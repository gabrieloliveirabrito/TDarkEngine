using System.Diagnostics;
using System.Net.WebSockets;
using System.Text;
using System.Text.Json;
using TDarkEngine.Engine;
using TDarkEngine.Engine.Math;

namespace TDarkEngine.Server.Services;

/// <summary>
/// Gerencia clientes WebSocket, transmite frames binários (Editor=0, Jogo=1) e
/// despacha comandos JSON para o CoreRuntimeService. Não conhece a implementação
/// do Core: depende apenas de CoreRuntimeService.
/// </summary>
public sealed class WebSocketHub : IDisposable
{
    private readonly CoreRuntimeService _runtime;
    private readonly List<WebSocket> _clients = new();
    private readonly object _clientsLock = new();
    private bool _disposed;

    public WebSocketHub(CoreRuntimeService runtime)
    {
        _runtime = runtime;
        _runtime.FrameReady += OnFrameReady;
        _runtime.Log += OnLog;
    }

    private async Task OnFrameReady(byte target, DirtyBlock[] blocks, int width, int height)
    {
        var frame = BuildFrame(target, blocks, width, height);
        await BroadcastBinary(frame, target, blocks.Length, frame.Length);
    }

    private void OnLog(string message)
        => _ = BroadcastJson(new { type = "log", message, timestamp = DateTimeOffset.UtcNow.ToUnixTimeMilliseconds() });

    public async Task HandleClient(WebSocket webSocket, CoreRuntimeService runtime)
    {
        lock (_clientsLock) _clients.Add(webSocket);

        try
        {
            // Sincroniza cena e lista de fontes assim que o cliente conecta.
            await SendJson(webSocket, new { type = "sceneSync", objects = runtime.GetSceneSync() });
            await SendJson(webSocket, new { type = "sourceList", path = "Source", tree = SourceService.ListarPasta("Source") });

            var buffer = new byte[8192];
            while (webSocket.State == WebSocketState.Open && !_disposed)
            {
                var result = await webSocket.ReceiveAsync(new ArraySegment<byte>(buffer), CancellationToken.None);
                if (result.MessageType == WebSocketMessageType.Close)
                {
                    await webSocket.CloseAsync(WebSocketCloseStatus.NormalClosure, "fechado pelo cliente", CancellationToken.None);
                    break;
                }
                if (result.MessageType == WebSocketMessageType.Binary)
                {
                    // O cliente não envia binário neste MVP.
                }
                else if (result.MessageType == WebSocketMessageType.Text)
                {
                    var json = Encoding.UTF8.GetString(buffer, 0, result.Count);
                    await ProcessCommand(webSocket, runtime, json);
                }
            }
        }
        catch (WebSocketException ex)
        {
            _runtime.Metrics.RecordDisconnection();
            _runtime.LogMessage($"WebSocket desconectado: {ex.Message}");
        }
        catch (Exception ex)
        {
            _runtime.Metrics.RecordException();
            _runtime.LogMessage($"WebSocket exceção: {ex.Message}");
        }
        finally
        {
            lock (_clientsLock) _clients.Remove(webSocket);
        }
    }

    private async Task ProcessCommand(WebSocket ws, CoreRuntimeService runtime, string json)
    {
        try
        {
            using var doc = JsonDocument.Parse(json);
            var root = doc.RootElement;
            if (!root.TryGetProperty("type", out var typeProp)) return;
            var type = typeProp.GetString() ?? string.Empty;

            switch (type)
            {
                case "transform":
                    ProcessTransform(runtime, root);
                    break;
                case "create":
                    ProcessCreate(runtime, root);
                    break;
                case "destroy":
                    ProcessDestroy(runtime, root);
                    break;
                case "setActive":
                    ProcessSetActive(runtime, root);
                    break;
                case "setParent":
                    ProcessSetParent(runtime, root);
                    break;
                case "sceneSync":
                    await SendJson(ws, new { type = "sceneSync", objects = runtime.GetSceneSync() });
                    break;
                case "save":
                    await ProcessSave(runtime, root);
                    break;
                case "load":
                    await ProcessLoad(ws, runtime, root);
                    break;
                case "sourceList":
                    await SendJson(ws, new { type = "sourceList", path = "Source", tree = SourceService.ListarPasta("Source") });
                    break;
                case "pick":
                    // Seleção é feita pelo cliente (projeção das posições do sceneSync).
                    await SendJson(ws, new { type = "pickAck" });
                    break;
            }
        }
        catch (Exception ex)
        {
            _runtime.Metrics.RecordException();
            await SendJson(ws, new { type = "error", message = ex.Message });
        }
    }

    private static void ProcessTransform(CoreRuntimeService runtime, JsonElement root)
    {
        var id = root.GetProperty("objectId").GetUInt64();
        var pos = root.GetProperty("position");
        var rot = root.GetProperty("rotation");
        var scl = root.GetProperty("scale");
        runtime.SetTransform(id,
            new Vector3(pos[0].GetSingle(), pos[1].GetSingle(), pos[2].GetSingle()),
            new Quaternion(rot[0].GetSingle(), rot[1].GetSingle(), rot[2].GetSingle(), rot[3].GetSingle()),
            new Vector3(scl[0].GetSingle(), scl[1].GetSingle(), scl[2].GetSingle()));
    }

