all:
	@mkdir -p bin
	hipcc -O0 -o bin/main src/main.cpp

clean:
	rm -rf bin

.PHONY: all clean

