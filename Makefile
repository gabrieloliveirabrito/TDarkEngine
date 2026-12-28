# Makefile raiz: orquestra a compilação de todos os projetos do TDarkEngine.
# O Core é C++; os demais projetos em src/ são C# (.NET) e devem ser
# adicionados aqui quando seus arquivos .csproj forem criados.

.PHONY: all core clean

all: core

core:
	$(MAKE) -C src/TDarkEngine.Core

clean:
	$(MAKE) -C src/TDarkEngine.Core clean
