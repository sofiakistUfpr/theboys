# makefile The Boys - VERSÃO CORRIGIDA
CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -std=c99
LDLIBS  = -lm
MAIN    = theboys
ENTREGA = $(MAIN)

# lista de arquivos de cabeçalho
HDR = fila.h fprio.h conjunto.h entidades.h mundo.h evento.h

# lista de arquivos-objeto (NÃO inclui conjunto.o)
OBJ = fila.o fprio.o theboys.o mundo.o evento.o 

# construir o executável - REGRA CORRIGIDA
$(MAIN): $(OBJ)
	$(CC) $(CFLAGS) -o $(MAIN) $(OBJ) conjunto.o $(LDLIBS)

# construir os arquivos-objeto
theboys.o: theboys.c $(HDR)
	$(CC) $(CFLAGS) -c theboys.c

mundo.o: mundo.c mundo.h entidades.h
	$(CC) $(CFLAGS) -c mundo.c

evento.o: evento.c evento.h entidades.h
	$(CC) $(CFLAGS) -c evento.c

fila.o: fila.c fila.h
	$(CC) $(CFLAGS) -c fila.c

fprio.o: fprio.c fprio.h
	$(CC) $(CFLAGS) -c fprio.c

# executar
run: $(MAIN)
	./$(MAIN)

# testar no Valgrind
valgrind: $(MAIN)
	valgrind --leak-check=full --track-origins=yes ./$(MAIN)

# gerar arquivo TGZ para entregar
tgz: clean
	-mkdir -p /tmp/$(USER)/$(ENTREGA)
	chmod 0700 /tmp/$(USER)/$(ENTREGA)
	cp *.c *.h conjunto.o makefile /tmp/$(USER)/$(ENTREGA)
	tar czvf $(ENTREGA).tgz -C /tmp/$(USER) $(ENTREGA)
	rm -rf /tmp/$(USER)
	@echo "Arquivo $(ENTREGA).tgz criado para entrega"

# limpar arquivos temporários
clean:
	rm -f *~ $(OBJ) $(MAIN) /tmp/$(USER)/$(ENTREGA) $(ENTREGA).tgz

.PHONY: run valgrind tgz clean