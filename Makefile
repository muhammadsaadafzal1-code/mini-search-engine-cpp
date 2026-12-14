CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

search_engine: src/main.cpp src/SearchEngine.cpp include/SearchEngine.h
	$(CXX) $(CXXFLAGS) -o search_engine src/main.cpp src/SearchEngine.cpp

run: search_engine
	./search_engine

clean:
	rm -f search_engine
