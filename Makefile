CC := gcc
CFLAGS_STRICT := -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS := -Iinclude -Iexercicios/comum
LDFLAGS := -Llib -libge -lm
OUT_DIR := output
RPATH := -Wl,-rpath,'$$ORIGIN/../lib'

EX01_BIN := $(OUT_DIR)/ex01
EX02_BIN := $(OUT_DIR)/ex02
EX03_BIN := $(OUT_DIR)/ex03
EX05_BIN := $(OUT_DIR)/ex05
EX06_BIN := $(OUT_DIR)/ex06
EX07_BIN := $(OUT_DIR)/ex07
EX08_BIN := $(OUT_DIR)/ex08
LISTAR_BIN := $(OUT_DIR)/listarMunicipios
SAMPLE_BIN := $(OUT_DIR)/consulta_cidade

ALL_BINS := $(EX01_BIN) $(EX02_BIN) $(EX03_BIN) \
            $(EX05_BIN) $(EX06_BIN) $(EX07_BIN) $(EX08_BIN) \
            $(LISTAR_BIN) $(SAMPLE_BIN)

.PHONY: all clean help run ex01 ex02 ex03 ex05 ex06 ex07 ex08 listarMunicipios consulta_cidade

RUN_TARGET := $(word 2,$(MAKECMDGOALS))

all: $(ALL_BINS)

ex01: $(EX01_BIN)
ex02: $(EX02_BIN)
ex03: $(EX03_BIN)
ex05: $(EX05_BIN)
ex06: $(EX06_BIN)
ex07: $(EX07_BIN)
ex08: $(EX08_BIN)
listarMunicipios: $(LISTAR_BIN)
consulta_cidade: $(SAMPLE_BIN)

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

$(EX01_BIN): exercicios/ex01_distancia_cidades/main.c exercicios/comum/haversine.c exercicios/comum/uf.c | $(OUT_DIR)
	$(CC) $(CFLAGS_STRICT) $(CPPFLAGS) $^ $(LDFLAGS) $(RPATH) -o $@

$(EX02_BIN): exercicios/ex02_dez_mais_proximas/main.c exercicios/comum/haversine.c exercicios/comum/cache.c | $(OUT_DIR)
	$(CC) $(CFLAGS_STRICT) $(CPPFLAGS) $^ $(LDFLAGS) $(RPATH) -o $@

$(EX03_BIN): exercicios/ex03_raio_geografico/main.c exercicios/comum/haversine.c exercicios/comum/cache.c | $(OUT_DIR)
	$(CC) $(CFLAGS_STRICT) $(CPPFLAGS) $^ $(LDFLAGS) $(RPATH) -o $@

$(EX05_BIN): exercicios/ex05_existe_rota/main.c | $(OUT_DIR)
	$(CC) -Iinclude $^ $(LDFLAGS) $(RPATH) -o $@

$(EX06_BIN): exercicios/ex06_menor_rota_dijkstra/main.c | $(OUT_DIR)
	$(CC) -Iinclude $^ $(LDFLAGS) $(RPATH) -o $@

$(EX07_BIN): exercicios/ex07_mais_vizinhos_uf/main.c | $(OUT_DIR)
	$(CC) -Iinclude $^ $(LDFLAGS) $(RPATH) -o $@

$(EX08_BIN): exercicios/ex08_caixeiro_viajante/main.c | $(OUT_DIR)
	$(CC) -O2 -Iinclude $^ $(LDFLAGS) $(RPATH) -o $@

$(LISTAR_BIN): src/listarMunicipios.c | $(OUT_DIR)
	$(CC) -Iinclude $^ -Llib -libge $(RPATH) -o $@

$(SAMPLE_BIN): sample/consulta_cidade.c | $(OUT_DIR)
	$(CC) -Iinclude $^ -Llib -libge $(RPATH) -o $@

run:
	@if [ -z "$(RUN_TARGET)" ]; then \
		echo "Uso: make run <alvo> (ex.: make run ex01)"; \
		exit 1; \
	fi
	@$(MAKE) --no-print-directory $(RUN_TARGET)
	@./$(OUT_DIR)/$(RUN_TARGET)

clean:
	rm -rf $(OUT_DIR)

help:
	@echo "Alvos disponíveis (binários gerados em $(OUT_DIR)/):"
	@echo "  make all              - Compila todos os exercícios e programas"
	@echo "  make ex01             - Compila o Exercício 1"
	@echo "  make ex02             - Compila o Exercício 2"
	@echo "  make ex03             - Compila o Exercício 3"
	@echo "  make ex05             - Compila o Exercício 5"
	@echo "  make ex06             - Compila o Exercício 6"
	@echo "  make ex07             - Compila o Exercício 7"
	@echo "  make ex08             - Compila o Exercício 8"
	@echo "  make listarMunicipios - Compila src/listarMunicipios.c"
	@echo "  make consulta_cidade  - Compila sample/consulta_cidade.c"
	@echo "  make run <alvo>       - Compila e executa o alvo (ex.: make run ex01)"
	@echo "  make clean            - Remove a pasta $(OUT_DIR)/"
