all:
	@mkdir -p bin
	hipcc -o bin/main src/main.cpp

clean:
	rm -rf bin

.PHONY: all clean

