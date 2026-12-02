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
| 5 | Existência de rota entre Pau dos Ferros e Natal (arestas ≤ 20 km) | `exercicios/ex05_existe_rota/` | Enthony Araujo de Oliveira | Concluída |
| 6 | Menor rota por distância entre Pau dos Ferros e João Pessoa (Dijkstra) | `exercicios/ex06_menor_rota_dijkstra/` | Enthony Araujo de Oliveira | Concluída |
| 7 | Município com mais vizinhos por UF no Brasil (arestas ≤ 15 km) | `exercicios/ex07_mais_vizinhos_uf/` | Enthony Araujo de Oliveira | Concluída |
| 8 | Caixeiro viajante com 19 municípios A/B do RN (partindo de Acari) | `exercicios/ex08_caixeiro_viajante/` | Enthony Araujo de Oliveira | Concluída |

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

**Código-fonte:** `exercicios/ex05_existe_rota/main.c`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** Concluída.

### Procedimento (BFS ou DFS no grafo do RN com arestas ≤ 20 km)

O programa lista todos os municípios via `ibgeListarMunicipios` e filtra os **167 municípios do Rio Grande do Norte** (código IBGE iniciado por `24`). Em seguida, consulta as coordenadas de cada município por meio de `ibgeBuscarMunicipio`, identifica a origem (**Pau dos Ferros**, `2409407`) e o destino (**Natal**, `2408102`), constrói um **grafo não direcionado** com arestas entre pares cuja distância de Haversine seja de no máximo **20 km**, e executa uma **busca em profundidade (DFS)** recursiva para verificar se existe caminho entre os dois vértices.

### Resultados Obtidos

- **Resultado:** **Não existe rota** entre **Pau dos Ferros** e **Natal** utilizando apenas conexões de até **20 km**.
- **Justificativa:** com o limite máximo de 20 km por aresta, o grafo dos municípios do RN fica desconexo entre a região do Alto Oeste (onde está Pau dos Ferros) e a região Leste/Metropolitana (onde está Natal), não havendo sequência contínua de municípios separados por no máximo 20 km que ligue as duas cidades.

### Compilação e Saída do Programa

```bash
gcc exercicios/ex05_existe_rota/main.c -Iinclude -Llib -libge -lm -o ex05 && LD_LIBRARY_PATH=./lib ./ex05
```

```text
nao existe rota entre as cidades.
```

---

## Questão 6 — Menor rota por distância

**Código-fonte:** `exercicios/ex06_menor_rota_dijkstra/main.c`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** Concluída.

### Procedimento (Dijkstra no grafo RN + CE + PB com arestas ≤ 30 km)

O programa coleta os municípios dos estados do **Rio Grande do Norte (`24`)**, **Ceará (`23`)** e **Paraíba (`25`)** (574 municípios ao todo), obtém suas coordenadas via `ibgeBuscarMunicipio` e calcula a matriz de distâncias geográficas (Haversine) entre todos os pares, permitindo conexões interestaduais. Sobre o grafo não direcionado filtrado para arestas de até **30 km**, executa o **algoritmo de Dijkstra** a partir de **Pau dos Ferros** (`2409407`) até **João Pessoa** (`2507507`), reconstruindo a sequência de municípios de menor distância acumulada.

### Resultados Obtidos

Foi encontrada uma rota válida respeitando o limite de **30 km** por trecho, passando por 19 municípios (18 trechos):

| Trecho | Origem | Destino | Distância (km) |
| :---: | --- | --- | ---: |
| 1 | Pau dos Ferros | Antônio Martins | 29.05 |
| 2 | Antônio Martins | Catolé do Rocha | 26.66 |
| 3 | Catolé do Rocha | São Bento | 28.82 |
| 4 | São Bento | Serra Negra do Norte | 19.25 |
| 5 | Serra Negra do Norte | São João do Sabugi | 23.29 |
| 6 | São João do Sabugi | Várzea | 17.51 |
| 7 | Várzea | São José do Sabugi | 26.13 |
| 8 | São José do Sabugi | Equador | 18.73 |
| 9 | Equador | São Vicente do Seridó | 23.95 |
| 10 | São Vicente do Seridó | Olivedos | 22.60 |
| 11 | Olivedos | Pocinhos | 19.96 |
| 12 | Pocinhos | Montadas | 17.46 |
| 13 | Montadas | Matinhas | 19.11 |
| 14 | Matinhas | Juarez Távora | 22.08 |
| 15 | Juarez Távora | Gurinhém | 14.16 |
| 16 | Gurinhém | Riachão do Poço | 16.47 |
| 17 | Riachão do Poço | Cruz do Espírito Santo | 20.12 |
| 18 | Cruz do Espírito Santo | João Pessoa | 25.69 |

