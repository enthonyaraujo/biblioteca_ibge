#include <stdio.h>

#include "cache.h"
#include "haversine.h"
#include "ibge_api.h"

#define CODIGO_MOSSORO 2408003
#define CODIGO_PAU_DOS_FERROS 2409407
#define UF_RN 24

#define RAIO_MAXIMO_KM 100.0
/* O RN possui 167 municipios; 256 oferece margem segura. */
#define MAX_MUNICIPIOS_RN 256
#define MAX_TENTATIVAS 5

typedef struct {
    int codigos[MAX_MUNICIPIOS_RN];
    int quantidade;
    int excedeuCapacidade;
} ListaCodigos;

typedef struct {
    Municipio municipio;
    double distMossoroKm;
    double distPauDosFerrosKm;
} MunicipioNoRaio;

/* Callback usada por ibgeListarMunicipios para coletar apenas municipios do RN. */
static int coletarCodigosRN(int codigo, const char *nome, void *contexto) {
    ListaCodigos *lista = (ListaCodigos *)contexto;
    int codigoUf = codigo / 100000;

    (void)nome;

    if (codigoUf != UF_RN) {
        return 1;
    }

    if (lista->quantidade >= MAX_MUNICIPIOS_RN) {
        lista->excedeuCapacidade = 1;
        return 0;
    }

    lista->codigos[lista->quantidade] = codigo;
    lista->quantidade++;
    return 1;
}

int main(void) {
    Municipio mossoro;
    Municipio pauDosFerros;
    ListaCodigos lista = {0};
    MunicipioNoRaio encontrados[MAX_MUNICIPIOS_RN];
    int totalEncontrados = 0;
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
        CODIGO_MOSSORO, &mossoro, MAX_TENTATIVAS);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Mossoro (%d): %s\n",
                CODIGO_MOSSORO, ibgeStatusMensagem(status));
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

    status = ibgeListarMunicipios(coletarCodigosRN, &lista);
    if (status != IBGE_OK) {
        if (lista.excedeuCapacidade) {
            fprintf(stderr, "Erro: limite de %d municipios excedido.\n",
                    MAX_MUNICIPIOS_RN);
        } else {
            fprintf(stderr, "Erro ao listar municipios: %s\n",
                    ibgeStatusMensagem(status));
        }
        cacheLiberar(&cache);
        return 1;
    }

    for (int i = 0; i < lista.quantidade; i++) {
        Municipio atual;

        fprintf(stderr, "\rConsultando municipios do RN: %d/%d",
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

        double distMossoro = calcularDistanciaHaversine(
            mossoro.latitude, mossoro.longitude,
            atual.latitude, atual.longitude);
        double distPauDosFerros = calcularDistanciaHaversine(
            pauDosFerros.latitude, pauDosFerros.longitude,
            atual.latitude, atual.longitude);

        if (distMossoro <= RAIO_MAXIMO_KM &&
            distPauDosFerros <= RAIO_MAXIMO_KM) {
            encontrados[totalEncontrados].municipio = atual;
            encontrados[totalEncontrados].distMossoroKm = distMossoro;
            encontrados[totalEncontrados].distPauDosFerrosKm = distPauDosFerros;
            totalEncontrados++;
        }
    }
    fprintf(stderr, "\n");

    cacheLiberar(&cache);

    printf("=== Exercicio 3: Municipios do RN em um raio de %.0f km ===\n\n",
           RAIO_MAXIMO_KM);
    printf("Referencia 1: %s (%s) - Codigo IBGE: %d (%.6f, %.6f)\n",
           mossoro.nome, mossoro.uf, mossoro.codigo,
           mossoro.latitude, mossoro.longitude);
    printf("Referencia 2: %s (%s) - Codigo IBGE: %d (%.6f, %.6f)\n",
           pauDosFerros.nome, pauDosFerros.uf, pauDosFerros.codigo,
           pauDosFerros.latitude, pauDosFerros.longitude);
    printf("Total de municipios do RN analisados: %d\n\n", lista.quantidade);

    printf("Codigo IBGE | Dist. Mossoro (km) | Dist. Pau dos Ferros (km) | Municipio\n");
    printf("------------+--------------------+---------------------------+------------------------------\n");

    for (int i = 0; i < totalEncontrados; i++) {
        printf("%11d | %18.2f | %25.2f | %s\n",
               encontrados[i].municipio.codigo,
               encontrados[i].distMossoroKm,
               encontrados[i].distPauDosFerrosKm,
               encontrados[i].municipio.nome);
    }

    printf("\nQuantidade de municipios encontrados: %d\n", totalEncontrados);

    return 0;
}
