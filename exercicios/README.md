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

## Como compilar um exercício

A partir da raiz do projeto (`biblioteca_ibge/`):

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude \
  exercicios/ex01_distancia_cidades/main.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex01_distancia_cidades/ex01
```
