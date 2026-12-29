# Plano: TDarkEngine.GameEditor — Uno 7, offscreen, TOON, assets e 3D

## Objetivo

Construir o Editor em **Uno Platform 7**, com as três telas solicitadas (splash, projetos recentes/criar e editor), viewport **offscreen**, serialização **`.toon`** (não JSON para dados TDarkEngine), projeto de jogo criado pelo Editor em modo headless fora de `src/`, asset manager com SHA-256 e otimização de high-poly, logs do Core no Editor, Undo/Redo, classe global `GameState` somente leitura e, em partes seguintes, 3D, áudio, física, animação e hot-reload de `.cs`.

Projetos de jogo não usam prefixo `TDarkEngine.` (esse prefixo fica nos projetos de `src/`), todos os arquivos/pastas de conteúdo criados usam PascalCase, e o projeto gerado referencia o Engine como projeto/pacote, sem copiar código. Lacunas de Core são prioridade; o sketch do Editor pode avançar em paralelo.

O plano está dividido em partes **P0–P6**, agora materializadas em `SPECS/` seguindo o modelo existente e implementadas por partes. A primeira entrega cobre P0–P4: plataforma/viewport, fundação, projetos/.toon/asset manager, UI/edição e runtime offscreen. P5 é 3D; P6 é áudio/física/animação/hot-reload/polimento.

## Contexto verificado

- `TDarkEngine.Core` é C++: cena, primitivos, timers, backends e runtime. Cria janela SDL própria e usa câmera fixa no OpenGL; não há API de câmera, picking, input, luz, som, mesh/texture/material/shader, serialização nem log capturável.
- `TDarkEngine.Engine` tem bindings P/Invoke, `CoreRuntime`, `Scene`, `GameObject`, componentes TOON e prefabs em memória. Não há serialização de cena, carregamento de scripts, asset manager nem logging.
- `TDarkEngine.GameEditor` existe só com `src/` vazio.
- `TDarkEngine.Engine.csproj` compila o Core e copia a biblioteca nativa; o Engine constrói o Core antes. O GameEditor deve seguir esse padrão.
- Restrições do `AGENTS.md`: código em `src/`; `make` na raiz é o build autorizado; jogo in-process, nunca processo filho, com ciclo de vida no Editor; Core autoritativo para matemática/cena; não alterar estrutura/compilação sem atualizar o Makefile; não editar roadmaps/SPECs sem pedido.
- Ambiente: Linux Arch, .NET SDK 11/runtime 10; projetos atuais em `net10.0`. Alvo: Windows/Linux/macOS. Windows/WSL com projeto no WSL é posterior.
- TOON é a especificação **Token-Oriented Object Notation v4.4** (`.toon`, `text/toon`, MIT), formato texto para o modelo JSON. Existem implementações .NET oficiais/comunidade; é necessário validar conformidade antes de escolher a biblioteca.

## Decisões

### 1. Framework: Uno 7, com fallback restrito a Avalonia MVVM

Primário: **Uno Platform 7.0.x** (`Uno.Sdk` single-project, somente formato suportado), target `net10.0-desktop`, renderer Skia, .NET 10 LTS. Use o head desktop em todos os SOs, não o Windows App SDK/WinUI, para manter Skia/`SKCanvasElement` consistente. Linux X11; macOS via `net10.0-desktop`; Windows Win32. Vulkan é default em Linux/Windows, com fallback OpenGL/software; macOS usa Metal. Hot Reload do Uno serve para XAML/C# do Editor, não para scripts do jogo.

Fallback: **Avalonia MVVM 12.2.x** (`net10.0`) somente se o spike P0 concluir que o Uno não consegue hospedar o projeto (UI + viewport offscreen + runtime in-process + requisitos centrais). Não construir ambos em paralelo.

### 2. Viewport: offscreen obrigatório

O Core deve renderizar offscreen para uma textura/framebuffer; o Editor compõe essa textura no Uno. Sem janela nativa filha e sem processo separado.