- **Distância total da menor rota:** **391,06 km**

### Compilação e Saída do Programa

```bash
gcc exercicios/ex06_menor_rota_dijkstra/main.c -Iinclude -Llib -libge -lm -o ex06 && LD_LIBRARY_PATH=./lib ./ex06
```

```text
menor rota encontrada:

Pau dos Ferros -> Antônio Martins: 29.05 km
Antônio Martins -> Catolé do Rocha: 26.66 km
Catolé do Rocha -> São Bento: 28.82 km
São Bento -> Serra Negra do Norte: 19.25 km
Serra Negra do Norte -> São João do Sabugi: 23.29 km
São João do Sabugi -> Várzea: 17.51 km
Várzea -> São José do Sabugi: 26.13 km
São José do Sabugi -> Equador: 18.73 km
Equador -> São Vicente do Seridó: 23.95 km
São Vicente do Seridó -> Olivedos: 22.60 km
Olivedos -> Pocinhos: 19.96 km
Pocinhos -> Montadas: 17.46 km
Montadas -> Matinhas: 19.11 km
Matinhas -> Juarez Távora: 22.08 km
Juarez Távora -> Gurinhém: 14.16 km
Gurinhém -> Riachão do Poço: 16.47 km
Riachão do Poço -> Cruz do Espírito Santo: 20.12 km
Cruz do Espírito Santo -> João Pessoa: 25.69 km

distancia total: 391.06 km
```

---

## Questão 7 — Município com mais vizinhos por estado

**Código-fonte:** `exercicios/ex07_mais_vizinhos_uf/main.c`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** Concluída.

### Procedimento (Grafo nacional com arestas ≤ 15 km)

O programa coleta todos os municípios brasileiros retornados por `ibgeListarMunicipios` (5.571 códigos) e consulta as coordenadas de cada um via `ibgeBuscarMunicipio`. O município `5101837` (Boa Esperança do Norte/MT, incorporado recentemente à base do IBGE com `"microrregiao": null`) retorna erro de formato na `libibge` e é ignorado com aviso, prosseguindo com os **5.570 municípios** válidos.

Para cada par de municípios `(i, j)` em todo o país (sem restringir à mesma UF), calcula-se a distância de Haversine; quando `distancia <= 15 km`, incrementa-se o grau (`vizinhos`) de ambos os vértices e, caso pertençam a UFs distintas (`codigos[i] / 100000 != codigos[j] / 100000`), contabiliza-se em `vizinhos_outra_uf`. Por fim, determina-se o maior grau de cada UF e exibem-se todos os municípios empatados nesse máximo.

### Resultados Obtidos

