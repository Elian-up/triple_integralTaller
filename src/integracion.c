#include <stdlib.h>
#include "integracion.h"

double integral_riemann(Funcion3D f, void *params, Limites lim, int nx, int ny, int nz) {
    double dx = (lim.xmax - lim.xmin) / (double)nx;
    double dy = (lim.ymax - lim.ymin) / (double)ny;
    double dz = (lim.zmax - lim.zmin) / (double)nz;
    double dV = dx * dy * dz;

    double suma = 0.0;

    /* Recorrido de todas las subceldas evaluando en sus puntos medios */
    for (int i = 0; i < nx; i++) {
        double x = lim.xmin + (i + 0.5) * dx;
        for (int j = 0; j < ny; j++) {
            double y = lim.ymin + (j + 0.5) * dy;
            for (int k = 0; k < nz; k++) {
                double z = lim.zmin + (k + 0.5) * dz;
                suma += f(x, y, z, params);
            }
        }
    }

    return suma * dV;
}

double integral_montecarlo(Funcion3D f, void *params, Limites lim, long n_muestras) {
    double lx = lim.xmax - lim.xmin;
    double ly = lim.ymax - lim.ymin;
    double lz = lim.zmax - lim.zmin;
    double volumen = lx * ly * lz;

    double suma = 0.0;

    /* Generación de N puntos aleatorios uniformes dentro de la caja [xmin, xmax] x ... */
    for (long i = 0; i < n_muestras; i++) {
        double ux = (double)rand() / (double)RAND_MAX;
        double uy = (double)rand() / (double)RAND_MAX;
        double uz = (double)rand() / (double)RAND_MAX;

        double x = lim.xmin + ux * lx;
        double y = lim.ymin + uy * ly;
        double z = lim.zmin + uz * lz;

        suma += f(x, y, z, params);
    }

    /* Estimación de la integral: V * promedio(f) */
    return volumen * (suma / (double)n_muestras);
}
