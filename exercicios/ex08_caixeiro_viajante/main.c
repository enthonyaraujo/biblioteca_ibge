#include <stdio.h>
#include <math.h>
#include "ibge_api.h"

#define quantidade 19
#define combinacoes (1 << (quantidade - 1))
#define pi 3.141592653589793
#define raio_da_terra 6371.0

// codigos dos municipios utilizados no exercicio
int codigos[quantidade] = {
    2400109, 2400208, 2400307, 2400406, 2400505,
    2400604, 2400703, 2400802, 2400901, 2401008,
    2401107, 2401206, 2401404, 2401453, 2401503,
    2401602, 2401651, 2401701, 2401800
};

Municipio cidades[quantidade];
double grafo[quantidade][quantidade];

// armazena os resultados ja calculados
double memo[combinacoes][quantidade];

// armazena o proximo municipio da menor rota
unsigned char proximo[combinacoes][quantidade];

// encontra a menor rota utilizando programacao dinamica
double menor_rota(int atual, int restantes) {

    // retorna para acari quando todos forem visitados
    if (restantes == 0) {
        return grafo[atual][0];
    }

    // verifica se o resultado ja foi calculado
    if (memo[restantes][atual] >= 0) {
        return memo[restantes][atual];
    }

    double menor = INFINITY;

    // percorre os municipios restantes
    for (int i = 1; i < quantidade; i++) {
        int bit = 1 << (i - 1);

        // verifica se o municipio ainda precisa ser visitado
        if (restantes & bit) {

            // calcula a distancia da rota
            double distancia = grafo[atual][i] +
                menor_rota(i, restantes ^ bit);

            // verifica se encontrou uma rota menor
            if (distancia < menor) {
                menor = distancia;
                proximo[restantes][atual] = i;
            }
        }
    }

    // salva o resultado para evitar calculos repetidos
    memo[restantes][atual] = menor;

    return menor;
}

// gera o arquivo para visualizar o percurso no mapa
int gerar_mapa(int rota[]) {
    FILE *arquivo = fopen("rota.kml", "w");

    if (arquivo == NULL) {
        printf("erro ao criar o mapa.\n");
        return 1;
    }

    fprintf(arquivo, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(arquivo, "<kml xmlns=\"http://www.opengis.net/kml/2.2\"><Document>\n");

    // adiciona os municipios ao mapa
    for (int i = 0; i < quantidade; i++) {
        int cidade = rota[i];

        fprintf(arquivo, "<Placemark><name>%d - %s</name><Point>"
                "<coordinates>%.6f,%.6f,0</coordinates>"
                "</Point></Placemark>\n",
                i + 1,
                cidades[cidade].nome,
                cidades[cidade].longitude,
                cidades[cidade].latitude);
    }

    // cria a linha que representa o percurso
    fprintf(arquivo, "<Placemark><name>rota geografica</name>"
            "<Style><LineStyle><color>ffff0000</color><width>3</width>"
            "</LineStyle></Style><LineString><tessellate>1</tessellate>"
            "<coordinates>\n");

    // adiciona as coordenadas na ordem da rota
    for (int i = 0; i <= quantidade; i++) {
        int cidade = rota[i];

        fprintf(arquivo, "%.6f,%.6f,0\n",
                cidades[cidade].longitude,
                cidades[cidade].latitude);
    }

    fprintf(arquivo, "</coordinates></LineString></Placemark></Document></kml>\n");

    return fclose(arquivo) != 0;
}

int main(void) {

    // busca os dados dos municipios
    for (int i = 0; i < quantidade; i++) {
        if (ibgeBuscarMunicipio(codigos[i], &cidades[i]) != IBGE_OK) {
            printf("erro ao buscar municipio %d.\n", codigos[i]);
            return 1;
        }
    }

    // constroi o grafo completo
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

            // armazena as distancias nos dois sentidos
            grafo[i][j] = distancia;
            grafo[j][i] = distancia;
        }
    }

    // inicializa os resultados como nao calculados
    for (int i = 0; i < combinacoes; i++) {
        for (int j = 0; j < quantidade; j++) {
            memo[i][j] = -1;
        }
    }

    // indica que os outros 18 municipios precisam ser visitados
    int restantes = combinacoes - 1;

    // calcula a menor rota partindo de acari
    double total = menor_rota(0, restantes);

    // vetor que armazena a rota completa
    int rota[quantidade + 1];

    // inicia em acari
    rota[0] = 0;

    int atual = 0;

    // recupera a ordem dos municipios visitados
    for (int i = 1; i < quantidade; i++) {
        int cidade = proximo[restantes][atual];

        rota[i] = cidade;

        restantes = restantes ^ (1 << (cidade - 1));

        atual = cidade;
    }

    // retorna para acari
    rota[quantidade] = 0;

    printf("menor rota encontrada:\n\n");

    // exibe os municipios e as distancias de cada trecho
    for (int i = 0; i < quantidade; i++) {
        int a = rota[i];
        int b = rota[i + 1];

        printf("%s -> %s: %.2f km\n",
               cidades[a].nome,
               cidades[b].nome,
               grafo[a][b]);
    }

    printf("\ndistancia total: %.2f km\n", total);

    // gera o arquivo do mapa
    if (gerar_mapa(rota) != 0) {
        return 1;
    }

    printf("mapa salvo em rota.kml\n");

    return 0;
}