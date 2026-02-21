#include <stdio.h>

int main() {
    int n;
    FILE *archivo;

    archivo = fopen("matriz.txt", "r"); // usa nombre simple si está en la misma carpeta
    if (archivo == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return 1;
    }

    fscanf(archivo, "%d", &n);
    int matriz[n][n];
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            fscanf(archivo, "%d", &matriz[i][j]);
        }
    }

    fclose(archivo);

    int grados[n];
    int m = 0;

    for (i = 0; i < n; i++) {
        grados[i] = 0;
        for (j = 0; j < n; j++) {
            if (matriz[i][j] == 1) {
                grados[i]++;
                if (j > i)
                    m++;
            }
        }
    }

    printf("Número de vértices (n): %d\n", n);
    printf("Número de aristas (m): %d\n", m);
    printf("\nGrado de cada vértice:\n");

    for (i = 0; i < n; i++) {
        printf("Vértice %d: %d\n", i + 1, grados[i]);
    }

    return 0;
}
