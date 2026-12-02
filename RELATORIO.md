# Relatório — Atividade 03: Grafos e Localização de Municípios

## Identificação do Grupo

- **Integrantes:**
  - Douglas Patrick Cardozo Freitas
  - Enthony Araujo de Oliveira
- **Repositório:** `biblioteca_ibge`
- **Referência da atividade:** [docs/atividade.md](docs/atividade.md)

## Divisão e Status das Questões

| Questão | Descrição | Diretório | Responsável | Status |
| :---: | --- | --- | --- | :---: |
| 1 | Distância entre Pau dos Ferros e Mossoró | `exercicios/ex01_distancia_cidades/` | Douglas Patrick Cardozo Freitas | Concluída |
| 2 | Dez cidades mais próximas de Pau dos Ferros (RN, PB e CE) | `exercicios/ex02_dez_mais_proximas/` | Douglas Patrick Cardozo Freitas | Concluída |
| 3 | Municípios do RN até 100 km de Mossoró e Pau dos Ferros | `exercicios/ex03_raio_geografico/` | Douglas Patrick Cardozo Freitas | Concluída |
| 5 | Existência de rota entre Pau dos Ferros e Natal (arestas ≤ 20 km) | `exercicios/ex05_existe_rota/` | Enthony Araujo de Oliveira | Pendente |
| 6 | Menor rota por distância entre Pau dos Ferros e João Pessoa (Dijkstra) | `exercicios/ex06_menor_rota_dijkstra/` | Enthony Araujo de Oliveira | Pendente |
| 7 | Município com mais vizinhos por UF no Brasil (arestas ≤ 15 km) | `exercicios/ex07_mais_vizinhos_uf/` | Enthony Araujo de Oliveira | Pendente |
| 8 | Caixeiro viajante com 19 municípios A/B do RN (partindo de Acari) | `exercicios/ex08_caixeiro_viajante/` | Enthony Araujo de Oliveira | Pendente |

> **Observação:** conforme especificado em `docs/atividade.md`, a numeração original das questões pula o número 4, totalizando 7 exercícios.

---

## Metodologia Geral

Todos os programas foram implementados em **C11** (`gcc -std=c11 -Wall -Wextra -Wpedantic`), utilizando a biblioteca compartilhada fornecida (`include/ibge_api.h` e `lib/libibge.so`), que consulta a API oficial de localidades e malhas do IBGE.

### Módulo Compartilhado de Haversine

Para evitar duplicação de código entre os exercícios, a fórmula de Haversine foi centralizada em:

- `exercicios/comum/haversine.h`
- `exercicios/comum/haversine.c`

Adotou-se o raio aproximado da Terra $R = 6371\ \text{km}$ e conversão prévia das coordenadas geográficas (latitude e longitude em graus) para radianos:

$$
\varphi = \text{latitude} \times \frac{\pi}{180}, \qquad \lambda = \text{longitude} \times \frac{\pi}{180}
$$

$$
a = \sin^2\left(\frac{\Delta\varphi}{2}\right) + \cos(\varphi_1)\cos(\varphi_2)\sin^2\left(\frac{\Delta\lambda}{2}\right)
$$

$$
c = 2 \cdot \operatorname{atan2}\left(\sqrt{a}, \sqrt{1 - a}\right), \qquad d = R \cdot c
$$

As coordenadas retornadas por `ibgeBuscarMunicipio` correspondem ao **ponto central aproximado da caixa envolvente** (bounding box) da malha municipal do IBGE em WGS 84, não necessariamente à sede urbana de cada município.

---

## Questão 1 — Distância entre duas cidades

**Código-fonte:** `exercicios/ex01_distancia_cidades/main.c` (com módulos compartilhados `exercicios/comum/haversine.c` e `exercicios/comum/uf.c`)

### Procedimento

