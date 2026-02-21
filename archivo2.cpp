#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    ifstream archivoEntrada; // Objeto para leer archivo

    // Abrir archivo para lectura
    archivoEntrada.open("ejemplo_20260131.txt");

    if (!archivoEntrada.is_open()) {
        cout << "Error al abrir el archivo para lectura!" << endl;
        cout << "Asegúrate de que el archivo 'ejemplo_20260131.txt' existe" << endl;
        return 1;
    }

    cout << "=== Contenido del archivo ===" << endl;

    string linea;
    int numeroLinea = 1;

    // Leer línea por línea hasta el final del archivo
    while (getline(archivoEntrada, linea)) {
        cout << "Linea " << numeroLinea << ": " << linea << endl;
        numeroLinea++;
    }

    // Cerrar el archivo
    archivoEntrada.close();

    return 0;
}
