#include <stdio.h>
#include <math.h>
#include "ibge_api.h"

#define max 700
#define pi 3.141592653589793
#define raio_da_terra 6371.0
#define limite 30.0

Municipio cidades[max];
int codigos[max];
int quantidade = 0;

double grafo[max][max];
double distancias[max];
int anterior[max];

// coleta os municipios do rn, ce e pb
int coletar_municipio(int codigo, const char *nome, void *contexto) {
    int uf = codigo / 100000;

    if (uf == 24 || uf == 23 || uf == 25) { // rn 24, ce 23 e pb 25
        if (quantidade >= max) {
            return 0;
        }

        codigos[quantidade] = codigo;
        quantidade++;
    }

    return 1;
}

// busca a menor rota utilizando dijkstra
double dijkstra(int origem, int destino, int buscar_limite) {
    int visitado[max] = {0};

    // inicializa as distancias e os antecessores
    for (int i = 0; i < quantidade; i++) {
        distancias[i] = INFINITY;
        anterior[i] = -1;
    }

    // a distancia da origem ate ela mesma e zero
    distancias[origem] = 0;

    for (int i = 0; i < quantidade; i++) {
        int atual = -1;

        // procura o municipio nao visitado com menor distancia
        for (int j = 0; j < quantidade; j++) {
            if (!visitado[j]) {
                if (atual == -1 || distancias[j] < distancias[atual]) {
                    atual = j;
                }
            }
        }

        // encerra caso nao existam municipios alcancaveis
        if (atual == -1 || isinf(distancias[atual])) {
            break;
        }

        // encerra caso tenha chegado ao destino
        if (atual == destino) {
            break;
        }

        visitado[atual] = 1;

        // verifica os municipios vizinhos
        for (int j = 0; j < quantidade; j++) {
            if (visitado[j]) {
                continue;
            }

            double peso = grafo[atual][j];
            double nova_distancia;

            if (buscar_limite) {

                // procura o menor limite capaz de conectar as cidades
                nova_distancia = fmax(distancias[atual], peso);

            } else {

                // ignora conexoes acima de 30 km
                if (peso > limite) {
                    continue;
                }

                // soma a distancia atual com a distancia do trecho
                nova_distancia = distancias[atual] + peso;
            }

            // atualiza caso encontre um caminho melhor
            if (nova_distancia < distancias[j]) {
                distancias[j] = nova_distancia;
                anterior[j] = atual;
            }
        }
    }

    return distancias[destino];
}

int main(void) {
    int origem = -1;
    int destino = -1;

    // coleta os codigos dos municipios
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

        // identifica joao pessoa
        if (codigos[i] == 2507507) {
            destino = i;
        }
    }

    // verifica se os municipios foram encontrados
    if (origem == -1 || destino == -1) {
        printf("municipio nao encontrado.\n");
        return 1;
    }

    // calcula as distancias entre os municipios
    for (int i = 0; i < quantidade; i++) {
        for (int j = i + 1; j < quantidade; j++) {

            // converte as coordenadas para radianos
            double lat1 = cidades[i].latitude * pi / 180;
            double lat2 = cidades[j].latitude * pi / 180;
            double lon1 = cidades[i].longitude * pi / 180;
            double lon2 = cidades[j].longitude * pi / 180;

            // calcula a distancia geografica
            double a = pow(sin((lat2 - lat1) / 2), 2)
                     + cos(lat1) * cos(lat2)
                     * pow(sin((lon2 - lon1) / 2), 2);

            a = fmin(a, 1.0);

            double distancia = raio_da_terra * 2 *
                               atan2(sqrt(a), sqrt(1 - a));

            // armazena a distancia nos dois sentidos
            grafo[i][j] = distancia;
            grafo[j][i] = distancia;
        }
    }

    // executa dijkstra com o limite de 30 km
    double total = dijkstra(origem, destino, 0);

    // verifica se existe uma rota
    if (isinf(total)) {
        printf("nao existe rota com o limite de 30 km.\n");

        // calcula o menor limite necessario para existir uma rota
        double minimo = dijkstra(origem, destino, 1);

        printf("limite minimo: aproximadamente %.6f km\n", minimo);

        return 0;
    }

    int caminho[max];
    int tamanho = 0;
    int atual = destino;

    // reconstruir o caminho do destino ate a origem
    while (atual != -1) {
        caminho[tamanho] = atual;
        tamanho++;

        atual = anterior[atual];
    }

    printf("menor rota encontrada:\n\n");

    // imprime o caminho e a distancia de cada trecho
    for (int i = tamanho - 1; i > 0; i--) {
        int a = caminho[i];
        int b = caminho[i - 1];

        printf("%s -> %s: %.2f km\n",
               cidades[a].nome,
               cidades[b].nome,
               grafo[a][b]);
    }

    printf("\ndistancia total: %.2f km\n", total);

    return 0;
}