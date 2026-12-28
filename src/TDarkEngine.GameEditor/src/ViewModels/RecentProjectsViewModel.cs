using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Windows.Input;
using TDarkEngine.GameEditor;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class RecentProjectsViewModel : ViewModelBase
{
    private readonly RecentProjects _recent = new();
    private readonly AppViewModel _shell;
    private string _status = string.Empty;
    private RecentItemViewModel? _selected;

    public ObservableCollection<RecentItemViewModel> Entries { get; } = new();
    public string Status
    {
        get => _status;
        set => Set(ref _status, value);
    }
    public RecentItemViewModel? Selected
    {
        get => _selected;
        set
        {
            if (Set(ref _selected, value))
                OpenSelectedCommand.RaiseCanExecuteChanged();
        }
    }

    public RelayCommand RefreshCommand { get; }
    public RelayCommand CreateNewCommand { get; }
    public RelayCommand OpenSelectedCommand { get; }

    public RecentProjectsViewModel(AppViewModel shell)
    {
        _shell = shell;
        RefreshCommand = new RelayCommand(_ => Refresh());
        CreateNewCommand = new RelayCommand(_ => CreateNew());
        OpenSelectedCommand = new RelayCommand(_ => OpenSelected(), _ => Selected is not null && Selected.Exists);
        Refresh();
    }

    public void Refresh()
    {
        Entries.Clear();
        _recent.CleanMissing();
        foreach (var e in _recent.Entries)
            Entries.Add(new RecentItemViewModel(e.Path));
        Status = $"{Entries.Count} projeto(s) recente(s)";
    }

    public void OpenSelected()
    {
        if (Selected is null || !Selected.Exists)
        {
            Status = "Selecione um projeto válido.";
            return;
        }
        try
        {
            _recent.Validate(Selected.Path);
            _shell.Status = $"Aberto: {Selected.Name}";
            _shell.Navigate(new EditorViewModel(Selected.Path));
        }
        catch (Exception ex)
        {
            Status = $"Erro ao abrir: {ex.Message}";
        }
    }

    public void CreateNew() => _shell.Navigate(new CreateProjectViewModel(_shell, this));
}
