using System;
using System.Collections.Generic;
using System.Threading.Tasks;
using System.Windows.Input;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class SplashStage
{
    public string Text { get; set; } = string.Empty;
    public double Progress { get; set; }
}

public sealed class SplashViewModel : ViewModelBase
{
    private readonly List<SplashStage> _stages = new();
    private readonly AppViewModel _shell;
    private string _status = string.Empty;
    private bool _canContinue;

    public IList<SplashStage> Stages => _stages;
    public string Status
    {
        get => _status;
        set => Set(ref _status, value);
    }
    public bool CanContinue
    {
        get => _canContinue;
        set => Set(ref _canContinue, value);
    }

    public ICommand ContinueCommand { get; }

    public SplashViewModel(AppViewModel shell)
    {
        _shell = shell;
        ContinueCommand = new RelayCommand(_ => _shell.Navigate(new RecentProjectsViewModel(_shell)));

        AddStage("Inicializando Core/Engine (biblioteca nativa)", 0);
        AddStage("Carregando backends de renderização", 0);
        AddStage("Inicializando ponte de logs do Core", 0);
        AddStage("Carregando projetos recentes", 0);
        AddStage("Interface pronta", 0);

        Status = "Inicializando...";
        _ = RunStages();
    }

    void AddStage(string text, double progress)
        => _stages.Add(new SplashStage { Text = text, Progress = progress });

    async Task RunStages()
    {
        foreach (var stage in _stages)
        {
            Status = stage.Text;
            for (double p = 0; p <= 1.0; p += 0.25)
            {
                stage.Progress = p;
                await Task.Delay(100);
            }
            stage.Progress = 1.0;
        }

        Status = "Pronto";
        CanContinue = true;
    }
}
