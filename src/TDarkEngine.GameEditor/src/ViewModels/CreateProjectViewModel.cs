using System;
using System.Windows.Input;
using TDarkEngine.GameEditor;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class CreateProjectViewModel : ViewModelBase
{
    private readonly AppViewModel _shell;
    private readonly RecentProjectsViewModel _recents;
    private string _name = string.Empty;
    private string _output = string.Empty;
    private string _template = "default";
    private bool _force;
    private string _status = string.Empty;
    private bool _isBusy;

    public string Name
    {
        get => _name;
        set => Set(ref _name, value);
    }
    public string Output
    {
        get => _output;
        set => Set(ref _output, value);
    }
    public string Template
    {
        get => _template;
        set => Set(ref _template, value);
    }
    public bool Force
    {
        get => _force;
        set => Set(ref _force, value);
    }
    public string Status
    {
        get => _status;
        set => Set(ref _status, value);
    }
    public bool IsBusy
    {
        get => _isBusy;
        set
        {
            if (Set(ref _isBusy, value))
                CreateCommand.RaiseCanExecuteChanged();
        }
    }

    public RelayCommand CreateCommand { get; }
    public RelayCommand BackCommand { get; }

    public CreateProjectViewModel(AppViewModel shell, RecentProjectsViewModel recents)
    {
        _shell = shell;
        _recents = recents;
        CreateCommand = new RelayCommand(_ => Create(), _ => !IsBusy);
        BackCommand = new RelayCommand(_ => Back());
    }

    public void Create()
    {
        if (IsBusy) return;
        IsBusy = true;
        Status = "Criando projeto...";

        try
        {
            int exitCode = ProjectCreator.CreateHeadless(Name, Output, Template, Force);
            if (exitCode == 0)
            {
                string projectPath = Path.GetFullPath(Path.Combine(string.IsNullOrWhiteSpace(Output) ? $"examples/{Name}" : Output, Name));
                _recents.Refresh();
                Status = $"Projeto '{Name}' criado com sucesso!";
                _shell.Status = $"Projeto criado: {Name}";
            }
            else
            {
                Status = "Falha ao criar o projeto.";
            }
        }
        catch (Exception ex)
        {
            Status = $"Erro: {ex.Message}";
        }
        finally
        {
            IsBusy = false;
        }
    }

    public void Back() => _shell.Navigate(_recents);
}
