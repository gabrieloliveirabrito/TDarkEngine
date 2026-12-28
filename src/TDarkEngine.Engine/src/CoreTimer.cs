namespace TDarkEngine.Engine;

/// <summary>
/// Handle gerenciado de um timer nativo do Core. O avanço ocorre em
/// <see cref="CoreRuntime.Tick"/> sem threads ou callbacks gerenciados por frame.
/// </summary>
public sealed class CoreTimer : IDisposable
{
    private readonly CoreRuntime _runtime;
    private readonly ulong _id;
    private bool _disposed;

    internal CoreTimer(CoreRuntime runtime, ulong id)
    {
        _runtime = runtime;
        _id = id;
    }

    public ulong Id => _id;

    public float Elapsed => Read().Elapsed;
    public float Duration => Read().Duration;
    public float Progress => Read().Progress;
    public bool IsRunning => Read().Running != 0;
    public bool IsFinished => Read().Finished != 0;
    public ulong Cycles => Read().Cycles;

    public bool Reset()
    {
        ThrowIfDisposed();
        return _runtime.ResetTimer(_id);
    }

    public bool Pause()
    {
        ThrowIfDisposed();
        return _runtime.PauseTimer(_id, true);
    }

    public bool Resume()
    {
        ThrowIfDisposed();
        return _runtime.PauseTimer(_id, false);
    }

    public bool SetLooping(bool looping)
    {
        ThrowIfDisposed();
        return _runtime.SetTimerLooping(_id, looping);
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        _runtime.DestroyTimer(_id);
    }

    private NativeTimerInfo Read()
    {
        ThrowIfDisposed();
        if (!_runtime.TryGetTimerInfo(_id, out NativeTimerInfo info))
        {
            throw new ObjectDisposedException(nameof(CoreTimer));
        }
        return info;
    }

    private void ThrowIfDisposed()
    {
        if (_disposed)
        {
            throw new ObjectDisposedException(nameof(CoreTimer));
        }
    }
}
