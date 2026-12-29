namespace TDarkEngine.Engine;

/// <summary>Componente de script. Um prefab só é renderizado com um script carregado e ativo.</summary>
public abstract class ScriptBehaviour : Component
{
    public virtual bool IsLoaded => true;

    /// <summary>Último delta time recebido pelo script no laço do jogo.</summary>
    public float DeltaTime { get; private set; }

    protected virtual void OnUpdate(float deltaTime)
    {
    }

    internal void Update(float deltaTime)
    {
        DeltaTime = deltaTime;
        OnUpdate(deltaTime);
    }
}
