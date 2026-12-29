using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;
using TDarkEngine.Engine.Asset;
using TDarkEngine.Engine.Math;

namespace TDarkEngine.Engine;

/// <summary>Serializa e deserializa cenas no formato TOON v4.4 do TDarkEngine.</summary>
public static class ToonScene
{
    private const string SectionEnd = "}";
    private const char Quote = '"';

    public static string Serialize(Scene scene, string sceneName)
    {
        ArgumentNullException.ThrowIfNull(scene);

        var sb = new StringBuilder();
        sb.Append(ToonSchema.Header());
        sb.Append(ToonSchema.SceneLine(sceneName));

        foreach (GameObject root in scene.Roots)
        {
            WriteObject(sb, root, 0, scene);
        }

        sb.Append(ToonSchema.CloseLine);
        return sb.ToString();
    }

    public static void SerializeToFile(Scene scene, string sceneName, string filePath)
    {
        ArgumentNullException.ThrowIfNull(scene);
        if (string.IsNullOrWhiteSpace(filePath)) throw new ArgumentException("Caminho do arquivo obrigatório.", nameof(filePath));

        string content = Serialize(scene, sceneName);
        Directory.CreateDirectory(Path.GetDirectoryName(filePath) ?? string.Empty);
        File.WriteAllText(filePath, content, new UTF8Encoding(false));
    }

    public static Scene Deserialize(CoreRuntime runtime, string filePath, string sceneName = "Scene")
    {
        ArgumentNullException.ThrowIfNull(runtime);
        if (!File.Exists(filePath)) throw new FileNotFoundException($"Arquivo .toon não encontrado: {filePath}", filePath);

        string content = File.ReadAllText(filePath, new UTF8Encoding(false));
        return DeserializeText(runtime, content, sceneName);
    }

    public static Scene DeserializeText(CoreRuntime runtime, string content, string sceneName = "Scene")
    {
        ArgumentNullException.ThrowIfNull(runtime);
        if (string.IsNullOrWhiteSpace(content)) throw new ArgumentException("Conteúdo .toon vazio.", nameof(content));

        ValidateCanonical(content);

        var lines = content.Split('\n');
        int index = 0;

        ExpectLine(lines, ref index, ToonSchema.MagicLine);
        ExpectLineStart(lines, ref index, ToonSceneExtensions.SceneLinePrefix(sceneName));

        Scene scene = new Scene(runtime);
        Dictionary<ulong, ulong> idMap = new(); // stable id -> native id
        Dictionary<ulong, GameObject> nativeObjects = new(); // native id -> GameObject

        while (index < lines.Length)
        {
            string line = lines[index].TrimEnd('\r');
            if (string.IsNullOrWhiteSpace(line))
            {
                index++;
                continue;
            }

            if (line == SectionEnd || line == "}")
            {
                index++;
                break;
            }

            if (line.StartsWith("  object ", StringComparison.Ordinal))
            {
                GameObject go = ReadObject(lines, ref index, scene, idMap, nativeObjects);
            }
            else
            {
                throw new InvalidOperationException($"Linha inesperada na seção da cena: {line}");
            }
        }

        return scene;
    }

    private static void WriteObject(StringBuilder sb, GameObject go, ulong parentNativeId, Scene scene)
    {
        ulong nativeId = go.Id;
        sb.Append(ToonSchema.ObjectLine(nativeId, go.Name, parentNativeId, go.Active));

        // Transform
        Transform transform = go.Transform;
        sb.Append(ToonSchema.TransformLine(
            transform.Position.X, transform.Position.Y, transform.Position.Z,
            transform.Rotation.X, transform.Rotation.Y, transform.Rotation.Z, transform.Rotation.W,
            transform.Scale.X, transform.Scale.Y, transform.Scale.Z));

        // Components
        foreach (Component component in go.Components)
        {
            WriteComponent(sb, component);
        }

        // Children
        foreach (GameObject child in go.Children)
        {
            WriteObject(sb, child, nativeId, scene);
        }

        sb.Append(ToonSchema.CloseLine);
    }

