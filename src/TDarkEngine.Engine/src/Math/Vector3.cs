using System.Runtime.InteropServices;

namespace TDarkEngine.Engine.Math;

/// <summary>
/// Espelho blittable de Vector3 do Core. Todas as operações são executadas
/// nativamente em C++ e retornam por valor, sem alocações gerenciadas.
/// </summary>
[StructLayout(LayoutKind.Sequential)]
public struct Vector3 : IEquatable<Vector3>
{
    public static readonly Vector3 Zero = new(0.0f, 0.0f, 0.0f);
    public static readonly Vector3 One = new(1.0f, 1.0f, 1.0f);
    public static readonly Vector3 UnitX = new(1.0f, 0.0f, 0.0f);
    public static readonly Vector3 UnitY = new(0.0f, 1.0f, 0.0f);
    public static readonly Vector3 UnitZ = new(0.0f, 0.0f, 1.0f);
    public static readonly Vector3 Right = UnitX;
    public static readonly Vector3 Up = UnitY;
    public static readonly Vector3 Forward = UnitZ;

    public float X;
    public float Y;
    public float Z;

    public Vector3(float x, float y, float z)
    {
        X = x;
        Y = y;
        Z = z;
    }

    public Vector3(float value) : this(value, value, value)
    {
    }

    public float Length() => CoreNative.Vector3Length(this);
    public float LengthSquared() => CoreNative.Vector3Dot(this, this);
    public Vector3 Normalized() => CoreNative.Vector3Normalize(this);
    public static Vector3 Normalize(Vector3 value) => value.Normalized();
    public static float Dot(Vector3 left, Vector3 right) => CoreNative.Vector3Dot(left, right);
    public static Vector3 Cross(Vector3 left, Vector3 right) => CoreNative.Vector3Cross(left, right);
    public static float Distance(Vector3 left, Vector3 right) => CoreNative.Vector3Distance(left, right);
    public static float DistanceSquared(Vector3 left, Vector3 right) => (left - right).LengthSquared();

    public bool ApproximatelyEquals(Vector3 other, float epsilon = 1e-5f) =>
        MathF.Abs(X - other.X) <= epsilon &&
        MathF.Abs(Y - other.Y) <= epsilon &&
        MathF.Abs(Z - other.Z) <= epsilon;

    public static Vector3 operator +(Vector3 left, Vector3 right) => CoreNative.Vector3Add(left, right);
    public static Vector3 operator -(Vector3 left, Vector3 right) => CoreNative.Vector3Subtract(left, right);
    public static Vector3 operator -(Vector3 value) => CoreNative.Vector3Negate(value);
    public static Vector3 operator *(Vector3 left, Vector3 right) => CoreNative.Vector3Multiply(left, right);
    public static Vector3 operator /(Vector3 left, Vector3 right) => CoreNative.Vector3Divide(left, right);
    public static Vector3 operator *(Vector3 value, float scalar) => CoreNative.Vector3Scale(value, scalar);
    public static Vector3 operator *(float scalar, Vector3 value) => CoreNative.Vector3Scale(value, scalar);
    public static Vector3 operator /(Vector3 value, float scalar) => CoreNative.Vector3DivideScalar(value, scalar);

    public static bool operator ==(Vector3 left, Vector3 right) => left.Equals(right);
    public static bool operator !=(Vector3 left, Vector3 right) => !left.Equals(right);

    public bool Equals(Vector3 other) =>
        X.Equals(other.X) && Y.Equals(other.Y) && Z.Equals(other.Z);

    public override bool Equals(object? obj) => obj is Vector3 other && Equals(other);
    public override int GetHashCode() => HashCode.Combine(X, Y, Z);
    public override string ToString() => $"({X}, {Y}, {Z})";
}
