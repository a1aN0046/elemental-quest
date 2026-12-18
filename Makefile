CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
CORE = src/quest.c src/motion.c

quest: $(CORE) examples/terminal.c src/quest.h
	$(CC) $(CFLAGS) -Isrc $(CORE) examples/terminal.c -o $@ -lm

quest-tests: $(CORE) tests/test_quest.c src/quest.h
	$(CC) $(CFLAGS) -Isrc $(CORE) tests/test_quest.c -o $@ -lm

.PHONY: test
test: quest-tests
	./quest-tests
