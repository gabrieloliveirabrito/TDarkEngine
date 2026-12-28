using Avalonia;
using Avalonia.Controls;
using Avalonia.Markup.Xaml;

namespace TDarkEngine.GameEditor.Views;

public partial class RecentProjectsView : UserControl
{
    public RecentProjectsView()
    {
        InitializeComponent();
    }

    private void InitializeComponent()
    {
        AvaloniaXamlLoader.Load(this);
    }
}
