using System;
using System.Runtime.InteropServices;
using TDarkEngine.Engine;
using TDarkEngine.Engine.Math;
namespace TDarkEngine.Engine.ExampleSdlOffscreen;

/// <summary>
/// Exemplo: renderiza a cena do Core offscreen (buffer de pixels RGBA) e exibe
/// numa janela SDL2 criada em C# via P/Invoke, usando SDL_GetWindowSurface +
/// SDL_LockSurface (sem renderer OpenGL, sem conflito de contexto).
/// </summary>
public static class Program
{
    private const string SDL_LIB = "SDL2";

    private const int SDL_INIT_VIDEO = 0x00000020;
    private const int SDL_WINDOWPOS_CENTERED = 0x2FFF0000;
    private const uint SDL_WINDOW_SHOWN = 0x00000004;
    private const int SDL_QUIT = 0x100;
    private const int SDL_KEYDOWN = 0x300;

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int SDL_Init(uint flags);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern void SDL_Quit();

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern IntPtr SDL_CreateWindow([MarshalAs(UnmanagedType.LPUTF8Str)] string title,
        int x, int y, int w, int h, uint flags);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern void SDL_DestroyWindow(IntPtr window);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern void SDL_RenderClear(IntPtr window);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern IntPtr SDL_GetError();

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern IntPtr SDL_GetWindowSurface(IntPtr window);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int SDL_LockSurface(IntPtr surface);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern void SDL_UnlockSurface(IntPtr surface);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int SDL_UpdateWindowSurface(IntPtr window);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern int SDL_PollEvent(out SDL_Event ev);

    [DllImport(SDL_LIB, CallingConvention = CallingConvention.Cdecl, ExactSpelling = true)]
    private static extern void SDL_Delay(uint ms);

    [StructLayout(LayoutKind.Sequential)]
    private struct SDL_Event
    {
        public uint type;
        public ulong timestamp;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct SDL_Surface
    {
        public uint flags;
        public IntPtr format;
        public int w;
        public int h;
        public int pitch;
        public IntPtr pixels;
        public IntPtr userdata;
        public IntPtr locked;
        public IntPtr lock_data;
        public IntPtr clip_rect;
        public IntPtr map;
        public int refcount;
    }

    private const int Width = 1366;
    private const int Height = 768;

    public static int Main(string[] args)
    {
        // Core cria o runtime offscreen primeiro.
        Console.Error.WriteLine($"Core version: {CoreBindings.Version}");
        Console.Error.Flush();

        const BackendType backend = BackendType.OpenGL;
        using var runtime = CoreRuntime.CreateOffscreen(backend, Width, Height);
        Console.Error.WriteLine($"Runtime offscreen criado: {runtime != null}");
        Console.Error.Flush();
        if (runtime == null)
        {
            Console.Error.WriteLine("Falha ao criar CoreRuntime offscreen (OpenGL).");
            return 1;
        }

        // C# inicializa SDL e abre janela (SEM renderer/textura OpenGL).
        if (SDL_Init(SDL_INIT_VIDEO) != 0)
        {
            Console.Error.WriteLine("SDL_Init falhou.");
            return 1;
        }

        IntPtr window = SDL_CreateWindow(
            $"TDarkEngine - Offscreen em {CoreBindings.GetBackendName(backend)} (C#)",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            Width, Height,
            SDL_WINDOW_SHOWN);
        if (window == IntPtr.Zero)
        {
            Console.Error.WriteLine($"SDL_CreateWindow falhou: {SDL_GetError()}");
            SDL_Quit();
            return 1;
        }

        IntPtr windowSurface = SDL_GetWindowSurface(window);
        if (windowSurface == IntPtr.Zero)
        {
            IntPtr err = SDL_GetError();
            Console.Error.WriteLine($"SDL_GetWindowSurface falhou: {Marshal.PtrToStringAnsi(err)}");
            SDL_DestroyWindow(window);
            SDL_Quit();
            return 1;
        }

        Console.Error.WriteLine("Janela SDL aberta. Feche-a ou pressione ESC para sair.");
        Console.Error.Flush();

        // Cena.
        using var scene = new Scene(runtime);
        var root = scene.CreateGameObject("Root");
        root.Transform.SetPosition(0, 0, 0);

        var cube = scene.CreateGameObject("Cube", root);
        cube.Transform.SetPosition(0, 0, -3);
        cube.AddComponent<PrimitiveRenderer>(r =>
        {
            r.Type = PrimitiveType.Cube;
            r.Parameters = new PrimitiveParams { Size = 1, R = 0.2f, G = 0.7f, B = 1.0f };
        });
        cube.AddComponent<NoOpScript>();

        var sphere = scene.CreateGameObject("Sphere", root);
        sphere.Transform.SetPosition(2, 0, -3);
        sphere.AddComponent<PrimitiveRenderer>(r =>
        {
            r.Type = PrimitiveType.Sphere;
            r.Parameters = new PrimitiveParams { Size = 0.7f, R = 1.0f, G = 0.3f, B = 0.3f };
        });
        sphere.AddComponent<NoOpScript>();

        // Loop.
        int pitch = Width * 4;
        byte[] pixels = new byte[Width * Height * 4];
        float cubeAngle = 0.0f;

        int frames = 0;
        const int maxFrames = 600;
        bool running = true;

        while (running && frames < maxFrames)
        {
            while (SDL_PollEvent(out var ev) != 0)
            {
                if (ev.type == SDL_QUIT)
                    running = false;
                if (ev.type == SDL_KEYDOWN)
                    running = false;
            }
            
            runtime.Clear(0, 0, 0);

            float dt = runtime.Tick();

            cubeAngle += dt * 90.0f;
            if (cubeAngle >= 360.0f) cubeAngle -= 360.0f;
            cube.Transform.SetRotation(Quaternion.FromEulerDegrees(cubeAngle, cubeAngle * 0.5f, 0.0f));

            runtime.DrawText($"Frame: {frames}", 12f, 12f, 2.5f, 0.9f, 0.95f, 1f);
            runtime.DrawText($"Cubo rotativo (Offscreen)", 12f, 42f, 3f, 0.35f, 0.8f, 1f);
            runtime.DrawText($"Backend: {CoreBindings.GetBackendName(backend)}", 12f, 82f, 3f, 0.35f, 0.8f, 1f);

            var frame = runtime.RenderOffscreen(scene, Width, Height);
            Buffer.BlockCopy(frame, 0, pixels, 0, frame.Length);

            // Copia pixels para a superfície da janela via SDL_LockSurface.
            if (SDL_LockSurface(windowSurface) == 0)
            {
                var surf = Marshal.PtrToStructure<SDL_Surface>(windowSurface);
                Marshal.Copy(pixels, 0, surf.pixels, pixels.Length);
                SDL_UnlockSurface(windowSurface);
                SDL_UpdateWindowSurface(window);
            }

            frames++;
            if (frames % 60 == 0)
                Console.Error.WriteLine($"Frame {frames}, renderables={scene.GetRenderableCount()}");
            SDL_Delay(1);
        }

        Console.Error.WriteLine($"Loop finalizado após {frames} frames.");
        Console.Error.Flush();

        SDL_DestroyWindow(window);
        SDL_Quit();

        Console.Error.WriteLine("Encerrado.");
        Console.Error.Flush();
        return 0;
    }

    sealed class NoOpScript : ScriptBehaviour
    {
    }
}
