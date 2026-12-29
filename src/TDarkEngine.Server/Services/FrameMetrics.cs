using System;
using System.Collections.Generic;

namespace TDarkEngine.Server.Services;

/// <summary>Métricas de streaming de frame do CoreRuntimeService.</summary>
public sealed class FrameMetrics
{
    public long FramesProduced { get; private set; }
    public long FramesCaptured { get; private set; }
    public long FramesSent { get; private set; }
    public long DirtyBlocksSent { get; private set; }
    public long BytesSent { get; private set; }
    public long BytesSentLastSecond { get; private set; }
    public long Exceptions { get; private set; }
    public long Disconnections { get; private set; }

    public double FpsProduced { get; private set; }
    public double FpsSent { get; private set; }
    public double AvgCaptureMs { get; private set; }
    public double AvgSendMs { get; private set; }
    public double AvgDirtyRatio { get; private set; }

    private readonly List<double> _captureMs = new();
    private readonly List<double> _sendMs = new();
    private readonly List<double> _dirtyRatios = new();
    private DateTime _lastFpsUpdate = DateTime.UtcNow;
    private long _framesProducedAtLastFps;
    private long _framesSentAtLastFps;
    private long _bytesSentAtLastFps;

    public void RecordFrameProduced()
    {
        FramesProduced++;
        UpdateFps();
    }

    public void RecordFrameCaptured(double elapsedMs)
    {
        FramesCaptured++;
        _captureMs.Add(elapsedMs);
        if (_captureMs.Count > 120) _captureMs.RemoveAt(0);
        AvgCaptureMs = _captureMs.Count > 0 ? _captureMs.Average() : 0;
    }

    public void RecordFrameSent(int blockCount, long bytes)
    {
        FramesSent++;
        DirtyBlocksSent += blockCount;
        BytesSent += bytes;
        UpdateFps();
    }

    public void RecordSendMs(double elapsedMs)
    {
        _sendMs.Add(elapsedMs);
        if (_sendMs.Count > 120) _sendMs.RemoveAt(0);
        AvgSendMs = _sendMs.Count > 0 ? _sendMs.Average() : 0;
    }

    public void RecordDirtyRatio(double ratio)
    {
        _dirtyRatios.Add(ratio);
        if (_dirtyRatios.Count > 120) _dirtyRatios.RemoveAt(0);
        AvgDirtyRatio = _dirtyRatios.Count > 0 ? _dirtyRatios.Average() : 0;
    }

    public void RecordException()
    {
        Exceptions++;
    }

    public void RecordDisconnection()
    {
        Disconnections++;
    }

    public void ResetSecondCounters()
    {
        BytesSentLastSecond = BytesSent - _bytesSentAtLastFps;
        _bytesSentAtLastFps = BytesSent;
    }

    private void UpdateFps()
    {
        var now = DateTime.UtcNow;
        var elapsed = (now - _lastFpsUpdate).TotalSeconds;
        if (elapsed >= 1.0)
        {
            FpsProduced = (FramesProduced - _framesProducedAtLastFps) / elapsed;
            FpsSent = (FramesSent - _framesSentAtLastFps) / elapsed;
            _framesProducedAtLastFps = FramesProduced;
            _framesSentAtLastFps = FramesSent;
            _lastFpsUpdate = now;
            ResetSecondCounters();
        }
    }

    public string GetSummary()
    {
        return $"FPS produced={FpsProduced:F1} FPS sent={FpsSent:F1} " +
               $"frames={FramesProduced}/{FramesSent} blocks={DirtyBlocksSent} " +
               $"bytes={BytesSent} ({BytesSentLastSecond}/s) " +
               $"capture={AvgCaptureMs:F2}ms send={AvgSendMs:F2}ms " +
               $"dirty={AvgDirtyRatio:P1} exceptions={Exceptions} disc={Disconnections}";
    }
}
