main: src/*.c src/*.h
	gcc src/main.c -o main -Isrc/raylib -Llib -lraylib -lopengl32 -lgdi32 -lwinmm

run: main
	./main

clean:
	rm -rf *.exe *.msi main
