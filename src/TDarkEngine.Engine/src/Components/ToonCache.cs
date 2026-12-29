using System.Reflection;

namespace TDarkEngine.Engine;

/// <summary>
/// Cache TOON de descritores de componentes. Reflexão ocorre apenas em cache miss;
/// o laço de renderização nunca consulta reflexão nem este cache.
/// </summary>
public static class ToonCache
{
    private static readonly object Sync = new();
    private static readonly Dictionary<Type, ComponentDescriptor> Descriptors = new();
    private static long _generation;

    static ToonCache()
    {
        ScriptChangeEvents.Changed += Invalidate;
    }

    public static long Generation
    {
        get
        {
            lock (Sync) return _generation;
        }
    }

    public static int CachedTypeCount
    {
        get
        {
            lock (Sync) return Descriptors.Count;
        }
    }

    public static ComponentDescriptor Describe(Type componentType)
    {
        lock (Sync)
        {
            if (Descriptors.TryGetValue(componentType, out ComponentDescriptor? cached))
            {
                return cached;
            }

            ComponentDescriptor descriptor = ComponentDescriptor.Build(componentType, _generation);
            Descriptors.Add(componentType, descriptor);
            return descriptor;
        }
    }

    public static void Invalidate(Assembly? assembly = null)
    {
        lock (Sync)
        {
            _generation++;
            if (assembly is null)
            {
                Descriptors.Clear();
                return;
            }

            var stale = new List<Type>();
            foreach (Type type in Descriptors.Keys)
            {
                if (type.Assembly == assembly)
                {
                    stale.Add(type);
                }
            }

            foreach (Type type in stale)
            {
                Descriptors.Remove(type);
            }
        }
    }

    /// <summary>Descoberta explícita usada pelo editor futuro; não é chamada durante o frame.</summary>
    public static IReadOnlyList<Type> DiscoverComponentTypes(Assembly assembly)
    {
        var result = new List<Type>();
        foreach (Type type in assembly.GetTypes())
        {
            if (!type.IsAbstract && !type.ContainsGenericParameters && typeof(Component).IsAssignableFrom(type))
            {
                result.Add(type);
            }
        }
        result.Sort((left, right) => string.CompareOrdinal(left.FullName, right.FullName));
        return result;
    }
}
