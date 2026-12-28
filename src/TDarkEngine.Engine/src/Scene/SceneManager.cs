namespace TDarkEngine.Engine;

/// <summary>Mantém a cena ativa e aplica trocas somente no início do quadro.</summary>
public sealed class SceneManager
{
    private Scene? _activeScene;
    private Scene? _pendingScene;
    private bool _hasPendingScene;

    public Scene? ActiveScene => _activeScene;

    public void SetActive(Scene? scene)
    {
        _pendingScene = scene;
        _hasPendingScene = true;
    }

    public void BeginFrame()
    {
        if (!_hasPendingScene) return;
        _activeScene = _pendingScene;
        _pendingScene = null;
        _hasPendingScene = false;
    }

    /// <summary>Avança o relógio do runtime ativo e atualiza os scripts da cena.</summary>
    public float Update()
    {
        if (_activeScene is null) return 0.0f;
        float deltaTime = _activeScene.Runtime.Tick();
        _activeScene.Update(deltaTime);
        return deltaTime;
    }

    public void Update(float deltaTime)
    {
        _activeScene?.Update(deltaTime);
    }

    public void Render()
    {
        _activeScene?.Render();
    }
}
