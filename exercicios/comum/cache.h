#ifndef CACHE_H
#define CACHE_H

#include "ibge_api.h"

#define CACHE_MUNICIPIOS_ARQUIVO "exercicios/comum/cache_municipios.tsv"

typedef struct {
    Municipio *itens;
    int quantidade;
    int capacidade;
} CacheMunicipios;

/* Inicializa uma estrutura de cache vazia. */
void cacheInicializar(CacheMunicipios *cache);

/* Libera a memoria alocada pelo cache. */
void cacheLiberar(CacheMunicipios *cache);

/*
 * Carrega municipios previamente salvos no arquivo TSV.
 * Se o arquivo ainda nao existir, retorna 1 com o cache vazio.
 */
int cacheCarregar(CacheMunicipios *cache, const char *caminhoArquivo);

/* Procura um municipio pelo codigo IBGE no cache em memoria. */
const Municipio *cacheBuscarPorCodigo(const CacheMunicipios *cache, int codigo);

/*
 * Obtem um municipio usando o cache local quando disponivel; caso contrario,
 * consulta `ibgeBuscarMunicipio` (com novas tentativas) e salva no arquivo.
 */
IbgeStatus obterMunicipioComCache(CacheMunicipios *cache,
                                  const char *caminhoArquivo,
                                  int codigo,
                                  Municipio *destino,
                                  int maxTentativas);

#endif
