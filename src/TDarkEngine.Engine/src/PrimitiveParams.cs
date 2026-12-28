using System.Runtime.InteropServices;

namespace TDarkEngine.Engine;

/// <summary>Parâmetros de um primitivo; o layout espelha TDarkPrimitiveParams do Core C++.</summary>
[StructLayout(LayoutKind.Sequential)]
public struct PrimitiveParams
{
    public float Size;
    public float Width;
    public float Height;
    public float Depth;
    public float Radius;
    public float AngleRadians;
    public float X;
    public float Y;
    public float Z;
    public float R;
    public float G;
    public float B;
    public int Segments;
    public int Rings;
    public float Thickness;

    public PrimitiveParams()
    {
        Size = 1.0f;
        Width = 1.0f;
        Height = 1.0f;
        Depth = 1.0f;
        Radius = 0.5f;
        AngleRadians = 0.0f;
        X = 0.0f;
        Y = 0.0f;
        Z = 0.0f;
        R = 1.0f;
        G = 1.0f;
        B = 1.0f;
        Segments = 16;
        Rings = 8;
        Thickness = 0.05f;
    }
}
