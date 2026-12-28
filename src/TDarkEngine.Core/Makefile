# Makefile para TDarkEngine.Core
# Projeto C++ chamado via PInvoke pelo Editor C#

# Diretórios do projeto
PROJECT_DIR := $(shell pwd)
INCLUDE_DIR := $(PROJECT_DIR)/include
SRC_DIR := $(PROJECT_DIR)/src
EX_DIR := $(PROJECT_DIR)/examples
BUILD_DIR := $(EX_DIR)/release
LIB_DIR := $(BUILD_DIR)/lib

# Compilação
VULKAN_PATH := /usr/lib
INCLUDE_PATH := /usr/include

CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -fPIC
INCLUDES := -I$(INCLUDE_DIR) -I$(INCLUDE_PATH) -I$(INCLUDE_PATH)/SDL2

# Bibliotecas
LIBS := -lvulkan -lSDL2 -lGL -lpthread

SOURCE_FILES := $(wildcard $(SRC_DIR)/Rendering/*.cpp)
OBJECT_FILES := $(patsubst $(SRC_DIR)/Rendering/%.cpp,$(LIB_DIR)/%.o,$(SOURCE_FILES))

.PHONY: all clean test example

all: TDarkEngine.Core

# Compilar biblioteca
TDarkEngine.Core: $(OBJECT_FILES)
	ar rcs $(LIB_DIR)/libTDarkEngine.Core.a $(OBJECT_FILES)

$(LIB_DIR)/%.o: $(SRC_DIR)/Rendering/%.cpp
	@mkdir -p $(LIB_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compilar exemplo
example: TDarkEngine.Core
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(EX_DIR)/main.cpp $(LIB_DIR)/libTDarkEngine.Core.a -o $(BUILD_DIR)/example -L$(VULKAN_PATH) $(LIBS)

# Compilar para teste
test: example
	@echo "Executando teste..."
	@$(BUILD_DIR)/example

# Regras de limpeza
clean:
	rm -rf $(BUILD_DIR)
