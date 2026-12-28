using System;
using System.Runtime.InteropServices;
using System.Threading;
using Avalonia;
using Avalonia.Media;
using Avalonia.Media.Imaging;
using Avalonia.Platform;
using Avalonia.Threading;
using System.Windows.Input;
using TDarkEngine.Engine;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class EditorViewModel : ViewModelBase, IDisposable
{
    private readonly string _projectPath;
    private CoreRuntime? _runtime;
    private DispatcherTimer? _renderTimer;
    private WriteableBitmap? _bitmap;
    private byte[]? _rgba;
    private byte[]? _bgra;
    private int _viewportWidth = 800;
    private int _viewportHeight = 600;
    private bool _disposed;
    private int _frames;
    private DateTime _lastFps = DateTime.UtcNow;
    private WriteableBitmap? _viewportBitmap;
    private string _status = string.Empty;
    private string _fpsText = "FPS: 0";
    private string _hudText = string.Empty;
    private BackendType _selectedBackend = BackendType.OpenGL;

    public WriteableBitmap? ViewportBitmap
    {
        get => _viewportBitmap;
        private set => Set(ref _viewportBitmap, value);
    }
    public string Status
    {
        get => _status;
        set => Set(ref _status, value);
    }
    public string FpsText
    {
        get => _fpsText;
        set => Set(ref _fpsText, value);
    }
    public string HudText
    {
        get => _hudText;
        set => Set(ref _hudText, value);
    }
    public BackendType SelectedBackend
    {
        get => _selectedBackend;
        set => Set(ref _selectedBackend, value);
    }
    public IReadOnlyList<BackendType> AvailableBackends => CoreBindings.GetAvailableBackends();
    public ICommand RestartCommand { get; }

    public EditorViewModel(string projectPath)
    {
        _projectPath = projectPath;
        RestartCommand = new RelayCommand(_ => Restart());
        Status = $"Projeto: {projectPath}";
        HudText = $"TDarkEngine Editor  |  Projeto: {projectPath}  |  Backend: {SelectedBackend}";
        Initialize();
    }

    void Initialize()
    {
        try
        {
            if (!CoreBindings.IsBackendAvailable(SelectedBackend))
            {
                Status = $"Backend {SelectedBackend} não disponível.";
                return;
            }

            _runtime = CoreRuntime.CreateOffscreen(SelectedBackend, _viewportWidth, _viewportHeight);
            _rgba = new byte[_viewportWidth * _viewportHeight * 4];
            _bgra = new byte[_viewportWidth * _viewportHeight * 4];

            _bitmap = new WriteableBitmap(
                new PixelSize(_viewportWidth, _viewportHeight),
                new Vector(96, 96),
                PixelFormat.Bgra8888,
                AlphaFormat.Opaque);

            ViewportBitmap = _bitmap;

            _renderTimer = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(16) };
            _renderTimer.Tick += OnRenderTick;
            _renderTimer.Start();

            Status = $"Viewport offscreen ativo ({_viewportWidth}x{_viewportHeight}, {SelectedBackend}).";
        }
        catch (Exception ex)
        {
            Status = $"Falha ao iniciar viewport: {ex.Message}";
        }
    }

    void OnRenderTick(object? sender, EventArgs e)
    {
        if (_disposed || _runtime is null || _bitmap is null || _rgba is null || _bgra is null)
            return;

        try
        {
            _runtime.Tick();

            _runtime.RenderOffscreen(_viewportWidth, _viewportHeight).CopyTo(_rgba, 0);

            int width = _viewportWidth;
            int height = _viewportHeight;
            unsafe
            {
                fixed (byte* src = _rgba)
                fixed (byte* dst = _bgra)
                {
                    for (int y = 0; y < height; y++)
                    {
                        int row = y * width * 4;
                        for (int x = 0; x < width; x++)
                        {
                            int o = row + x * 4;
                            dst[o] = src[o + 2]; // B
                            dst[o + 1] = src[o + 1]; // G
                            dst[o + 2] = src[o]; // R
                            dst[o + 3] = src[o + 3]; // A
                        }
                    }
                }
            }

            using (var fb = _bitmap.Lock())
            {
                unsafe
                {
                    fixed (byte* src = _bgra)
                    {
                        byte* dest = (byte*)fb.Address;
                        for (int y = 0; y < height; y++)
                        {
                            Buffer.MemoryCopy(
                                src + y * width * 4,
                                dest + y * fb.RowBytes,
                                width * 4,
                                width * 4);
                        }
                    }
                }
            }

            _frames++;
            var now = DateTime.UtcNow;
            if ((now - _lastFps).TotalSeconds >= 1.0)
            {
                FpsText = $"FPS: {_frames}";
                _frames = 0;
                _lastFps = now;
            }
        }
        catch
        {
            // Render loop transient failure; keep running
        }
    }

    public void Restart()
    {
        _renderTimer?.Stop();
        _runtime?.Dispose();
        _runtime = null;
        _bitmap = null;
        ViewportBitmap = null;
        Initialize();
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        _renderTimer?.Stop();
        _runtime?.Dispose();
        _bitmap?.Dispose();
    }
}
