namespace TDarkEngine.Engine;

/// <summary>Base de todos os componentes gerenciados de um GameObject.</summary>
public abstract class Component
{
    private bool _enabled = true;

    public GameObject? Owner { get; internal set; }

    public bool Enabled
    {
        get => _enabled;
        set
        {
            if (_enabled == value) return;
            _enabled = value;
            OnEnabledChanged();
            Owner?.RefreshNativeState();
        }
    }

    protected internal virtual void OnAttach()
    {
    }

    protected internal virtual void OnDetach()
    {
    }

    protected internal virtual void OnEnabledChanged()
    {
    }

    internal void Attach(GameObject owner)
    {
        Owner = owner;
        OnAttach();
    }

    internal void Detach()
    {
        OnDetach();
        Owner = null;
    }
}
