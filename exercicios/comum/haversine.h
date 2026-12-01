#ifndef HAVERSINE_H
#define HAVERSINE_H

/* Raio medio aproximado da Terra em quilometros, conforme docs/atividade.md. */
#define RAIO_TERRA_KM 6371.0

/* Valor de PI definido explicitamente para compatibilidade com C11 estrito. */
#define PI 3.14159265358979323846

/**
 * Converte um angulo de graus para radianos.
 */
double grausParaRadianos(double graus);

/**
 * Calcula a distancia de grande circulo (em quilometros) entre dois pontos
 * geograficos (latitude e longitude em graus) utilizando a formula de Haversine.
 */
double calcularDistanciaHaversine(double lat1, double lon1,
                                  double lat2, double lon2);

#endif
