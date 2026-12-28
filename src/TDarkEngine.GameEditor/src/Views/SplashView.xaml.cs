using Avalonia;
using Avalonia.Controls;
using Avalonia.Markup.Xaml;
using TDarkEngine.GameEditor.ViewModels;

namespace TDarkEngine.GameEditor.Views;

public partial class SplashView : UserControl
{
    public SplashView()
    {
        InitializeComponent();
    }

    private void InitializeComponent()
    {
        AvaloniaXamlLoader.Load(this);
    }
}
