# Exercícios — Atividade 03

Pasta organizada para as soluções dos **7 exercícios** descritos em [docs/atividade.md](../docs/atividade.md) (a numeração original pula o número 4).

## Estrutura

```text
exercicios/
├── comum/                     # Utilitários compartilhados (Haversine, estruturas de grafo, etc.)
├── ex01_distancia_cidades/    # 1. Distância entre Pau dos Ferros e Mossoró
├── ex02_dez_mais_proximas/    # 2. Dez cidades mais próximas de Pau dos Ferros (RN, PB, CE)
├── ex03_raio_geografico/      # 3. Municípios do RN até 100 km de Mossoró e Pau dos Ferros
├── ex05_existe_rota/          # 5. BFS/DFS entre Pau dos Ferros e Natal (arestas <= 20 km)
├── ex06_menor_rota_dijkstra/  # 6. Dijkstra entre Pau dos Ferros e João Pessoa (arestas <= 30 km)
├── ex07_mais_vizinhos_uf/     # 7. Município com mais vizinhos por UF no Brasil (arestas <= 15 km)
└── ex08_caixeiro_viajante/    # 8. Caixeiro viajante (19 municípios A/B do RN, saindo de Acari)
```

## Como compilar e executar os exercícios

A partir da raiz do projeto (`biblioteca_ibge/`), inclua o diretório `exercicios/comum/` e o arquivo `exercicios/comum/haversine.c`:

### Exercício 1 — Distância entre Pau dos Ferros e Mossoró
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex01_distancia_cidades/main.c exercicios/comum/haversine.c exercicios/comum/uf.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex01_distancia_cidades/ex01

./exercicios/ex01_distancia_cidades/ex01
```

### Exercício 2 — Dez cidades mais próximas de Pau dos Ferros (RN, PB e CE)
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex02_dez_mais_proximas/main.c exercicios/comum/haversine.c exercicios/comum/cache.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex02_dez_mais_proximas/ex02

./exercicios/ex02_dez_mais_proximas/ex02
```

### Exercício 3 — Cidades do RN até 100 km de Mossoró e Pau dos Ferros
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex03_raio_geografico/main.c exercicios/comum/haversine.c exercicios/comum/cache.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex03_raio_geografico/ex03

./exercicios/ex03_raio_geografico/ex03
```

### Exercício 5 - Existe rota entre duas cidades?
```bash
gcc exercicios/ex05_existe_rota/main.c -Iinclude -Llib -libge -lm -o ex05 
LD_LIBRARY_PATH=./lib ./ex05
```

### Exercício 6 - Menor rota por distância
```bash
gcc exercicios/ex06_menor_rota_dijkstra/main.c -Iinclude -Llib -libge -lm -o ex06
LD_LIBRARY_PATH=./lib ./ex06
```

### Exercício 7 - Município com mais vizinhos por estado
```bash
gcc exercicios/ex07_mais_vizinhos_uf/main.c -Iinclude -Llib -libge -lm -o ex07
LD_LIBRARY_PATH=./lib ./ex07
```

### Exercício 8 - Caixeiro viajante com municípios iniciados por A ou B 
```bash
gcc exercicios/ex08_caixeiro_viajante/main.c -Iinclude -Llib -libge -lm -O2 -o ex08
LD_LIBRARY_PATH=./lib ./ex08
```

### Executar Prova

```bash
gcc exercicios/prova/main.c -Iinclude -Llib -libge -lm -O2 -o prova
LD_LIBRARY_PATH=./lib ./prova
```

