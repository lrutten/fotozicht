all: build

lsp:
	cmake -S . -G "Unix Makefiles" -B cmake

rebuild: src/fotozicht.cpp
	cd build;make

build: src/fotozicht.cpp
	mkdir build;cd build;cmake ..;make

valgrind: build/fotozicht
	valgrind --leak-check=full --show-leak-kinds=all build/fotozicht

install: build/fotozicht
	cp -v build/fotozicht ~/bin

docs:
	mkdir docs
	doxygen doxy-config

clean:
	rm -Rvf build

