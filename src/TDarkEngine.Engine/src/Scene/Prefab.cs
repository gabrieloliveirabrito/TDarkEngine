namespace TDarkEngine.Engine;

/// <summary>
/// Modelo em memória de um prefab. A criação de componentes usa os descritores
/// TOON; a configuração exposta à API é fortemente tipada por componente.
/// Nenhum objeto é renderizado sem um ScriptBehaviour válido.
/// </summary>
public sealed class Prefab
{
    private readonly List<ComponentDefinition> _components = new();

    public Prefab(string name)
    {
        Name = name;
    }

    public string Name { get; set; }

    public bool HasScript => _components.Exists(definition =>
        typeof(ScriptBehaviour).IsAssignableFrom(definition.ComponentType));

    public Prefab AddComponent<T>(Action<T>? configure = null) where T : Component
    {
        ToonCache.Describe(typeof(T));
        Action<Component>? apply = configure is null
            ? null
            : component => configure((T)component);
        _components.Add(new ComponentDefinition(typeof(T), apply));
        return this;
    }

    public Prefab AddComponent(Type componentType, Action<Component>? configure = null)
    {
        ArgumentNullException.ThrowIfNull(componentType);
        ToonCache.Describe(componentType);
        _components.Add(new ComponentDefinition(componentType, configure));
        return this;
    }

    public GameObject Instantiate(Scene scene, GameObject? parent = null)
    {
        ArgumentNullException.ThrowIfNull(scene);
        GameObject gameObject = scene.CreateGameObject(Name, parent);

        foreach (ComponentDefinition definition in _components)
        {
            ComponentDescriptor descriptor = ToonCache.Describe(definition.ComponentType);
            Component component = descriptor.Create();
            definition.Configure?.Invoke(component);
            gameObject.AddComponent(component);
        }

        return gameObject;
    }

    private sealed record ComponentDefinition(Type ComponentType, Action<Component>? Configure);
}