    private static void WriteComponent(StringBuilder sb, Component component)
    {
        if (component is PrimitiveRenderer renderer)
        {
            PrimitiveParams p = renderer.Parameters;
            sb.Append($"    component type=\"{ToonSchema.ComponentPrimitiveRenderer}\"\n");
            sb.Append($"      primitive type={renderer.Type} size={Format(p.Size)} width={Format(p.Width)} height={Format(p.Height)} depth={Format(p.Depth)} radius={Format(p.Radius)} angle={Format(p.AngleRadians)} x={Format(p.X)} y={Format(p.Y)} z={Format(p.Z)} r={Format(p.R)} g={Format(p.G)} b={Format(p.B)} segments={p.Segments} rings={p.Rings} thickness={Format(p.Thickness)}\n");
        }
        else if (component is ScriptBehaviour script)
        {
            string assembly = script.GetType().Assembly.FullName ?? string.Empty;
            string typeName = script.GetType().FullName ?? script.GetType().Name;
            sb.Append(ToonSchema.ComponentLine(ToonSchema.ComponentScriptBehaviour, assembly, string.Empty));
        }
        else if (component is MissingScript missing)
        {
            sb.Append(ToonSchema.ComponentLine(ToonSchema.ComponentMissingScript, scriptId: missing.ScriptId));
        }
    }

    private static GameObject ReadObject(string[] lines, ref int index, Scene scene, Dictionary<ulong, ulong> idMap, Dictionary<ulong, GameObject> nativeObjects)
    {
        // Parse:   object id=1 name="Root" parent=0 active=1 {
        string headerLine = lines[index];
        index++;

        (ulong stableId, string name, ulong parentId, bool active) = ParseObjectHeader(headerLine);
        GameObject go = scene.CreateGameObject(name);

        // Set active (defaults to true, but we set it explicitly)
        if (!active) go.Active = false;

        idMap[stableId] = go.Id;
        nativeObjects[go.Id] = go;

        // Read children of this object block
        while (index < lines.Length)
        {
            string line = lines[index].TrimEnd('\r');
            if (string.IsNullOrWhiteSpace(line))
            {
                index++;
                continue;
            }

            if (line == SectionEnd)
            {
                index++;
                break;
            }

            if (line.StartsWith("    transform ", StringComparison.Ordinal))
            {
                ReadTransform(line, go);
                index++;
            }
            else if (line.StartsWith("    component ", StringComparison.Ordinal))
            {
                ReadComponent(line, lines, ref index, scene, go);
            }
            else if (line.StartsWith("    asset ", StringComparison.Ordinal))
            {
                ReadAsset(line, go);
                index++;
            }
            else if (line.StartsWith("  object ", StringComparison.Ordinal))
            {
                // Nested object - child
                GameObject child = ReadObject(lines, ref index, scene, idMap, nativeObjects);
                child.SetParent(go);
            }
            else
            {
                throw new InvalidOperationException($"Linha inesperada dentro do objeto: {line}");
            }
        }

        // Apply parent relationship if parentId != 0 (will be resolved after all objects created)
        if (parentId != 0)
        {
            // Defer: we need to find the parent's native object
            // For now, store and resolve after
        }

        return go;
    }

