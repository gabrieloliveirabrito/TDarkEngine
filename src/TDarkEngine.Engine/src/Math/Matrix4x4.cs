namespace TDarkEngine.Engine.Math;

/// <summary>
/// Espelho de dados de Matrix4x4 do Core. Armazenamento coluna-maior,
/// vetor-coluna: M[coluna * 4 + linha]. Não contém operações matemáticas.
/// </summary>
public struct Matrix4x4 : IEquatable<Matrix4x4>
{
    public float M0;
    public float M1;
    public float M2;
    public float M3;
    public float M4;
    public float M5;
    public float M6;
    public float M7;
    public float M8;
    public float M9;
    public float M10;
    public float M11;
    public float M12;
    public float M13;
    public float M14;
    public float M15;

    public static Matrix4x4 Identity => new() { M0 = 1.0f, M5 = 1.0f, M10 = 1.0f, M15 = 1.0f };

    public static Matrix4x4 FromArray(ReadOnlySpan<float> values)
    {
        if (values.Length < 16)
        {
            throw new ArgumentException("A matriz precisa de 16 valores.", nameof(values));
        }

        return new Matrix4x4
        {
            M0 = values[0], M1 = values[1], M2 = values[2], M3 = values[3],
            M4 = values[4], M5 = values[5], M6 = values[6], M7 = values[7],
            M8 = values[8], M9 = values[9], M10 = values[10], M11 = values[11],
            M12 = values[12], M13 = values[13], M14 = values[14], M15 = values[15]
        };
    }

    public readonly float[] ToArray() =>
    [
        M0, M1, M2, M3,
        M4, M5, M6, M7,
        M8, M9, M10, M11,
        M12, M13, M14, M15
    ];

    public bool Equals(Matrix4x4 other)
    {
        return M0.Equals(other.M0) && M1.Equals(other.M1) &&
               M2.Equals(other.M2) && M3.Equals(other.M3) &&
               M4.Equals(other.M4) && M5.Equals(other.M5) &&
               M6.Equals(other.M6) && M7.Equals(other.M7) &&
               M8.Equals(other.M8) && M9.Equals(other.M9) &&
               M10.Equals(other.M10) && M11.Equals(other.M11) &&
               M12.Equals(other.M12) && M13.Equals(other.M13) &&
               M14.Equals(other.M14) && M15.Equals(other.M15);
    }

    public override bool Equals(object? obj) => obj is Matrix4x4 other && Equals(other);

    public override int GetHashCode()
    {
        var hash = new HashCode();
        hash.Add(M0); hash.Add(M1); hash.Add(M2); hash.Add(M3);
        hash.Add(M4); hash.Add(M5); hash.Add(M6); hash.Add(M7);
        hash.Add(M8); hash.Add(M9); hash.Add(M10); hash.Add(M11);
        hash.Add(M12); hash.Add(M13); hash.Add(M14); hash.Add(M15);
        return hash.ToHashCode();
    }
}
