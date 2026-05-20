bats=bats/bats-core/bin/bats
CC=gcc
OPTIONS= -std=c11 -DNDEBUG -Wall
LDFLAGS=-lm
TESTS_DIR = tests
EXE = weatherstats

# Phony targets
.PHONY: all clean test help html
.DEFAULT_GOAL := all

# Help
# ----
help:
	@echo "Cibles disponibles :"
	@echo "  all     - Compile l'exécutable weatherstats"
	@echo "  clean   - Supprime les fichiers générés"
	@echo "  test    - Lance les tests automatisés"
	@echo "  html    - Génère la documentation HTML"
	@echo "  help    - Affiche cette aide"

# Build
# -----
all: $(EXE)

$(EXE): $(EXE).c
	$(CC) $(OPTIONS) -o $@ $< $(LDFLAGS)

# Clean
# -----
clean:
	rm -f $(EXE) *.o *.html

# Test
# ----
test: $(EXE)
	@echo "Running tests..."
	$(bats) $(TESTS_DIR)/*.bats

# Documentation
# -------------
html: README.md
	pandoc README.md -s -c misc/github-pandoc.css -o README.html
