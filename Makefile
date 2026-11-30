CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2
LDFLAGS ?=
APP = sistema-cadastro
TEST = test-aluno
SOURCES = main.c aluno.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all run test test-e2e test-all clean

all: $(APP)

$(APP): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJECTS)

main.o: main.c aluno.h
	$(CC) $(CFLAGS) -c main.c -o $@

aluno.o: aluno.c aluno.h
	$(CC) $(CFLAGS) -c aluno.c -o $@

$(TEST): tests/test_aluno.c aluno.c aluno.h
	$(CC) $(CFLAGS) $(LDFLAGS) -I. tests/test_aluno.c aluno.c -lm -o $@

run: $(APP)
	./$(APP)

test: $(TEST)
	./$(TEST)

test-e2e: $(APP)
	bash tests/test_cli.sh ./$(APP)

test-all: test test-e2e

clean:
	$(RM) $(APP) $(TEST) main.o aluno.o alunos_teste.dat alunos_teste.dat.tmp
