using System.Runtime.InteropServices;

namespace TDarkEngine.Engine.Math;

/// <summary>
/// Espelho blittable de Vector2 do Core. Todas as operações são executadas
/// nativamente em C++ e retornam por valor, sem alocações gerenciadas.
/// </summary>
[StructLayout(LayoutKind.Sequential)]
public struct Vector2 : IEquatable<Vector2>
{
    public static readonly Vector2 Zero = new(0.0f, 0.0f);
    public static readonly Vector2 One = new(1.0f, 1.0f);
    public static readonly Vector2 UnitX = new(1.0f, 0.0f);
    public static readonly Vector2 UnitY = new(0.0f, 1.0f);

    public float X;
    public float Y;

    public Vector2(float x, float y)
    {
        X = x;
        Y = y;
    }

    public Vector2(float value) : this(value, value)
    {
    }

    public float Length() => CoreNative.Vector2Length(this);
    public float LengthSquared() => CoreNative.Vector2Dot(this, this);
    public Vector2 Normalized() => CoreNative.Vector2Normalize(this);
    public static Vector2 Normalize(Vector2 value) => value.Normalized();
    public static float Dot(Vector2 left, Vector2 right) => CoreNative.Vector2Dot(left, right);
    public static float Distance(Vector2 left, Vector2 right) => CoreNative.Vector2Distance(left, right);
    public static float DistanceSquared(Vector2 left, Vector2 right) => (left - right).LengthSquared();

    public bool ApproximatelyEquals(Vector2 other, float epsilon = 1e-5f) =>
        MathF.Abs(X - other.X) <= epsilon && MathF.Abs(Y - other.Y) <= epsilon;

    public static Vector2 operator +(Vector2 left, Vector2 right) => CoreNative.Vector2Add(left, right);
    public static Vector2 operator -(Vector2 left, Vector2 right) => CoreNative.Vector2Subtract(left, right);
    public static Vector2 operator -(Vector2 value) => CoreNative.Vector2Negate(value);
    public static Vector2 operator *(Vector2 left, Vector2 right) => CoreNative.Vector2Multiply(left, right);
    public static Vector2 operator /(Vector2 left, Vector2 right) => CoreNative.Vector2Divide(left, right);
    public static Vector2 operator *(Vector2 value, float scalar) => CoreNative.Vector2Scale(value, scalar);
    public static Vector2 operator *(float scalar, Vector2 value) => CoreNative.Vector2Scale(value, scalar);
    public static Vector2 operator /(Vector2 value, float scalar) => CoreNative.Vector2DivideScalar(value, scalar);

    public static bool operator ==(Vector2 left, Vector2 right) => left.Equals(right);
    public static bool operator !=(Vector2 left, Vector2 right) => !left.Equals(right);

    public bool Equals(Vector2 other) => X.Equals(other.X) && Y.Equals(other.Y);
    public override bool Equals(object? obj) => obj is Vector2 other && Equals(other);
    public override int GetHashCode() => HashCode.Combine(X, Y);
    public override string ToString() => $"({X}, {Y})";
}
