#include <stdio.h>

#include "haversine.h"
#include "ibge_api.h"

#define CODIGO_PAU_DOS_FERROS 2409407
#define CODIGO_MOSSORO 2408003

static void exibirMunicipio(const Municipio *municipio) {
    printf("Nome: %s (%s)\n", municipio->nome, municipio->uf);
    printf("Codigo IBGE: %d\n", municipio->codigo);
    printf("Latitude: %.6f\n", municipio->latitude);
    printf("Longitude: %.6f\n", municipio->longitude);
}

int main(void) {
    Municipio pauDosFerros;
    Municipio mossoro;
    IbgeStatus status;

    status = ibgeBuscarMunicipio(CODIGO_PAU_DOS_FERROS, &pauDosFerros);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Pau dos Ferros (%d): %s\n",
                CODIGO_PAU_DOS_FERROS, ibgeStatusMensagem(status));
        return 1;
    }

    status = ibgeBuscarMunicipio(CODIGO_MOSSORO, &mossoro);
    if (status != IBGE_OK) {
        fprintf(stderr, "Erro ao consultar Mossoro (%d): %s\n",
                CODIGO_MOSSORO, ibgeStatusMensagem(status));
        return 1;
    }

    double distanciaKm = calcularDistanciaHaversine(
        pauDosFerros.latitude, pauDosFerros.longitude,
        mossoro.latitude, mossoro.longitude);

    printf("=== Exercicio 1: Distancia entre duas cidades ===\n\n");

    printf("Municipio 1:\n");
    exibirMunicipio(&pauDosFerros);

    printf("\nMunicipio 2:\n");
    exibirMunicipio(&mossoro);

    printf("\nDistancia geografica (Haversine): %.2f km\n\n", distanciaKm);
    printf("Observacao: este valor representa a distancia de grande circulo "
           "(em linha reta sobre a superficie esferica da Terra, com R = %.0f km), "
           "calculada a partir do centro aproximado da caixa envolvente de cada "
           "municipio, e NAO corresponde a distancia percorrida por rodovias.\n",
           RAIO_TERRA_KM);

    return 0;
}
