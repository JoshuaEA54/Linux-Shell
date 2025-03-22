# Ruta base
SRC_DIR = src
CPP_DIR = $(SRC_DIR)/cpps
HEADER_DIR = $(SRC_DIR)/headers
BUILD_DIR = build
TARGET = shell

# Compilador y flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I$(HEADER_DIR)

# Archivos fuente
SOURCES = $(wildcard $(CPP_DIR)/*.cpp)
OBJECTS = $(patsubst $(CPP_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SOURCES))

# Regla principal
all: $(TARGET)

# Cómo compilar el ejecutable
$(TARGET): $(OBJECTS)
	@mkdir -p bin
	$(CXX) $(OBJECTS) -o bin/$(TARGET)

# Cómo compilar los .o
$(BUILD_DIR)/%.o: $(CPP_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpieza
clean:
	rm -rf $(BUILD_DIR) bin

# Ayuda
help:
	@echo "Comandos disponibles:"
	@echo "  make        → Compila el proyecto"
	@echo "  make clean  → Elimina archivos compilados"
	@echo "  make help   → Muestra este mensaje"

.PHONY: all clean help
