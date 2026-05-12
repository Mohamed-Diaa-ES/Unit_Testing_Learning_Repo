# Variables
CC      = gcc
RUBY    = ruby
CFLAGS  = -I src -I test/unity -I test/cmock/src -I test/mocks

# Files
TARGET  = test_runner
UNITY   = test/unity/unity.c
CMOCK   = test/cmock/src/cmock.c
MOCK_C  = test/mocks/Mockdisplay.c
APP_C   = src/calculator.c
TEST_C  = test/test_calculator.c

all: clean generate compile run

generate:
	@echo "Generating mocks using cmock.yml..."
	@$(RUBY) test/cmock/lib/cmock.rb -o cmock.yml src/display.h

compile: generate
	@echo "Compiling..."
	$(CC) $(CFLAGS) $(UNITY) $(CMOCK) $(MOCK_C) $(APP_C) $(TEST_C) -o $(TARGET)

run: compile
	@echo "Running tests..."
	@./$(TARGET)

clean:
	@echo "Cleaning up..."
	@rm -rf test/mocks $(TARGET)
