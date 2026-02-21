#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    int opcion;
    double saldo = 5000.00;
    double monto;

    do {
        cout << "======================================" << endl;
        cout << "           MENU PRINCIPAL              " << endl;
        cout << "======================================" << endl;
        cout << "1. Consultar saldo" << endl;
        cout << "2. Depositar efectivo" << endl;
        cout << "3. Transferir efectivo" << endl;
        cout << "4. Extraer dinero" << endl;
        cout << "5. Salir" << endl;
        cout << "======================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "\n======================================" << endl;
                cout << "          CONSULTA DE SALDO            " << endl;
                cout << "======================================" << endl;
                cout << fixed << setprecision(2);
                cout << "Su saldo actual es: $" << saldo << endl;
                break;

            case 2:
                cout << "\n======================================" << endl;
                cout << "          DEPOSITAR EFECTIVO           " << endl;
                cout << "======================================" << endl;
                cout << "Saldo actual: $" << saldo << endl;
                cout << "Ingrese el monto a depositar: $";
                cin >> monto;

                if (monto > 0) {
                    saldo += monto;
                    cout << "Deposito exitoso." << endl;
                    cout << "Nuevo saldo: $" << saldo << endl;
                } else {
                    cout << "Monto invalido." << endl;
                }
                break;

            case 3:
                cout << "\n======================================" << endl;
                cout << "        TRANSFERIR EFECTIVO            " << endl;
                cout << "======================================" << endl;
                cout << "Ingrese el monto a transferir: $";
                cin >> monto;

                if (monto > 0 && monto <= saldo) {
                    saldo -= monto;
                    cout << "Transferencia realizada con exito." << endl;
                    cout << "Saldo restante: $" << saldo << endl;
                } else {
                    cout << "Fondos insuficientes o monto invalido." << endl;
                }
                break;

            case 4:
                cout << "\n======================================" << endl;
                cout << "           EXTRAER DINERO              " << endl;
                cout << "======================================" << endl;
                cout << "Ingrese el monto a retirar: $";
                cin >> monto;

                if (monto > 0 && monto <= saldo) {
                    saldo -= monto;
                    cout << "Retiro exitoso." << endl;
                    cout << "Saldo restante: $" << saldo << endl;
                } else {
                    cout << "Fondos insuficientes o monto invalido." << endl;
                }
                break;

            case 5:
                cout << "\nGracias por usar el cajero automatico." << endl;
                break;

            default:
                cout << "\nOpcion invalida. Intente nuevamente." << endl;
        }

        cout << endl;

    } while (opcion != 5);

    return 0;
}