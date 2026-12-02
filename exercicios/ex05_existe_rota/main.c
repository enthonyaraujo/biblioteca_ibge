#include <stdio.h>
#include <math.h>
#include "ibge_api.h"

#define max 256
#define pi 3.141592653589793
#define raio_da_terra 6371.0
#define distancia_cidades 20.0 // distancia maxima permitida entre cidades

Municipio cidades[max]; // vetor que guarda os dados de cada municipio 
int codigos[max]; // vetor que guarda os codigos do IBGE de cada municipio
int quantidade = 0; // quantidade de municipios coletados

double grafo[max][max];
int visitado[max];
int caminho[max];

// coleta os municipios do rn
int coletar_municipio(int codigo, const char *nome, void *contexto) {
    if (codigo / 100000 == 24) { // o codigo 24 indica o RN
        if (quantidade >= max) { 
            return 0;
        }

        codigos[quantidade] = codigo;
        quantidade++;
    }

    return 1;
}

// busca uma rota utilizando recursividade
int dfs(int atual, int destino, int nivel) {
    visitado[atual] = 1;
    caminho[nivel] = atual;

    // verifica se chegou ao destino
    if (atual == destino) {
        printf("existe uma rota!\n");

        for (int i = 0; i <= nivel; i++) {
            printf("%s\n", cidades[caminho[i]].nome);
        }

        return 1;
    }

    // percorre os municipios vizinhos
    for (int i = 0; i < quantidade; i++) {
        if (grafo[atual][i] >= 0 && !visitado[i]) {
            if (dfs(i, destino, nivel + 1)) {
                return 1;
            }
        }
    }

    return 0;
}

int main(void) {
    int origem = -1;
    int destino = -1;

    // coleta os codigos dos municipios do RN
    if (ibgeListarMunicipios(coletar_municipio, NULL) != IBGE_OK) {
        return 1;
    }

    // busca os dados dos municipios
    for (int i = 0; i < quantidade; i++) {
        if (ibgeBuscarMunicipio(codigos[i], &cidades[i]) != IBGE_OK) {
            return 1;
        }

        // identifica pau dos ferros
        if (codigos[i] == 2409407) {
            origem = i;
        }

        // identifica natal
        if (codigos[i] == 2408102) {
            destino = i;
        }
    }

    // verifica se os municipios foram encontrados
    if (origem == -1 || destino == -1) {
        printf("municipio nao encontrado.\n");
        return 1;
    }

    // constroi o grafo
    for (int i = 0; i < quantidade; i++) {
        for (int j = i + 1; j < quantidade; j++) {

            // converte as coordenadas para radianos
            double lat1 = cidades[i].latitude * pi / 180;
            double lat2 = cidades[j].latitude * pi / 180;
            double lon1 = cidades[i].longitude * pi / 180;
            double lon2 = cidades[j].longitude * pi / 180;

            // calcula a distancia entre os municipios
            double a = pow(sin((lat2 - lat1) / 2), 2)
                     + cos(lat1) * cos(lat2)
                     * pow(sin((lon2 - lon1) / 2), 2);

            a = fmin(a, 1.0);

            double distancia = raio_da_terra * 2 *
                               atan2(sqrt(a), sqrt(1 - a));

            // verifica se existe conexao
            if (distancia <= distancia_cidades) {
                grafo[i][j] = distancia;
                grafo[j][i] = distancia;
            } else {
                grafo[i][j] = -1;
                grafo[j][i] = -1;
            }
        }
    }

    // verifica se existe uma rota
    if (!dfs(origem, destino, 0)) {
        printf("nao existe rota entre as cidades.\n");
    }

    return 0;
}