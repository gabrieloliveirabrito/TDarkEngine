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
LIBS := -lvulkan -lSDL2 -lGL -lEGL -lX11 -lwayland-egl -lwayland-client -lpthread

SOURCE_FILES := $(wildcard $(SRC_DIR)/*.cpp) $(wildcard $(SRC_DIR)/Rendering/*.cpp) $(wildcard $(SRC_DIR)/Primitives/*.cpp) $(wildcard $(SRC_DIR)/Scene/*.cpp) $(wildcard $(SRC_DIR)/Timing/*.cpp)
HEADER_FILES := $(shell find $(INCLUDE_DIR) -name '*.h')
OBJECT_FILES := $(patsubst $(SRC_DIR)/%.cpp,$(LIB_DIR)/%.o,$(SOURCE_FILES))
STATIC_LIB := $(LIB_DIR)/libTDarkEngine.Core.a
SHARED_LIB := $(LIB_DIR)/libTDarkEngine.Core.so

.PHONY: all clean test unit-test example

all: clean TDarkEngine.Core

# Compilar biblioteca estática e compartilhada (P/Invoke)
TDarkEngine.Core: $(STATIC_LIB) $(SHARED_LIB)

$(STATIC_LIB): $(OBJECT_FILES)
	@mkdir -p $(dir $@)
	ar rcs $@ $(OBJECT_FILES)

$(SHARED_LIB): $(OBJECT_FILES)
	@mkdir -p $(dir $@)
	$(CXX) -shared -Wl,-soname,libTDarkEngine.Core.so -o $@ $(OBJECT_FILES) -L$(VULKAN_PATH) $(LIBS)

$(LIB_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADER_FILES)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Compilar exemplo
example: TDarkEngine.Core
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(EX_DIR)/main.cpp $(STATIC_LIB) -o $(BUILD_DIR)/example -L$(VULKAN_PATH) $(LIBS)

# Compilar para teste
test: example
	@echo "Executando teste..."
	@$(BUILD_DIR)/example

UNIT_TEST_SRC := $(EX_DIR)/tests/core_math_scene_test.cpp
UNIT_TEST_BIN := $(BUILD_DIR)/core_math_scene_test

unit-test: $(UNIT_TEST_BIN)
	@echo "Executando testes nativos..."
	@$(UNIT_TEST_BIN)

$(UNIT_TEST_BIN): $(STATIC_LIB) $(UNIT_TEST_SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(UNIT_TEST_SRC) $(STATIC_LIB) -o $@ -L$(VULKAN_PATH) $(LIBS)

# Regras de limpeza
clean:
	rm -rf $(BUILD_DIR)
