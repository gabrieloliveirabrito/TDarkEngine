using System;
using System.IO;
using System.Linq;
using System.Text.RegularExpressions;

namespace TDarkEngine.Engine;

public sealed class ProjectModel
{
    public string Name { get; }
    public string RootPath { get; }
    public string ManifestPath => Path.Combine(RootPath, "project.toon");

    public ProjectModel(string name, string rootPath)
    {
        if (string.IsNullOrWhiteSpace(name)) throw new ArgumentException("Name required");
        if (!Regex.IsMatch(name, "^[A-Z][A-Za-z0-9]*$")) throw new ArgumentException("PascalCase required");
        if (name.StartsWith("TDarkEngine.")) throw new ArgumentException("Generated game projects must not use TDarkEngine. prefix");
        Name = name;
        RootPath = rootPath;
    }

    public static bool IsValidContentName(string name) => Regex.IsMatch(name, "^[A-Z][A-Za-z0-9]*$");

    public static bool IsUnderExamples(string path) => path.Replace('\\','/').Contains("/examples/");
}
