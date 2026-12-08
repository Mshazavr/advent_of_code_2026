STD = c++17

BUILD_FLAGS = -std=$(STD) -O2 -I eigen
DEBUG_FLAGS = -std=$(STD) -g -O0 -Wall -I eigen

.DEFAULT_GOAL := app

logger.o: logger.cpp logger.hpp
	g++ $(BUILD_FLAGS) -c logger.cpp -o bin/logger.o

solutions.o: solutions.cpp solutions.hpp types.hpp
	g++ $(BUILD_FLAGS) -c solutions.cpp -o bin/solutions.o

app: main.cpp types.hpp logger.hpp logger.o solutions.hpp solutions.o
	g++ $(BUILD_FLAGS) main.cpp bin/logger.o bin/solutions.o -o app

debug: main.cpp types.hpp logger.hpp logger.o solutions.hpp solutions.o
	g++ $(DEBUG_FLAGS) main.cpp bin/logger.o bin/solutions.o -o app_debug

.PHONY: clean

clean:
	rm -rf app app_debug bin/* 