Spike P0 com opções: Core OpenGL/SDL offscreen -> textura; apresentação via `SKCanvasElement`/`SKImage`/import GPU, com preferença por zero-copy; fallback de readback CPU apenas com limite de desempenho documentado. Testar 60 FPS no alvo, input mouse/teclado, resize/foco, troca de backend e ciclo de vida. Se o Uno não apresentar offscreen com desempenho aceitável, acionar o fallback Avalonia MVVM com interop GL offscreen; registrar a limitação.

A aba “Jogo” é o viewport offscreen em execução; a aba “Cena” é edição, com gizmos/câmera quando P5 disponibilizar. Input do viewport é tratado pelo Editor e repassado ao Core/picking.

### 3. Serialização `.toon`

- `.toon` = TOON v4.4 para manifesto do projeto, cenas, metadados de componentes/objetos e metadados de assets. Binários (PNG, modelos, etc.) permanecem em formato nativo, com hash/referência no `.toon`.
- Adotar schema TDarkEngine versionado: versão, IDs estáveis, pai/ativo, transform, componentes e tipos, `PrimitiveRenderer`/parâmetros, referências de script/assembly e assets com SHA-256. TOON é JSON-shaped; usar DTOs/schema e validação estrita.
- Codificação canônica: UTF-8, LF, indentação fixa, delimitador padrão, validação de tamanho/indentação/duplicatas; testes de conformidade e round-trip.
- Não gravar dados TDarkEngine em JSON. Se uma biblioteca usara JSON internamente, converter na fronteira; storage é `.toon`.
- Não há projetos `.json` legados; se aparecer, criar importador único explícito.
- Confirmado: usar TOON v4.4 oficial (Token-Oriented Object Notation) com schema TDarkEngine e SHA-256; não existe formato `.toon` interno a preservar.

### 4. Projetos, localização, nomenclatura e referência ao Engine

- Projetos de jogo **não** usam prefixo `TDarkEngine.`. Esse prefixo fica restrito aos projetos de `src/` (`TDarkEngine.Core`, `TDarkEngine.Engine`, `TDarkEngine.Utilities`, `TDarkEngine.GameEditor`). O nome da pasta/assembly/namespace do projeto de jogo é escolhido pelo usuário, em PascalCase, sem esse prefixo.
- Todos os arquivos e pastas de conteúdo/fonte criados no novo projeto começam com letra maiúscula e seguem convenção .NET (PascalCase), inclusive arquivos não-C#: `Source/`, `Scenes/`, `Scripts/`, `Art/`, `Main.toon`, `TerrainGrid.png`, `MyGame.csproj`. Exceções: artefatos de build (`bin`, `obj`, DLL/EXE gerados) e metadados ocultos de ferramentas (`.gitignore`, `.editorconfig`, `global.json`), que não são conteúdo do jogo; `Directory.Build.props`/arquivos de projeto usam PascalCase quando criados. Nomes sem maiúscula/inválidos são normalizados ou falham com erro claro.
- Namespace raiz = nome da pasta/projeto (sem `TDarkEngine.`); subnamespaces como `Nome.Scripts`. Validar na criação e ao abrir; projetos de `src/` mantêm o prefixo.
- Localização: headless/repo `examples/<Nome>/`; nunca `src/`. Headless com `--output` sob `examples/`; UI cria sob `examples/` por padrão e recusa `src/`; caminho externo só com override explícito do usuário. `src/.../examples` são amostras de código do Engine, não projetos de jogo gerados.
- Referência ao Engine: o projeto gerado referencia `TDarkEngine.Engine` como pacote (`PackageReference`) para distribuição; `ProjectReference` só como fallback local explícito antes do pack, nunca copiando código/fonte. O Engine permanece em `src/` e é buildado antes.
- Manifesto `.toon` fora de `Source/`: nome, versão, backend, pasta de origem, cena inicial, assembly/scripts e metadados. `Source/` é a raiz do explorador; nunca expor `src/` do repositório.

### 5. Asset Manager