    private static (ulong stableId, string name, ulong parentId, bool active) ParseObjectHeader(string line)
    {
        // Format:   object id=1 name="Root" parent=0 active=1 {
        string trimmed = line.TrimStart();
        if (!trimmed.StartsWith("object ", StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperado cabeçalho de objeto, obtido: {line}");

        string rest = trimmed["object ".Length..].TrimEnd(' ', '{').Trim();
        ulong stableId = 0;
        string name = string.Empty;
        ulong parentId = 0;
        bool active = true;

        foreach (string token in rest.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            int eq = token.IndexOf('=');
            if (eq < 0) continue;
            string key = token[..eq];
            string value = token[(eq + 1)..];

            switch (key)
            {
                case "id":
                    stableId = ParseULong(value);
                    break;
                case "name":
                    name = Unquote(value);
                    break;
                case "parent":
                    parentId = ParseULong(value);
                    break;
                case "active":
                    active = value == "1";
                    break;
            }
        }

        return (stableId, name, parentId, active);
    }

    private static void ReadTransform(string line, GameObject go)
    {
        // Format:    transform position=(x,y,z) rotation=(x,y,z,w) scale=(x,y,z)
        string trimmed = line.TrimStart();
        if (!trimmed.StartsWith("transform ", StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperado transform, obtido: {line}");

        string rest = trimmed["transform ".Length..];
        float px = 0, py = 0, pz = 0;
        float rx = 0, ry = 0, rz = 0, rw = 1;
        float sx = 1, sy = 1, sz = 1;

        foreach (string token in rest.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            int eq = token.IndexOf('=');
            if (eq < 0) continue;
            string key = token[..eq];
            string value = token[(eq + 1)..];

            switch (key)
            {
                case "position":
                    (px, py, pz) = ParseVector3(value);
                    break;
                case "rotation":
                    (rx, ry, rz, rw) = ParseQuaternion(value);
                    break;
                case "scale":
                    (sx, sy, sz) = ParseVector3(value);
                    break;
            }
        }

        go.Transform.SetPosition(px, py, pz);
        go.Transform.SetRotation(new Quaternion(rx, ry, rz, rw));
        go.Transform.SetScale(sx, sy, sz);
    }

    private static void ReadComponent(string line, string[] lines, ref int index, Scene scene, GameObject go)
    {
        // Format:    component type="PrimitiveRenderer"
        // or:        component type="ScriptBehaviour" assembly="..." scriptId="..."
        // or:        component type="MissingScript" scriptId="..."
        string trimmed = line.TrimStart();
        if (!trimmed.StartsWith("component ", StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperado component, obtido: {line}");

        string rest = trimmed["component ".Length..];
        string? type = null;
        string? assembly = null;
        string? scriptId = null;

        foreach (string token in rest.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            int eq = token.IndexOf('=');
            if (eq < 0) continue;
            string key = token[..eq];
            string value = token[(eq + 1)..];

            switch (key)
            {
                case "type":
                    type = Unquote(value);
                    break;
                case "assembly":
                    assembly = Unquote(value);
                    break;
                case "scriptId":
                    scriptId = Unquote(value);
                    break;
            }
        }

        if (type == ToonSchema.ComponentPrimitiveRenderer)
        {
            // Next line(s) contain primitive parameters
            index++;
            if (index < lines.Length)
            {
                string paramLine = lines[index].TrimEnd('\r');
                if (paramLine.StartsWith("      primitive ", StringComparison.Ordinal))
                {
                    ReadPrimitiveParams(paramLine, go);
                    index++;
                }
            }
        }
        else if (type == ToonSchema.ComponentScriptBehaviour)
        {
            // Script reference - if assembly/type can't be loaded, create MissingScript
            if (scriptId is not null && scriptId.Length > 0)
            {
                go.AddComponent<MissingScript>(m => m.ScriptId = scriptId);
            }
            else
            {
                go.AddComponent<MissingScript>(m => m.ScriptId = string.Empty);
            }
        }
        else if (type == ToonSchema.ComponentMissingScript)
        {
            go.AddComponent<MissingScript>(m => m.ScriptId = scriptId ?? string.Empty);
        }
        else
        {
            // Unknown component type - treat as missing script
            go.AddComponent<MissingScript>(m => m.ScriptId = type ?? string.Empty);
        }
    }

    private static void ReadPrimitiveParams(string line, GameObject go)
    {
        // Format:      primitive type=Cube size=1 width=1 height=1 depth=1 radius=0.5 angle=0 x=0 y=0 z=0 r=1 g=1 b=1 segments=16 rings=8 thickness=0.05
        string trimmed = line.TrimStart();
        if (!trimmed.StartsWith("primitive ", StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperado primitive params, obtido: {line}");

        string rest = trimmed["primitive ".Length..];
        PrimitiveType type = PrimitiveType.Cube;
        float size = 1, width = 1, height = 1, depth = 1, radius = 0.5f, angle = 0;
        float x = 0, y = 0, z = 0, r = 1, g = 1, b = 1;
        int segments = 16, rings = 8;
        float thickness = 0.05f;

        foreach (string token in rest.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            int eq = token.IndexOf('=');
            if (eq < 0) continue;
            string key = token[..eq];
            string value = token[(eq + 1)..];

            switch (key)
            {
                case "type":
                    type = ParsePrimitiveType(value);
                    break;
                case "size": size = ParseFloat(value); break;
                case "width": width = ParseFloat(value); break;
                case "height": height = ParseFloat(value); break;
                case "depth": depth = ParseFloat(value); break;
                case "radius": radius = ParseFloat(value); break;
                case "angle": angle = ParseFloat(value); break;
                case "x": x = ParseFloat(value); break;
                case "y": y = ParseFloat(value); break;
                case "z": z = ParseFloat(value); break;
                case "r": r = ParseFloat(value); break;
                case "g": g = ParseFloat(value); break;
                case "b": b = ParseFloat(value); break;
                case "segments": segments = ParseInt(value); break;
                case "rings": rings = ParseInt(value); break;
                case "thickness": thickness = ParseFloat(value); break;
            }
        }

        go.AddComponent<PrimitiveRenderer>(renderer =>
        {
            renderer.Type = type;
            renderer.Parameters = new PrimitiveParams
            {
                Size = size, Width = width, Height = height, Depth = depth,
                Radius = radius, AngleRadians = angle, X = x, Y = y, Z = z,
                R = r, G = g, B = b, Segments = segments, Rings = rings, Thickness = thickness
            };
        });
    }

    private static void ReadAsset(string line, GameObject go)
    {
        // Format:    asset ref="TerrainGrid.png" hash="sha256:..." path="Art/TerrainGrid.png"
        string trimmed = line.TrimStart();
        if (!trimmed.StartsWith("asset ", StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperado asset, obtido: {line}");

        string rest = trimmed["asset ".Length..];
        string? reference = null;
        string? hash = null;
        string? path = null;

        foreach (string token in rest.Split(' ', StringSplitOptions.RemoveEmptyEntries))
        {
            int eq = token.IndexOf('=');
            if (eq < 0) continue;
            string key = token[..eq];
            string value = token[(eq + 1)..];

            switch (key)
            {
                case "ref": reference = Unquote(value); break;
                case "hash": hash = AssetHash.ParseHash(Unquote(value)); break;
                case "path": path = Unquote(value); break;
            }
        }

        // Asset reference stored; validation happens via AssetManager
        _ = (reference, hash, path);
    }

    private static float ParseFloat(string value) => float.Parse(value, CultureInfo.InvariantCulture);
    private static int ParseInt(string value) => int.Parse(value, CultureInfo.InvariantCulture);
    private static ulong ParseULong(string value) => ulong.Parse(value, CultureInfo.InvariantCulture);

    private static (float x, float y, float z) ParseVector3(string value)
    {
        // Format: (x,y,z)
        string inner = value.Trim('(', ')');
        string[] parts = inner.Split(',', StringSplitOptions.RemoveEmptyEntries);
        return (ParseFloat(parts[0]), ParseFloat(parts[1]), ParseFloat(parts[2]));
    }

    private static (float x, float y, float z, float w) ParseQuaternion(string value)
    {
        string inner = value.Trim('(', ')');
        string[] parts = inner.Split(',', StringSplitOptions.RemoveEmptyEntries);
        return (ParseFloat(parts[0]), ParseFloat(parts[1]), ParseFloat(parts[2]), ParseFloat(parts[3]));
    }

    private static PrimitiveType ParsePrimitiveType(string value) =>
        Enum.Parse<PrimitiveType>(value, ignoreCase: true);

    private static string Unquote(string value)
    {
        if (value.Length >= 2 && value.StartsWith(Quote) && value.EndsWith(Quote))
            return value[1..^1].Replace("\\\"", "\"").Replace("\\\\", "\\").Replace("\\n", "\n").Replace("\\r", "\r");
        return value;
    }

    private static string Format(float value) => value.ToString("G9", CultureInfo.InvariantCulture);

    private static void ValidateCanonical(string content)
    {
        if (content.Contains("\r\n")) throw new InvalidOperationException("O arquivo .toon deve usar LF (\\n), não CRLF.");
        if (content.Contains("\r")) throw new InvalidOperationException("O arquivo .toon não deve conter CR.");
        if (!content.EndsWith("\n")) throw new InvalidOperationException("O arquivo .toon deve terminar com nova linha.");
    }

    private static void ExpectLine(string[] lines, ref int index, string expected)
    {
        if (index >= lines.Length)
            throw new InvalidOperationException($"Fim inesperado do arquivo, esperava: {expected}");
        string line = lines[index].TrimEnd('\r');
        if (line != expected)
            throw new InvalidOperationException($"Esperava '{expected}', obteve '{line}'");
        index++;
    }

    private static void ExpectLineStart(string[] lines, ref int index, string expectedStart)
    {
        if (index >= lines.Length)
            throw new InvalidOperationException($"Fim inesperado do arquivo, esperava início: {expectedStart}");
        string line = lines[index].TrimEnd('\r');
        if (!line.StartsWith(expectedStart, StringComparison.Ordinal))
            throw new InvalidOperationException($"Esperava início '{expectedStart}', obteve '{line}'");
        index++;
    }
}

internal static class ToonSceneExtensions
{
    public static string SceneLinePrefix(string sceneName) => $"scene \"{Escape(sceneName)}\" {{";

    private static string Escape(string value) =>
        value.Replace("\\", "\\\\").Replace("\"", "\\\"");
}
