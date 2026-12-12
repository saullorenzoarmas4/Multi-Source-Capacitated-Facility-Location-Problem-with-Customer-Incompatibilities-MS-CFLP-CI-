# ==============================================================================
# VARIABLES DEL COMPILADOR
# ==============================================================================
CXX = g++

# -w: Silencia TODOS los warnings. 
# -I . : Busca los includes desde la raíz.
CXXFLAGS = -std=c++17 -w -O3 -march=native -I .

# ==============================================================================
# ARCHIVOS Y CARPETAS
# ==============================================================================
# Nombre del ejecutable final
TARGET = p05_MS_CFLP_CI

# Encuentra el main en la raíz y todos los .cc dentro de la carpeta src
SRCS = main.cc $(wildcard src/*.cc)

# ==============================================================================
# REGLAS DE COMPILACIÓN
# ==============================================================================
# Regla principal: compilar todo directamente sin generar .o
all:
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# Regla para limpiar el ejecutable
clean:
	rm -f $(TARGET)

# Evita conflictos si hay archivos que se llamen "all" o "clean"
.PHONY: all clean