No Engine (ou novo projeto `TDarkEngine.Assets` se o Engine ficar grande; decidir em P1), com pipeline de import/escaneamento:

- SHA-256 do arquivo, tamanho, tipo, caminho original e metadados; validar em import/abertura/carga/alteração; divergência gera erro/repair, não silêncio.
- `.hash`/manifesto `.toon` com hash; cache content-addressed; preservar originals e assets otimizados; reportar custo/estatísticas.
- Formatos de import e otimização definidos em spike: glTF/GLB, OBJ e outros conforme necessário; high-poly com LOD/decimação, compressão/downsampling de textura quando aplicável; determinismo e integração com o manifesto.
- Otimização não pode descartar o original; hash do original e do asset otimizado são distintos e registrados.
- Terrain/plane: asset PNG de checkerboard cinza/branco com quadrados de 1m, gerado como asset separado e hash-validado; usado pelo primitive terrain/plane em P5.

### 6. Logging

Logger gerenciado no Engine (nível, categoria, timestamp, sink console/arquivo/UI e overlay opcional); o jogo e o Editor compartilham. Core deve expor log via callback C++ (ou captura mínima de stderr) e o Editor subscreve, classificando como `Core`; não depender de `std::cerr` visível. Console do Editor é console de logs, não shell. Logs por frame são proibidos; FPS/perf em intervalos.

### 7. Undo/Redo

Padrão comando/transação por cena/edit mode: transform, propriedades, adicionar/remover componente, hierarquia/rename, operações de arquivo quando aplicável. Agrupar drags/arrastos. Undo/Redo por cena e por modo de edição; durante play, desabilitado/limitado; stop restaura snapshot e mantém histórico coerente; troca de backend preserva histórico quando a cena é preservada. Redo também; sem perda silenciosa.

### 8. Runtime, play/pause/stop e cenas

- `GameRuntimeHost` in-process com thread de loop, `CoreRuntime`/`SceneManager`/`Scene`, delta time, FPS e eventos. Play inicia, Pause congela, Stop restaura snapshot de edição e volta para a aba Cena; alterações durante execução são descartadas com log.
- Troca de backend recria runtime/cena preservando projeto/cena/histórico quando possível, sem reiniciar o app; falha mantém o anterior e registra erro.
- Troca de cena no jogo: carregar/descarregar cenas, referências/ativos e estado; transições podem ser fase posterior. Editor tem cena atual/tabs.
- Hot-reload de `.cs` é fase posterior e customizado: watcher, compilação, AssemblyLoadContext coletável, troca de scripts, preservação de cena/estado, fallback para última versão boa e logs. O Hot Reload do Uno não substitui esse pipeline.

### 9. 3D, áudio, física e animação (fases seguintes)

P5: Camera, Input (Keyboard/Mouse/Axis), Mesh, Texture, Material, Shader, Shader Caching, Lighting e primitive terrain/plane com checkerboard 1m; manipulação 3D e picking. P6: Sound Listener/Source, física, animação, hot-reload `.cs`, Undo/Redo completo e polimento. Escopo/engenho de física e animação deve ser definido nas specs; não assumir engine específico.

### 10. GameState global

- Classe estática/global `GameState` no Engine, acessível a scripts, jogo e Editor, somente leitura para consumidores. Propriedades mínimas: `DeltaTime` (segundos), `FPS` (média móvel), `ElapsedTime`, `FrameCount`, `IsPlaying`, `Backend` e `SceneName`; o conjunto pode crescer.
- Atualizada pelo runtime host uma vez por frame, com leitura thread-safe (snapshot/imutável/Volatile) e sem setters públicos. Não substitui cena/simulação nem expõe estado mutável compartilhado.

## Lacunas de Core (prioridade)

O usuário definiu que tudo que falta no Core é prioridade; o sketch do Editor pode avançar em paralelo, mas não reduz essa prioridade.

