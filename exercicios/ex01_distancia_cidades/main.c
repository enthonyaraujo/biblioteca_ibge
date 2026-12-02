#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "haversine.h"
#include "ibge_api.h"
#include "uf.h"

#define CODIGO_PAU_DOS_FERROS 2409407
#define CODIGO_MOSSORO 2408003
#define MAX_TENTATIVAS 3
#define CAPACIDADE_INICIAL_BRASIL 6000
#define LARGURA_COLUNA_UF 19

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

/* Limpa o terminal usando sequencias ANSI e posiciona o cursor no topo. */
static void limparTerminal(void) {
    printf("\033[H\033[2J\033[3J");
    fflush(stdout);
}

/* Imprime texto UTF-8 alinhado a esquerda contando caracteres visiveis. */
static void imprimirAlinhadoUtf8(const char *texto, int largura) {
    int visiveis = 0;

    for (size_t i = 0; texto[i] != '\0'; i++) {
        if (((unsigned char)texto[i] & 0xC0) != 0x80) {
            visiveis++;
        }
    }

    printf("%s", texto);
    for (int i = visiveis; i < largura; i++) {
        putchar(' ');
    }
}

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

static void exibirMunicipio(const Municipio *municipio) {
    printf("Nome: %s (%s)\n", municipio->nome, municipio->uf);
    printf("Codigo IBGE: %d\n", municipio->codigo);
    printf("Latitude: %.6f\n", municipio->latitude);
    printf("Longitude: %.6f\n", municipio->longitude);
}

static void exibirResultadoDistancia(const Municipio *cidade1,
                                     const Municipio *cidade2) {
    double distanciaKm = calcularDistanciaHaversine(
        cidade1->latitude, cidade1->longitude,
        cidade2->latitude, cidade2->longitude);

    printf("=== Exercicio 1: Distancia entre duas cidades ===\n\n");

    printf("Municipio 1:\n");
    exibirMunicipio(cidade1);

    printf("\nMunicipio 2:\n");
    exibirMunicipio(cidade2);

    printf("\nDistancia geografica (Haversine): %.2f km\n\n", distanciaKm);
    printf("Observacao: este valor representa a distancia de grande circulo "
           "(em linha reta sobre a superficie esferica da Terra, com R = %.0f km), "
           "calculada a partir do centro aproximado da caixa envolvente de cada "
           "municipio, e NAO corresponde a distancia percorrida por rodovias.\n",
           RAIO_TERRA_KM);
}

