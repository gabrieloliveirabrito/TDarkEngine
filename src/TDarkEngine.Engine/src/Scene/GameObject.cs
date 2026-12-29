namespace TDarkEngine.Engine;

/// <summary>Objeto de cena; sempre possui um Transform e componentes gerenciados.</summary>
public class GameObject
{
    private readonly List<Component> _components = new();
    private readonly List<GameObject> _children = new();
    private bool _active = true;

    internal GameObject(Scene scene, ulong id, string name)
    {
        Scene = scene;
        Id = id;
        Name = name;
        Transform = new Transform(this);
    }

    public Scene Scene { get; }
    public ulong Id { get; }
    public string Name { get; set; }
    public Transform Transform { get; }
    public GameObject? Parent { get; private set; }
    public IReadOnlyList<GameObject> Children => _children;
    public IReadOnlyList<Component> Components => _components;
    public bool IsDestroyed { get; private set; }

    public bool Active
    {
        get => _active;
        set
        {
            if (IsDestroyed) throw new ObjectDisposedException(nameof(GameObject));
            Scene.SetActive(this, value);
            _active = value;
        }
    }

    public bool IsActiveInHierarchy
    {
        get
        {
            if (IsDestroyed) return false;
            for (GameObject? current = this; current is not null; current = current.Parent)
            {
                if (!current._active) return false;
            }
            return true;
        }
    }

    public T AddComponent<T>() where T : Component
    {
        return (T)AddComponent(typeof(T));
    }

    public T AddComponent<T>(Action<T> configure) where T : Component
    {
        ArgumentNullException.ThrowIfNull(configure);
        T component = AddComponent<T>();
        configure(component);
        return component;
    }

    public Component AddComponent(Type componentType)
    {
        ArgumentNullException.ThrowIfNull(componentType);
        EnsureAlive();
        if (typeof(Transform).IsAssignableFrom(componentType))
        {
            throw new InvalidOperationException("Todo GameObject já possui um Transform.");
        }

        Component component = ToonCache.Describe(componentType).Create();
        AddComponent(component);
        return component;
    }

    public void AddComponent(Component component)
    {
        ArgumentNullException.ThrowIfNull(component);
        EnsureAlive();
        if (component.Owner is not null)
        {
            throw new InvalidOperationException("O componente já pertence a outro GameObject.");
        }

        _components.Add(component);
        if (component is ScriptBehaviour script)
        {
            Scene.RegisterScript(script);
        }
        component.Attach(this);
        RefreshNativeState();
    }

    public bool RemoveComponent(Component component)
    {
        ArgumentNullException.ThrowIfNull(component);
        if (!_components.Remove(component)) return false;
        if (component is ScriptBehaviour script)
        {
            Scene.UnregisterScript(script);
        }
        component.Detach();
        RefreshNativeState();
        return true;
    }

    public bool RemoveComponent<T>() where T : Component
    {
        T? component = GetComponent<T>();
        return component is not null && RemoveComponent(component);
    }

    public T? GetComponent<T>() where T : class
    {
        foreach (Component component in _components)
        {
            if (component is T result) return result;
        }
        return null;
    }

    public bool TryGetComponent<T>(out T? component) where T : class
    {
        component = GetComponent<T>();
        return component is not null;
    }

    public IReadOnlyList<T> GetComponents<T>() where T : class
    {
        var result = new List<T>();
        foreach (Component component in _components)
        {
            if (component is T typed) result.Add(typed);
        }
        return result;
    }

    public bool HasValidScript()
    {
        foreach (Component component in _components)
        {
            if (component is ScriptBehaviour script && script.Enabled && script.IsLoaded)
            {
                return true;
            }
        }
        return false;
    }

    public void SetParent(GameObject? parent)
    {
        EnsureAlive();
        Scene.SetParent(this, parent);
    }

    public void Destroy()
    {
        if (!IsDestroyed) Scene.Destroy(this);
    }

    internal void RefreshNativeState()
    {
        if (IsDestroyed) return;

        Scene.RefreshScriptState(Id, HasValidScript());
        PrimitiveRenderer? renderer = GetComponent<PrimitiveRenderer>();
        if (renderer is not null && renderer.Enabled)
        {
            renderer.ApplyNative();
        }
        else
        {
            Scene.ClearRenderable(Id);
        }
    }

    internal void AttachChild(GameObject child)
    {
        _children.Add(child);
    }

    internal void DetachChild(GameObject child)
    {
        _children.Remove(child);
    }

    internal void SetParentReference(GameObject? parent)
    {
        Parent = parent;
    }

    internal void DetachAllComponents()
    {
        foreach (Component component in _components.ToArray())
        {
            if (component is ScriptBehaviour script)
            {
                Scene.UnregisterScript(script);
            }
            component.Detach();
        }
        _components.Clear();
        _children.Clear();
    }

    internal void MarkDestroyed()
    {
        IsDestroyed = true;
        Parent = null;
    }

    private void EnsureAlive()
    {
        if (IsDestroyed) throw new ObjectDisposedException(nameof(GameObject));
    }
}
