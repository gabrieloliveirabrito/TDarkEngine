using System.IO;
using System.Security.Cryptography;
using System.Text;

namespace TDarkEngine.Engine.Asset;

/// <summary>Computa o hash SHA-256 de um arquivo de ativo.</summary>
public static class AssetHash
{
    private static readonly byte[] EmptyHash = SHA256.HashData(Array.Empty<byte>());

    public static string ComputeFileHash(string filePath)
    {
        if (!File.Exists(filePath))
            throw new FileNotFoundException($"Arquivo de ativo não encontrado: {filePath}", filePath);

        using var stream = File.OpenRead(filePath);
        using var sha = SHA256.Create();
        byte[] hash = sha.ComputeHash(stream);
        return ToHex(hash);
    }

    public static string ComputeStreamHash(Stream stream)
    {
        ArgumentNullException.ThrowIfNull(stream);
        using var sha = SHA256.Create();
        byte[] hash = sha.ComputeHash(stream);
        return ToHex(hash);
    }

    public static string ComputeBytesHash(byte[] data)
    {
        ArgumentNullException.ThrowIfNull(data);
        using var sha = SHA256.Create();
        byte[] hash = sha.ComputeHash(data);
        return ToHex(hash);
    }

    public static bool VerifyFileHash(string filePath, string expectedHash)
    {
        if (!File.Exists(filePath)) return false;
        try
        {
            string actual = ComputeFileHash(filePath);
            return string.Equals(actual, expectedHash, StringComparison.OrdinalIgnoreCase);
        }
        catch
        {
            return false;
        }
    }

    public static string FormatHash(string hexHash)
    {
        if (string.IsNullOrWhiteSpace(hexHash)) return string.Empty;
        return hexHash.StartsWith("sha256:", StringComparison.OrdinalIgnoreCase)
            ? hexHash
            : $"sha256:{hexHash}";
    }

    public static string ParseHash(string formattedHash)
    {
        if (string.IsNullOrWhiteSpace(formattedHash)) return string.Empty;
        return formattedHash.StartsWith("sha256:", StringComparison.OrdinalIgnoreCase)
            ? formattedHash["sha256:".Length..]
            : formattedHash;
    }

    public static bool IsValidHash(string hash)
    {
        if (string.IsNullOrWhiteSpace(hash)) return false;
        string hex = ParseHash(hash);
        return hex.Length == 64 && IsHex(hex);
    }

    private static bool IsHex(string hex)
    {
        foreach (char c in hex)
        {
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
                return false;
        }
        return true;
    }

    private static string ToHex(byte[] bytes)
    {
        var sb = new StringBuilder(bytes.Length * 2);
        foreach (byte b in bytes)
            sb.Append(b.ToString("x2"));
        return sb.ToString();
    }
}
