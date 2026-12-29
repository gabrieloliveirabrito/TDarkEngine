using System.Linq.Expressions;
using System.Reflection;

namespace TDarkEngine.Engine;

public sealed class ComponentPropertyDescriptor
{
    public string Name { get; }
    public string DisplayName { get; }
    public int Order { get; }
    public Type PropertyType { get; }
    public bool CanRead { get; }
    public bool CanWrite { get; }

    private readonly Func<Component, object?>? _getter;
    private readonly Action<Component, object?>? _setter;

    internal ComponentPropertyDescriptor(
        PropertyInfo property,
        ComponentAttribute attribute,
        Func<Component, object?>? getter,
        Action<Component, object?>? setter)
    {
        Name = property.Name;
        DisplayName = attribute.DisplayName ?? property.Name;
        Order = attribute.Order;
        PropertyType = property.PropertyType;
        CanRead = getter is not null;
        CanWrite = setter is not null;
        _getter = getter;
        _setter = setter;
    }

    public object? Get(Component component)
    {
        if (_getter is null) throw new InvalidOperationException($"A propriedade {Name} não possui getter público.");
        return _getter(component);
    }

    public void Set(Component component, object? value)
    {
        if (_setter is null) throw new InvalidOperationException($"A propriedade {Name} não possui setter público.");
        _setter(component, value);
    }
}

/// <summary>Metadados imutáveis de um tipo de componente, produzidos uma vez pelo TOON cache.</summary>
public sealed class ComponentDescriptor
{
    public Type ComponentType { get; }
    public string DisplayName { get; }
    public IReadOnlyList<ComponentPropertyDescriptor> Properties { get; }
    public long Generation { get; }

    private readonly Func<Component> _factory;

    internal ComponentDescriptor(
        Type componentType,
        IReadOnlyList<ComponentPropertyDescriptor> properties,
        Func<Component> factory,
        long generation)
    {
        ComponentType = componentType;
        DisplayName = componentType.Name;
        Properties = properties;
        _factory = factory;
        Generation = generation;
    }

    public ComponentPropertyDescriptor? FindProperty(string propertyName)
    {
        foreach (ComponentPropertyDescriptor property in Properties)
        {
            if (string.Equals(property.Name, propertyName, StringComparison.Ordinal))
            {
                return property;
            }
        }
        return null;
    }

    public Component Create() => _factory();

    internal static ComponentDescriptor Build(Type type, long generation)
    {
        if (type.IsAbstract || !typeof(Component).IsAssignableFrom(type) || type.ContainsGenericParameters)
        {
            throw new InvalidOperationException($"O tipo {type.FullName} não é um componente concreto.");
        }

        ConstructorInfo constructor = type.GetConstructor(Type.EmptyTypes)
            ?? throw new InvalidOperationException(
                $"O componente {type.FullName} precisa de um construtor público sem parâmetros.");

        var properties = new List<ComponentPropertyDescriptor>();
        foreach (PropertyInfo property in type.GetProperties(BindingFlags.Instance | BindingFlags.Public))
        {
            if (property.GetIndexParameters().Length > 0) continue;

            var attribute = property.GetCustomAttribute<ComponentAttribute>(inherit: true);
            if (attribute is null) continue;

            MethodInfo? getMethod = property.GetMethod;
            if (getMethod is null || !getMethod.IsPublic)
            {
                throw new InvalidOperationException(
                    $"A propriedade [{nameof(Component)}] {type.Name}.{property.Name} precisa de getter público.");
            }

            Func<Component, object?> getter = BuildGetter(type, property);
            Action<Component, object?>? setter = null;
            if (property.SetMethod is { IsPublic: true })
            {
                setter = BuildSetter(type, property);
            }

            properties.Add(new ComponentPropertyDescriptor(property, attribute, getter, setter));
        }

        properties.Sort((left, right) =>
        {
            int order = left.Order.CompareTo(right.Order);
            return order != 0 ? order : string.CompareOrdinal(left.Name, right.Name);
        });

        var factoryExpression = Expression.Lambda<Func<Component>>(
            Expression.Convert(Expression.New(constructor), typeof(Component)));
        Func<Component> factory = factoryExpression.Compile();

        return new ComponentDescriptor(type, properties.AsReadOnly(), factory, generation);
    }

    private static Func<Component, object?> BuildGetter(Type type, PropertyInfo property)
    {
        ParameterExpression instance = Expression.Parameter(typeof(Component), "instance");
        Expression typedInstance = Expression.Convert(instance, type);
        Expression propertyAccess = Expression.Property(typedInstance, property);
        Expression boxed = Expression.Convert(propertyAccess, typeof(object));
        return Expression.Lambda<Func<Component, object?>>(boxed, instance).Compile();
    }

    private static Action<Component, object?> BuildSetter(Type type, PropertyInfo property)
    {
        ParameterExpression instance = Expression.Parameter(typeof(Component), "instance");
        ParameterExpression value = Expression.Parameter(typeof(object), "value");
        Expression typedInstance = Expression.Convert(instance, type);
        Expression propertyAccess = Expression.Property(typedInstance, property);
        Expression convertedValue = Expression.Convert(value, property.PropertyType);
        Expression assign = Expression.Assign(propertyAccess, convertedValue);
        return Expression.Lambda<Action<Component, object?>>(assign, instance, value).Compile();
    }
}