| UF | Município(s) com Mais Vizinhos | Código IBGE | Total de Vizinhos (≤ 15 km) | Vizinhos em Outra UF |
| :---: | --- | ---: | ---: | ---: |
| RO | *Empate entre todos os 52 municípios do estado* | — | 0 | 0 |
| AC | *Empate entre todos os 22 municípios do estado* | — | 0 | 0 |
| AM | Nhamundá | `1303007` | 1 | 1 |
| RR | *Empate entre todos os 15 municípios do estado* | — | 0 | 0 |
| PA | Ananindeua | `1500800` | 3 | 0 |
| AP | Itaubal | `1600253` | 1 | 0 |
| AP | Macapá | `1600303` | 1 | 0 |
| TO | Combinado | `1705557` | 2 | 1 |
| TO | Novo Alegre | `1715150` | 2 | 1 |
| MA | Bernardo do Mearim | `2101939` | 2 | 0 |
| MA | Esperantinópolis | `2104008` | 2 | 0 |
| MA | Igarapé Grande | `2105203` | 2 | 0 |
| MA | Lago do Junco | `2105807` | 2 | 0 |
| MA | Lago dos Rodrigues | `2105948` | 2 | 0 |
| MA | Luís Domingues | `2106201` | 2 | 0 |
| MA | Matinha | `2106508` | 2 | 0 |
| MA | Olinda Nova do Maranhão | `2107456` | 2 | 0 |
| MA | Paço do Lumiar | `2107506` | 2 | 0 |
| MA | Pedreiras | `2108207` | 2 | 0 |
| MA | São Bento | `2110500` | 2 | 0 |
| MA | São Vicente Ferrer | `2111706` | 2 | 0 |
| MA | Trizidela do Vale | `2112233` | 2 | 0 |
| PI | Lagoinha do Piauí | `2205540` | 5 | 0 |
| CE | Acarape | `2300150` | 3 | 0 |
| CE | Itaitinga | `2306256` | 3 | 0 |
| CE | Maracanaú | `2307650` | 3 | 0 |
| CE | Uruburetama | `2313807` | 3 | 0 |
| RN | Luís Gomes | `2407005` | 8 | 3 |
| PB | Lagoa de Dentro | `2508208` | 8 | 0 |
| PB | Lagoa Seca | `2508307` | 8 | 0 |
| PB | Pirpirituba | `2511806` | 8 | 0 |
| PE | Igarassu | `2606804` | 6 | 0 |
| AL | Belém | `2700805` | 4 | 0 |
| AL | Campestre | `2701357` | 4 | 1 |
| AL | Colônia Leopoldina | `2702108` | 4 | 2 |
| AL | Jacaré dos Homens | `2703403` | 4 | 0 |
| AL | Jundiá | `2703908` | 4 | 0 |
| AL | Mar Vermelho | `2704906` | 4 | 0 |
| AL | Monteirópolis | `2705408` | 4 | 0 |
| AL | Novo Lino | `2705606` | 4 | 1 |
| AL | Olho d'Água das Flores | `2705705` | 4 | 0 |
| AL | Porto de Pedras | `2707404` | 4 | 0 |
| AL | São Brás | `2708204` | 4 | 2 |
| AL | Tanque d'Arca | `2709004` | 4 | 0 |
| AL | Taquarana | `2709103` | 4 | 0 |
| SE | Divina Pastora | `2802007` | 7 | 0 |
| BA | Cruz das Almas | `2909802` | 5 | 0 |
| BA | Governador Mangabeira | `2911600` | 5 | 0 |
| BA | Muniz Ferreira | `2922201` | 5 | 0 |
| MG | Guarará | `3128501` | 6 | 0 |
| MG | São José da Lapa | `3162955` | 6 | 0 |
| ES | Apiacá | `3200508` | 3 | 1 |
| ES | Bom Jesus do Norte | `3201100` | 3 | 1 |
| ES | São José do Calçado | `3204807` | 3 | 1 |
| RJ | Mesquita | `3302858` | 5 | 0 |
| SP | Carapicuíba | `3510609` | 7 | 0 |
| SP | Itapevi | `3522505` | 7 | 0 |
| SP | Jandira | `3525003` | 7 | 0 |
| SP | Suzano | `3552502` | 7 | 0 |
| PR | Doutor Camargo | `4107306` | 4 | 0 |
| PR | Flórida | `4108106` | 4 | 0 |
| PR | Indianópolis | `4110409` | 4 | 0 |
| PR | Japurá | `4112405` | 4 | 0 |
| PR | Ourizona | `4117404` | 4 | 0 |
| PR | São Manoel do Paraná | `4125555` | 4 | 0 |
| SC | Bom Jesus do Oeste | `4202578` | 8 | 0 |
| SC | Sul Brasil | `4217758` | 8 | 0 |
| RS | Bom Princípio | `4302352` | 9 | 0 |
| RS | Lindolfo Collor | `4311627` | 9 | 0 |
| RS | Presidente Lucena | `4315149` | 9 | 0 |
| RS | Tupandi | `4322251` | 9 | 0 |
| MS | *Empate entre todos os 79 municípios do estado* | — | 0 | 0 |
| MT | *Empate entre todos os 141 municípios do estado* | — | 0 | 0 |
| GO | Nova Veneza | `5215009` | 4 | 0 |
| DF | Brasília | `5300108` | 0 | 0 |

> **Observação:** em estados com municípios territorialmente extensos (RO, AC, RR, MS e MT), nenhum par de centros de caixa envolvente fica a ≤ 15 km, resultando em grau máximo `0` (empate entre todos os municípios do estado). O maior grau do país foi **9 vizinhos** no **RS** (Bom Princípio, Lindolfo Collor, Presidente Lucena e Tupandi).

### Compilação e Saída do Programa

```bash
gcc exercicios/ex07_mais_vizinhos_uf/main.c -Iinclude -Llib -libge -lm -o ex07 && LD_LIBRARY_PATH=./lib ./ex07
```

