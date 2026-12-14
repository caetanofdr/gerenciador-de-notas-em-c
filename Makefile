CC = cc
CFLAGS = -Wall -Wextra
FONTES = notas.c tela.c
EXEC = notas

$(EXEC): $(FONTES) tela.h
	$(CC) $(CFLAGS) $(FONTES) -o $(EXEC)

run: $(EXEC)
	./$(EXEC)

debug: $(FONTES) tela.h
	$(CC) $(CFLAGS) -g -fsanitize=address,undefined $(FONTES) -o $(EXEC)

clean:
	rm -f $(EXEC)

.PHONY: run clean
