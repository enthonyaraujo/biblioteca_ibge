/* 
gcc exercicios/prova/main.c -Iinclude -Llib -libge -lm -O2 -o prova
LD_LIBRARY_PATH=./lib ./prova
*/


#include <stdio.h>
#include <stdlib.h>

#include "ibge_api.h"

#define CODIGO_UF_PB 25
#define MAX_TENTATIVAS 3
#define CAPACIDADE_INICIAL_BRASIL 6000

typedef struct {
    int codigo;
    char nome[IBGE_NOME_TAMANHO];
} MunicipioResumo;

typedef struct {
    MunicipioResumo *itens;
    int quantidade;
    int capacidade;
    int erroMemoria;
} ListaMunicipiosBrasil;

/* Consulta um municipio com novas tentativas em caso de falha temporaria de rede. */
static IbgeStatus buscarMunicipioComTentativas(int codigo, Municipio *municipio) {
    IbgeStatus status = IBGE_ERRO_CONEXAO;

    for (int tentativa = 0; tentativa < MAX_TENTATIVAS; tentativa++) {
        status = ibgeBuscarMunicipio(codigo, municipio);
        if (status == IBGE_OK) {
            return IBGE_OK;
        }
    }

    return status;
}

/* Callback para armazenar todos os municipios retornados pela API em memoria. */
static int coletarMunicipioBrasil(int codigo, const char *nome, void *contexto) {
    ListaMunicipiosBrasil *lista = (ListaMunicipiosBrasil *)contexto;

    if (lista->quantidade >= lista->capacidade) {
        int novaCapacidade = lista->capacidade == 0
                                 ? CAPACIDADE_INICIAL_BRASIL
                                 : lista->capacidade * 2;
        MunicipioResumo *novoBloco = realloc(
            lista->itens, (size_t)novaCapacidade * sizeof(MunicipioResumo));

        if (novoBloco == NULL) {
            lista->erroMemoria = 1;
            return 0;
        }

        lista->itens = novoBloco;
        lista->capacidade = novaCapacidade;
    }

    MunicipioResumo *destino = &lista->itens[lista->quantidade];
    destino->codigo = codigo;
    snprintf(destino->nome, sizeof(destino->nome), "%s", nome);
    lista->quantidade++;
    return 1;
}

static int carregarMunicipiosBrasil(ListaMunicipiosBrasil *lista) {
    printf("Carregando lista de municipios do IBGE...\n");
    fflush(stdout);

    IbgeStatus status = ibgeListarMunicipios(coletarMunicipioBrasil, lista);
    if (status != IBGE_OK) {
        if (lista->erroMemoria) {
            fprintf(stderr, "Erro: memoria insuficiente ao carregar municipios.\n");
        } else {
            fprintf(stderr, "Erro ao listar municipios: %s\n",
                    ibgeStatusMensagem(status));
        }
        return 0;
    }

    return 1;
}

int main(void) {
    ListaMunicipiosBrasil listaBrasil = {0};

    if (!carregarMunicipiosBrasil(&listaBrasil)) {
        free(listaBrasil.itens);
        return 1;
    }

    printf("\n=== Municipios da Paraiba (PB) e suas coordenadas ===\n\n");

    int totalPb = 0;
    for (int i = 0; i < listaBrasil.quantidade; i++) {
        const MunicipioResumo *resumo = &listaBrasil.itens[i];
        if (resumo->codigo / 100000 != CODIGO_UF_PB) {
            continue;
        }

        totalPb++;
        Municipio municipio;
        IbgeStatus status = buscarMunicipioComTentativas(resumo->codigo, &municipio);
        if (status == IBGE_OK) {
            printf("%3d - %s (Codigo IBGE: %d) | Lat: %.6f | Lon: %.6f\n",
                   totalPb,
                   municipio.nome,
                   municipio.codigo,
                   municipio.latitude,
                   municipio.longitude);
        } else {
            fprintf(stderr,
                    "%3d - %s (Codigo IBGE: %d) | Erro ao consultar coordenadas: %s\n",
                    totalPb,
                    resumo->nome,
                    resumo->codigo,
                    ibgeStatusMensagem(status));
        }
        fflush(stdout);
    }

    printf("\nTotal de municipios encontrados na Paraiba (PB): %d\n", totalPb);

    free(listaBrasil.itens);
    return 0;
}
