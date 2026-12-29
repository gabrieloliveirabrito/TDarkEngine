namespace TDarkEngine.Engine;

/// <summary>Marca uma propriedade de componente exposta a prefabs e ao editor.</summary>
[AttributeUsage(AttributeTargets.Property, Inherited = true, AllowMultiple = false)]
public sealed class ComponentAttribute : Attribute
{
    public string? DisplayName { get; set; }
    public int Order { get; set; }
}
