# 🗺️ ROADMAP: Desenvolvimento da Engine TDarkEngine

## 🎯 Objetivo
Este documento rastreia o progresso do desenvolvimento da Engine.

## ✅ Status Atual (Fase de Arquitetura)
*   **Concluído:** Definição da arquitetura de projetos (`src/TDarkEngine.Core` para código C++, demais projetos em `src/` para código C#, `docs/` para documentação).
*   **Concluído:** Definição da separação de responsabilidades entre o Core (C++) e o Editor (C#).
*   **Concluído:** Estabelecimento do `Makefile` como o orquestrador de build.
*   **Concluído:** Definição de SDL2 como backend padrão para interface do Editor (decisão em SPECS).

## ➡️ Próxima Fase (Foco: Base de Dados e Math)
**Meta:** Criar a fundação matemática e o objeto central.

1.  **Implementação Math System:** Definir e implementar `Vector3` e `Quaternion` em C#.
2.  **GameObject Base:** Criar a classe base `GameObject` e o atributo `[Component]`.
3.  **Component Registry (Cache TOON):** Implementar o cache inicial de componentes e o mecanismo de invalidação baseado em eventos de script.

## 🚧 Fase 2 (Foco: Assets e Transform)
**Meta:** Habilitar a manipulação de dados e a persistência de ativos.

1.  **Asset Manager:** Implementar o hashing SHA-256 e a validação de arquivos `.hash`.
2.  **Transform Component:** Anexar o componente `Transform` padrão (Posição, Rotação, Escala).
3.  **Editor UX:** Adicionar a exibição dual de unidades no Editor.

## 🌟 Fase 3 (Foco: Renderização e Interação)
**Meta:** Conectar o motor ao hardware gráfico e ao editor de design.

1.  **IRenderBackend:** Criar a interface e as implementações *mock* de Vulkan/DX.
2.  **Editor Tooling:** Implementar a lógica de manipulação de transform (Move/Rotate/Scale) na GUI do Editor usando SDL2.
3.  **Scene Generation:** Implementar a geração de cena inicial com o `TerrainComponent`.

## ⚙️ Próximos Passos
Aguardando instrução para iniciar o desenvolvimento do módulo **Math System** (Primeiro item da Próxima Fase).

## 📝 Decisões de Arquitetura

### Backend Gráfico
- **Decisão:** SDL2 como backend padrão para interface do Editor
- **Justificativa:** Abstração limpa, suporte multiplataforma, fácil integração com P/Invoke no C#
- **Alternativas consideradas:** GLFW (menos recursos), OpenGL puro (complexidade desnecessária)
