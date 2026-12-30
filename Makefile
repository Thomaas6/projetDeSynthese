CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude -std=c11 -MMD
LDLIBS = -lm

# Tous les .o, sauf les deux qui contiennent un main
COMMUN = build/algo.o build/dyntable.o build/graph.o build/heap.o build/list.o build/tree.o build/util.o

all: build/main

# Programme principal
build/main: build/main.o $(COMMUN)
	$(CC) $^ -o $@ $(LDLIBS)

# Programme de mesure des temps (exercice 31)
expe: build/expe.o $(COMMUN) | script
	$(CC) $^ -o script/expe $(LDLIBS)

# Compiler un .c en .o
build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

# Creer les dossiers s'ils n'existent pas
build script:
	mkdir $@

# make run in=graphe.txt out=solution.txt source=Metz heap=0
run: all
	./build/main $(in) $(out) $(source) $(heap)

clean:
	rm -rf build script/expe script/expe.exe

-include $(wildcard build/*.d)

.PHONY: all expe run clean