#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_ITER 100
#define K 3   // número de clusters

typedef struct {
    double x, y;
    int cluster;
} Point;

typedef struct {
    double x, y;
} Centroid;

// Función para calcular la distancia euclidiana
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

// Asignar cada punto al centroide más cercano
void assign_points(Point points[], Centroid centroids[], int n) {
    for (int i = 0; i < n; i++) {
        double minDist = distance(points[i].x, points[i].y, centroids[0].x, centroids[0].y);
        int cluster = 0;

        for (int k = 1; k < K; k++) {
            double dist = distance(points[i].x, points[i].y, centroids[k].x, centroids[k].y);
            if (dist < minDist) {
                minDist = dist;
                cluster = k;
            }
        }
        points[i].cluster = cluster;
    }
}

// Recalcular los centroides
void update_centroids(Point points[], Centroid centroids[], int n) {
    double sumX[K] = {0}, sumY[K] = {0};
    int count[K] = {0};

    for (int i = 0; i < n; i++) {
        int c = points[i].cluster;
        sumX[c] += points[i].x;
        sumY[c] += points[i].y;
        count[c]++;
    }

    for (int k = 0; k < K; k++) {
        if (count[k] > 0) {
            centroids[k].x = sumX[k] / count[k];
            centroids[k].y = sumY[k] / count[k];
        }
    }
}

int main() {
    srand(time(NULL));

    int n;
    Point points[MAX_POINTS];
    Centroid centroids[K];

    printf("Número de puntos: ");
    scanf("%d", &n);

    printf("Ingrese los puntos en formato: x y\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    // Inicializar centroides aleatoriamente
    for (int k = 0; k < K; k++) {
        int idx = rand() % n;
        centroids[k].x = points[idx].x;
        centroids[k].y = points[idx].y;
    }

    // Ciclo principal de K-Means
    for (int iter = 0; iter < MAX_ITER; iter++) {
        assign_points(points, centroids, n);
        update_centroids(points, centroids, n);
    }

    // Mostrar resultados
    printf("\nRESULTADOS DEL AGRUPAMIENTO K-MEANS:\n");
    for (int i = 0; i < n; i++) {
        printf("Punto (%.2lf, %.2lf) -> Cluster %d\n",
               points[i].x, points[i].y, points[i].cluster);
    }

    printf("\nCentroides finales:\n");
    for (int k = 0; k < K; k++) {
        printf("Cluster %d: (%.2lf, %.2lf)\n", k, centroids[k].x, centroids[k].y);
    }

    return 0;
}
