CC=gcc
C_FLAGS=-std=c99 -Wall -Wextra -Wpedantic -O2
APP_EXEC_NAME=./pdf
TEST_FILENAME="irb.pdf"

all: build

run: build
	$(APP_EXEC_NAME) $(TEST_FILENAME)

debug: C_FLAGS += -DDEBUG -O0 -g
debug: build
	valgrind $(APP_EXEC_NAME) $(TEST_FILENAME) > data.tmp

build:
	$(CC) $(C_FLAGS) src/*.c -o $(APP_EXEC_NAME)

clean:
	$(RM) -f $(APP_EXEC_NAME)

.PHONY = all build clean debug run