1. **Consulta padrão da atividade:** ao iniciar, o programa consulta diretamente os municípios de **Pau dos Ferros** (`2409407`) e **Mossoró** (`2408003`) por meio de `ibgeBuscarMunicipio`, valida o status retornado (`IBGE_OK`) e aplica `calcularDistanciaHaversine` às coordenadas obtidas.
2. **Modo interativo complementar:** logo após exibir o resultado padrão, pergunta `"Quer consultar a distancia entre outras cidades? (Sim/Nao): "`. Caso o usuário responda **Sim**, o programa carrega a lista nacional via `ibgeListarMunicipios` (apenas uma vez, em memória), limpa a tela e permite escolher por número o estado (entre as 27 UFs brasileiras) e o município da Cidade 1; em seguida exibe o nome da Cidade 1 selecionada acima da lista de estados para escolha do estado e município da Cidade 2, exibindo ao final o resultado completo com a mesma formatação da consulta padrão.

### Dados Obtidos

| Município | UF | Código IBGE | Latitude | Longitude |
| --- | :---: | ---: | ---: | ---: |
| Pau dos Ferros | RN | `2409407` | `-6.102950` | `-38.158300` |
| Mossoró | RN | `2408003` | `-5.185750` | `-37.347100` |

### Desenvolvimento do Cálculo

Convertendo as coordenadas para radianos:

- Pau dos Ferros: $\varphi_1 = -0{,}106516572\ \text{rad}$, $\lambda_1 = -0{,}665987972\ \text{rad}$
- Mossoró: $\varphi_2 = -0{,}090508412\ \text{rad}$, $\lambda_2 = -0{,}651829861\ \text{rad}$
- Diferenças: $\Delta\varphi = 0{,}016008160\ \text{rad}$ e $\Delta\lambda = 0{,}014158111\ \text{rad}$

Aplicando a fórmula de Haversine:

- $a = 0{,}000113688$ *(valor intermediário de Haversine)*
- $c = 0{,}021325333$ *(ângulo central em radianos)*
- $d = 6371 \times 0{,}021325333 \approx \mathbf{135{,}86\ km}$ *(distância geográfica)*

### Resultado

- **Distância geográfica (Haversine):** **135,86 km**

### Interpretação

O valor de **135,86 km** representa a **distância de grande círculo** (em linha reta sobre a superfície esférica da Terra) entre os pontos centrais aproximados das caixas envolventes das malhas municipais de Pau dos Ferros e Mossoró. Portanto, **não corresponde à distância real de uma rota por rodovias** (como via BR-405/BR-110), que é maior devido ao traçado das estradas, curvas, relevo e acesso às sedes urbanas.

### Compilação e Saída do Programa

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex01_distancia_cidades/main.c exercicios/comum/haversine.c exercicios/comum/uf.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex01_distancia_cidades/ex01

./exercicios/ex01_distancia_cidades/ex01
```

```text
=== Exercicio 1: Distancia entre duas cidades ===

Municipio 1:
Nome: Pau dos Ferros (RN)
Codigo IBGE: 2409407
Latitude: -6.102950
Longitude: -38.158300

Municipio 2:
Nome: Mossoró (RN)
Codigo IBGE: 2408003
Latitude: -5.185750
Longitude: -37.347100

Distancia geografica (Haversine): 135.86 km

Observacao: este valor representa a distancia de grande circulo (em linha reta sobre a superficie esferica da Terra, com R = 6371 km), calculada a partir do centro aproximado da caixa envolvente de cada municipio, e NAO corresponde a distancia percorrida por rodovias.