    private static void ProcessCreate(CoreRuntimeService runtime, JsonElement root)
    {
        var name = root.GetProperty("name").GetString() ?? "GameObject";
        ulong? parentId = null;
        if (root.TryGetProperty("parentId", out var pid) && pid.GetUInt64() != 0)
            parentId = pid.GetUInt64();
        runtime.CreateGameObject(name, parentId);
    }

    private static void ProcessDestroy(CoreRuntimeService runtime, JsonElement root)
    {
        var id = root.GetProperty("objectId").GetUInt64();
        runtime.Destroy(id);
    }

    private static void ProcessSetActive(CoreRuntimeService runtime, JsonElement root)
    {
        var id = root.GetProperty("objectId").GetUInt64();
        var active = root.GetProperty("active").GetBoolean();
        runtime.SetActive(id, active);
    }

    private static void ProcessSetParent(CoreRuntimeService runtime, JsonElement root)
    {
        var id = root.GetProperty("objectId").GetUInt64();
        var parentId = root.GetProperty("parentId").GetUInt64();
        runtime.SetParent(id, parentId);
    }

    private async Task ProcessSave(CoreRuntimeService runtime, JsonElement root)
    {
        var path = root.GetProperty("path").GetString() ?? "scene.toon";
        await runtime.Save(path);
        await BroadcastJson(new { type = "saved", path });
    }

    private async Task ProcessLoad(WebSocket ws, CoreRuntimeService runtime, JsonElement root)
    {
        var path = root.GetProperty("path").GetString() ?? "scene.toon";
        var ok = await runtime.Load(path);
        if (!ok)
        {
            await SendJson(ws, new { type = "error", message = $"Arquivo não encontrado: {path}" });
            return;
        }
        await BroadcastJson(new { type = "sceneSync", objects = runtime.GetSceneSync() });
    }

    private static byte[] BuildFrame(byte target, DirtyBlock[] blocks, int width, int height)
    {
        using var ms = new MemoryStream();
        using var bw = new BinaryWriter(ms);
        bw.Write(target);
        bw.Write((ushort)blocks.Length);
        bw.Write((ushort)width);
        bw.Write((ushort)height);
        bw.Write(_frameSequence++);
        foreach (var block in blocks)
        {
            bw.Write(block.X);
            bw.Write(block.Y);
            bw.Write(block.Width);
            bw.Write(block.Height);
            bw.Write((uint)block.Pixels.Length);
            bw.Write(block.Pixels);
        }
        return ms.ToArray();
    }

    private static int _frameSequence;

    private static byte[] BuildJsonFrame(object message)
    {
        var json = JsonSerializer.Serialize(message);
        var bytes = Encoding.UTF8.GetBytes(json);
        using var ms = new MemoryStream();
        using var bw = new BinaryWriter(ms);
        bw.Write((byte)2);
        bw.Write((uint)bytes.Length);
        bw.Write(bytes);
        return ms.ToArray();
    }

    private async Task BroadcastBinary(byte[] frame, byte target, int blockCount, long frameBytes)
    {
        List<WebSocket> targets;
        lock (_clientsLock) targets = _clients.Where(w => w.State == WebSocketState.Open).ToList();

        if (targets.Count == 0) return;

        var sendSw = Stopwatch.StartNew();
        var dead = new List<WebSocket>();
        foreach (var ws in targets)
        {
            try
            {
                await ws.SendAsync(frame, WebSocketMessageType.Binary, true, CancellationToken.None);
            }
            catch (WebSocketException)
            {
                dead.Add(ws);
            }
            catch (Exception ex)
            {
                _runtime.Metrics.RecordException();
                _runtime.LogMessage($"exceção ao enviar frame binário: {ex.Message}");
                dead.Add(ws);
            }
        }
        sendSw.Stop();

        lock (_clientsLock)
        {
            foreach (var d in dead) _clients.Remove(d);
        }

        // Reporta métricas de envio ao CoreRuntimeService (uma vez por frame, não por cliente)
        _runtime.ReportFrameSent(target, blockCount, frameBytes, sendSw.Elapsed.TotalMilliseconds);
    }

    private Task BroadcastJson(object message)
    {
        var frame = BuildJsonFrame(message);
        List<WebSocket> targets;
        lock (_clientsLock) targets = _clients.Where(w => w.State == WebSocketState.Open).ToList();

        var dead = new List<WebSocket>();
        foreach (var ws in targets)
        {
            try { _ = ws.SendAsync(frame, WebSocketMessageType.Binary, true, CancellationToken.None); }
            catch { dead.Add(ws); }
        }

        lock (_clientsLock)
        {
            foreach (var d in dead) _clients.Remove(d);
        }
        return Task.CompletedTask;
    }

    private static Task SendJson(WebSocket ws, object message)
    {
        var frame = BuildJsonFrame(message);
        return ws.SendAsync(frame, WebSocketMessageType.Binary, true, CancellationToken.None);
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        _runtime.FrameReady -= OnFrameReady;
        _runtime.Log -= OnLog;
        lock (_clientsLock)
        {
            foreach (var ws in _clients.ToArray())
            {
                try { ws.Abort(); } catch { }
            }
            _clients.Clear();
        }
    }
}
