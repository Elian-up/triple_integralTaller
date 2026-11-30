#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "densidades.h"
#include "integracion.h"

typedef struct {
    Funcion3D rho;
    ParametrosDensidad p_dens;
} ContextoMomento;

static double integrando_masa(double x, double y, double z, void *ctx) {
    ContextoMomento *c = (ContextoMomento *)ctx;
    return c->rho(x, y, z, &c->p_dens);
}

static double integrando_x(double x, double y, double z, void *ctx) {
    ContextoMomento *c = (ContextoMomento *)ctx;
    return x * c->rho(x, y, z, &c->p_dens);
}

static double integrando_y(double x, double y, double z, void *ctx) {
    ContextoMomento *c = (ContextoMomento *)ctx;
    return y * c->rho(x, y, z, &c->p_dens);
}

static double integrando_z(double x, double y, double z, void *ctx) {
    ContextoMomento *c = (ContextoMomento *)ctx;
    return z * c->rho(x, y, z, &c->p_dens);
}

/* Guarda resultados sin espacios tras las comas, respetando el formato del README */
void guardar_csv(const char *archivo, const char *metodo, const char *densidad,
                 long nx, long ny, long nz, double M,
                 double x_bar, double y_bar, double z_bar, double tiempo) {
    int escribir_cabecera = 0;
    FILE *check = fopen(archivo, "r");
    if (check == NULL) {
        escribir_cabecera = 1;
    } else {
        fclose(check);
    }

    FILE *fp = fopen(archivo, "a");
    if (fp == NULL) {
        perror("Error al abrir resultados.csv");
        return;
    }

    if (escribir_cabecera) {
        fprintf(fp, "Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo\n");
    }

    fprintf(fp, "%s,%s,%ld,%ld,%ld,%.6f,%.6f,%.6f,%.6f,%.6f\n",
            metodo, densidad, nx, ny, nz, M, x_bar, y_bar, z_bar, tiempo);

    fclose(fp);
}