Quer consultar a distancia entre outras cidades? (Sim/Nao): Nao
```

---

## Questão 2 — Dez cidades mais próximas de Pau dos Ferros

**Código-fonte:** `exercicios/ex02_dez_mais_proximas/main.c`

### Procedimento

1. Consulta os dados de referência de **Pau dos Ferros** (`2409407`) via `ibgeBuscarMunicipio`.
2. Percorre a lista nacional com `ibgeListarMunicipios` e, na função callback `coletarCodigosEstados`, filtra apenas os municípios dos estados solicitados utilizando o prefixo oficial de 2 dígitos do código IBGE (`codigo / 100000`):
   - **23** — Ceará (CE): 184 municípios
   - **24** — Rio Grande do Norte (RN): 167 municípios (166 após excluir Pau dos Ferros)
   - **25** — Paraíba (PB): 223 municípios
   - **Total analisado:** **573 municípios** (excluindo a cidade de referência).
3. Para cada código coletado, consulta o município com `ibgeBuscarMunicipio`, calcula sua distância até Pau dos Ferros via `calcularDistanciaHaversine` e armazena o par na estrutura `DistanciaMunicipio` (`Municipio` + `double distanciaKm`).
4. Ordena o vetor de pares em ordem crescente de distância com `qsort` (`compararPorDistancia`) e exibe os **10 primeiros colocados**.

### Resultados Obtidos

- **Cidade de referência:** Pau dos Ferros (RN) — Código IBGE `2409407` (`-6.102950`, `-38.158300`)
- **Municípios analisados (RN, PB e CE, exceto Pau dos Ferros):** `573`

| Posição | Município | UF | Código IBGE | Distância (km) |
| :---: | --- | :---: | ---: | ---: |
| 1 | Francisco Dantas | RN | `2403905` | 9,38 |
| 2 | São Francisco do Oeste | RN | `2411908` | 12,58 |
| 3 | Rafael Fernandes | RN | `2410504` | 13,21 |
| 4 | Encanto | RN | `2403301` | 16,80 |
| 5 | Portalegre | RN | `2410207` | 17,13 |
| 6 | Serrinha dos Pintos | RN | `2413557` | 18,87 |
| 7 | Ereré | CE | `2304277` | 19,31 |
| 8 | Marcelino Vieira | RN | `2407302` | 19,84 |
| 9 | Água Nova | RN | `2400406` | 20,94 |
| 10 | Taboleiro Grande | RN | `2413805` | 22,96 |

### Análise

Entre os 10 municípios mais próximos de Pau dos Ferros, 9 pertencem ao Rio Grande do Norte e 1 pertence ao Ceará (**Ereré/CE**, em 7º lugar, a **19,31 km**). Esse resultado evidencia a localização fronteiriça do Alto Oeste Potiguar e confirma a importância de considerar também os estados vizinhos (CE e PB) na busca.

### Compilação e Saída do Programa

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex02_dez_mais_proximas/main.c exercicios/comum/haversine.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex02_dez_mais_proximas/ex02

./exercicios/ex02_dez_mais_proximas/ex02
```

```text
=== Exercicio 2: 10 cidades mais proximas de Pau dos Ferros ===

Cidade de referencia: Pau dos Ferros (RN) - Codigo IBGE: 2409407
Coordenadas: latitude -6.102950, longitude -38.158300
Total de municipios analisados (RN, PB e CE, exceto Pau dos Ferros): 573

Pos | Codigo IBGE | UF | Distancia (km) | Municipio
----+-------------+----+----------------+------------------------------
  1 |     2403905 | RN |           9.38 | Francisco Dantas
  2 |     2411908 | RN |          12.58 | São Francisco do Oeste
  3 |     2410504 | RN |          13.21 | Rafael Fernandes
  4 |     2403301 | RN |          16.80 | Encanto
  5 |     2410207 | RN |          17.13 | Portalegre
  6 |     2413557 | RN |          18.87 | Serrinha dos Pintos
  7 |     2304277 | CE |          19.31 | Ereré
  8 |     2407302 | RN |          19.84 | Marcelino Vieira
  9 |     2400406 | RN |          20.94 | Água Nova
 10 |     2413805 | RN |          22.96 | Taboleiro Grande
```

---

