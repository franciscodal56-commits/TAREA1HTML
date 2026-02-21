#include <stdio.h>
#include <string.h>

// --------------------- AGENTES ---------------------

// Agente 1: Verifica edad
int agenteEdad(int edad) {
    if (edad >= 18 && edad <= 75) {
        return 1;  // Aceptado
    }
    return 0;      // Rechazado
}

// Agente 2: Verifica ingresos
int agenteIngresos(float ingreso) {
    if (ingreso >= 7000) {
        return 1;
    }
    return 0;
}

// Agente 3: Verifica historial crediticio
int agenteHistorial(char historial[]) {
    if (strcmp(historial, "bueno") == 0) {
        return 1;
    }
    return 0;
}

// ----------------- AGENTE SUPERVISOR -----------------

int agenteSupervisor(int r1, int r2, int r3) {
    int aprobaciones = r1 + r2 + r3;

    // Decide según el número de aprobaciones
    if (aprobaciones == 3) {
        return 1; // Aprobado
    }
    return 0;     // Rechazado
}

// --------------------- MAIN -------------------------

int main() {
    int edad;
    float ingreso;
    char historial[20];

    printf("=== Evaluador Multiagente de Tarjetas de Credito ===\n");

    printf("Ingresa tu edad: ");
    scanf("%d", &edad);

    printf("Ingresa tu ingreso mensual: ");
    scanf("%f", &ingreso);

    printf("Historial crediticio (bueno/malo): ");
    scanf("%s", historial);

    // Llamar agentes
    int rEdad = agenteEdad(edad);
    int rIngresos = agenteIngresos(ingreso);
    int rHistorial = agenteHistorial(historial);

    // Supervisor
    int resultado = agenteSupervisor(rEdad, rIngresos, rHistorial);

    printf("\n--- RESULTADOS DE LOS AGENTES ---\n");
    printf("Agente de Edad: %s\n", rEdad ? "Aceptado" : "Rechazado");
    printf("Agente de Ingresos: %s\n", rIngresos ? "Aceptado" : "Rechazado");
    printf("Agente de Historial: %s\n", rHistorial ? "Aceptado" : "Rechazado");

    printf("\n--- DECISION FINAL ---\n");

    if (resultado) {
        printf("¡Felicidades! Tu tarjeta ha sido APROBADA.\n");
    } else {
        printf("Lo sentimos, tu tarjeta ha sido RECHAZADA.\n");
    }

    return 0;
}
