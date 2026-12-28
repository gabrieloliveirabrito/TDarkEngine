using System;
using System.IO;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class RecentItemViewModel : ViewModelBase
{
    public string Name { get; }
    public string Path { get; }
    public bool Exists { get; }

    public RecentItemViewModel(string path)
    {
        Path = path;
        Name = new DirectoryInfo(path).Name;
        Exists = Directory.Exists(path);
    }
}