/* Le uma linha de stdin, descartando excessos e removendo espacos nas pontas. */
static int lerLinhaLimpa(char *buffer, size_t tamanho) {
    if (fgets(buffer, (int)tamanho, stdin) == NULL) {
        return 0;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    while (len > 0 && isspace((unsigned char)buffer[len - 1])) {
        buffer[--len] = '\0';
    }

    size_t inicio = 0;
    while (buffer[inicio] != '\0' && isspace((unsigned char)buffer[inicio])) {
        inicio++;
    }

    if (inicio > 0) {
        memmove(buffer, buffer + inicio, len - inicio + 1);
    }

    return 1;
}

/* Pergunta ao usuario Sim/Nao. Retorna 1 para Sim e 0 para Nao ou EOF. */
static int perguntarSimOuNao(const char *mensagem) {
    char resposta[64];

    printf("\n%s", mensagem);
    fflush(stdout);

    while (1) {
        if (!lerLinhaLimpa(resposta, sizeof(resposta))) {
            putchar('\n');
            return 0;
        }

        for (size_t i = 0; resposta[i] != '\0'; i++) {
            unsigned char c = (unsigned char)resposta[i];
            if (c < 128) {
                resposta[i] = (char)tolower(c);
            }
        }

        if (strcmp(resposta, "s") == 0 ||
            strcmp(resposta, "sim") == 0 ||
            strcmp(resposta, "1") == 0) {
            return 1;
        }

        if (strcmp(resposta, "n") == 0 ||
            strcmp(resposta, "nao") == 0 ||
            strcmp(resposta, "não") == 0 ||
            strcmp(resposta, "0") == 0) {
            return 0;
        }

        printf("Resposta invalida. Digite Sim ou Nao: ");
        fflush(stdout);
    }
}

/* Le um inteiro valido no intervalo [min, max]. Retorna 0 apenas em EOF. */
static int lerOpcaoNumerica(const char *prompt, int min, int max, int *opcao) {
    char linha[64];

    printf("\n%s", prompt);
    fflush(stdout);

    while (1) {
        if (!lerLinhaLimpa(linha, sizeof(linha))) {
            putchar('\n');
            return 0;
        }

        if (linha[0] != '\0') {
            char *fim = NULL;
            errno = 0;
            long valor = strtol(linha, &fim, 10);

            if (errno == 0 && fim != linha && *fim == '\0' &&
                valor >= min && valor <= max && valor <= INT_MAX) {
                *opcao = (int)valor;
                return 1;
            }
        }

        printf("Opcao invalida. Digite um numero entre %d e %d: ", min, max);
        fflush(stdout);
    }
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
    printf("\nCarregando lista de municipios do IBGE...\n");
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

static void exibirListaEstados(void) {
    int totalUfs = 0;
    const UnidadeFederativa *ufs = obterListaUfs(&totalUfs);

    for (int i = 0; i < totalUfs; i++) {
        printf("%2d - ", i + 1);
        imprimirAlinhadoUtf8(ufs[i].nome, LARGURA_COLUNA_UF);
        printf(" | %s\n", ufs[i].sigla);
    }
}

/*
 * Exibe a lista de estados e depois os municipios do estado escolhido.
 * Retorna 1 se um municipio foi escolhido ou 0 se o usuario cancelou.
 */
static int selecionarMunicipioInterativo(
    const ListaMunicipiosBrasil *brasil,
    int numeroCidade,
    const MunicipioResumo *cidade1Selecionada,
    const UnidadeFederativa *uf1Selecionada,
    MunicipioResumo *escolhido,
    const UnidadeFederativa **ufEscolhida) {

    int totalUfs = 0;
    const UnidadeFederativa *ufs = obterListaUfs(&totalUfs);

    const MunicipioResumo **filtrados = malloc(
        (size_t)brasil->quantidade * sizeof(*filtrados));
    if (filtrados == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente para filtrar municipios.\n");
        return 0;
    }

    while (1) {
        int opcaoEstado = 0;
        char promptEstado[96];

        limparTerminal();

        if (cidade1Selecionada != NULL && uf1Selecionada != NULL) {
            printf("Cidade 1: %s (%s)\n\n",
                   cidade1Selecionada->nome, uf1Selecionada->sigla);
        }

        printf("=== Selecione o estado da Cidade %d ===\n\n", numeroCidade);
        exibirListaEstados();

        snprintf(promptEstado, sizeof(promptEstado),
                 "Digite o numero do estado (1 a %d, ou 0 para cancelar): ",
                 totalUfs);

        if (!lerOpcaoNumerica(promptEstado, 0, totalUfs, &opcaoEstado) ||
            opcaoEstado == 0) {
            free(filtrados);
            return 0;
        }

        const UnidadeFederativa *ufAtual = &ufs[opcaoEstado - 1];
        int totalFiltrados = 0;

        for (int i = 0; i < brasil->quantidade; i++) {
            if (brasil->itens[i].codigo / 100000 == ufAtual->codigoUf) {
                filtrados[totalFiltrados++] = &brasil->itens[i];
            }
        }

        if (totalFiltrados == 0) {
            fprintf(stderr, "Nenhum municipio encontrado para %s.\n",
                    ufAtual->nome);
            continue;
        }

        limparTerminal();

        if (cidade1Selecionada != NULL && uf1Selecionada != NULL) {
            printf("Cidade 1: %s (%s)\n",
                   cidade1Selecionada->nome, uf1Selecionada->sigla);
        }

        printf("Estado selecionado (Cidade %d): %s (%s)\n\n",
               numeroCidade, ufAtual->nome, ufAtual->sigla);
        printf("=== Selecione o municipio da Cidade %d ===\n\n", numeroCidade);

        for (int i = 0; i < totalFiltrados; i++) {
            printf("%3d - %s\n", i + 1, filtrados[i]->nome);
        }

        char promptMunicipio[96];
        int opcaoMunicipio = 0;
        snprintf(promptMunicipio, sizeof(promptMunicipio),
                 "Digite o numero do municipio (1 a %d, ou 0 para trocar o estado): ",
                 totalFiltrados);

        if (!lerOpcaoNumerica(promptMunicipio, 0, totalFiltrados, &opcaoMunicipio)) {
            free(filtrados);
            return 0;
        }

        if (opcaoMunicipio == 0) {
            continue;
        }

        *escolhido = *filtrados[opcaoMunicipio - 1];
        *ufEscolhida = ufAtual;
        free(filtrados);
        return 1;
    }
}

static int consultarEExibirDistancia(int codigo1, int codigo2,
                                     int limparAntesDeExibir) {
    Municipio cidade1;
    Municipio cidade2;
    IbgeStatus status;

    status = buscarMunicipioComTentativas(codigo1, &cidade1);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar municipio %d: %s\n",
                codigo1, ibgeStatusMensagem(status));
        return 0;
    }

    status = buscarMunicipioComTentativas(codigo2, &cidade2);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar municipio %d: %s\n",
                codigo2, ibgeStatusMensagem(status));
        return 0;
    }

    if (limparAntesDeExibir) {
        limparTerminal();
    }

    exibirResultadoDistancia(&cidade1, &cidade2);
    return 1;
}

int main(void) {
    ListaMunicipiosBrasil listaBrasil = {0};

    if (!consultarEExibirDistancia(CODIGO_PAU_DOS_FERROS, CODIGO_MOSSORO, 0)) {
        return 1;
    }

    while (perguntarSimOuNao(
        "Quer consultar a distancia entre outras cidades? (Sim/Nao): ")) {
        MunicipioResumo cidade1Resumo;
        MunicipioResumo cidade2Resumo;
        const UnidadeFederativa *uf1 = NULL;
        const UnidadeFederativa *uf2 = NULL;

        if (listaBrasil.quantidade == 0 &&
            !carregarMunicipiosBrasil(&listaBrasil)) {
            free(listaBrasil.itens);
            return 1;
        }

        if (!selecionarMunicipioInterativo(
                &listaBrasil, 1, NULL, NULL, &cidade1Resumo, &uf1)) {
            limparTerminal();
            printf("Selecao cancelada.\n");
            continue;
        }

        if (!selecionarMunicipioInterativo(
                &listaBrasil, 2, &cidade1Resumo, uf1, &cidade2Resumo, &uf2)) {
            limparTerminal();
            printf("Selecao cancelada.\n");
            continue;
        }

        limparTerminal();
        printf("Consultando coordenadas de %s (%s) e %s (%s)...\n",
               cidade1Resumo.nome, uf1->sigla,
               cidade2Resumo.nome, uf2->sigla);
        fflush(stdout);

        if (!consultarEExibirDistancia(cidade1Resumo.codigo,
                                       cidade2Resumo.codigo, 1)) {
            free(listaBrasil.itens);
            return 1;
        }
    }

    free(listaBrasil.itens);
    return 0;
}
