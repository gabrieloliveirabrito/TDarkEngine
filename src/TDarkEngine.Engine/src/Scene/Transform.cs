using TDarkEngine.Engine.Math;

namespace TDarkEngine.Engine;

/// <summary>Fachada gerenciada do Transform nativo; os cálculos ficam no C++.</summary>
public sealed class Transform
{
    private readonly GameObject _owner;
    private Vector3 _position = Vector3.Zero;
    private Quaternion _rotation = Quaternion.Identity;
    private Vector3 _scale = Vector3.One;

    internal Transform(GameObject owner)
    {
        _owner = owner;
    }

    internal GameObject Owner => _owner;

    public Vector3 Position
    {
        get => _position;
        set
        {
            _position = value;
            Apply();
        }
    }

    public Quaternion Rotation
    {
        get => _rotation;
        set
        {
            _rotation = value;
            Apply();
        }
    }

    public Vector3 Scale
    {
        get => _scale;
        set
        {
            _scale = value;
            Apply();
        }
    }

    public Transform? Parent => _owner.Parent?.Transform;
    public Matrix4x4 WorldMatrix => _owner.Scene.GetWorldMatrix(_owner);

    public void SetParent(Transform? parent)
    {
        _owner.SetParent(parent?.Owner);
    }

    public void SetPosition(float x, float y, float z) => Position = new Vector3(x, y, z);
    public void SetRotation(Quaternion rotation) => Rotation = rotation;
    public void SetScale(float x, float y, float z) => Scale = new Vector3(x, y, z);

    private void Apply()
    {
        if (_owner.IsDestroyed) throw new ObjectDisposedException(nameof(GameObject));
        _owner.Scene.SetTransform(_owner.Id, _position, _rotation, _scale);
    }
}
