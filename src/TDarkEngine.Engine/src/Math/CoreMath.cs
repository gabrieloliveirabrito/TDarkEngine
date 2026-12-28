namespace TDarkEngine.Engine.Math;

/// <summary>
/// Fachada de compatibilidade para operações nativas de rotação. Prefira os
/// operadores e métodos de <see cref="Vector2"/>, <see cref="Vector3"/> e
/// <see cref="Quaternion"/>.
/// </summary>
public static class CoreMath
{
    public static Quaternion FromAxisAngle(Vector3 axis, float angleRadians) =>
        Quaternion.FromAxisAngle(axis, angleRadians);

    public static Quaternion FromEulerDegrees(float xDegrees, float yDegrees, float zDegrees) =>
        Quaternion.FromEulerDegrees(xDegrees, yDegrees, zDegrees);

    public static Quaternion Multiply(Quaternion left, Quaternion right) => left * right;

    public static Vector3 Rotate(Quaternion rotation, Vector3 vector) => rotation * vector;
}
