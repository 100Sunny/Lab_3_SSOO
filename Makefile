CXX = g++
CXXFLAGS = -std=c++17 -pthread -Wall -Iinclude

SRC = src/main.cpp src/Cliente.cpp src/SistemaPago.cpp src/Servidor.cpp src/Buscador.cpp

OBJ = $(SRC:src/%.cpp=obj/%.o)

EXEC = exec/buscador

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Regla para compilar .cpp → obj/.o
obj/%.o: src/%.cpp
	@mkdir -p obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f obj/*.o $(EXEC)