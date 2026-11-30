#include <math.h>
#include "densidades.h"

/*
 * 1. Densidad constante: rho(x, y, z) = 1
 * Representación: Material homogéneo con densidad uniforme en todo el dominio.
 * Contexto de uso: Sólidos de composición uniforme y caso base de validación
 * analítica (donde la masa equivale al volumen de la región).
 */
double densidad_constante(double x, double y, double z, void *params) {
    (void)x;
    (void)y;
    (void)z;
    (void)params;
    return 1.0;
}

/*
 * 2. Densidad lineal: rho(x, y, z) = x + y + z (coeficientes fijos a=b=c=1)
 * Representación: Variación lineal de la densidad a lo largo de los tres ejes.
 * Contexto de uso: Modelado de gradientes de temperatura, concentración o
 * composición en materiales estratificados.
 */
double densidad_lineal(double x, double y, double z, void *params) {
    if (params != NULL) {
        ParametrosDensidad *p = (ParametrosDensidad *)params;
        return (p->a * x) + (p->b * y) + (p->c * z);
    }
    return x + y + z;
}

/*
 * 3. Densidad gaussiana: rho(x, y, z) = exp(-(x^2 + y^2 + z^2))
 * Representación: Distribución concentrada alrededor del origen que decae
 * exponencialmente hacia los bordes.
 * Contexto de uso: Física de partículas, nubes de probabilidad y difusión térmica.
 */
double densidad_gaussiana(double x, double y, double z, void *params) {
    (void)params;
    return exp(-(x * x + y * y + z * z));
}