## Questão 3 — Cidades em um raio geográfico

**Código-fonte:** `exercicios/ex03_raio_geografico/main.c`

### Procedimento

1. Consulta as duas cidades de referência: **Mossoró** (`2408003`) e **Pau dos Ferros** (`2409407`).
2. Usa `ibgeListarMunicipios` com a callback `coletarCodigosRN` para coletar todos os municípios do Rio Grande do Norte (`codigo / 100000 == 24`), totalizando **167 municípios**.
3. Para cada município do RN, obtém suas coordenadas via `ibgeBuscarMunicipio`, calcula simultaneamente a distância até Mossoró e a distância até Pau dos Ferros por Haversine, e o inclui no vetor `encontrados` somente quando **ambas** as distâncias são menores ou iguais a `100 km`.

### Resultados Obtidos

- **Referência 1:** Mossoró (RN) — Código IBGE `2408003` (`-5.185750`, `-37.347100`)
- **Referência 2:** Pau dos Ferros (RN) — Código IBGE `2409407` (`-6.102950`, `-38.158300`)
- **Total de municípios do RN analisados:** `167`

| Município | Código IBGE | Distância até Mossoró (km) | Distância até Pau dos Ferros (km) |
| --- | ---: | ---: | ---: |
| Apodi | `2401008` | 75,67 | 61,85 |
| Campo Grande | `2401305` | 79,22 | 96,03 |
| Caraúbas | `2402303` | 70,67 | 72,90 |
| Felipe Guerra | `2403707` | 52,18 | 83,70 |
| Itaú | `2404903` | 94,38 | 41,73 |
| Janduís | `2405207` | 91,14 | 76,38 |
| Olho d'Água do Borges | `2408409` | 97,06 | 51,31 |
| Severiano Melo | `2413607` | 95,15 | 41,94 |

- **Quantidade total de municípios encontrados:** **8**

### Análise

Como a distância geográfica entre Mossoró e Pau dos Ferros é de **135,86 km** (conforme verificado na Questão 1), nenhuma das duas cidades de referência está dentro de `100 km` da outra. Assim, os **8 municípios encontrados** correspondem exatamente à interseção dos dois discos geográficos de raio `100 km` centrados em Mossoró e Pau dos Ferros, concentrando-se na faixa intermediária do Oeste Potiguar (com destaque para **Caraúbas**, praticamente equidistante das duas cidades: 70,67 km de Mossoró e 72,90 km de Pau dos Ferros).

### Compilação e Saída do Programa

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude -Iexercicios/comum \
  exercicios/ex03_raio_geografico/main.c exercicios/comum/haversine.c \
  -Llib -libge -lm \
  -Wl,-rpath,'$ORIGIN/../../lib' \
  -o exercicios/ex03_raio_geografico/ex03

./exercicios/ex03_raio_geografico/ex03
```

```text
=== Exercicio 3: Municipios do RN em um raio de 100 km ===

Referencia 1: Mossoró (RN) - Codigo IBGE: 2408003 (-5.185750, -37.347100)
Referencia 2: Pau dos Ferros (RN) - Codigo IBGE: 2409407 (-6.102950, -38.158300)
Total de municipios do RN analisados: 167

Codigo IBGE | Dist. Mossoro (km) | Dist. Pau dos Ferros (km) | Municipio
------------+--------------------+---------------------------+------------------------------
    2401008 |              75.67 |                     61.85 | Apodi
    2401305 |              79.22 |                     96.03 | Campo Grande
    2402303 |              70.67 |                     72.90 | Caraúbas
    2403707 |              52.18 |                     83.70 | Felipe Guerra
    2404903 |              94.38 |                     41.73 | Itaú
    2405207 |              91.14 |                     76.38 | Janduís
    2408409 |              97.06 |                     51.31 | Olho d'Água do Borges
    2413607 |              95.15 |                     41.94 | Severiano Melo

