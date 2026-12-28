using TDarkEngine.Engine.Math;

namespace TDarkEngine.Engine;

/// <summary>Cena gerenciada pelo Core; mantém handles nativos e objetos gerenciados associados.</summary>
public sealed class Scene : IDisposable
{
    private readonly CoreRuntime _runtime;
    private readonly Dictionary<ulong, GameObject> _objects = new();
    private readonly List<GameObject> _roots = new();
    private readonly List<ScriptBehaviour> _scripts = new();
    private readonly List<ScriptBehaviour> _scriptSnapshot = new();
    private IntPtr _handle;
    private bool _disposed;

    public Scene(CoreRuntime runtime)
    {
        ArgumentNullException.ThrowIfNull(runtime);
        _runtime = runtime;
        _handle = CoreNative.SceneCreate(runtime.Handle);
        if (_handle == IntPtr.Zero)
        {
            throw new InvalidOperationException("Falha ao criar a cena nativa.");
        }
    }

    public IReadOnlyList<GameObject> Roots => _roots;
    public CoreRuntime Runtime => _runtime;

    internal IntPtr Handle
    {
        get
        {
            ThrowIfDisposed();
            return _handle;
        }
    }

    public GameObject CreateGameObject(string name = "GameObject", GameObject? parent = null)
    {
        ThrowIfDisposed();
        if (parent is not null && !ReferenceEquals(parent.Scene, this))
        {
            throw new InvalidOperationException("O pai pertence a outra cena.");
        }

        ulong id = CoreNative.SceneCreateObject(Handle, parent?.Id ?? 0);
        if (id == 0)
        {
            throw new InvalidOperationException("Falha ao criar o objeto nativo.");
        }

        var gameObject = new GameObject(this, id, name);
        _objects.Add(id, gameObject);

        if (parent is null)
        {
            _roots.Add(gameObject);
        }
        else
        {
            parent.AttachChild(gameObject);
            gameObject.SetParentReference(parent);
        }

        return gameObject;
    }

    public void Destroy(GameObject gameObject)
    {
        ArgumentNullException.ThrowIfNull(gameObject);
        ThrowIfDisposed();
        if (!ReferenceEquals(gameObject.Scene, this) || gameObject.IsDestroyed) return;

        var subtree = new List<GameObject>();
        CollectManagedSubtree(gameObject, subtree);

        CoreNative.SceneDestroyObject(_handle, gameObject.Id);

        if (gameObject.Parent is not null)
        {
            gameObject.Parent.DetachChild(gameObject);
        }
        else
        {
            _roots.Remove(gameObject);
        }

        foreach (GameObject item in subtree)
        {
            _objects.Remove(item.Id);
            item.DetachAllComponents();
            item.MarkDestroyed();
        }
    }

    public void SetParent(GameObject gameObject, GameObject? parent)
    {
        ArgumentNullException.ThrowIfNull(gameObject);
        ThrowIfDisposed();
        EnsureAlive(gameObject);
        if (parent is not null)
        {
            if (!ReferenceEquals(parent.Scene, this)) throw new InvalidOperationException("O pai pertence a outra cena.");
            EnsureAlive(parent);
        }

        ulong parentId = parent?.Id ?? 0;
        if (CoreNative.SceneSetParent(_handle, gameObject.Id, parentId) == 0)
        {
            throw new InvalidOperationException("Hierarquia inválida: o pai não pode ser descendente do objeto.");
        }

        if (gameObject.Parent is not null)
        {
            gameObject.Parent.DetachChild(gameObject);
        }
        else
        {
            _roots.Remove(gameObject);
        }

        if (parent is null)
        {
            _roots.Add(gameObject);
            gameObject.SetParentReference(null);
        }
        else
        {
            parent.AttachChild(gameObject);
            gameObject.SetParentReference(parent);
        }
    }

    public void SetActive(GameObject gameObject, bool active)
    {
        ArgumentNullException.ThrowIfNull(gameObject);
        ThrowIfDisposed();
        EnsureAlive(gameObject);
        if (CoreNative.SceneSetActive(_handle, gameObject.Id, active ? 1 : 0) == 0)
        {
            throw new InvalidOperationException("Falha ao atualizar o estado ativo do objeto.");
        }
    }

