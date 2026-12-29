using System;
using System.IO;

namespace TDarkEngine.Engine.Asset;

/// <summary>Metadados de um ativo: caminho, hash, tamanho, tipo e caminho original.</summary>
public sealed class AssetInfo
{
    public string Path { get; }
    public string RelativePath { get; }
    public string Hash { get; }
    public long Size { get; }
    public string Type { get; }
    public string? OriginalPath { get; }
    public string? OptimizedHash { get; }
    public long? OptimizedSize { get; }
    public DateTime ImportedAt { get; }

    public AssetInfo(
        string path,
        string relativePath,
        string hash,
        long size,
        string type,
        string? originalPath = null,
        string? optimizedHash = null,
        long? optimizedSize = null,
        DateTime? importedAt = null)
    {
        Path = path ?? throw new ArgumentNullException(nameof(path));
        RelativePath = relativePath ?? throw new ArgumentNullException(nameof(relativePath));
        Hash = AssetHash.FormatHash(hash ?? string.Empty);
        Size = size;
        Type = type ?? throw new ArgumentNullException(nameof(type));
        OriginalPath = originalPath;
        OptimizedHash = optimizedHash is not null ? AssetHash.FormatHash(optimizedHash) : null;
        OptimizedSize = optimizedSize;
        ImportedAt = importedAt ?? DateTime.UtcNow;
    }

    public string DisplayHash => AssetHash.ParseHash(Hash);
    public string? DisplayOptimizedHash => OptimizedHash is not null ? AssetHash.ParseHash(OptimizedHash) : null;

    public bool HasOptimized => OptimizedHash is not null;

    public static AssetInfo FromFile(string filePath, string basePath, string? originalPath = null)
    {
        if (!File.Exists(filePath))
            throw new FileNotFoundException($"Arquivo não encontrado: {filePath}", filePath);

        string relativePath = MakeRelative(filePath, basePath);
        string hash = AssetHash.ComputeFileHash(filePath);
        long size = new FileInfo(filePath).Length;
        string type = System.IO.Path.GetExtension(filePath).TrimStart('.').ToLowerInvariant();

        return new AssetInfo(filePath, relativePath, hash, size, type, originalPath);
    }

    private static string MakeRelative(string filePath, string basePath)
    {
        Uri fileUri = new(filePath);
        Uri baseUri = new(basePath.EndsWith(System.IO.Path.DirectorySeparatorChar.ToString()) ? basePath : basePath + System.IO.Path.DirectorySeparatorChar);
        Uri relativeUri = baseUri.MakeRelativeUri(fileUri);
        return Uri.UnescapeDataString(relativeUri.ToString()).Replace('/', System.IO.Path.DirectorySeparatorChar);
    }
}
