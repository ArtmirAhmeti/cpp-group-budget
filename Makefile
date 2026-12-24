CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
TARGET = budget_cli
SRCS = src/main.cpp src/budget.cpp

$(TARGET): $(SRCS)
    $(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
    rm -f $(TARGET) *.o
