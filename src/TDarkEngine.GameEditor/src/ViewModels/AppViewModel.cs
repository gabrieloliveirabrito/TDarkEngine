using System;
using TDarkEngine.GameEditor;

namespace TDarkEngine.GameEditor.ViewModels;

public sealed class AppViewModel : ViewModelBase
{
    private object? _currentView;
    private string _status = string.Empty;

    public object? CurrentView
    {
        get => _currentView;
        set => Set(ref _currentView, value);
    }

    public string Status
    {
        get => _status;
        set => Set(ref _status, value);
    }

    public void Navigate<TViewModel>() where TViewModel : ViewModelBase, new()
        => CurrentView = new TViewModel();

    public void Navigate(object viewModel)
    {
        if (viewModel is IDisposable disposable && CurrentView is IDisposable current)
            current.Dispose();
        CurrentView = viewModel;
    }
}
