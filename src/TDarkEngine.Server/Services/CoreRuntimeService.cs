using System;
using System.Text.Json;
using TDarkEngine.Engine;
using TDarkEngine.Engine.Math;

namespace TDarkEngine.Server.Services;

/// <summary>Região retangular de um frame que mudou desde o último envio.</summary>
public sealed class DirtyBlock
{
    public ushort X { get; init; }
    public ushort Y { get; init; }
    public ushort Width { get; init; }
    public ushort Height { get; init; }
    public byte[] Pixels { get; init; } = Array.Empty<byte>();
}

/// <summary>
/// Dono do CoreRuntime (EGL offscreen) e da Scene. Executa o loop de renderização
/// (Tick → Render → RenderOffscreen) e expõe os comandos de cena manipulados pelo
/// WebSocketHub. Envia apenas blocos sujos (dirty rectangles) para economizar banda.
/// </summary>
public sealed class CoreRuntimeService : IDisposable
{
    private CoreRuntime? _runtime;
    private Scene? _scene;
    private readonly object _lock = new();
    private bool _disposed;
    private System.Timers.Timer? _renderTimer;
    private byte[]? _lastFrame;

    private const int Width = 800;
    private const int Height = 600;
    private const int BlockSize = 32;

    public event Func<byte, DirtyBlock[], int, int, Task>? FrameReady;
    public event Action<string>? Log;

    /// <summary>Métricas de streaming de frame (produção, captura, envio, FPS, latência).</summary>
    public FrameMetrics Metrics { get; } = new();

    public bool IsReady
    {
        get
        {
            lock (_lock) { return _runtime != null && _scene != null; }
        }
    }

    public CoreRuntimeService()
    {
        // Logs do Core C++ são direcionados ao Console via Logger.Initialize()
        // (chamado em Program.cs) e dali encaminhados aos clientes pelo ConsoleRedirect.

        _runtime = CoreRuntime.CreateOffscreenEgl(Width, Height);
        if (_runtime == null)
        {
            LogMessage("CoreRuntime.CreateOffscreenEgl falhou.");
            Metrics.RecordException();
            return;
        }

        _scene = new Scene(_runtime);
        CriarCenaExemplo();
        SalvarCenaPadrao();

        LogMessage("CoreRuntime e Scene criados (EGL offscreen).");

        _renderTimer = new System.Timers.Timer(16); // ~60 FPS
        _renderTimer.Elapsed += (_, _) => RenderTick();
        _renderTimer.AutoReset = true;
        _renderTimer.Start();
    }

    private void RenderTick()
    {
        if (_disposed) return;

        lock (_lock)
        {
            if (_runtime == null || _scene == null) return;

            Metrics.RecordFrameProduced();

            var captureSw = System.Diagnostics.Stopwatch.StartNew();
            _runtime.Tick();
            _scene.Render();

            var pixels = _runtime.RenderOffscreen(_scene, Width, Height);
            captureSw.Stop();
            Metrics.RecordFrameCaptured(captureSw.Elapsed.TotalMilliseconds);

            var blocks = GetDirtyBlocks(pixels, _lastFrame, Width, Height, BlockSize);
            _lastFrame = (byte[])pixels.Clone();

            long dirtyBytes = 0;
            foreach (var b in blocks) dirtyBytes += b.Pixels.Length;
            var ratio = blocks.Length == 0 ? 0 : (double)dirtyBytes / (Width * Height * 4);
            Metrics.RecordDirtyRatio(ratio);

            _ = EnviarFrame(0, blocks, Width, Height); // Editor
            _ = EnviarFrame(1, blocks, Width, Height); // Jogo
        }
    }

    /// <summary>Chamado pelo WebSocketHub após enviar um frame para atualizar métricas de transmissão.</summary>
    public void ReportFrameSent(byte target, int blockCount, long bytes, double sendMs)
    {
        lock (_lock)
        {
            Metrics.RecordFrameSent(blockCount, bytes);
            Metrics.RecordSendMs(sendMs);
        }
    }

