#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// Constantes
const double SALDO_INICIAL = 5000.0;

// Prototipos
void mostrarMenu();
void mostrarSaldo(double saldo);
double depositarEfectivo(double saldoActual);
double transferirEfectivo(double saldoActual);
double extraerDinero(double saldoActual);
void crearArchivoMovimiento(const string& tipoMovimiento, double monto, double saldoAnterior, double saldoNuevo);
string obtenerFechaHoraActual();
bool esNumeroValido(double monto);
void limpiarBuffer();

int main() {
    double saldo = SALDO_INICIAL;
    int opcion;
    bool continuar = true;

    cout << "==========================================\n";
    cout << " BIENVENIDO AL CAJERO AUTOMATICO \n";
    cout << "==========================================\n";

    do {
        mostrarMenu();
        cout << "Seleccione una opcion: ";

        while (!(cin >> opcion)) {
            cout << "Error: Por favor ingrese un numero valido: ";
            limpiarBuffer();
        }

        switch (opcion) {
        case 1:
            mostrarSaldo(saldo);
            break;
        case 2:
            saldo = depositarEfectivo(saldo);
            break;
        case 3:
            saldo = transferirEfectivo(saldo);
            break;
        case 4:
            saldo = extraerDinero(saldo);
            break;
        case 5:
            cout << "\nGracias por utilizar nuestro cajero automatico.\n";
            cout << "Que tenga un excelente dia!\n";
            continuar = false;
            break;
        default:
            cout << "\nError: Opcion no valida. Por favor seleccione una opcion del 1 al 5.\n";
            break;
        }

        if (opcion >= 2 && opcion <= 4) {
            cout << "\nPresione Enter para continuar...";
            limpiarBuffer();
            cin.get();
        }

    } while (continuar);

    return 0;
}

void mostrarMenu() {
    cout << "\n==========================================\n";
    cout << " MENU PRINCIPAL \n";
    cout << "==========================================\n";
    cout << "1. Consultar saldo\n";
    cout << "2. Depositar efectivo\n";
    cout << "3. Transferir efectivo\n";
    cout << "4. Extraer dinero\n";
    cout << "5. Salir\n";
    cout << "==========================================\n";
}

void mostrarSaldo(double saldo) {
    cout << "\n==========================================\n";
    cout << " CONSULTA DE SALDO \n";
    cout << "==========================================\n";
    cout << fixed << setprecision(2);
    cout << "Su saldo actual es: $" << saldo << "\n";
    cout << "==========================================\n";
}

double depositarEfectivo(double saldoActual) {
    double monto;
    cout << "\n==========================================\n";
    cout << " DEPOSITAR EFECTIVO \n";
    cout << "==========================================\n";
    cout << "Saldo actual: $" << fixed << setprecision(2) << saldoActual << "\n";
    cout << "Ingrese el monto a depositar: $";

    while (!(cin >> monto) || !esNumeroValido(monto) || monto <= 0) {
        cout << "Error: El monto debe ser mayor a cero.\n";
        cout << "Ingrese un monto valido: $";
        if (!cin) limpiarBuffer();
    }

    double saldoAnterior = saldoActual;
    saldoActual += monto;

    crearArchivoMovimiento("Deposito", monto, saldoAnterior, saldoActual);
    return saldoActual;
}

double transferirEfectivo(double saldoActual) {
    double monto;
    cout << "\n==========================================\n";
    cout << " TRANSFERIR EFECTIVO \n";
    cout << "==========================================\n";
    cout << "Saldo actual: $" << fixed << setprecision(2) << saldoActual << "\n";
    cout << "Ingrese el monto a transferir: $";

    while (!(cin >> monto) || !esNumeroValido(monto) || monto <= 0) {
        cout << "Error: El monto debe ser mayor a cero.\n";
        cout << "Ingrese un monto valido: $";
        if (!cin) limpiarBuffer();
    }

    if (monto > saldoActual) {
        cout << "Fondos insuficientes.\n";
        return saldoActual;
    }

    limpiarBuffer();
    string cuentaDestino;
    cout << "Ingrese la cuenta destino: ";
    getline(cin, cuentaDestino);

    double saldoAnterior = saldoActual;
    saldoActual -= monto;

    crearArchivoMovimiento("Transferencia", monto, saldoAnterior, saldoActual);
    return saldoActual;
}

double extraerDinero(double saldoActual) {
    double monto;
    cout << "\n==========================================\n";
    cout << " EXTRAER DINERO \n";
    cout << "==========================================\n";
    cout << "Saldo actual: $" << fixed << setprecision(2) << saldoActual << "\n";
    cout << "Ingrese el monto a extraer: $";

    while (!(cin >> monto) || !esNumeroValido(monto) || monto <= 0) {
        cout << "Error: El monto debe ser mayor a cero.\n";
        cout << "Ingrese un monto valido: $";
        if (!cin) limpiarBuffer();
    }

    if (monto > saldoActual) {
        cout << "Fondos insuficientes.\n";
        return saldoActual;
    }

    double saldoAnterior = saldoActual;
    saldoActual -= monto;

    crearArchivoMovimiento("Extraccion", monto, saldoAnterior, saldoActual);
    return saldoActual;
}

void crearArchivoMovimiento(const string& tipoMovimiento, double monto, double saldoAnterior, double saldoNuevo) {
    string nombreArchivo = tipoMovimiento + "_" + obtenerFechaHoraActual() + ".txt";

    for (char &c : nombreArchivo) {
        if (c == ' ' || c == ':') c = '_';
    }

    ofstream archivo(nombreArchivo);
    if (archivo.is_open()) {
        archivo << "COMPROBANTE DE MOVIMIENTO\n";
        archivo << "Tipo: " << tipoMovimiento << "\n";
        archivo << "Fecha: " << obtenerFechaHoraActual() << "\n";
        archivo << fixed << setprecision(2);
        archivo << "Monto: $" << monto << "\n";
        archivo << "Saldo anterior: $" << saldoAnterior << "\n";
        archivo << "Saldo nuevo: $" << saldoNuevo << "\n";
        archivo.close();
    }
}

string obtenerFechaHoraActual() {
    time_t t = time(nullptr);
    tm* tl = localtime(&t);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d_%H-%M-%S", tl);
    return string(buf);
}

bool esNumeroValido(double monto) {
    return !cin.fail() && monto >= 0;
}

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}