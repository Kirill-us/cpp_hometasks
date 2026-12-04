
CXX = g++

GRAPH_DIR = ../lib/Graph_lib

CXXFLAGS = -std=c++17 -Wall -Wextra -O2 \
           -I$(GRAPH_DIR) \
           -I$(GRAPH_DIR)/ext \
           $(shell fltk-config --cxxflags)

LDFLAGS = $(shell fltk-config --ldflags)

TARGET = fractal_tree

SOURCES = main.cpp fractal_tree.cpp \
          $(GRAPH_DIR)/Graph.cpp \
          $(GRAPH_DIR)/Window.cpp

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