    public void Update(float deltaTime)
    {
        ThrowIfDisposed();
        if (_scripts.Count == 0) return;

        _scriptSnapshot.Clear();
        _scriptSnapshot.AddRange(_scripts);
        foreach (ScriptBehaviour script in _scriptSnapshot)
        {
            GameObject? owner = script.Owner;
            if (owner is null || owner.IsDestroyed || !owner.IsActiveInHierarchy) continue;
            if (!script.Enabled || !script.IsLoaded) continue;
            script.Update(deltaTime);
        }
    }

    public void Render()
    {
        ThrowIfDisposed();
        CoreNative.SceneRender(_runtime.Handle, _handle);
    }

    public int GetRenderableCount()
    {
        ThrowIfDisposed();
        return CoreNative.SceneGetRenderableCount(_handle);
    }

    public Matrix4x4 GetWorldMatrix(GameObject gameObject)
    {
        ArgumentNullException.ThrowIfNull(gameObject);
        ThrowIfDisposed();
        EnsureAlive(gameObject);
        var values = new float[16];
        if (CoreNative.SceneGetWorldMatrix(_handle, gameObject.Id, values) == 0)
        {
            throw new InvalidOperationException("Objeto não encontrado na cena nativa.");
        }
        return Matrix4x4.FromArray(values);
    }

    internal void SetTransform(ulong objectId, Vector3 position, Quaternion rotation, Vector3 scale)
    {
        ThrowIfDisposed();
        if (CoreNative.SceneSetTransform(
                _handle,
                objectId,
                position.X, position.Y, position.Z,
                rotation.X, rotation.Y, rotation.Z, rotation.W,
                scale.X, scale.Y, scale.Z) == 0)
        {
            throw new InvalidOperationException("Falha ao atualizar o Transform nativo.");
        }
    }

    internal void SetRenderable(ulong objectId, PrimitiveType type, PrimitiveParams parameters)
    {
        ThrowIfDisposed();
        PrimitiveParams resolved = parameters;
        CoreNative.SceneSetRenderable(_handle, objectId, (int)type, ref resolved);
    }

    internal void ClearRenderable(ulong objectId)
    {
        if (_disposed) return;
        CoreNative.SceneClearRenderable(_handle, objectId);
    }

    internal void RefreshScriptState(ulong objectId, bool ready)
    {
        if (_disposed) return;
        CoreNative.SceneSetScriptReady(_handle, objectId, ready ? 1 : 0);
    }

    internal void RegisterScript(ScriptBehaviour script)
    {
        if (!_scripts.Contains(script))
        {
            _scripts.Add(script);
        }
    }

    internal void UnregisterScript(ScriptBehaviour script)
    {
        _scripts.Remove(script);
    }

    private void CollectManagedSubtree(GameObject gameObject, List<GameObject> result)
    {
        result.Add(gameObject);
        foreach (GameObject child in gameObject.Children)
        {
            CollectManagedSubtree(child, result);
        }
    }

    private void EnsureAlive(GameObject gameObject)
    {
        if (gameObject.IsDestroyed || !ReferenceEquals(gameObject.Scene, this))
        {
            throw new ObjectDisposedException(nameof(GameObject));
        }
    }

    private void ThrowIfDisposed()
    {
        if (_disposed)
        {
            throw new ObjectDisposedException(nameof(Scene));
        }
    }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;

        if (!_runtime.IsDisposed && _handle != IntPtr.Zero)
        {
            CoreNative.SceneDestroy(_runtime.Handle, _handle);
        }
        _handle = IntPtr.Zero;

        foreach (GameObject gameObject in _objects.Values)
        {
            gameObject.DetachAllComponents();
            gameObject.MarkDestroyed();
        }
        _objects.Clear();
        _roots.Clear();
        _scripts.Clear();
        _scriptSnapshot.Clear();
    }
}