    private static DirtyBlock[] GetDirtyBlocks(byte[] current, byte[]? previous, int width, int height, int blockSize)
    {
        if (previous == null || previous.Length != current.Length)
        {
            // Primeiro frame: envia tudo como um único bloco.
            return new[]
            {
                new DirtyBlock
                {
                    X = 0,
                    Y = 0,
                    Width = (ushort)width,
                    Height = (ushort)height,
                    Pixels = current
                }
            };
        }

        var dirty = new List<DirtyBlock>();
        int cols = (width + blockSize - 1) / blockSize;
        int rows = (height + blockSize - 1) / blockSize;

        for (int by = 0; by < rows; by++)
        {
            for (int bx = 0; bx < cols; bx++)
            {
                int sx = bx * blockSize;
                int sy = by * blockSize;
                int bw = Math.Min(blockSize, width - sx);
                int bh = Math.Min(blockSize, height - sy);

                bool isDirty = false;
                for (int yy = 0; yy < bh && !isDirty; yy++)
                {
                    int rowBase = ((sy + yy) * width + sx) * 4;
                    for (int xx = 0; xx < bw && !isDirty; xx++)
                    {
                        int idx = rowBase + xx * 4;
                        if (current[idx] != previous[idx] ||
                            current[idx + 1] != previous[idx + 1] ||
                            current[idx + 2] != previous[idx + 2] ||
                            current[idx + 3] != previous[idx + 3])
                        {
                            isDirty = true;
                        }
                    }
                }

                if (!isDirty) continue;

                int pixelLen = bw * bh * 4;
                var blockPixels = new byte[pixelLen];
                int pi = 0;
                for (int yy = 0; yy < bh; yy++)
                {
                    int rowStart = ((sy + yy) * width + sx) * 4;
                    Array.Copy(current, rowStart, blockPixels, pi, bw * 4);
                    pi += bw * 4;
                }

                dirty.Add(new DirtyBlock
                {
                    X = (ushort)sx,
                    Y = (ushort)sy,
                    Width = (ushort)bw,
                    Height = (ushort)bh,
                    Pixels = blockPixels
                });
            }
        }

        return dirty.Count == 0
            ? Array.Empty<DirtyBlock>()
            : dirty.ToArray();
    }

    private Task EnviarFrame(byte target, DirtyBlock[] blocks, int w, int h)
        => FrameReady?.Invoke(target, blocks, w, h) ?? Task.CompletedTask;

    public void LogMessage(string msg)
    {
        Log?.Invoke(msg);
    }

    public void WriteLog(string msg)
    {
        Log?.Invoke(msg);
    }

    public IReadOnlyList<object> GetSceneSync()
    {
        lock (_lock)
        {
            if (_scene == null) return Array.Empty<object>();
            var list = new List<object>();
            foreach (var root in _scene.Roots)
                AdicionarObjetoRecursivo(list, root);
            return list;
        }
    }

    private void AdicionarObjetoRecursivo(List<object> list, GameObject go)
    {
        list.Add(new
        {
            id = go.Id,
            name = go.Name,
            position = new[] { go.Transform.Position.X, go.Transform.Position.Y, go.Transform.Position.Z },
            rotation = new[] { go.Transform.Rotation.X, go.Transform.Rotation.Y, go.Transform.Rotation.Z, go.Transform.Rotation.W },
            scale = new[] { go.Transform.Scale.X, go.Transform.Scale.Y, go.Transform.Scale.Z },
            active = go.Active,
            parentId = go.Parent?.Id ?? 0,
            renderable = go.GetComponent<PrimitiveRenderer>() is { } r && r.Enabled
        });
        foreach (var child in go.Children) AdicionarObjetoRecursivo(list, child);
    }

    private GameObject? EncontrarObjeto(ulong id)
    {
        if (_scene == null) return null;
        foreach (var root in _scene.Roots)
        {
            var found = EncontrarRecursivo(root, id);
            if (found != null) return found;
        }
        return null;
    }

    private static GameObject? EncontrarRecursivo(GameObject go, ulong id)
    {
        if (go.Id == id) return go;
        foreach (var child in go.Children)
        {
            var found = EncontrarRecursivo(child, id);
            if (found != null) return found;
        }
        return null;
    }

    public void SetTransform(ulong objectId, Vector3 position, Quaternion rotation, Vector3 scale)
    {
        lock (_lock)
        {
            try
            {
                _scene?.SetTransform(objectId, position, rotation, scale);
                LogMessage($"transform objectId={objectId} pos=({position.X:G4},{position.Y:G4},{position.Z:G4})");
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em SetTransform: {ex.Message}");
            }
        }
    }

