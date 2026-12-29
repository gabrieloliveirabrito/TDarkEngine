using TDarkEngine.Engine.Math;

namespace TDarkEngine.Engine;

/// <summary>Janela nativa, backend de renderização, tempo e timers gerenciados pelo Core via P/Invoke.</summary>
public sealed class CoreRuntime : IDisposable
{
    private IntPtr _handle;
    private bool _disposed;

    internal IntPtr Handle
    {
        get
        {
            ThrowIfDisposed();
            return _handle;
        }
    }

    internal bool IsDisposed => _disposed;

    private CoreRuntime(IntPtr handle)
    {
        _handle = handle;
    }

    public float DeltaTime { get; private set; }
    public float TotalTime => CoreNative.RuntimeGetTime(Handle);

    private bool _dirty = true;
    public bool Dirty
    {
        get => _dirty;
        set => _dirty = value;
    }

    public void MarkDirty() => _dirty = true;

    public float TimeScale
    {
        get => _timeScale;
        set
        {
            ThrowIfDisposed();
            if (value < 0.0f) throw new ArgumentOutOfRangeException(nameof(value));
            CoreNative.RuntimeSetTimeScale(_handle, value);
            _timeScale = value;
        }
    }

    public bool Paused
    {
        get => _paused;
        set
        {
            ThrowIfDisposed();
            CoreNative.RuntimeSetPaused(_handle, value ? 1 : 0);
            _paused = value;
        }
    }

    private float _timeScale = 1.0f;
    private bool _paused;

    public static CoreRuntime Create(
        BackendType backend,
        string title = "TDarkEngine",
        int width = 800,
        int height = 600)
    {
        if (!CoreBindings.IsBackendAvailable(backend))
        {
            throw new InvalidOperationException(
                $"O backend {CoreBindings.GetBackendName(backend)} não está disponível nesta plataforma.");
        }

        IntPtr handle = CoreNative.RuntimeCreate((int)backend, title, width, height);
        if (handle == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"Falha ao inicializar o Core com o backend {CoreBindings.GetBackendName(backend)}.");
        }

