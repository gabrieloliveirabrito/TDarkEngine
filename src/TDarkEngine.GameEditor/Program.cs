using System;
using Avalonia;
using Avalonia.Controls.ApplicationLifetimes;
using TDarkEngine.GameEditor;

namespace TDarkEngine.GameEditor;

public static class Program
{
    public static int Main(string[] args)
    {
        if (args.Length > 0 && args[0] == "--headless")
            return RunHeadless(args[1..]);

        try
        {
            Console.WriteLine("Iniciando GameEditor (GUI)...");
            BuildAvaloniaApp().StartWithClassicDesktopLifetime(args);
            Console.WriteLine("GameEditor finalizado.");
            return 0;
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"Exceção ao iniciar GUI: {ex}");
            return 1;
        }
    }

    static int RunHeadless(string[] args)
    {
        bool create = false, force = false;
        string? name = null, output = null, template = null;

        for (int i = 0; i < args.Length; i++)
        {
            switch (args[i])
            {
                case "--create": create = true; break;
                case "--force": force = true; break;
                case "--name" when i + 1 < args.Length: name = args[++i]; break;
                case "--output" when i + 1 < args.Length: output = args[++i]; break;
                case "--template" when i + 1 < args.Length: template = args[++i]; break;
            }
        }

        if (!create)
        {
            Console.Error.WriteLine("Erro: modo headless requer --create.");
            return 1;
        }
        if (name is null)
        {
            Console.Error.WriteLine("Erro: --name é obrigatório.");
            return 1;
        }
        template ??= "default";

        return ProjectCreator.CreateHeadless(name, output ?? string.Empty, template ?? "default", force);
    }

    static AppBuilder BuildAvaloniaApp() =>
        AppBuilder.Configure<App>()
            .UseX11()
            .UseSkia()
            .LogToTrace();
}
