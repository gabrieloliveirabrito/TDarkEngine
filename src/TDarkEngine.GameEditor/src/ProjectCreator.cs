using System;
using System.IO;
using System.Reflection;
using System.Text.RegularExpressions;
using TDarkEngine.Engine;

namespace TDarkEngine.GameEditor;

/// <summary>Cria projetos de jogo seguindo as regras de nomenclatura, localização e referência do Engine.</summary>
public static class ProjectCreator
{
    private static readonly Regex PascalCaseRegex = new("^[A-Z][A-Za-z0-9]*$", RegexOptions.Compiled);
    private static readonly string[] ContentFolders = { "Source", "Scenes", "Scripts", "Art" };

    public static int CreateHeadless(string name, string output, string template, bool force)
    {
        try
        {
            ValidateName(name);
            string projectRoot = ResolveOutput(output, name, force);
            CreateProject(name, projectRoot, template);
            Console.WriteLine($"Projeto '{name}' criado em: {projectRoot}");
            return 0;
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"Erro: {ex.Message}");
            return 1;
        }
    }

    public static void ValidateName(string name)
    {
        if (string.IsNullOrWhiteSpace(name))
            throw new ArgumentException("Nome do projeto é obrigatório.");
        if (!PascalCaseRegex.IsMatch(name))
            throw new ArgumentException($"Nome '{name}' não está em PascalCase. Deve começar com letra maiúscula e conter apenas letras e dígitos.");
        if (name.StartsWith("TDarkEngine."))
            throw new ArgumentException("Projetos gerados não podem usar o prefixo 'TDarkEngine.' (reservado para projetos src/).");
    }

    public static string ResolveOutput(string output, string name, bool force)
    {
        if (string.IsNullOrWhiteSpace(output))
            output = Path.Combine("examples", name);

        string normalized = output.Replace('\\', '/');
        if (normalized.StartsWith("src/") || normalized.Contains("/src/") || normalized.EndsWith("/src"))
            throw new ArgumentException($"Projetos gerados não podem ficar sob 'src/'. Use 'examples/{name}' ou um caminho externo com substituição explícita.");

        if (!normalized.StartsWith("examples/") && !Path.IsPathRooted(normalized))
            throw new ArgumentException($"Caminho de saída deve estar sob 'examples/' ou ser um caminho absoluto. Obtido: {output}");

        string fullPath = Path.GetFullPath(normalized);
        if (Directory.Exists(fullPath))
        {
            if (!force)
                throw new ArgumentException($"O diretório de destino já existe: {fullPath}. Use --force para sobrescrever.");
        }

        return fullPath;
    }

    private static void CreateProject(string name, string rootPath, string template)
    {
        Directory.CreateDirectory(rootPath);

        foreach (string folder in ContentFolders)
            Directory.CreateDirectory(Path.Combine(rootPath, folder));

        // Manifest .toon fora de Source/
        string manifestPath = Path.Combine(rootPath, "project.toon");
        WriteManifest(manifestPath, name, template);

        // Cena inicial
        string scenePath = Path.Combine(rootPath, "Scenes", "Main.toon");
        WriteScene(scenePath, "Main");

        // Projeto C#
        string csprojPath = Path.Combine(rootPath, $"{name}.csproj");
        WriteCsproj(csprojPath, name);
    }

    private static void WriteManifest(string path, string name, string template)
    {
        var lines = new[]
        {
            "TOON 4.4",
            $"project name=\"{name}\" template=\"{template}\"",
            $"  source=\"Source\"",
            $"  backend=\"SDL\"",
            $"  initialScene=\"Scenes/Main.toon\"",
            $"  assembly=\"{name}.dll\"",
            $"  scripts=\"Scripts\"",
            $"  assets={{",
            $"  }}",
            $"  naming={{ rule=\"PascalCase\", prefixForbidden=\"TDarkEngine.\" }}",
            $"  version={{ schema=4, minor=4 }}",
            "}"
        };
        File.WriteAllText(path, string.Join("\n", lines) + "\n", new System.Text.UTF8Encoding(false));
    }

    private static void WriteScene(string path, string sceneName)
    {
        var lines = new[]
        {
            "TOON 4.4",
            $"scene \"{sceneName}\" {{",
            $"  object id=1 name=\"Root\" parent=0 active=1 {{",
            $"    transform position=(0,0,0) rotation=(0,0,0,1) scale=(1,1,1)",
            $"  }}",
            "}"
        };
        File.WriteAllText(path, string.Join("\n", lines) + "\n", new System.Text.UTF8Encoding(false));
    }

    private static void WriteCsproj(string path, string name)
    {
        var lines = new[]
        {
            "<Project Sdk=\"Microsoft.NET.Sdk\">",
            "  <PropertyGroup>",
            $"    <OutputType>Exe</OutputType>",
            $"    <TargetFramework>net10.0</TargetFramework>",
            $"    <ImplicitUsings>enable</ImplicitUsings>",
            $"    <Nullable>enable</Nullable>",
            $"    <AssemblyName>{name}</AssemblyName>",
            $"    <RootNamespace>{name}</RootNamespace>",
            "  </PropertyGroup>",
            "  <ItemGroup>",
            $"    <PackageReference Include=\"TDarkEngine.Engine\" Version=\"1.0.0\" />",
            "  </ItemGroup>",
            "</Project>"
        };
        File.WriteAllText(path, string.Join("\n", lines) + "\n", new System.Text.UTF8Encoding(false));
    }
}