        return new CoreRuntime(handle);
    }

    public static CoreRuntime CreateOffscreen(
        BackendType backend,
        int width = 800,
        int height = 600)
    {
        if (!CoreBindings.IsBackendAvailable(backend))
        {
            throw new InvalidOperationException(
                $"O backend {CoreBindings.GetBackendName(backend)} não está disponível nesta plataforma.");
        }

        IntPtr handle = CoreNative.RuntimeCreateOffscreen((int)backend, width, height);
        if (handle == IntPtr.Zero)
        {
            throw new InvalidOperationException(
                $"Falha ao inicializar o Core offscreen com o backend {CoreBindings.GetBackendName(backend)}.");
        }

        return new CoreRuntime(handle);
    }

    public static CoreRuntime? CreateOffscreenEgl(
        int width = 800,
        int height = 600)
    {
        IntPtr handle = CoreNative.RuntimeCreateOffscreenEgl(width, height);
        if (handle == IntPtr.Zero)
        {
            return null;
        }

        return new CoreRuntime(handle);
    }

    public bool PollEvents()
    {
        ThrowIfDisposed();
        return CoreNative.RuntimePollEvents(_handle) != 0;
    }

    /// <summary>
    /// Avança o relógio do jogo, atualiza os timers nativos e retorna o delta time
    /// já afetado por <see cref="TimeScale"/> e <see cref="Paused"/>.
    /// </summary>
    public float Tick()
    {
        ThrowIfDisposed();
        DeltaTime = CoreNative.RuntimeTick(_handle);
        return DeltaTime;
    }

    public CoreTimer CreateTimer(float durationSeconds, bool looping = false)
    {
        ThrowIfDisposed();
        if (durationSeconds < 0.0f)
        {
            throw new ArgumentOutOfRangeException(nameof(durationSeconds));
        }

        ulong id = CoreNative.TimerCreate(_handle, durationSeconds, looping ? 1 : 0);
        if (id == 0)
        {
            throw new InvalidOperationException("Falha ao criar timer nativo.");
        }
        return new CoreTimer(this, id);
    }

    public void Clear(float r, float g, float b, float a = 1.0f)
    {
        ThrowIfDisposed();
        CoreNative.RuntimeClear(_handle, r, g, b, a);
    }

    /// <summary>Desenha um primitivo descrito pelo enumerador e seus parâmetros.</summary>
    public void DrawPrimitive(PrimitiveType type, PrimitiveParams? parameters = null)
    {
        ThrowIfDisposed();
        PrimitiveParams resolved = parameters ?? new PrimitiveParams();
        CoreNative.RuntimeDrawPrimitive(_handle, (int)type, ref resolved);
    }

    /// <summary>Desenha um primitivo já montado.</summary>
    public void DrawPrimitive(Primitive primitive)
    {
        DrawPrimitive(primitive.Type, primitive.Parameters);
    }

    /// <summary>Desenha um primitivo com uma matriz de modelo calculada pelo Core/Engine.</summary>
    public void DrawPrimitiveTransformed(
        PrimitiveType type,
        Matrix4x4 transform,
        PrimitiveParams? parameters = null)
    {
        ThrowIfDisposed();
        PrimitiveParams resolved = parameters ?? new PrimitiveParams();
        CoreNative.RuntimeDrawPrimitiveTransformed(
            _handle,
            (int)type,
            ref resolved,
            transform.ToArray());
    }

    /// <summary>Desenha texto de HUD em coordenadas de pixel, independente do espaço 3D.</summary>
    public void DrawText(
        string text,
        float x,
        float y,
        float scale = 3.0f,
        float r = 1.0f,
        float g = 1.0f,
        float b = 1.0f)
    {
        ThrowIfDisposed();
        if (string.IsNullOrEmpty(text)) return;
        CoreNative.RuntimeDrawText(_handle, text, x, y, scale, r, g, b);
    }

    public void Present()
    {
        ThrowIfDisposed();
        CoreNative.RuntimePresent(_handle);
    }

    /// <summary>
    /// Renderiza a cena para um buffer de pixels RGBA em memória (offscreen).
    /// Retorna um array de bytes (width * height * 4) com os pixels RGBA.
    /// </summary>
    public byte[] RenderOffscreen(Scene scene, int width, int height)
    {
        ThrowIfDisposed();
        if (width <= 0 || height <= 0)
            throw new ArgumentOutOfRangeException("width/height", "Dimensões devem ser positivas.");
        ArgumentNullException.ThrowIfNull(scene);

        byte[] pixels = new byte[width * height * 4];
        int result = CoreNative.RuntimeRenderOffscreen(_handle, scene.Handle, width, height, pixels);
        if (result == 0)
            throw new InvalidOperationException("Falha ao renderizar offscreen.");
        return pixels;
    }

    internal bool DestroyTimer(ulong timerId)
    {
        if (_disposed) return false;
        return CoreNative.TimerDestroy(_handle, timerId) != 0;
    }

    internal bool ResetTimer(ulong timerId)
    {
        ThrowIfDisposed();
        return CoreNative.TimerReset(_handle, timerId) != 0;
    }

    internal bool PauseTimer(ulong timerId, bool paused)
    {
        ThrowIfDisposed();
        return CoreNative.TimerSetPaused(_handle, timerId, paused ? 1 : 0) != 0;
    }

    internal bool SetTimerLooping(ulong timerId, bool looping)
    {
        ThrowIfDisposed();
        return CoreNative.TimerSetLooping(_handle, timerId, looping ? 1 : 0) != 0;
    }

    internal bool TryGetTimerInfo(ulong timerId, out NativeTimerInfo info)
    {
        if (_disposed)
        {
            info = default;
            return false;
        }
        return CoreNative.TimerGetInfo(_handle, timerId, out info) != 0;
    }

    public void Dispose()
    {
        if (_disposed) return;

        _disposed = true;
        if (_handle != IntPtr.Zero)
        {
            CoreNative.RuntimeDestroy(_handle);
            _handle = IntPtr.Zero;
        }
    }

    internal void ThrowIfDisposed()
    {
        if (_disposed)
        {
            throw new ObjectDisposedException(nameof(CoreRuntime));
        }
    }
}
