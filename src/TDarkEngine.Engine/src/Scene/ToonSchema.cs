using System;
using TDarkEngine.Engine.Asset;

namespace TDarkEngine.Engine;

/// <summary>Esquema TOON v4.4 para serialização de cenas do TDarkEngine.</summary>
public static class ToonSchema
{
    public const int Version = 4;
    public const int Minor = 4;
    public const string Signature = "TOON";
    public const string MagicLine = "TOON 4.4";

    public const string SectionScene = "scene";
    public const string SectionObject = "object";
    public const string SectionTransform = "transform";
    public const string SectionComponent = "component";
    public const string SectionAsset = "asset";

    public const string KeyVersion = "version";
    public const string KeyName = "name";
    public const string KeyId = "id";
    public const string KeyParent = "parent";
    public const string KeyActive = "active";
    public const string KeyType = "type";
    public const string KeyAssembly = "assembly";
    public const string KeyScriptId = "scriptId";
    public const string KeyHash = "hash";
    public const string KeyPath = "path";
    public const string KeyRef = "ref";

    public const string ComponentPrimitiveRenderer = "PrimitiveRenderer";
    public const string ComponentScriptBehaviour = "ScriptBehaviour";
    public const string ComponentMissingScript = "MissingScript";

    public static readonly char[] NewLine = "\n".ToCharArray();

    public static string Header() => $"{MagicLine}\n";
    public static string SceneLine(string name) => $"scene \"{Escape(name)}\" {{\n";
    public static string CloseLine => "}\n";
    public static string ObjectLine(ulong id, string name, ulong parentId, bool active) =>
        $"  object id={id} name=\"{Escape(name)}\" parent={parentId} active={((active ? 1 : 0))} {{\n";
    public static string TransformLine(float px, float py, float pz, float rx, float ry, float rz, float rw, float sx, float sy, float sz) =>
        $"    transform position=({Format(px)},{Format(py)},{Format(pz)}) rotation=({Format(rx)},{Format(ry)},{Format(rz)},{Format(rw)}) scale=({Format(sx)},{Format(sy)},{Format(sz)})\n";
    public static string ComponentLine(string type, string? assembly = null, string? scriptId = null)
    {
        var parts = new System.Collections.Generic.List<string> { $"type=\"{Escape(type)}\"" };
        if (assembly is not null) parts.Add($"assembly=\"{Escape(assembly)}\"");
        if (scriptId is not null) parts.Add($"scriptId=\"{Escape(scriptId)}\"");
        return $"    component {string.Join(" ", parts)}\n";
    }
    public static string AssetLine(string reference, string hash, string path) =>
        $"    asset ref=\"{Escape(reference)}\" hash=\"{AssetHashFormat(hash)}\" path=\"{Escape(path)}\"\n";

    private static string Escape(string value) =>
        value.Replace("\\", "\\\\").Replace("\"", "\\\"").Replace("\n", "\\n").Replace("\r", "\\r");

    private static string Format(float value) => value.ToString("G9", System.Globalization.CultureInfo.InvariantCulture);

    private static string AssetHashFormat(string hash) =>
        hash.StartsWith("sha256:", StringComparison.OrdinalIgnoreCase) ? hash : ($"sha256:{hash}");
}
