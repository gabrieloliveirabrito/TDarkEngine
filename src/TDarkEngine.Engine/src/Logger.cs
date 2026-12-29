using System;
using System.Runtime.InteropServices;

namespace TDarkEngine.Engine;

public enum LogLevel { Trace, Debug, Info, Warning, Error }

public static class Logger
{
    public static void Initialize()
    {
        CoreNative.SetLogCallback((level, ptr) =>
        {
            var msg = Marshal.PtrToStringAnsi(ptr) ?? string.Empty;
            Console.WriteLine($"[Core][{(LogLevel)level}] {msg}");
        });
    }

    public static void Log(LogLevel level, string category, string message)
        => Console.WriteLine($"[{level}][{category}] {message}");
}
