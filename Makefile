# Makefile raiz: orquestra a compilação de todos os projetos do TDarkEngine.
# O Core é C++; os demais projetos em src/ são C# (.NET).

DOTNET ?= dotnet
ARGS ?=
UTILITIES_PROJECT := src/TDarkEngine.Utilities/TDarkEngine.Utilities.csproj
ENGINE_PROJECT := src/TDarkEngine.Engine/TDarkEngine.Engine.csproj
ENGINE_EXAMPLE_PROJECT := src/TDarkEngine.Engine/examples/TDarkEngine.Engine.Example/TDarkEngine.Engine.Example.csproj
GAMEEDITOR_PROJECT := src/TDarkEngine.GameEditor/TDarkEngine.GameEditor.csproj
SERVER_PROJECT := src/TDarkEngine.Server/TDarkEngine.Server.csproj
SDL_OFFSCREEN_EXAMPLE_PROJECT := src/TDarkEngine.Engine/examples/TDarkEngine.Engine.ExampleSdlOffscreen/TDarkEngine.Engine.ExampleSdlOffscreen.csproj
WEB_PROJECT := src/TDarkEngine.Web

TEST_PROJECT := src/TDarkEngine.Tests/TDarkEngine.Tests.csproj

.PHONY: all core utilities engine server web example run unit-test clean

all: utilities engine server web test

test:
	$(DOTNET) test $(TEST_PROJECT)

core:
	$(MAKE) -C src/TDarkEngine.Core

utilities:
	$(DOTNET) build $(UTILITIES_PROJECT)

# O projeto Engine também dispara o build do Core por conta própria (ver csproj).
engine:
	$(DOTNET) build $(ENGINE_PROJECT)

server:
	$(DOTNET) build $(SERVER_PROJECT)

web:
	cd $(WEB_PROJECT) && npm install && npm run build

run-web:
	cd $(WEB_PROJECT) && npm run dev

run-server: server web
	$(DOTNET) run --project $(SERVER_PROJECT) --no-build

# Compila o exemplo C# que consome o Core via P/Invoke pelo Engine.
example:
	$(DOTNET) build $(ENGINE_EXAMPLE_PROJECT)

editor:
	$(DOTNET) build $(GAMEEDITOR_PROJECT)

run-editor: editor
	$(DOTNET) run --project $(GAMEEDITOR_PROJECT) --no-build

# Executa o exemplo do Core (ex.: make run ARGS=OpenGL).
run-example: example
	$(DOTNET) run --project $(ENGINE_EXAMPLE_PROJECT) --no-build -- $(ARGS)

# Executa o exemplo de offscreen renderizado numa janela SDL via C#/P/Invoke.
sdl-offscreen: example
	$(DOTNET) build $(SDL_OFFSCREEN_EXAMPLE_PROJECT)

run-sdl-offscreen: sdl-offscreen
	$(DOTNET) run --project $(SDL_OFFSCREEN_EXAMPLE_PROJECT) --no-build

# Executa os testes nativos de matemática, Transform e cena.
unit-test: core
	$(MAKE) -C src/TDarkEngine.Core unit-test

clean:
	$(MAKE) -C src/TDarkEngine.Core clean
	rm -rf src/TDarkEngine.Utilities/bin src/TDarkEngine.Utilities/obj
	rm -rf src/TDarkEngine.Engine/bin src/TDarkEngine.Engine/obj
	rm -rf src/TDarkEngine.Engine/examples/TDarkEngine.Engine.Example/bin
	rm -rf src/TDarkEngine.Engine/examples/TDarkEngine.Engine.Example/obj
	rm -rf src/TDarkEngine.GameEditor/bin src/TDarkEngine.GameEditor/obj
	rm -rf src/TDarkEngine.Server/bin src/TDarkEngine.Server/obj
	rm -rf src/TDarkEngine.Web/dist
	rm -rf src/TDarkEngine.Tests/bin src/TDarkEngine.Tests/obj
