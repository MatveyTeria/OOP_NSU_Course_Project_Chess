CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude -IC:/msys64/ucrt64/include -O3
GTEST_FLAGS := ...

LIB_SRCS := src/chesslib/Board.cpp src/chesslib/Game.cpp src/chesslib/MoveGenerator.cpp src/chesslib/MoveValidator.cpp src/chesslib/BotPlayer.cpp \
		    src/chesslib/ConsolePlayer.cpp src/chesslib/ConsoleObserver.cpp src/chesslib/GameController.cpp src/engine/TranspositionTable.cpp src/engine/MoveOrderer.cpp
LIB_OBJS := $(LIB_SRCS:.cpp=.o)

TEST_SRCS := tests/BoardTests.cpp tests/MoveGeneratorTests.cpp tests/BotPlayerTests.cpp
TEST_OBJS := $(TEST_SRCS:.cpp=.o)

export TMPDIR := $(CURDIR)/tmp
export TMP    := $(CURDIR)/tmp
export TEMP   := $(CURDIR)/tmp

.PHONY: all test clean

all: app

app: app/main.o $(LIB_OBJS)
	$(CXX) $^ -o $@

run_tests: $(TEST_OBJS) $(LIB_OBJS)
	$(CXX) $^ -LC:/msys64/ucrt64/lib -lgtest -lgtest_main -o $@

test: run_tests
	./run_tests

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(LIB_OBJS) $(TEST_OBJS) app/main.o run_tests