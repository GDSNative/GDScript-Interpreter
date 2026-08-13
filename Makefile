CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iinclude

TARGET = gdscript_interpreter
SRCS = src/main.cpp \
       src/lexer/Lexer.cpp \
       src/lexer/Token.cpp \
       src/parser/Parser.cpp \
       src/interpreter/Interpreter.cpp \
       src/runtime/Value.cpp \
       src/runtime/Builtins.cpp

OBJS = $(SRCS:.cpp=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe $(OBJS)