int main(void) {
    srand((unsigned int)time(NULL));

    int opcion_densidad, opcion_metodo;
    Limites lim;
    /* Coeficientes fijos a=1, b=1, c=1 según especificaciones del README */
    ContextoMomento ctx = {NULL, {1.0, 1.0, 1.0}};
    const char *nombre_densidad = "";
    const char *nombre_metodo = "";

    printf("=== CÁLCULO DE MASA Y CENTRO DE MASA ===\n\n");

    /* 1. Tipo de densidad */
    printf("Seleccione el tipo de densidad:\n");
    printf("1. Densidad constante: rho(x,y,z) = 1\n");
    printf("2. Densidad lineal: rho(x,y,z) = x + y + z\n");
    printf("3. Densidad gaussiana: rho(x,y,z) = e^(-(x^2+y^2+z^2))\n");
    printf("Opción: ");
    if (scanf("%d", &opcion_densidad) != 1) {
        fprintf(stderr, "Error: entrada inválida.\n");
        return 1;
    }

    switch (opcion_densidad) {
        case 1:
            ctx.rho = densidad_constante;
            nombre_densidad = "Constante";
            break;
        case 2:
            ctx.rho = densidad_lineal;
            nombre_densidad = "Lineal";
            break;
        case 3:
            ctx.rho = densidad_gaussiana;
            nombre_densidad = "Gaussiana";
            break;
        default:
            fprintf(stderr, "Error: opción de densidad no válida.\n");
            return 1;
    }

    /* 2. Límites de integración */
    printf("\nIngrese los límites de integración:\n");
    printf("xmin xmax: ");
    if (scanf("%lf %lf", &lim.xmin, &lim.xmax) != 2 || lim.xmax <= lim.xmin) {
        fprintf(stderr, "Error: límites en X inválidos.\n");
        return 1;
    }
    printf("ymin ymax: ");
    if (scanf("%lf %lf", &lim.ymin, &lim.ymax) != 2 || lim.ymax <= lim.ymin) {
        fprintf(stderr, "Error: límites en Y inválidos.\n");
        return 1;
    }
    printf("zmin zmax: ");
    if (scanf("%lf %lf", &lim.zmin, &lim.zmax) != 2 || lim.zmax <= lim.zmin) {
        fprintf(stderr, "Error: límites en Z inválidos.\n");
        return 1;
    }

    /* 3. Método de integración */
    printf("\nSeleccione el método de integración:\n");
    printf("1. Riemann tridimensional\n");
    printf("2. Monte Carlo\n");
    printf("Opción: ");
    if (scanf("%d", &opcion_metodo) != 1) {
        fprintf(stderr, "Error: entrada inválida.\n");
        return 1;
    }

    long nx = 0, ny = 0, nz = 0, n_muestras = 0;
    double M = 0.0, Mx = 0.0, My = 0.0, Mz = 0.0;
    clock_t inicio, fin;

    if (opcion_metodo == 1) {
        nombre_metodo = "Riemann";
        printf("\nIngrese número de subdivisiones:\n");
        printf("Nx Ny Nz: ");
        if (scanf("%ld %ld %ld", &nx, &ny, &nz) != 3 || nx <= 0 || ny <= 0 || nz <= 0) {
            fprintf(stderr, "Error: subdivisiones inválidas.\n");
            return 1;
        }

        printf("\nCalculando con método de Riemann...\n");
        inicio = clock();
        M  = integral_riemann(integrando_masa, &ctx, lim, (int)nx, (int)ny, (int)nz);
        Mx = integral_riemann(integrando_x,    &ctx, lim, (int)nx, (int)ny, (int)nz);
        My = integral_riemann(integrando_y,    &ctx, lim, (int)nx, (int)ny, (int)nz);
        Mz = integral_riemann(integrando_z,    &ctx, lim, (int)nx, (int)ny, (int)nz);
        fin = clock();

    } else if (opcion_metodo == 2) {
        nombre_metodo = "MonteCarlo";
        printf("\nIngrese número de muestras:\n");
        printf("N: ");
        if (scanf("%ld", &n_muestras) != 1 || n_muestras <= 0) {
            fprintf(stderr, "Error: número de muestras inválido.\n");
            return 1;
        }
        /* Se registra N en Nx y 0 en Ny, Nz para conservar las 10 columnas del CSV */
        nx = n_muestras;
        ny = 0;
        nz = 0;

        printf("\nCalculando con método de Monte Carlo...\n");
        inicio = clock();
        M  = integral_montecarlo(integrando_masa, &ctx, lim, n_muestras);
        Mx = integral_montecarlo(integrando_x,    &ctx, lim, n_muestras);
        My = integral_montecarlo(integrando_y,    &ctx, lim, n_muestras);
        Mz = integral_montecarlo(integrando_z,    &ctx, lim, n_muestras);
        fin = clock();

    } else {
        fprintf(stderr, "Error: método no válido.\n");
        return 1;
    }

    double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;

    if (fabs(M) < 1e-12) {
        fprintf(stderr, "Error: la masa total M es cero; el centro de masa no está definido.\n");
        return 1;
    }

    double x_bar = Mx / M;
    double y_bar = My / M;
    double z_bar = Mz / M;

    printf("\n=== RESULTADOS ===\n");
    printf("Masa total (M):    %.6f\n", M);
    printf("Centro de masa:\n");
    printf("  x_bar = %.6f\n", x_bar);
    printf("  y_bar = %.6f\n", y_bar);
    printf("  z_bar = %.6f\n", z_bar);
    printf("Tiempo de cálculo: %.6f segundos\n\n", tiempo);

    guardar_csv("resultados.csv", nombre_metodo, nombre_densidad,
                nx, ny, nz, M, x_bar, y_bar, z_bar, tiempo);
    printf("Resultados guardados en resultados.csv\n");

    return 0;
}