| Lacuna | Por quê | Parte |
|---|---|---|
| Render offscreen com textura/framebuffer e ciclo de vida sem janela | viewport obrigatório | P0/P1 |
| Câmera, picking e input (Keyboard/Mouse/Axis) base | manipulação e 3D | P0/P1 base; P5 completo |
| Callback de log do Core | logs do Core no Editor | P0/P1 |
| Mesh, Texture, Material, Shader e shader caching | 3D e assets | P5 |
| Lighting | 3D | P5 |
| Terrain/plane com checkerboard 1m e asset gerado | P5, com hash no Asset Manager | P2/P5 |
| Sound Listener/Source | áudio | P6 |
| Física e animação | gameplay | P6 |
| Carregamento de scripts e hot-reload `.cs` | runtime/editor | P2/P6 |
| Carregamento/troca de cenas | runtime | P1/P4 |

Asset Manager é Engine (ou projeto separado), mas faz parte dessa prioridade por ser dependência de assets/3D.

## Partes

| Parte | Entrega | SPECS previsto |
|---|---|---|
| P0 | Gate Uno/Avalonia, lacunas de Core, spike offscreen, camera/picking/input base, codec TOON, ponte de log Core | `SPECS/003-GAMEEDITOR-PLATFORM-VIEWPORT-TOON.md` |
| P1 | Core offscreen/camera/picking/input base, build Uno, shell, logging, codec TOON, modelo de projeto | `SPECS/004-GAMEEDITOR-FOUNDATION.md` |
| P2 | Projetos headless/sem prefixo/PascalCase/referência ao Engine, cenas `.toon`, asset manager SHA-256/otimização | `SPECS/005-GAMEEDITOR-PROJECTS-ASSETS.md` |
| P3 | UI das três telas, árvore/inspetor/explorer/console, Undo/Redo básico, GameState | `SPECS/006-GAMEEDITOR-UI.md` |
| P4 | Runtime in-process, play/pause/stop, offscreen, troca de backend/cena, GameState | `SPECS/007-GAMEEDITOR-RUNTIME-VIEWPORT.md` |
| P5 | 3D Core/Engine: camera, input, mesh/texture/material/shader, lighting, terrain checkerboard | `SPECS/008-GAMEEDITOR-3D.md` |
| P6 | Áudio, física, animação, hot-reload `.cs`, Undo/Redo completo, polimento | `SPECS/009-GAMEEDITOR-AUDIO-PHYSICS-ANIMATION-HOTLOAD.md` |

### P0 — Gate, lacunas de Core e spikes

- Inventariar e priorizar todas as lacunas de Core; definir ordem mínima para offscreen/camera/picking/input e log. O sketch do Editor pode correr em paralelo, sem bloquear ou rebaixar o Core.
- App Uno 7 desktop Skia em Linux (e Windows se possível); validar `Uno.Sdk`, `net10.0-desktop`, build Core/Engine e nativo.
- Spike offscreen: Core renderiza para textura; Uno exibe; medir FPS, CPU/GPU, readback, input, resize, troca de backend. Critério: viável sem janela nativa e sem processo filho; se não, fallback Avalonia MVVM.
- Spike base de camera/picking/input (mínimo) e ponte de log Core: callback C++ -> logger gerenciado; testar falha de backend/inicialização.
- Spike codec TOON .NET: conformidade v4.4, round-trip, performance/licença; schema mínimo de cena/manifesto.
- Saída: decisão registrada (Uno ou Avalonia), abordagem offscreen, ordem de lacunas de Core, biblioteca TOON, contrato de log. Se o gate falhar, parar antes de construir UI.

### P1 — Fundação, Core mínimo, build e shell

- Entregar as lacunas de Core necessárias ao offscreen e ao esboço: render offscreen/textura, camera/picking/input base, callback de log; manter retrocompatibilidade e testes.
- Projeto Uno (`Uno.Sdk`, `net10.0-desktop`, Skia), referência a Engine, build/copy do Core/nativo, alvos `editor`/`run-editor`/`clean` no Makefile; manter alvos existentes.
- Navegação splash → recentes → editor; tema escuro; ciclo de vida; sem lógica de jogo completa ainda.
- Logger no Engine, sinks, ponte Core, console de logs (viewmodel) e integração básica.
- Codec TOON + schema/DTO mínimo; testes de conformidade/round-trip.
- Aceite: build Linux; splash→recentes; log Core aparece; `.toon` round-trip; offscreen/camera/input base; `make unit-test` não regride.

