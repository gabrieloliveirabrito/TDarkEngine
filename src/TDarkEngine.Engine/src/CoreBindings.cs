using System.Runtime.InteropServices;

namespace TDarkEngine.Engine;

/// <summary>Bindings P/Invoke explícitos para a biblioteca nativa TDarkEngine.Core.</summary>
public static class CoreBindings
{
    public static string Version =>
        Marshal.PtrToStringUTF8(CoreNative.Version()) ?? string.Empty;

    public static bool IsBackendAvailable(BackendType type) =>
        CoreNative.IsBackendAvailable((int)type) != 0;

    public static string GetBackendName(BackendType type) =>
        Marshal.PtrToStringUTF8(CoreNative.GetBackendName((int)type)) ?? "Unknown";

    public static BackendType GetDefaultBackendType() =>
        (BackendType)CoreNative.GetDefaultBackendType();

    public static IReadOnlyList<BackendType> GetAvailableBackends()
    {
        var result = new List<BackendType>();
        foreach (BackendType type in Enum.GetValues<BackendType>())
        {
            if (IsBackendAvailable(type))
            {
                result.Add(type);
            }
        }
        return result;
    }
}
