#include <stdio.h>
#include <stdlib.h>

#include "cache.h"
#include "haversine.h"
#include "ibge_api.h"

#define CODIGO_PAU_DOS_FERROS 2409407
#define UF_CE 23
#define UF_RN 24
#define UF_PB 25

/* RN (167) + PB (223) + CE (184) = 574 municipios; 1024 oferece margem segura. */
#define MAX_MUNICIPIOS 1024
#define TOP_MAIS_PROXIMAS 10
#define MAX_TENTATIVAS 5

typedef struct {
    int codigos[MAX_MUNICIPIOS];
    int quantidade;
    int excedeuCapacidade;
} ListaCodigos;

typedef struct {
    Municipio municipio;
    double distanciaKm;
} DistanciaMunicipio;

/* Callback usada por ibgeListarMunicipios para filtrar apenas RN, PB e CE. */
static int coletarCodigosEstados(int codigo, const char *nome, void *contexto) {
    ListaCodigos *lista = (ListaCodigos *)contexto;
    int codigoUf = codigo / 100000;

    (void)nome;

    if (codigoUf != UF_RN && codigoUf != UF_PB && codigoUf != UF_CE) {
        return 1;
    }

    /* Exclui a propria cidade de referencia (Pau dos Ferros). */
    if (codigo == CODIGO_PAU_DOS_FERROS) {
        return 1;
    }

    if (lista->quantidade >= MAX_MUNICIPIOS) {
        lista->excedeuCapacidade = 1;
        return 0;
    }

    lista->codigos[lista->quantidade] = codigo;
    lista->quantidade++;
    return 1;
}

/* Funcao de comparacao para ordenar os pares (municipio, distancia) em ordem crescente. */
static int compararPorDistancia(const void *a, const void *b) {
    const DistanciaMunicipio *itemA = (const DistanciaMunicipio *)a;
    const DistanciaMunicipio *itemB = (const DistanciaMunicipio *)b;

    if (itemA->distanciaKm < itemB->distanciaKm) {
        return -1;
    }
    if (itemA->distanciaKm > itemB->distanciaKm) {
        return 1;
    }
    return itemA->municipio.codigo - itemB->municipio.codigo;
}

int main(void) {
    Municipio pauDosFerros;
    ListaCodigos lista = {0};
    DistanciaMunicipio resultados[MAX_MUNICIPIOS];
    CacheMunicipios cache;
    IbgeStatus status;

    cacheInicializar(&cache);
    if (!cacheCarregar(&cache, CACHE_MUNICIPIOS_ARQUIVO)) {
        fprintf(stderr, "Erro ao carregar cache de municipios.\n");
        cacheLiberar(&cache);
        return 1;
    }

    status = obterMunicipioComCache(
        &cache, CACHE_MUNICIPIOS_ARQUIVO,
        CODIGO_PAU_DOS_FERROS, &pauDosFerros, MAX_TENTATIVAS);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Pau dos Ferros (%d): %s\n",
                CODIGO_PAU_DOS_FERROS, ibgeStatusMensagem(status));
        cacheLiberar(&cache);
        return 1;
    }

    status = ibgeListarMunicipios(coletarCodigosEstados, &lista);
    if (status != IBGE_OK) {
        if (lista.excedeuCapacidade) {
            fprintf(stderr, "Erro: limite de %d municipios excedido.\n",
                    MAX_MUNICIPIOS);
        } else {
            fprintf(stderr, "Erro ao listar municipios: %s\n",
                    ibgeStatusMensagem(status));
        }
        cacheLiberar(&cache);
        return 1;
    }

    for (int i = 0; i < lista.quantidade; i++) {
        Municipio atual;

        fprintf(stderr, "\rConsultando municipios (RN, PB, CE): %d/%d",
                i + 1, lista.quantidade);
        fflush(stderr);

        status = obterMunicipioComCache(
            &cache, CACHE_MUNICIPIOS_ARQUIVO,
            lista.codigos[i], &atual, MAX_TENTATIVAS);
        if (status != IBGE_OK) {
            fprintf(stderr, "\nErro ao consultar municipio %d: %s\n",
                    lista.codigos[i], ibgeStatusMensagem(status));
            cacheLiberar(&cache);
            return 1;
        }

        resultados[i].municipio = atual;
        resultados[i].distanciaKm = calcularDistanciaHaversine(
            pauDosFerros.latitude, pauDosFerros.longitude,
            atual.latitude, atual.longitude);
    }
    fprintf(stderr, "\n");

    cacheLiberar(&cache);

    qsort(resultados, (size_t)lista.quantidade, sizeof(DistanciaMunicipio),
          compararPorDistancia);

    int limiteExibicao = lista.quantidade < TOP_MAIS_PROXIMAS
                             ? lista.quantidade
                             : TOP_MAIS_PROXIMAS;

    printf("=== Exercicio 2: 10 cidades mais proximas de Pau dos Ferros ===\n\n");
    printf("Cidade de referencia: %s (%s) - Codigo IBGE: %d\n",
           pauDosFerros.nome, pauDosFerros.uf, pauDosFerros.codigo);
    printf("Coordenadas: latitude %.6f, longitude %.6f\n",
           pauDosFerros.latitude, pauDosFerros.longitude);
    printf("Total de municipios analisados (RN, PB e CE, exceto Pau dos Ferros): %d\n\n",
           lista.quantidade);

    printf("Pos | Codigo IBGE | UF | Distancia (km) | Municipio\n");
    printf("----+-------------+----+----------------+------------------------------\n");

    for (int i = 0; i < limiteExibicao; i++) {
        printf("%3d | %11d | %2s | %14.2f | %s\n",
               i + 1,
               resultados[i].municipio.codigo,
               resultados[i].municipio.uf,
               resultados[i].distanciaKm,
               resultados[i].municipio.nome);
    }

    return 0;
}
