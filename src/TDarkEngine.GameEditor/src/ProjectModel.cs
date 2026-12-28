using System;
using System.IO;

namespace TDarkEngine.GameEditor;

/// <summary>Modelo e regras de validação de projetos do TDarkEngine.</summary>
public static class ProjectModel
{
    public const string SrcPrefix = "TDarkEngine.";
    private const string ExamplesRoot = "examples";

    /// <summary>Valida se o nome do conteúdo segue as regras: PascalCase, sem prefixo TDarkEngine.</para></summary>
    public static bool IsValidContentName(string name)
    {
        if (string.IsNullOrWhiteSpace(name)) return false;
        if (name.StartsWith(SrcPrefix, StringComparison.Ordinal)) return false;
        // PascalCase: começa com maiúscula, apenas letras e dígitos
        if (!char.IsUpper(name[0])) return false;
        foreach (char c in name)
        {
            if (!char.IsLetterOrDigit(c)) return false;
        }
        return true;
    }

    /// <summary>Verifica se o caminho está sob examples/ (não src/).</summary>
    public static bool IsUnderExamples(string path)
    {
        if (string.IsNullOrWhiteSpace(path)) return false;
        string normalized = path.Replace('\\', '/');
        return normalized.StartsWith(ExamplesRoot + "/") || normalized == ExamplesRoot;
    }

    /// <summary>Verifica se o caminho está sob src/ (proibido para projetos gerados).</summary>
    public static bool IsUnderSrc(string path)
    {
        if (string.IsNullOrWhiteSpace(path)) return false;
        string normalized = path.Replace('\\', '/');
        return normalized.StartsWith("src/") || normalized == "src";
    }

    public static string ValidateProjectPath(string path)
    {
        if (string.IsNullOrWhiteSpace(path))
            throw new ArgumentException("Caminho do projeto é obrigatório.");

        string normalized = path.Replace('\\', '/');
        if (IsUnderSrc(normalized))
            throw new ArgumentException($"Projetos gerados não podem ficar sob 'src/'. Obtido: {path}");

        if (!IsUnderExamples(normalized) && !Path.IsPathRooted(path))
            throw new ArgumentException($"Caminho deve estar sob 'examples/' ou ser absoluto. Obtido: {path}");

        string name = new DirectoryInfo(path).Name;
        if (!IsValidContentName(name))
            throw new ArgumentException($"Nome '{name}' não é PascalCase válido.");

        return path;
    }
}
