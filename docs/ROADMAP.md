# 🗺️ ROADMAP: Desenvolvimento da Engine TDarkEngine

## 🎯 Objetivo
Este documento rastreia o progresso do desenvolvimento da engine e orienta as próximas implementações.

## ✅ Status Atual

### Fase 1 — Math & GameObject Foundation: concluída

- **Math System:** `Vector2`, `Vector3`, `Quaternion`, `Matrix4x4` e `Transform` implementados em C++ (`TDarkEngine.Core`), com convenção documentada (coordenadas right-handed, vetores-coluna, armazenamento coluna-major e `Transform = T * R * S`). O projeto C# (`TDarkEngine.Engine`) expõe espelhos blittable; operações, rotações e Slerp chamam o Core nativo. `Matrix4x4` gerenciado é um espelho de dados, sem duplicar algoritmos.
- **Native Scene:** grafo de objetos com pai/filhos, transform local/mundo, propagação de dirty apenas para objetos afetados e descendentes, estado ativo na hierarquia, destruição de subárvore, rejeição de ciclos e render set incremental (somente objetos ativos, com renderer e script válido). Testes nativos cobrem composição de hierarquia e mudanças do render set.
- **GameObject Base:** `GameObject` possui `Transform` obrigatório, componentes gerenciados, `AddComponent<T>(Action<T>)`, consulta de componentes, pais/filhos, ativamento e destruição.
- **Component Registry (TOON Cache):** descritores imutáveis por tipo de componente, com factories, propriedades `[Component]` compiladas (get/set), geração e invalidação por eventos de script (`ScriptChangeEvents`) ou recarga de assembly. A descoberta explícita existe para o futuro editor; não há reflexão no loop de renderização.
- **Runtime:** timers nativos com `CoreTimer` descartável, atualização de scripts via `SceneManager` com `OnUpdate(float deltaTime)`, HUD `DrawText` com fonte bitmap e primitivos com transformação de modelo.

### Fase 2 — Assets & Transform: em andamento (Transform e Prefabs concluídos; Asset Manager pendente)

- **Transform Component:** concluído como `Transform` obrigatório do GameObject (posição, rotação e escala), com espelho gerenciado que repassa alterações ao Core e expõe `WorldMatrix`.
- **Prefabs:** concluído em memória (`Prefab` + `AddComponent<T>(Action<T>)`), instanciando objeto nativo e componentes gerenciados. Um prefab só é renderizado com `ScriptBehaviour` válido e ativo; sem script, permanece na cena mas não entra no render set. Não há formato de serialização de prefab (fora de escopo).
- **Asset Manager:** pendente. SHA-256 e validação de arquivos `.hash` ainda não implementados.
- **Editor UX — dual unit display:** pendente. Não existe o projeto `GameEditor` ainda.

### Fase 3 — Rendering & Interaction: em andamento (IRenderBackend concluído; tooling e scene generation pendentes)

- **IRenderBackend:** concluído. `IRenderBackend` é a única interface de renderização, com implementações Vulkan, OpenGL, DirectX e SDL e `BackendFactory` (seleção automática: Vulkan > SDL > OpenGL > DirectX; DirectX somente no Windows). Primitivos, texto HUD e apresentação estão abstraídos.
- **Editor Tooling:** pendente. Manipulação de transform (Move/Rotate/Scale) na GUI do Editor com SDL2 não existe ainda.
- **Scene Generation:** pendente. Não há `TerrainComponent` nem geração de cena inicial.

## 🚧 Próximos Passos

1. **Asset Manager:** implementar hashing SHA-256, validação de `.hash` e integração com o sistema de ativos.
2. **GameEditor:** iniciar o projeto de UI/editor e a manipulação de transform (Move/Rotate/Scale) na interface SDL2.
3. **Scene Generation:** implementar `TerrainComponent` e geração de cena inicial.
4. Consolidar testes automatizados do lado C#/Engine, se aplicável, mantendo os testes nativos atuais.

## 📝 Decisões de Arquitetura

### Backend Gráfico
- **Decisão:** SDL2 como backend padrão da interface do Editor; renderização abstraída em `IRenderBackend` com Vulkan, OpenGL, DirectX e SDL.
- **Justificativa:** abstração limpa, suporte multiplataforma e fácil integração com P/Invoke no C#.
- **Alternativas consideradas:** GLFW (menos recursos), OpenGL puro (complexidade desnecessária).

### Propriedade da Matemática
- **Decisão:** a matemática de runtime fica no C++ Core; o C# mantém espelhos blittable e delega operações, rotações e Slerp ao Core.
- **Justificativa:** evita duplicação de fórmulas e mantém uma única fonte de verdade para a matemática.
- **Alternativas consideradas:** implementar a matemática em C# (descartada por duplicação e divergência de comportamento).

### Build
- **Decisão:** o `Makefile` da raiz orquestra todos os projetos; o Engine constrói o Core antes e embute a biblioteca nativa na saída/publish.
- **Justificativa:** garante que a biblioteca nativa exigida por P/Invoke sempre exista antes do Engine.

### Prefabs e scripts
- **Decisão:** um prefab só é renderizado quando possui um `ScriptBehaviour` válido e habilitado.
- **Justificativa:** evita exibir objetos sem comportamento integrado e mantém a regra explícita de renderizabilidade.

### TOON Cache
- **Decisão:** descritores imutáveis com acesso compilado, invalidados por eventos de script ou recarga de assembly; descoberta explícita para o futuro editor.
- **Justificativa:** preserva desempenho no loop de renderização e permite reparo de componentes com script ausente.

## 🧪 Verificação
- `make unit-test` compila e executa os testes nativos de matemática, cena, timers e render set.
- `make engine` compila o Core e o Engine C#.
- `make run ARGS="--list-backends"` executa o exemplo e lista os backends disponíveis.
