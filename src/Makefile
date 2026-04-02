CC = gcc
AR = ar rcs
CFLAGS = -Wall -Wextra -Werror -std=c11 -I.
ADD_LIB = -lcheck -lm -lsubunit
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

SRC_DIR = code
TEST_DIR = tests
OBJ_DIR = objects
GCOV_DIR = gcov
VENV_DIR = .venv

SOURCE = $(wildcard $(SRC_DIR)/*.c)
TESTS = $(wildcard $(TEST_DIR)/*.c)
HEADER = $(wildcard *.h)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCE))
GCOV_OBJECTS = $(patsubst $(TEST_DIR)/%.c,$(GCOV_DIR)/%.o,$(TESTS))

LIBRARY = s21_matrix.a
TEST_EXEC := test_runner
GCOV_EXEC := $(GCOV_DIR)/test_gcov

BROWSER_APP = xdg-open
PYTHON = python3

all: clean style $(LIBRARY) test

$(LIBRARY): $(OBJECTS)
	$(AR) $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TESTS) $(LIBRARY) $(HEADER)
	$(CC) $(CFLAGS) $(TESTS) $(LIBRARY) $(ADD_LIB) -o $(TEST_EXEC)
	./$(TEST_EXEC)

install_gcovr:
	@if command -v gcovr >/dev/null 2>&1; then \
		echo "gcovr found globally."; \
	else \
		echo "gcovr not found globally. Installing in venv..."; \
		$(PYTHON) -m venv $(VENV_DIR); \
		$(VENV_DIR)/bin/pip install --upgrade pip gcovr; \
	fi

gcov_report: clean install_gcovr $(LIBRARY)
	mkdir -p $(GCOV_DIR)
	@for file in $(SOURCE) $(TESTS); do \
		base=$$(basename $$file .c); \
		$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $$file -o $(GCOV_DIR)/$$base.o; \
	done

	$(CC) $(GCOV_FLAGS) -o $(GCOV_EXEC) $(GCOV_DIR)/*.o $(ADD_LIB)
	@./$(GCOV_EXEC)

	@gcovr -r . --object-directory=$(GCOV_DIR) --html --html-details --exclude 'tests/*' -o $(GCOV_DIR)/index.html
	@echo "HTML coverage report generated at $(GCOV_DIR)/index.html"
	@$(BROWSER_APP) $(GCOV_DIR)/index.html

	@if [ -d "$(VENV_DIR)" ]; then \
		echo "Removing virtual environment..."; \
		rm -rf $(VENV_DIR); \
	fi

style:
	clang-format -style=Google -i $(SOURCE) $(HEADER) $(TESTS) 

memcheck: test
	valgrind --tool=memcheck --leak-check=yes ./$(TEST_EXEC)

clean:
	rm -rf $(OBJ_DIR) $(LIBRARY) $(TEST_EXEC)
	rm -rf $(GCOV_DIR)

.PHONY: all clean test install_gcovr gcov_report memcheck style
