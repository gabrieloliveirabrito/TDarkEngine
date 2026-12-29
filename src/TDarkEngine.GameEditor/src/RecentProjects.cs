using System;
using System.Collections.Generic;
using System.IO;
using System.Text.Json;

namespace TDarkEngine.GameEditor;

/// <summary>Registro de projetos recentes persistido por SO, com limite, deduplicação e verificação de existência.</summary>
public sealed class RecentProjects
{
    private const int MaxRecent = 10;
    private static readonly string ConfigDir =
        Environment.OSVersion.Platform == PlatformID.Unix &&
        Environment.OSVersion.Platform != PlatformID.MacOSX
            ? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), ".config", "TDarkEngine")
            : Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "TDarkEngine");

    private readonly string _storagePath;
    private readonly List<ProjectEntry> _entries = new();

    public IReadOnlyList<ProjectEntry> Entries => _entries;

    public RecentProjects()
    {
        Directory.CreateDirectory(ConfigDir);
        _storagePath = Path.Combine(ConfigDir, "recent.json");
        Load();
    }

    public void Add(string projectPath)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(projectPath);
        string fullPath = Path.GetFullPath(projectPath);
        if (!Directory.Exists(fullPath))
            throw new DirectoryNotFoundException($"Projeto não existe: {fullPath}");
        if (!ProjectModel.IsValidContentName(new DirectoryInfo(fullPath).Name))
            throw new ArgumentException($"Projeto não segue convenções de nomenclatura: {fullPath}");

        _entries.RemoveAll(e => string.Equals(e.Path, fullPath, StringComparison.OrdinalIgnoreCase));
        _entries.Insert(0, new ProjectEntry(fullPath, DateTime.UtcNow));
        if (_entries.Count > MaxRecent) _entries.RemoveRange(MaxRecent, _entries.Count - MaxRecent);
        Save();
    }

    public bool Remove(string projectPath)
    {
        string fullPath = Path.GetFullPath(projectPath);
        int removed = _entries.RemoveAll(e => string.Equals(e.Path, fullPath, StringComparison.OrdinalIgnoreCase));
        if (removed > 0)
        {
            Save();
        }
        return removed > 0;
    }

    public ProjectEntry? Validate(string projectPath)
    {
        string fullPath = Path.GetFullPath(projectPath);
        foreach (ProjectEntry entry in _entries)
        {
            if (string.Equals(entry.Path, fullPath, StringComparison.OrdinalIgnoreCase))
            {
                if (!Directory.Exists(entry.Path))
                {
                    _entries.Remove(entry);
                    Save();
                    throw new DirectoryNotFoundException($"Projeto recente não encontrado (removido da lista): {entry.Path}");
                }
                if (!ProjectModel.IsValidContentName(new DirectoryInfo(entry.Path).Name))
                {
                    throw new InvalidOperationException(
                        $"Projeto '{entry.Name}' não é conforme: nome deve ser PascalCase, sem prefixo 'TDarkEngine.' e estar sob 'examples/'.");
                }
                return entry;
            }
        }
        throw new FileNotFoundException($"Projeto não está na lista de recentes: {projectPath}");
    }

    public void CleanMissing()
    {
        int removed = _entries.RemoveAll(e => !Directory.Exists(e.Path));
        if (removed > 0)
        {
            Save();
        }
    }

    private void Load()
    {
        if (!File.Exists(_storagePath)) return;
        try
        {
            string json = File.ReadAllText(_storagePath);
            var data = JsonSerializer.Deserialize<RecentData>(json);
            if (data?.Entries is not null)
            {
                foreach (var e in data.Entries)
                {
                    if (!string.IsNullOrWhiteSpace(e.Path))
                        _entries.Add(new ProjectEntry(e.Path, e.LastOpened));
                }
            }
        }
        catch
        {
            _entries.Clear();
        }
    }

    private void Save()
    {
        var data = new RecentData
        {
            Entries = _entries.ConvertAll(e => new EntryDto(e.Path, e.LastOpened))
        };
        string json = JsonSerializer.Serialize(data, new JsonSerializerOptions { WriteIndented = true });
        File.WriteAllText(_storagePath, json);
    }

    public sealed record ProjectEntry(string Path, DateTime LastOpened)
    {
        public string Name => new DirectoryInfo(Path).Name;
    }

    private sealed class RecentData
    {
        public List<EntryDto> Entries { get; set; } = new();
    }

    private sealed class EntryDto
    {
        public string Path { get; set; } = string.Empty;
        public DateTime LastOpened { get; set; }
        public EntryDto(string path, DateTime lastOpened)
        {
            Path = path;
            LastOpened = lastOpened;
        }
    }
}
