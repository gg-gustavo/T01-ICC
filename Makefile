CC = gcc
CFLAGS = -O3 -Wall -Werror
LFLAGS = -lm

PROG = cgSolver
# Adicionado cgSolver aos módulos
MODULES = utils sislin $(PROG) 
OBJS = $(addsuffix .o,$(MODULES))
SRCS = $(addsuffix .c,$(MODULES))

# Lista de arquivos para distribuição
DISTFILES = *.c *.h Makefile README.md
DISTDIR = ggr20

.PHONY: clean purge dist all

all: $(PROG)

%.o: %.c
	$(CC) -c $(CFLAGS) $< -o $@

# Correção: A dependência estava em outra linha
$(PROG): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)

debug: CFLAGS += -g -D__DEBUG__
debug: all

clean:
	@echo "Limpando sujeira ....."
	@rm -f *.o *~ *.bak core

purge: clean
	@echo "Fazendo a faxina ....."
	@rm -f $(PROG)

dist: purge
	@echo "Gerando arquivo de distribuição ($(DISTDIR).tgz) ..."
	@mkdir -p $(DISTDIR)
	@cp $(DISTFILES) $(DISTDIR)/
	@tar -czvf $(DISTDIR).tgz $(DISTDIR)
	@rm -rf $(DISTDIR)