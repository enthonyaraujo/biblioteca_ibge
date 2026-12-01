#include "haversine.h"

#include <math.h>

double grausParaRadianos(double graus) {
    return graus * (PI / 180.0);
}

double calcularDistanciaHaversine(double lat1, double lon1,
                                  double lat2, double lon2) {
    double phi1 = grausParaRadianos(lat1);
    double phi2 = grausParaRadianos(lat2);
    double deltaPhi = grausParaRadianos(lat2 - lat1);
    double deltaLambda = grausParaRadianos(lon2 - lon1);

    double sinDeltaPhi = sin(deltaPhi / 2.0);
    double sinDeltaLambda = sin(deltaLambda / 2.0);

    double a = (sinDeltaPhi * sinDeltaPhi) +
               cos(phi1) * cos(phi2) * (sinDeltaLambda * sinDeltaLambda);

    /* Evita erro de dominio em sqrt(1.0 - a) por imprecisao de ponto flutuante. */
    if (a < 0.0) {
        a = 0.0;
    } else if (a > 1.0) {
        a = 1.0;
    }

    double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

    return RAIO_TERRA_KM * c;
}
