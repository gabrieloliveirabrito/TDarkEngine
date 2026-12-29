# Makefile raiz: orquestra a compilação de todos os projetos do TDarkEngine.
# O Core é C++; os demais projetos em src/ são C# (.NET).

DOTNET ?= dotnet
ARGS ?=
UTILITIES_PROJECT := src/TDarkEngine.Utilities/TDarkEngine.Utilities.csproj
ENGINE_PROJECT := src/TDarkEngine.Engine/TDarkEngine.Engine.csproj
ENGINE_EXAMPLE_PROJECT := src/TDarkEngine.Engine/examples/TDarkEngine.Engine.Example/TDarkEngine.Engine.Example.csproj
GAMEEDITOR_PROJECT := src/TDarkEngine.GameEditor/TDarkEngine.GameEditor.csproj

.PHONY: all core utilities engine example run unit-test clean

all: utilities engine

core:
	$(MAKE) -C src/TDarkEngine.Core

utilities:
	$(DOTNET) build $(UTILITIES_PROJECT)

# O projeto Engine também dispara o build do Core por conta própria (ver csproj).
engine:
	$(DOTNET) build $(ENGINE_PROJECT)

# Compila o exemplo C# que consome o Core via P/Invoke pelo Engine.
example:
	$(DOTNET) build $(ENGINE_EXAMPLE_PROJECT)

editor:
	$(DOTNET) build $(GAMEEDITOR_PROJECT)

run-editor: editor
	$(DOTNET) run --project $(GAMEEDITOR_PROJECT) --no-build

# Executa o exemplo do Core (ex.: make run ARGS=OpenGL).
run: example
	$(DOTNET) run --project $(ENGINE_EXAMPLE_PROJECT) --no-build -- $(ARGS)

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