```text
Aviso: pulando municipio 5101837 (erro na API).
municipios carregados: 5571/5571

municipios com mais vizinhos por estado:
(... saída resumida na tabela acima para todas as 27 UFs ...)
```

---

## Questão 8 — Caixeiro viajante com municípios iniciados por A ou B

**Código-fonte:** `exercicios/ex08_caixeiro_viajante/main.c`  
**Responsável:** Enthony Araujo de Oliveira  
**Status:** Concluída.

### Procedimento (Grafo completo com 19 municípios do RN, partindo de Acari)

O programa consulta via `ibgeBuscarMunicipio` os **19 municípios do Rio Grande do Norte** iniciados pelas letras A ou B (partindo de **Acari**, código `2400109`), monta um **grafo completo** com as distâncias geográficas (Haversine) entre todos os pares e resolve o Problema do Caixeiro Viajante (TSP) de forma exata utilizando **programação dinâmica com máscara de bits (algoritmo de Held-Karp)** (`2^18 = 262.144` estados), reconstruindo a rota ótima e exportando o percurso em formato KML (`rota.kml`).

### Resultados Obtidos

Ordem completa de visitação a partir de **Acari** até o retorno a **Acari**:

| Ordem | Origem | Destino | Distância (km) |
| :---: | --- | --- | ---: |
| 1 | Acari | Almino Afonso | 126.18 |
| 2 | Almino Afonso | Antônio Martins | 19.93 |
| 3 | Antônio Martins | Alexandria | 18.38 |
| 4 | Alexandria | Água Nova | 40.48 |
| 5 | Água Nova | Apodi | 81.40 |
| 6 | Apodi | Baraúna | 66.29 |
| 7 | Baraúna | Areia Branca | 69.37 |
| 8 | Areia Branca | Assú | 63.45 |
| 9 | Assú | Alto do Rodrigues | 44.81 |
| 10 | Alto do Rodrigues | Afonso Bezerra | 16.26 |
| 11 | Afonso Bezerra | Angicos | 22.97 |
| 12 | Angicos | Bento Fernandes | 80.82 |
| 13 | Bento Fernandes | Bom Jesus | 42.94 |
| 14 | Bom Jesus | Arez | 47.92 |
| 15 | Arez | Baía Formosa | 30.33 |
| 16 | Baía Formosa | Brejinho | 43.86 |
| 17 | Brejinho | Barcelona | 65.52 |
| 18 | Barcelona | Bodó | 56.22 |
| 19 | Bodó | Acari | 56.67 |

- **Distância total da menor rota (Haversine):** **993,81 km**

### Visualização no Mapa e Comparação com Distância Rodoviária

O percurso completo foi exportado para o arquivo [`rota.kml`](rota.kml) (compatível com Google Earth e Google My Maps), contendo os 19 marcadores numerados na ordem de visitação e a polilinha fechando o ciclo em Acari.

A distância total de **993,81 km** representa a soma das distâncias em linha reta sobre a esfera terrestre (Haversine) entre os centros aproximados das malhas municipais. Em um trajeto rodoviário real (como o exibido no Google Maps), a distância percorrida é significativamente maior devido ao traçado das rodovias, curvas, contornos geográficos e deslocamento até as sedes urbanas.

### Compilação e Saída do Programa

```bash
gcc exercicios/ex08_caixeiro_viajante/main.c -Iinclude -Llib -libge -lm -O2 -o ex08 && LD_LIBRARY_PATH=./lib ./ex08
```

```text
menor rota encontrada:

Acari -> Almino Afonso: 126.18 km
Almino Afonso -> Antônio Martins: 19.93 km
Antônio Martins -> Alexandria: 18.38 km
Alexandria -> Água Nova: 40.48 km
Água Nova -> Apodi: 81.40 km
Apodi -> Baraúna: 66.29 km
Baraúna -> Areia Branca: 69.37 km
Areia Branca -> Assú: 63.45 km
Assú -> Alto do Rodrigues: 44.81 km
Alto do Rodrigues -> Afonso Bezerra: 16.26 km
Afonso Bezerra -> Angicos: 22.97 km
Angicos -> Bento Fernandes: 80.82 km
Bento Fernandes -> Bom Jesus: 42.94 km
Bom Jesus -> Arez: 47.92 km
Arez -> Baía Formosa: 30.33 km
Baía Formosa -> Brejinho: 43.86 km
Brejinho -> Barcelona: 65.52 km
Barcelona -> Bodó: 56.22 km
Bodó -> Acari: 56.67 km

distancia total: 993.81 km
mapa salvo em rota.kml
```