    public void CreateGameObject(string name, ulong? parentId)
    {
        lock (_lock)
        {
            try
            {
                if (_scene == null) return;
                GameObject? parent = null;
                if (parentId.HasValue && parentId.Value != 0) parent = EncontrarObjeto(parentId.Value);
                var go = _scene.CreateGameObject(name, parent);
                LogMessage($"create id={go.Id} name={name} parent={parentId ?? 0}");
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em CreateGameObject: {ex.Message}");
            }
        }
    }

    public void Destroy(ulong objectId)
    {
        lock (_lock)
        {
            try
            {
                if (_scene == null) return;
                var go = EncontrarObjeto(objectId);
                if (go != null)
                {
                    _scene.Destroy(go);
                    LogMessage($"destroy id={objectId}");
                }
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em Destroy: {ex.Message}");
            }
        }
    }

    public void SetActive(ulong objectId, bool active)
    {
        lock (_lock)
        {
            try
            {
                var go = EncontrarObjeto(objectId);
                if (go != null)
                {
                    go.Active = active;
                    LogMessage($"setActive id={objectId} active={active}");
                }
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em SetActive: {ex.Message}");
            }
        }
    }

    public void SetParent(ulong objectId, ulong parentId)
    {
        lock (_lock)
        {
            try
            {
                var go = EncontrarObjeto(objectId);
                var parent = parentId == 0 ? null : EncontrarObjeto(parentId);
                if (go != null) go.SetParent(parent);
                LogMessage($"setParent id={objectId} parentId={parentId}");
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em SetParent: {ex.Message}");
            }
        }
    }

    public async Task Save(string path)
    {
        lock (_lock)
        {
            try
            {
                if (_scene == null) return;
                var full = ResolvePath(path);
                Directory.CreateDirectory(Path.GetDirectoryName(full) ?? string.Empty);
                ToonScene.SerializeToFile(_scene, "Scene", full);
                LogMessage($"save {full}");
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em Save: {ex.Message}");
            }
        }
        await Task.CompletedTask;
    }

    public async Task<bool> Load(string path)
    {
        lock (_lock)
        {
            try
            {
                if (_runtime == null) return false;
                var full = ResolvePath(path);
                if (!File.Exists(full))
                {
                    LogMessage($"load falhou: arquivo não encontrado {full}");
                    return false;
                }

                var oldScene = _scene;
                _scene = ToonScene.Deserialize(_runtime, full, "Scene");
                oldScene?.Dispose();
                _lastFrame = null; // Força reenvio completo do próximo frame
                LogMessage($"load {full} ({_scene.Roots.Count} roots)");
                return true;
            }
            catch (Exception ex)
            {
                Metrics.RecordException();
                LogMessage($"exceção em Load: {ex.Message}");
                return false;
            }
        }
    }

    private static string ResolvePath(string path)
    {
        var root = Directory.GetCurrentDirectory();
        return Path.GetFullPath(Path.Combine(root, path));
    }

    private void CriarCenaExemplo()
    {
        if (_scene == null) return;
        var root = _scene.CreateGameObject("Root");
        root.Transform.SetPosition(0, 0, 0);

        var cube = _scene.CreateGameObject("Cube", root);
        cube.Transform.SetPosition(0, 0, -3);
        cube.AddComponent<PrimitiveRenderer>(r =>
        {
            r.Type = PrimitiveType.Cube;
            r.Parameters = new PrimitiveParams { Size = 1, R = 0.2f, G = 0.7f, B = 1.0f };
        });

        var sphere = _scene.CreateGameObject("Sphere", root);
        sphere.Transform.SetPosition(2, 0, -3);
        sphere.AddComponent<PrimitiveRenderer>(r =>
        {
            r.Type = PrimitiveType.Sphere;
            r.Parameters = new PrimitiveParams { Size = 0.7f, R = 1.0f, G = 0.3f, B = 0.3f };
        });
    }

    private void SalvarCenaPadrao()
    {
        try
        {
            var full = ResolvePath("Source");
            Directory.CreateDirectory(full);
            var scenePath = Path.Combine(full, "default.toon");
            Save(scenePath).GetAwaiter().GetResult();
        }
        catch (Exception ex)
        {
            LogMessage($"salvar cena padrão falhou: {ex.Message}");
        }
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        _renderTimer?.Stop();
        _renderTimer?.Dispose();
        lock (_lock)
        {
            _scene?.Dispose();
            _runtime?.Dispose();
        }
    }
}
