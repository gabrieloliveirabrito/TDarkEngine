using TDarkEngine.Server.Services;

var builder = WebApplication.CreateBuilder(args);
builder.WebHost.UseUrls("http://localhost:5001");
builder.Services.AddSingleton<CoreRuntimeService>();
builder.Services.AddSingleton<WebSocketHub>();
builder.Services.AddSingleton<ConsoleRedirect>(sp =>
{
    var runtime = sp.GetRequiredService<CoreRuntimeService>();
    return new ConsoleRedirect(msg => runtime.WriteLog(msg));
});
builder.Logging.AddConsole();

var app = builder.Build();

// Redireciona Console.Out/Error (logs do .NET e do Core C++ via Logger.Initialize)
// para o WebSocketHub, que os encaminha aos clientes WebSocket.
var runtime = app.Services.GetRequiredService<CoreRuntimeService>();
var redirect = app.Services.GetRequiredService<ConsoleRedirect>();
Console.SetOut(redirect);
Console.SetError(redirect);
TDarkEngine.Engine.Logger.Initialize();

// Encerramento rápido: libera o CoreRuntimeService e o WebSocketHub ao parar a aplicação,
// evitando que o timer de renderização (16 ms) e as conexões WebSocket pendentes
// mantenham o processo vivo.
var hub = app.Services.GetRequiredService<WebSocketHub>();
app.Lifetime.ApplicationStopped.Register(() =>
{
    hub.Dispose();
    runtime.Dispose();
});

app.UseWebSockets(new WebSocketOptions { KeepAliveInterval = TimeSpan.FromSeconds(30) });
app.UseDefaultFiles();
app.UseStaticFiles();

app.MapGet("/health", () => Results.Ok(new { status = "ok" }));

app.MapGet("/metrics", (CoreRuntimeService rt) =>
{
    var m = rt.Metrics;
    return Results.Ok(new
    {
        frames_produced = m.FramesProduced,
        frames_captured = m.FramesCaptured,
        frames_sent = m.FramesSent,
        dirty_blocks_sent = m.DirtyBlocksSent,
        bytes_sent = m.BytesSent,
        bytes_sent_last_second = m.BytesSentLastSecond,
        fps_produced = Math.Round(m.FpsProduced, 2),
        fps_sent = Math.Round(m.FpsSent, 2),
        avg_capture_ms = Math.Round(m.AvgCaptureMs, 3),
        avg_send_ms = Math.Round(m.AvgSendMs, 3),
        avg_dirty_ratio = Math.Round(m.AvgDirtyRatio, 4),
        exceptions = m.Exceptions,
        disconnections = m.Disconnections,
        summary = m.GetSummary()
    });
});

app.MapGet("/api/source", (string? path) =>
{
    var p = string.IsNullOrEmpty(path) ? "Source" : path;
    return Results.Ok(SourceService.ListarPasta(p));
});

app.Map("/ws", async (HttpContext context) =>
{
    if (!context.WebSockets.IsWebSocketRequest)
    {
        context.Response.StatusCode = 400;
        return;
    }
    var hub = context.RequestServices.GetRequiredService<WebSocketHub>();
    var rt = context.RequestServices.GetRequiredService<CoreRuntimeService>();
    using var ws = await context.WebSockets.AcceptWebSocketAsync();
    await hub.HandleClient(ws, rt);
});

app.Run();
