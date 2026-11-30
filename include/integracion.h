#ifndef INTEGRACION_H
#define INTEGRACION_H

/* Puntero a función genérica f(x, y, z) para integrar tanto rho como x*rho, y*rho, z*rho */
typedef double (*Funcion3D)(double x, double y, double z, void *params);

/* Límites de la región rectangular [xmin, xmax] x [ymin, ymax] x [zmin, zmax] */
typedef struct {
    double xmin, xmax;
    double ymin, ymax;
    double zmin, zmax;
} Limites;

/* Calcula la integral triple mediante sumas de Riemann en el punto medio de cada subcelda */
double integral_riemann(Funcion3D f, void *params, Limites lim, int nx, int ny, int nz);

/* Calcula la integral triple mediante muestreo aleatorio de Monte Carlo */
double integral_montecarlo(Funcion3D f, void *params, Limites lim, long n_muestras);

#endif /* INTEGRACION_H */
