using System;
using System.Collections.Generic;
using System.IO;
using System.Security.Cryptography;
using TDarkEngine.Engine.Asset;

namespace TDarkEngine.GameEditor;

/// <summary>Gerenciador de ativos: scan, importação, hash SHA-256, validação.</summary>
public sealed class AssetManager : IDisposable
{
    private readonly string _sourceDir;
    private readonly Dictionary<string, AssetInfo> _assetsByPath = new(StringComparer.OrdinalIgnoreCase);
    private readonly Dictionary<string, AssetInfo> _assetsByHash = new(StringComparer.OrdinalIgnoreCase);

    public IReadOnlyDictionary<string, AssetInfo> AssetsByPath => _assetsByPath;
    public int AssetCount => _assetsByPath.Count;

    public AssetManager(string sourceDir)
    {
        _sourceDir = Path.GetFullPath(sourceDir);
    }

    public void Scan()
    {
        _assetsByPath.Clear();
        _assetsByHash.Clear();

        if (!Directory.Exists(_sourceDir)) return;

        foreach (string file in Directory.GetFiles(_sourceDir, "*", SearchOption.AllDirectories))
        {
            string relPath = MakeRelative(file, _sourceDir);
            if (relPath.StartsWith(".assetcache") || relPath.EndsWith(".hash")) continue;
            try
            {
                Import(file, null);
            }
            catch
            {
                // Ignorar arquivos ilegíveis
            }
        }
    }

    public AssetInfo Import(string filePath, string? originalPath = null)
    {
        if (!File.Exists(filePath))
            throw new FileNotFoundException($"Arquivo não encontrado: {filePath}", filePath);

        string fullPath = Path.GetFullPath(filePath);
        string relPath = MakeRelative(fullPath, _sourceDir);
        string hash = AssetHash.ComputeFileHash(fullPath);

        if (_assetsByHash.TryGetValue(hash, out AssetInfo? existing))
            return existing;

        long size = new FileInfo(fullPath).Length;
        string type = Path.GetExtension(fullPath).TrimStart('.').ToLowerInvariant();

        var info = new AssetInfo(fullPath, relPath, hash, size, type, originalPath);
        _assetsByPath[relPath] = info;
        _assetsByHash[hash] = info;

        // Escreve sidecar .hash
        File.WriteAllText(fullPath + ".hash", AssetHash.FormatHash(hash) + "\n", new System.Text.UTF8Encoding(false));

        return info;
    }

    public bool Validate(string filePath)
    {
        if (!File.Exists(filePath)) return false;
        string sidecar = filePath + ".hash";
        if (!File.Exists(sidecar)) return true;

        string storedHash;
        try { storedHash = File.ReadAllText(sidecar).Trim(); }
        catch { return false; }

        string actualHash = AssetHash.ComputeFileHash(filePath);
        return string.Equals(storedHash, actualHash, StringComparison.OrdinalIgnoreCase);
    }

    public AssetInfo? GetAsset(string relativePath) =>
        _assetsByPath.TryGetValue(relativePath, out AssetInfo? info) ? info : null;

    public AssetInfo? GetAssetByHash(string hash) =>
        _assetsByHash.TryGetValue(AssetHash.FormatHash(hash), out AssetInfo? info) ? info : null;

    public void Dispose() { }

    private static string MakeRelative(string filePath, string basePath)
    {
        Uri fileUri = new(filePath);
        Uri baseUri = new(basePath.EndsWith(Path.DirectorySeparatorChar.ToString())
            ? basePath : basePath + Path.DirectorySeparatorChar);
        Uri relativeUri = baseUri.MakeRelativeUri(fileUri);
        return Uri.UnescapeDataString(relativeUri.ToString()).Replace('/', Path.DirectorySeparatorChar);
    }
}