### P2 — Projetos, `.toon` e asset manager

- `ProjectCreator` headless/UI: sem prefixo `TDarkEngine.` para o projeto de jogo, pasta/namespace/assembly PascalCase, todos os arquivos/pastas de conteúdo com maiúscula, `examples/`/recusa `src/`, referência ao Engine por `PackageReference` (com `ProjectReference` apenas fallback local explícito), sem cópia de código, manifesto `.toon`, `Source/`, cena demo.
- Recentes persistentes, abrir/criar, validação de projeto/cena/nomenclatura/prefixo de `src/`, estado sujo/confirmacao.
- Serializer/deserializer `.toon` de cena com IDs estáveis, componentes conhecidos e script ausente; sem JSON.
- Asset Manager: scan/import, SHA-256, validação, cache, manifesto; spike de formatos/otimização; high-poly LOD/decimação/compressão; originals preservados; report.
- Aceite: criar headless em `examples/` sem prefixo, com PascalCase e referência ao Engine; abrir/salvar `.toon`; hash inválido detectado; otimizar high-poly; explorer só `Source`.

### P3 — Editor UI e edição

- Splash, recentes e editor com barra superior (Play/Pause/Stop, FPS, backend), árvore à esquerda, abas Cena/Jogo, inspetor à direita, abas Arquivos/Console embaixo.
- Árvore, inspetor (nome/Transform/componentes), editores de propriedade, criar/renomear/excluir/adicionar componente, explorer em grid só `Source`, console com filtros.
- Undo/Redo básico para transform/propriedade/componente/hierarquia; comandos/agregação; estados de play/stop.
- `GameState` global somente leitura (DeltaTime, FPS, ElapsedTime, FrameCount, IsPlaying, Backend, SceneName), atualizada pelo runtime e acessível a scripts/Editor.
- Viewport de edição com câmera fixa/primitivos (P4 integra offscreen; P5 evolui 3D).
- Aceite: três telas; editar/undo/redo; explorer só Source; logs/Core logs; GameState legível e atualizado; layout responsivo.

### P4 — Runtime, GameState e viewport offscreen

- `GameRuntimeHost` in-process, loop, FPS, `GameState` (DeltaTime/FPS/outros dados read-only), play/pause/stop, snapshot/restauração, troca de backend recriando runtime sem reiniciar app, troca de cena básica.
- Integração offscreen com o spike P0 e as lacunas de Core; input/resize/foco; aba Jogo/Cena; demo com script/execução.
- Aceite: play/pause/stop restaura; FPS/DeltaTime em `GameState`; troca de backend preserva cena/falha com mensagem; troca de cena; um processo Editor; offscreen sem janela nativa; sem ESC que feche o app indevidamente.

### P5 — 3D (Core/Engine, prioridade)

- Lacunas de Core/Engine: Camera (view/proj, orbit/pan/zoom), picking, Input Keyboard/Mouse/Axis, Mesh/Texture/Material/Shader/Shader Caching, Lighting, terrain/plane com checkerboard 1m (PNG separado, cinza/branco, hash).
- Integração com assets/otimização, manipulação 3D e gizmos; performance.
- Aceite: importar/usar mesh/textura/material/shader; camera/orbit; luzes; terrain checkerboard; manipular/rotacionar/escalar 3D; cache de shader.

### P6 — Áudio, física, animação, hot-reload e polimento (Core/Engine, prioridade)

- Sound Listener/Source (3D/2D conforme spec), física, animação (escopo a definir), hot-reload `.cs` customizado, Undo/Redo completo, hot reload de scripts com fallback/erros.
- Builds Windows/Linux/macOS, publicação/empacotamento e integração WSL posterior como fases de hardening.
- Aceite: áudio; física; animação; hot-reload `.cs` aplica/troca script com fallback; undo/redo completo; builds multi-plataforma.

