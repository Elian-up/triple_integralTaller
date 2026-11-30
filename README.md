# Cálculo de Masa y Centro de Masa mediante Integración Triple en C

Programa modular en C para calcular la masa total y centro de masa de cuerpos tridimensionales con densidad variable mediante métodos de integración numérica.

## Estructura del Proyecto

```text
triple_integral/
├── src/
│   ├── main.c              # Programa principal e interfaz de usuario
│   ├── integracion.c       # Implementación de métodos numéricos
│   └── densidades.c        # Funciones de densidad
├── include/
│   ├── integracion.h       # Declaraciones de métodos de integración
│   └── densidades.h        # Declaraciones de funciones de densidad
├── Makefile                # Automatización de compilación
└── README.md               # Documentación
```

## Fundamento Teórico

### Masa Total

La masa de un cuerpo tridimensional se calcula mediante:

```text
M = ∭_V ρ(x,y,z) dV
```

### Centro de Masa

Las coordenadas del centro de masa son:

```text
x̄ = (1/M) ∭_V x·ρ(x,y,z) dV
ȳ = (1/M) ∭_V y·ρ(x,y,z) dV
z̄ = (1/M) ∭_V z·ρ(x,y,z) dV
```

## Funciones de Densidad

### 1. Densidad Constante

```c
ρ(x,y,z) = 1
```

Material homogéneo con densidad uniforme.

### 2. Densidad Lineal

```c
ρ(x,y,z) = x + y + z
```

Variación lineal de densidad. Modela gradientes de temperatura o composición.

### 3. Densidad Gaussiana

```c
ρ(x,y,z) = e^(-(x²+y²+z²))
```

Distribución que decae desde el origen. Aplicable en física de partículas.

## Métodos de Integración

### Riemann Tridimensional

- Divide la región en subceldas cúbicas
- Evalúa la función en el centro de cada subcelda
- Precisión aumenta con mayor número de subdivisiones (Nx, Ny, Nz)

### Monte Carlo

- Genera puntos aleatorios uniformemente en la región
- Estima la integral mediante el promedio: `I ≈ V·(1/N)Σf(xᵢ,yᵢ,zᵢ)`
- Precisión mejora con más muestras (error ∝ 1/√N)

## Compilación

### Requisitos

- GCC (C99 o superior)
- Make

### Comandos

```bash
# Compilar el proyecto
make

# Compilar y ejecutar
make run

# Limpiar archivos generados
make clean

# Verificar sintaxis
make check

# Mostrar ayuda
make help
```

## Uso

### Ejecución Interactiva

```bash
./triple_integral
```

El programa solicitará:

1. Tipo de densidad (1-3)
2. Límites de integración (xmin, xmax, ymin, ymax, zmin, zmax)
3. Método de integración (1: Riemann, 2: Monte Carlo)
4. Parámetros del método:
   - Riemann: número de subdivisiones (Nx, Ny, Nz)
   - Monte Carlo: número de muestras (N)

### Ejemplo de Sesión

```text
=== CÁLCULO DE MASA Y CENTRO DE MASA ===

Seleccione el tipo de densidad:
1. Densidad constante: rho(x,y,z) = 1
2. Densidad lineal: rho(x,y,z) = x + y + z
3. Densidad gaussiana: rho(x,y,z) = e^(-(x^2+y^2+z^2))
Opción: 1

Ingrese los límites de integración:
xmin xmax: 0 1
ymin ymax: 0 1
zmin zmax: 0 1

Seleccione el método de integración:
1. Riemann tridimensional
2. Monte Carlo
Opción: 1

Ingrese número de subdivisiones:
Nx Ny Nz: 100 100 100

Calculando con método de Riemann...

=== RESULTADOS ===
Masa total (M):    1.000000
Centro de masa:
  x_bar = 0.500000
  y_bar = 0.500000
  z_bar = 0.500000
Tiempo de cálculo: 0.012345 segundos

Resultados guardados en resultados.csv
```

## Archivo de Salida

Los resultados se guardan en `resultados.csv` con formato:

```csv
Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo
Riemann,Constante,100,100,100,1.000000,0.500000,0.500000,0.500000,0.012345
```

## Validación

### Caso de Prueba: Densidad Constante

Para `ρ(x,y,z) = 1` en región `[0,1]×[0,1]×[0,1]`:

- **Masa esperada**: M = 1
- **Centro de masa esperado**: (0.5, 0.5, 0.5)

Este caso tiene solución analítica y debe usarse para verificar la implementación.

## Consideraciones de Implementación

### Generación de Números Aleatorios

- Uso de `rand()` con semilla inicializada en `srand(time(NULL))` para evitar repetir la misma secuencia pseudoaleatoria en cada ejecución.
- Para aplicaciones concurrentes o que requieren mayor calidad estadística, se recomienda `rand_r(&seed)` (segura para hilos).

### Medición de Tiempo

```c
#include <time.h>
clock_t inicio = clock();
/* código a medir */
clock_t fin = clock();
double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;
```

### Error Estadístico en Monte Carlo

Por el Teorema Central del Límite, el error estándar disminuye como `σ/√N`, donde:

- `σ`: desviación estándar de la función evaluada en el dominio
- `N`: número de muestras

## Limitaciones

- Región de integración: solo rectángulos en coordenadas cartesianas
- Densidad lineal: coeficientes fijos (a=b=c=1)
- Números aleatorios: distribución uniforme con `rand()`

## Extensiones Posibles

1. Regiones no rectangulares mediante función característica
2. Coeficientes configurables para densidad lineal
3. Generador de números aleatorios mejorado
4. Visualización gráfica de resultados
5. Paralelización con OpenMP
6. Estimación de error en Monte Carlo

## Referencias

- Burden & Faires: _Numerical Analysis_ (Métodos numéricos)
- Press et al.: _Numerical Recipes in C_ (Implementación práctica)
- Documentación GCC: https://gcc.gnu.org/onlinedocs/

## Autor

Eduard Elian Urbano Pardo  
Universidad Nacional de Colombia  
Departamento de Matemáticas y Estadística  
Laboratorio de Calculo Vectorial
