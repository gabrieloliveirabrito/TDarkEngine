using TDarkEngine.Engine;
using TDarkEngine.Engine.Math;

Console.WriteLine("=== TDarkEngine.Engine - Native Scene Example ===");
Console.WriteLine($"Core version: {CoreBindings.Version}");

if (!TryResolveBackend(args, out BackendType backend))
{
    return 0;
}

if (!CoreBindings.IsBackendAvailable(backend))
{
    Console.Error.WriteLine($"O backend {CoreBindings.GetBackendName(backend)} não está disponível nesta plataforma.");
    return 1;
}

string backendName = CoreBindings.GetBackendName(backend);
Console.WriteLine($"Backend selecionado: {backendName}");
Console.WriteLine("Abra a janela, feche-a ou pressione ESC para sair.");

try
{
    using var runtime = CoreRuntime.Create(
        backend,
        $"TDarkEngine.Engine - {backendName}",
        800,
        600);

    using var scene = new Scene(runtime);
    var sceneManager = new SceneManager();
    sceneManager.SetActive(scene);
    sceneManager.BeginFrame();

    var root = scene.CreateGameObject("Root");
    root.Transform.Position = new Vector3(-1.1f, 0.0f, 0.0f);
    root.AddComponent<PrimitiveRenderer>(renderer =>
    {
        renderer.Type = PrimitiveType.Cube;
        renderer.Parameters = new PrimitiveParams
        {
            Size = 0.9f,
            R = 1.0f,
            G = 0.55f,
            B = 0.15f
        };
    });
    root.AddComponent<SpinScript>().Speed = 70.0f;

    var prefab = new Prefab("Decor")
        .AddComponent<PrimitiveRenderer>(renderer =>
        {
            renderer.Type = PrimitiveType.Sphere;
            renderer.Parameters = new PrimitiveParams
            {
                Size = 0.8f,
                R = 0.35f,
                G = 0.8f,
                B = 1.0f
            };
        });

    GameObject decor = prefab.Instantiate(scene, root);
    decor.Transform.Position = new Vector3(2.2f, 0.0f, 0.0f);
    decor.Transform.Scale = new Vector3(0.9f, 0.9f, 0.9f);

    Console.WriteLine($"Renderizáveis antes do script: {scene.GetRenderableCount()} (prefab sem script fica oculto)");

    double elapsed = 0.0;
    int frames = 0;
    double fpsTimer = 0.0;
    int fps = 0;
    bool scriptAttached = false;

    while (runtime.PollEvents())
    {
        float deltaTime = runtime.Tick();
        sceneManager.Update(deltaTime);
        elapsed += deltaTime;

        if (!scriptAttached && elapsed >= 2.0)
        {
            SpinScript script = decor.AddComponent<SpinScript>();
            script.Speed = 120.0f;
            scriptAttached = true;
            Console.WriteLine($"Script anexado ao prefab; renderizáveis: {scene.GetRenderableCount()}");
        }

        frames++;
        fpsTimer += deltaTime;
        if (fpsTimer >= 0.25)
        {
            fps = (int)(frames / fpsTimer + 0.5);
            frames = 0;
            fpsTimer = 0.0;
        }

        int renderables = scene.GetRenderableCount();
        runtime.Clear(0.05f, 0.05f, 0.08f, 1.0f);
        sceneManager.Render();
        runtime.DrawText(
            $"FPS: {fps} | Render: {renderables} | Script: {(scriptAttached ? "ON" : "OFF")}",
            12.0f,
            12.0f,
            2.5f,
            0.9f,
            0.95f,
            1.0f);
        runtime.DrawText(
            "Decor",
            12.0f,
            42.0f,
            3.0f,
            0.35f,
            0.8f,
            1.0f);
        runtime.Present();

        Thread.Sleep(1);
    }
}
catch (Exception ex)
{
    Console.Error.WriteLine(ex.Message);
    return 1;
}

Console.WriteLine("Backend finalizado.");
return 0;

static bool TryResolveBackend(string[] args, out BackendType backend)
{
    backend = CoreBindings.GetDefaultBackendType();

    for (int i = 0; i < args.Length; i++)
    {
        string argument = args[i];
        if (argument is "--help" or "-h")
        {
            PrintHelp();
            return false;
        }
        if (argument is "--list-backends" or "--list")
        {
            PrintBackends();
            return false;
        }
        if (argument is "--backend" or "-b" && i + 1 < args.Length)
        {
            if (!Enum.TryParse(args[++i], ignoreCase: true, out backend))
            {
                Console.Error.WriteLine($"Backend desconhecido: {args[i]}");
                return false;
            }
            return true;
        }
        if (Enum.TryParse(argument, ignoreCase: true, out BackendType parsed))
        {
            backend = parsed;
            return true;
        }
    }

    IReadOnlyList<BackendType> available = CoreBindings.GetAvailableBackends();
    if (available.Count == 0)
    {
        Console.Error.WriteLine("Nenhum backend disponível.");
        return false;
    }

    Console.WriteLine();
    Console.WriteLine("Backends disponíveis:");
    for (int i = 0; i < available.Count; i++)
    {
        Console.WriteLine($"  {i + 1}. {CoreBindings.GetBackendName(available[i])}");
    }
    Console.Write("Escolha o backend (número ou nome, ENTER para padrão): ");

    string? input = Console.ReadLine();
    if (string.IsNullOrWhiteSpace(input))
    {
        backend = CoreBindings.GetDefaultBackendType();
        return true;
    }

    input = input.Trim();
    if (int.TryParse(input, out int choice) && choice >= 1 && choice <= available.Count)
    {
        backend = available[choice - 1];
        return true;
    }
    if (Enum.TryParse(input, ignoreCase: true, out BackendType named))
    {
        backend = named;
        return true;
    }

    Console.Error.WriteLine($"Escolha inválida: {input}");
    return false;
}

static void PrintBackends()
{
    Console.WriteLine("Backends disponíveis:");
    foreach (BackendType type in CoreBindings.GetAvailableBackends())
    {
        Console.WriteLine($"  - {CoreBindings.GetBackendName(type)}");
    }
    Console.WriteLine("Use: make run ARGS=\"SDL\" ou make run ARGS=\"--backend OpenGL\"");
}

static void PrintHelp()
{
    Console.WriteLine("Uso: TDarkEngine.Engine.Example [Vulkan|OpenGL|DirectX|SDL]");
    Console.WriteLine("     TDarkEngine.Engine.Example --backend <nome>");
    Console.WriteLine("     TDarkEngine.Engine.Example --list-backends");
}

sealed class SpinScript : ScriptBehaviour
{
    [Component]
    public float Speed { get; set; } = 90.0f;

    private CoreTimer? _timer;
    private float _angleDegrees;

    protected override void OnAttach()
    {
        base.OnAttach();

        // O timer vive no Core; o script apenas controla seu ciclo de vida.
        _timer = Owner?.Scene.Runtime.CreateTimer(1.0f, looping: true);
    }

    protected override void OnUpdate(float deltaTime)
    {
        if (Owner is null) return;

        _angleDegrees = (_angleDegrees + deltaTime * Speed) % 360.0f;
        Owner.Transform.Rotation = Quaternion.FromEulerDegrees(_angleDegrees, 0.0f, 0.0f);
    }

    protected override void OnDetach()
    {
        _timer?.Dispose();
        _timer = null;
        base.OnDetach();
    }
}
