namespace TDarkEngine.Engine;

/// <summary>Marcador de script ausente; mantém o objeto na cena sem torná-lo renderizável.</summary>
public sealed class MissingScript : Component
{
    [Component]
    public string ScriptId { get; set; } = string.Empty;
}
