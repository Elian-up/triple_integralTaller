#ifndef DENSIDADES_H
#define DENSIDADES_H

/* Estructura para pasar parámetros a las funciones de densidad
 * sin recurrir a variables globales innecesarias. */
typedef struct {
    double a;
    double b;
    double c;
} ParametrosDensidad;

/* Prototipos de los tres modelos de densidad requeridos */
double densidad_constante(double x, double y, double z, void *params);
double densidad_lineal(double x, double y, double z, void *params);
double densidad_gaussiana(double x, double y, double z, void *params);

#endif /* DENSIDADES_H */
