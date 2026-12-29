namespace TDarkEngine.Engine;

/// <summary>Representação de um primitivo a ser enviado ao backend de renderização.</summary>
public readonly record struct Primitive(
    PrimitiveType Type,
    PrimitiveParams Parameters);
