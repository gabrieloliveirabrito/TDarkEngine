using System.Runtime.InteropServices;

namespace TDarkEngine.Engine.Math;

/// <summary>
/// Espelho blittable de Quaternion do Core. Operações, rotações e Slerp são
/// executados pela implementação nativa em C++, sem duplicação de fórmulas em C#.
/// </summary>
[StructLayout(LayoutKind.Sequential)]
public struct Quaternion : IEquatable<Quaternion>
{
    public static readonly Quaternion Identity = new(0.0f, 0.0f, 0.0f, 1.0f);

    public float X;
    public float Y;
    public float Z;
    public float W;

    public Quaternion(float x, float y, float z, float w)
    {
        X = x;
        Y = y;
        Z = z;
        W = w;
    }

    public static Quaternion FromAxisAngle(Vector3 axis, float angleRadians) =>
        CoreNative.QuaternionFromAxisAngle(axis, angleRadians);

    public static Quaternion FromEulerDegrees(float xDegrees, float yDegrees, float zDegrees) =>
        CoreNative.QuaternionFromEulerDegrees(xDegrees, yDegrees, zDegrees);

    public static Quaternion EulerDegrees(float xDegrees, float yDegrees, float zDegrees) =>
        FromEulerDegrees(xDegrees, yDegrees, zDegrees);

    public Vector3 ToEulerDegrees() => CoreNative.QuaternionToEulerDegrees(this);
    public Vector3 EulerDegrees() => ToEulerDegrees();

    public static Quaternion Slerp(Quaternion from, Quaternion to, float t) =>
        CoreNative.QuaternionSlerp(from, to, t);

    public Quaternion Normalized() => CoreNative.QuaternionNormalize(this);
    public static Quaternion Normalize(Quaternion value) => value.Normalized();
    public Quaternion Conjugate() => CoreNative.QuaternionConjugate(this);
    public Quaternion Inverse() => CoreNative.QuaternionInverse(this);
    public float Length() => CoreNative.QuaternionLength(this);
    public float LengthSquared() => CoreNative.QuaternionDot(this, this);
    public static float Dot(Quaternion left, Quaternion right) => CoreNative.QuaternionDot(left, right);

    public Vector3 Rotate(Vector3 vector) => CoreNative.QuaternionRotateVector(this, vector);

    public static Quaternion operator *(Quaternion left, Quaternion right) =>
        CoreNative.QuaternionMultiply(left, right);

    public static Vector3 operator *(Quaternion rotation, Vector3 vector) =>
        CoreNative.QuaternionRotateVector(rotation, vector);

    public bool ApproximatelyEquals(Quaternion other, float epsilon = 1e-5f) =>
        MathF.Abs(X - other.X) <= epsilon &&
        MathF.Abs(Y - other.Y) <= epsilon &&
        MathF.Abs(Z - other.Z) <= epsilon &&
        MathF.Abs(W - other.W) <= epsilon;

    public static bool operator ==(Quaternion left, Quaternion right) => left.Equals(right);
    public static bool operator !=(Quaternion left, Quaternion right) => !left.Equals(right);

    public bool Equals(Quaternion other) =>
        X.Equals(other.X) && Y.Equals(other.Y) && Z.Equals(other.Z) && W.Equals(other.W);

    public override bool Equals(object? obj) => obj is Quaternion other && Equals(other);
    public override int GetHashCode() => HashCode.Combine(X, Y, Z, W);
    public override string ToString() => $"({X}, {Y}, {Z}, {W})";
}
