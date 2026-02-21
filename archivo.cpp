#include <iostream>
#include <fstream>   // Para manejo de archivos
#include <string>

using namespace std;

int main() {
    ofstream archivoSalida; // Objeto para escribir en archivo

    // Abrir archivo para escritura (lo crea si no existe)
    archivoSalida.open("ejemplo_20260131.txt");

    if (!archivoSalida.is_open()) {
        cout << "Error al abrir el archivo para escritura!" << endl;
        return 1;
    }

    // Escribir datos en el archivo
    archivoSalida << "Primera línea del archivo" << endl;
    archivoSalida << "Segunda línea" << endl;
    archivoSalida << "Tercera línea" << endl;

    // Solicitar datos al usuario y guardarlos
    string entrada;
    cout << "Escribe algo para guardar en el archivo: ";
    getline(cin, entrada);
    archivoSalida << entrada << endl;

    // Cerrar el archivo
    archivoSalida.close();

    cout << "Datos escritos correctamente en 'ejemplo_20260131'" << endl;

    return 0;
}
