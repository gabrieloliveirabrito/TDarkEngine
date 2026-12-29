using System.IO;

namespace TDarkEngine.Server.Services;

/// <summary>Lista a árvore de arquivos da pasta Source do servidor.</summary>
public static class SourceService
{
    private static string Resolve(string path)
    {
        var root = Directory.GetCurrentDirectory();
        var combined = Path.GetFullPath(Path.Combine(root, path));
        return combined;
    }

    public static object ListarPasta(string path)
    {
        var full = Resolve(path);
        if (!Directory.Exists(full))
            return new { error = $"Pasta não encontrada: {path}" };

        var entries = new List<object>();
        foreach (var dir in Directory.GetDirectories(full))
            entries.Add(new { name = Path.GetFileName(dir), type = "folder", path = Path.GetRelativePath(Directory.GetCurrentDirectory(), dir) });
        foreach (var file in Directory.GetFiles(full))
            entries.Add(new { name = Path.GetFileName(file), type = "file", path = Path.GetRelativePath(Directory.GetCurrentDirectory(), file) });

        return entries;
    }
}