Quantidade de municipios encontrados: 8
```

---

## Questão 5 — Existe rota entre duas cidades?

**Código-fonte:** `exercicios/ex05_existe_rota/`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** *Pendente — espaço reservado para preenchimento.*

### Procedimento (BFS ou DFS no grafo do RN com arestas ≤ 20 km)

> *[A preencher por Enthony Araujo de Oliveira: descrever a modelagem do grafo não direcionado com todos os municípios do RN, critério de arestas até 20 km e o algoritmo de busca escolhido (BFS ou DFS).]*

### Resultados Obtidos

> *[A preencher: informar se existe rota entre Pau dos Ferros e Natal com limite de 20 km; se houver, listar a sequência de municípios visitados; caso contrário, justificar claramente que as conexões de até 20 km não ligam as duas cidades.]*

### Compilação e Saída do Programa

```text
[A preencher com o comando de compilação e a saída do programa.]
```

---

## Questão 6 — Menor rota por distância

**Código-fonte:** `exercicios/ex06_menor_rota_dijkstra/`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** *Pendente — espaço reservado para preenchimento.*

### Procedimento (Dijkstra no grafo RN + CE + PB com arestas ≤ 30 km)

> *[A preencher por Enthony Araujo de Oliveira: descrever a construção do grafo não direcionado abrangendo RN, CE e PB (incluindo arestas interestaduais ≤ 30 km) e a implementação do algoritmo de Dijkstra.]*

### Resultados Obtidos

> *[A preencher: exibir a sequência completa de municípios entre Pau dos Ferros e João Pessoa, a distância de cada trecho e a distância total. Caso não exista caminho com o limite de 30 km, apresentar a discussão sobre o limite mínimo necessário para viabilizar a rota.]*

### Compilação e Saída do Programa

```text
[A preencher com o comando de compilação e a saída do programa.]
```

---

## Questão 7 — Município com mais vizinhos por estado

**Código-fonte:** `exercicios/ex07_mais_vizinhos_uf/`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** *Pendente — espaço reservado para preenchimento.*

### Procedimento (Grafo nacional com arestas ≤ 15 km)

> *[A preencher por Enthony Araujo de Oliveira: descrever a consulta a todos os municípios brasileiros, construção das arestas ≤ 15 km (incluindo conexões entre estados vizinhos), cálculo do grau de cada vértice e tratamento de empates por UF.]*

### Resultados Obtidos

| UF | Município(s) com Mais Vizinhos | Código IBGE | Total de Vizinhos (≤ 15 km) | Vizinhos em Outra UF |
| :---: | --- | ---: | ---: | ---: |
| *[A preencher]* | *[A preencher]* | *[A preencher]* | *[A preencher]* | *[A preencher]* |

### Compilação e Saída do Programa

```text
[A preencher com o comando de compilação e a saída do programa.]
```

---

## Questão 8 — Caixeiro viajante com municípios iniciados por A ou B

**Código-fonte:** `exercicios/ex08_caixeiro_viajante/`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** *Pendente — espaço reservado para preenchimento.*

### Procedimento (Grafo completo com 19 municípios do RN, partindo de Acari)

> *[A preencher por Enthony Araujo de Oliveira: descrever a estratégia adotada para resolver o problema do Caixeiro Viajante (TSP) sobre o grafo completo dos 19 municípios iniciados por A ou B, partindo e retornando a Acari.]*

### Resultados Obtidos

> *[A preencher: ordem completa de visitação a partir de Acari até o retorno a Acari, distância de cada trecho e distância total da rota.]*

### Visualização no Mapa e Comparação com Distância Rodoviária

> *[A preencher: inserir imagem/link do mapa com o percurso traçado e discutir a diferença entre a distância geográfica calculada por Haversine e a distância rodoviária exibida no Google Maps.]*

### Compilação e Saída do Programa

```text
[A preencher com o comando de compilação e a saída do programa.]
```
