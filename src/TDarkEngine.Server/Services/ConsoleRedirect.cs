using System.Text;

namespace TDarkEngine.Server.Services;

/// <summary>
/// Reduz o Console.Out/Console.Error para um callback, de forma que logs do .NET
/// e do Core C++ (via Logger.Initialize) sejam encaminhados aos clientes WebSocket.
/// </summary>
public sealed class ConsoleRedirect : TextWriter
{
    private readonly Action<string> _onWrite;
    private readonly StringBuilder _line = new();

    public ConsoleRedirect(Action<string> onWrite)
    {
        _onWrite = onWrite;
    }

    public override Encoding Encoding => Encoding.UTF8;

    public override void Write(char value)
    {
        if (value == '\n')
        {
            FlushLine();
        }
        else if (value != '\r')
        {
            _line.Append(value);
        }
    }

    public override void Write(char[] buffer, int index, int count)
    {
        for (var i = index; i < index + count; i++) Write(buffer[i]);
    }

    public override void Write(string? value)
    {
        if (value is null) return;
        foreach (var c in value) Write(c);
    }

    public override void WriteLine()
    {
        FlushLine();
    }

    public override void WriteLine(string? value)
    {
        Write(value);
        WriteLine();
    }

    public override void Flush()
    {
        FlushLine();
    }

    private void FlushLine()
    {
        var line = _line.ToString();
        _line.Clear();
        if (line.Length > 0) _onWrite(line);
    }
}
