namespace TDarkEngine.Engine;

/// <summary>Componente que torna um GameObject candidato à renderização nativa.</summary>
public sealed class PrimitiveRenderer : Component
{
    private PrimitiveType _type = PrimitiveType.Cube;
    private PrimitiveParams _parameters = new();

    [Component(Order = 0)]
    public PrimitiveType Type
    {
        get => _type;
        set
        {
            if (_type == value) return;
            _type = value;
            ApplyIfAttached();
        }
    }

    [Component(Order = 1)]
    public PrimitiveParams Parameters
    {
        get => _parameters;
        set
        {
            _parameters = value;
            ApplyIfAttached();
        }
    }

    protected internal override void OnDetach()
    {
        if (Owner is not null)
        {
            Owner.Scene.ClearRenderable(Owner.Id);
        }
    }

    internal void ApplyNative()
    {
        if (Owner is null || Owner.IsDestroyed || !Enabled) return;
        Owner.Scene.SetRenderable(Owner.Id, _type, _parameters);
    }

    private void ApplyIfAttached()
    {
        if (Owner is not null)
        {
            Owner.RefreshNativeState();
        }
    }
}