## Arquitetura

- `TDarkEngine.GameEditor` (Uno): views/viewmodels/services; splash/recentes/editor; viewport offscreen; explorer/console; undo/redo; projetos/.toon/asset manager (ou dependências em Engine/Assets).
- `TDarkEngine.Engine`: runtime, cena, componentes, logging, asset manager (ou projeto separado), sem duplicar matemática.
- `TDarkEngine.Core`: bindings nativos, cena, rendering offscreen, log callback; adições mínimas e retrocompatíveis.
- `GameRuntimeHost`: ciclo de vida in-process, loop, FPS, `GameState`, play/pause/stop, backend/cena.
- `GameState`: estática/somente leitura no Engine, atualizada uma vez por frame, acessível a scripts/Editor.
- `ProjectCreator`/`RecentProjectsService`/`SceneSerializer`/`AssetManager`: serviços do Editor/Engine; sem prefixo para jogos, PascalCase, `examples/`/recusa `src/`, referência ao Engine, `.toon`/hash.
- `CoreGapBacklog`/`CoreWork`: ordem de prioridade das lacunas de Core (offscreen, camera/picking/input, log, 3D, áudio/física/animação).
- `IGameViewport`: isola offscreen/Core/Uno; permite fallback Avalonia sem contaminar UI.
- `UndoRedo`/`Command`: serviço central de edição.
- `Log` + bridge Core: logger gerenciado e eventos para Editor/jogo.

## Riscos

- **Uno offscreen:** interop/textura/performance com Vulkan/Metal/OpenGL; se falhar, fallback Avalonia MVVM. P0 é gate, não trabalho paralelo.
- **TOON:** maturidade/licença/conformidade da implementação .NET; schema e hash; não confundir com JSON.
- **Asset optimization:** formatos, ferramentas, determinismo e integração com hash; high-poly pode ser caro.
- **Core:** lacunas são prioridade; faltam câmera/picking/input/luz/mesh/textura/material/shader/som/física/animação e log/offscreen. P5/P6 exigem adições ao Core/Engine, sem bloquear o sketch do Editor.
- **Hot-reload .cs:** compilação/ALC/estado/fallback; não confundir com Hot Reload do Uno.
- **Projeto/localização/nomenclatura:** garantir `examples/`, recusa de `src/`, ausência de prefixo `TDarkEngine.` em jogos, PascalCase em todo conteúdo e referência ao Engine sem cópia; WSL posterior.
- **GameState:** leitura thread-safe, atualização por frame e ausência de setters públicos; scripts/Editor não podem mutar estado.
- **Logs nativos:** mudança no Core; thread-safety e fallback para stderr.
- **Undo/Redo:** escopo e interação com play/stop/backend/troca de cena; definir transação/perda.

## Fora de escopo imediato

Implementar tudo de uma vez não é o caminho: P5/P6 vêm depois de P0–P4, mas lacunas de Core permanecem prioridade e o sketch do Editor pode andar em paralelo. Physics/animation engines, shader authoring, exportação/empacotamento e integração WSL são fases futuras, salvo pedido.

## Validação

- `make editor`, `make run-editor`, modo headless de criação; `make unit-test`.
- Gate P0: inventário/prioridade de Core, offscreen no Uno (ou fallback Avalonia), camera/picking/input base, FPS/input/resize, TOON conformance, Core log.
- Projeto: sem prefixo `TDarkEngine.` em jogos, PascalCase em todo conteúdo, `examples/`/recusa `src/`, referência ao Engine sem cópia, round-trip `.toon`, hash/otimização; confirmar que `src/` mantém o prefixo.
- UI: três telas, edição/undo/redo, explorer/console, GameState somente leitura/atualizado, layout/DPI.
- Runtime: play/pause/stop, backend, troca de cena, offscreen, `GameState`, sem processo filho/app não reiniciado.
- P5/P6: 3D, áudio, física, animação, hot-reload, builds multi-plataforma.
