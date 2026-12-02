#include "cache.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CACHE_CAPACIDADE_INICIAL 600

static int cacheInserirMemoria(CacheMunicipios *cache, const Municipio *m) {
    if (cache->quantidade >= cache->capacidade) {
        int novaCapacidade = cache->capacidade == 0
                                 ? CACHE_CAPACIDADE_INICIAL
                                 : cache->capacidade * 2;
        Municipio *novoBloco = realloc(
            cache->itens, (size_t)novaCapacidade * sizeof(Municipio));
        if (novoBloco == NULL) {
            return 0;
        }
        cache->itens = novoBloco;
        cache->capacidade = novaCapacidade;
    }

    cache->itens[cache->quantidade++] = *m;
    return 1;
}

void cacheInicializar(CacheMunicipios *cache) {
    cache->itens = NULL;
    cache->quantidade = 0;
    cache->capacidade = 0;
}

void cacheLiberar(CacheMunicipios *cache) {
    free(cache->itens);
    cache->itens = NULL;
    cache->quantidade = 0;
    cache->capacidade = 0;
}

int cacheCarregar(CacheMunicipios *cache, const char *caminhoArquivo) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    char linha[512];

    if (arquivo == NULL) {
        return 1;
    }

    while (fgets(linha, (int)sizeof(linha), arquivo) != NULL) {
        Municipio m;
        memset(&m, 0, sizeof(m));

        if (sscanf(linha, "%d\t%2[^\t]\t%lf\t%lf\t%127[^\r\n]",
                   &m.codigo, m.uf, &m.latitude, &m.longitude, m.nome) == 5) {
            if (cacheBuscarPorCodigo(cache, m.codigo) == NULL) {
                if (!cacheInserirMemoria(cache, &m)) {
                    fclose(arquivo);
                    return 0;
                }
            }
        }
    }

    fclose(arquivo);
    return 1;
}

const Municipio *cacheBuscarPorCodigo(const CacheMunicipios *cache, int codigo) {
    for (int i = 0; i < cache->quantidade; i++) {
        if (cache->itens[i].codigo == codigo) {
            return &cache->itens[i];
        }
    }
    return NULL;
}

static void cacheAnexarNoArquivo(const char *caminhoArquivo, const Municipio *m) {
    FILE *arquivo = fopen(caminhoArquivo, "a");
    if (arquivo == NULL) {
        return;
    }

    fprintf(arquivo, "%d\t%s\t%.6f\t%.6f\t%s\n",
            m->codigo, m->uf, m->latitude, m->longitude, m->nome);
    fclose(arquivo);
}

IbgeStatus obterMunicipioComCache(CacheMunicipios *cache,
                                  const char *caminhoArquivo,
                                  int codigo,
                                  Municipio *destino,
                                  int maxTentativas) {
    const Municipio *emCache = cacheBuscarPorCodigo(cache, codigo);
    if (emCache != NULL) {
        *destino = *emCache;
        return IBGE_OK;
    }

    IbgeStatus status = IBGE_ERRO_CONEXAO;
    for (int tentativa = 0; tentativa < maxTentativas; tentativa++) {
        status = ibgeBuscarMunicipio(codigo, destino);
        if (status == IBGE_OK) {
            cacheInserirMemoria(cache, destino);
            cacheAnexarNoArquivo(caminhoArquivo, destino);
            return IBGE_OK;
        }
    }

    return status;
}
