using System.Reflection;

namespace TDarkEngine.Engine;

/// <summary>Eventos de mudança de scripts usados para invalidar o cache TOON.</summary>
public static class ScriptChangeEvents
{
    public static event Action<Assembly?>? Changed;

    public static void NotifyChanged(Assembly? assembly = null)
    {
        Changed?.Invoke(assembly);
    }
}
