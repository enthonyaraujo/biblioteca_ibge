#include <stdio.h>
#include <math.h>
#include "ibge_api.h"

#define max 6000
#define pi 3.141592653589793
#define raio_da_terra 6371.0
#define limite 15.0

Municipio cidades[max];
int codigos[max];
int quantidade = 0;

// armazena a quantidade de vizinhos de cada municipio
int vizinhos[max] = {0};

// armazena a quantidade de vizinhos de outros estados
int vizinhos_outra_uf[max] = {0};

// armazena o maior grau de cada estado
int maior_grau[100];

// coleta os codigos de todos os municipios brasileiros
int coletar_municipio(int codigo, const char *nome, void *contexto) {
    (void)nome;
    (void)contexto;

    if (quantidade >= max) {
        return 0;
    }

    codigos[quantidade] = codigo;
    quantidade++;

    return 1;
}

int main(void) {

    // coleta os codigos dos municipios
    if (ibgeListarMunicipios(coletar_municipio, NULL) != IBGE_OK) {
        printf("erro ao listar municipios.\n");
        return 1;
    }

    // busca os dados de todos os municipios
    int validos = 0;                                 
    for (int i = 0; i < quantidade; i++) {           
        if (ibgeBuscarMunicipio(codigos[i],          
        &cidades[validos]) != IBGE_OK) {             
            printf("\nAviso: pulando municipio %d (erro na API).\n", codigos[i]);
            continue;                                
        }                                            
        codigos[validos] = codigos[i];               
        validos++;                                   
                                                     
        printf("\rmunicipios carregados: %d/%d", i + 
        1, quantidade);                              
        fflush(stdout);                              
    }
    quantidade = validos;

    printf("\n\n");

    // percorre todos os pares de municipios
    for (int i = 0; i < quantidade; i++) {

        double lat1 = cidades[i].latitude * pi / 180;
        double lon1 = cidades[i].longitude * pi / 180;

        for (int j = i + 1; j < quantidade; j++) {

            // converte as coordenadas para radianos
            double lat2 = cidades[j].latitude * pi / 180;
            double lon2 = cidades[j].longitude * pi / 180;

            // calcula a distancia geografica
            double a = pow(sin((lat2 - lat1) / 2), 2)
                     + cos(lat1) * cos(lat2)
                     * pow(sin((lon2 - lon1) / 2), 2);

            a = fmin(a, 1.0);

            double distancia = raio_da_terra * 2 *
                               atan2(sqrt(a), sqrt(1 - a));

            // verifica se os municipios sao vizinhos
            if (distancia <= limite) {

                // incrementa o grau dos dois municipios
                vizinhos[i]++;
                vizinhos[j]++;

                // verifica se pertencem a estados diferentes
                if (codigos[i] / 100000 != codigos[j] / 100000) {
                    vizinhos_outra_uf[i]++;
                    vizinhos_outra_uf[j]++;
                }
            }
        }
    }

    // inicializa o maior grau de cada estado
    for (int i = 0; i < 100; i++) {
        maior_grau[i] = -1;
    }

    // encontra o maior grau de cada estado
    for (int i = 0; i < quantidade; i++) {
        int uf = codigos[i] / 100000;

        if (vizinhos[i] > maior_grau[uf]) {
            maior_grau[uf] = vizinhos[i];
        }
    }

    printf("municipios com mais vizinhos por estado:\n\n");

    // percorre os estados
    for (int uf = 0; uf < 100; uf++) {

        // ignora estados sem municipios cadastrados
        if (maior_grau[uf] == -1) {
            continue;
        }

        // percorre os municipios do estado
        for (int i = 0; i < quantidade; i++) {

            // verifica se o municipio possui o maior grau
            if (codigos[i] / 100000 == uf &&
                vizinhos[i] == maior_grau[uf]) {

                printf("uf: %s\n", cidades[i].uf);
                printf("municipio: %s\n", cidades[i].nome);
                printf("codigo: %d\n", codigos[i]);
                printf("vizinhos: %d\n", vizinhos[i]);
                printf("vizinhos de outra uf: %d\n",
                       vizinhos_outra_uf[i]);

                printf("------------------------------\n");
            }
        }
    }

    return 0;
}