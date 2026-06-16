#define _CRT_SECURE_NO_WARNINGS

#include <unordered_map>
#include <iomanip>
#include <limits>
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>    

using namespace std;


struct Pieza {
    string id;
    string nombre;
    int stock_actual;
    int punto_de_orden;
    int cantidad_a_ordenar; // Las "+N unidades" que se comprarán si hace falta
    double precio_estimado;
};

class SistemaInventarioTaller {
private:
    unordered_map<string, Pieza> base_datos;

    void moduloSalida(Pieza& pieza) {
        cout << "\n--- [Modulo de Salida] ---" << endl;
        cout << "[+] Asignando pieza a orden de trabajo." << endl;
        pieza.stock_actual--;
        cout << "[+] Actualizar stock automatizado (-1 unidad). Nuevo Stock: " << pieza.stock_actual << endl;


        if (pieza.stock_actual < pieza.punto_de_orden) {
            cout << "[!] ALERTA: ¿Stock < punto de orden?: SI (Stock: "
                << pieza.stock_actual << " < Minimo: " << pieza.punto_de_orden << ")" << endl;

            notificarAlertaReabastecimiento(pieza.nombre);
            generarSolicitudCompra(pieza);
        }
        else {
            cout << "[+] ¿Stock < punto de orden?: NO (Stock en niveles normales)." << endl;
        }
    }


    void moduloEntrada(Pieza& pieza) {
        cout << "\n--- [Modulo de Entrada (Stock en 0)] ---" << endl;
        generarSolicitudCompra(pieza);
    }

    void generarSolicitudCompra(Pieza& pieza) {
        cout << "[1] Generando solicitud de compra para: " << pieza.nombre << endl;
        cotizarProveedores(pieza);
    }

    void cotizarProveedores(Pieza& pieza) {
        cout << "[2] Cotizando con proveedores registrados..." << endl;
        recibirYVerificarPieza(pieza);
    }

    void recibirYVerificarPieza(Pieza& pieza) {
        cout << "[3] Recibiendo y verificando pieza..." << endl;
        ingresarSistemaRegistro(pieza);
    }

    void ingresarSistemaRegistro(Pieza& pieza) {
        cout << "[4] Ingresando pieza al sistema de registro (via QR/Barcode)..." << endl;
        actualizarStockCompra(pieza, pieza.cantidad_a_ordenar);
    }

    void actualizarStockCompra(Pieza& pieza, int cantidad) {
        pieza.stock_actual += cantidad;
        cout << "[+] Actualizar stock auto automatizado (+" << cantidad << " unidades)." << endl;
        cout << "    Nuevo Stock disponible: " << pieza.stock_actual << endl;
    }

    void notificarAlertaReabastecimiento(const string& nombre_pieza) {
        cout << "[NOTIFICACION] Alerta de reabastecimiento emitida para: " << nombre_pieza << endl;
    }

public:
    void registrarPieza(const string& id, const string& nombre, int stock_inicial, int punto_orden, int cant_ordenar, double precio) {
        base_datos[id] = { id, nombre, stock_inicial, punto_orden, cant_ordenar, precio };
    }

    bool existePieza(const string& id) {
        return base_datos.find(id) != base_datos.end();
    }


    void procesarNecesidadPieza(const string& id_pieza) {
        cout << "\n==================================================" << endl;
        cout << "INICIO: Necesidad de pieza para reparacion (ID: " << id_pieza << ")" << endl;
        cout << "==================================================" << endl;

        if (base_datos.find(id_pieza) == base_datos.end()) {
            cout << "[-] ERROR: La pieza no existe en la base de datos." << endl;
            return;
        }

        Pieza& pieza = base_datos[id_pieza];
        cout << "[+] Verificando disponibilidad de stock..." << endl;
        cout << "    Pieza: " << pieza.nombre << " | Stock Actual: " << pieza.stock_actual << endl;

        if (pieza.stock_actual > 0) {
            cout << "[->] ¿Pieza en stock?: SI" << endl;
            moduloSalida(pieza);
        }
        else {
            cout << "[->] ¿Pieza en stock?: NO" << endl;
            moduloEntrada(pieza);
            moduloSalida(pieza);
        }
        cout << "==================================================" << endl;
        cout << "FIN: REPARACION CONTINUA" << endl;
        cout << "==================================================\n" << endl;
    }

    void mostrarInventario() const {
        cout << "\n---------------------------- INVENTARIO ACTUAL ----------------------------" << endl;
        cout << left << setw(10) << "ID" << setw(25) << "Autoparte / Pieza" << setw(15) << "Stock Actual" << setw(15) << "Punto Orden" << "Precio" << endl;
        cout << "---------------------------------------------------------------------------" << endl;
        for (const auto& par : base_datos) {
            const Pieza& p = par.second;
            cout << left << setw(10) << p.id
                << setw(25) << p.nombre
                << setw(15) << p.stock_actual
                << setw(15) << p.punto_de_orden
                << "$" << p.precio_estimado << endl;
        }
        cout << "---------------------------------------------------------------------------\n" << endl;
    }
};

void limpiarBufferGlobal() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//struc para informacion de llantas
struct Llanta {
    bool registrada = false;
    double kmAlComprar = 0;
    double kmActual = 0;
    int tipoTerreno = 1;
};

class Cliente {
private:
    string nombre;
    int aniosFidelidad;
    Llanta llantaActual;

public:
    Cliente(string _nombre, int _anios) : nombre(_nombre), aniosFidelidad(_anios) {}

    int obtenerRango() {
        if (aniosFidelidad >= 3) return 3;
        else if (aniosFidelidad == 2) return 2;
        else if (aniosFidelidad == 1) return 1;
        return 0;
    }

    void comprarLlanta(double kmVehiculo, int terreno) {
        llantaActual.registrada = true;
        llantaActual.kmAlComprar = kmVehiculo;
        llantaActual.kmActual = kmVehiculo;
        llantaActual.tipoTerreno = terreno;
        cout << "\n[EXITO] Nuevo neumatico registrado a los " << kmVehiculo << " km." << endl;
    }

    void registrarVisita(double kmNuevo) {
        if (!llantaActual.registrada) {
            cout << "\n[INFO] El usuario no tiene neumaticos registrados en el sistema. Debe comprar primero." << endl;
            return;
        }
        if (kmNuevo < llantaActual.kmActual) {
            cout << "\n[ERROR] El kilometraje nuevo (" << kmNuevo << ") no puede ser menor al actual." << endl;
            return;
        }
        llantaActual.kmActual = kmNuevo;
        evaluarDesgaste();
    }

    void evaluarDesgaste() {
        double kmRecorridos = llantaActual.kmActual - llantaActual.kmAlComprar;
        double desgasteEfectivo = (llantaActual.tipoTerreno == 2) ? (kmRecorridos * 1.3) : kmRecorridos;
        double limiteDesgaste = 40000.0;

        cout << "\n--- ESTADO DE NEUMATICOS ---" << endl;
        cout << "Kilometros recorridos reales: " << kmRecorridos << " km" << endl;

        if (desgasteEfectivo >= limiteDesgaste) {
            lanzarAlertaOferta();
        }
        else {
            cout << "Estado: Optimo. Vida util restante aproximada: " << (limiteDesgaste - desgasteEfectivo) << " km." << endl;
        }
        cout << "-------------------------" << endl;
    }

    void lanzarAlertaOferta() {
        int rango = obtenerRango();
        double descuento = 0.0;
        if (rango == 1) descuento = 10.0;
        else if (rango == 2) descuento = 20.0;
        else if (rango == 3) descuento = 35.0;

        cout << "\n[ ! ] ALERTA DE SISTEMA: DESGASTE CRITICO DETECTADO [ ! ]" << endl;
        cout << "Hola " << nombre << ", el sistema indica que tus neumaticos han llegado al limite de su vida util." << endl;

        if (descuento > 0) {
            cout << "Como eres un cliente leal (Rango " << rango << "), te regalamos un *"
                << descuento << "% DE DESCUENTO* en la compra de tu proximo set de neumaticos." << endl;
        }
        else {
            cout << "Pasa por el taller para conocer nuestras mejores opciones de reemplazo." << endl;
        }
    }
};


int main()
{
    int opcion;
    string comando;


    SistemaInventarioTaller taller;
    taller.registrarPieza("REF-01", "Filtro de Aceite (Prueba)", 2, 2, 5, 12.0);
    taller.registrarPieza("REF-02", "Pastillas de Freno (Prueba)", 0, 3, 10, 35.0);

    while (true)
    {
        cout << "\n===== MENU PRINCIPAL =====" << endl;
        cout << "1. \"Registro de ganancias anuales\"" << endl;
        cout << "2. \"Sistema de Fidelidad en el taller\"" << endl;
        cout << "3. \"Gestion Stock\"" << endl;
        cout << "4. \"Registro de Vehiculos\"" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";

        while (!(cin >> opcion) || opcion < 1 || opcion > 5) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion no valida. Digite un numero del 1 al 5: ";
        }

        switch (opcion)
        {
        case 1:
        {
            cout << "\nEntraste a Registro de ganancias anuales" << endl;

            struct Registro {
                int anio;
                int mes;
                int dia;
                double ganancia;
            };
            Registro r;

            ifstream lectura("ganancias.txt");
            cout << "--- Registros guardados ---" << endl;
            cout << fixed << setprecision(2);

            while (lectura >> r.anio >> r.mes >> r.dia >> r.ganancia) {
                cout << r.dia << "/" << r.mes << "/" << r.anio << " - Ganancia: " << r.ganancia << endl;
            }
            lectura.close();

            cout << "\n--- Nuevo registro ---" << endl;
            cout << "Anio: ";
            while (!(cin >> r.anio) || r.anio < 0 || r.anio > 10000) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. Digite un anio real (ej. 2026): ";
            }

            cout << "Mes: ";
            while (!(cin >> r.mes) || r.mes < 1 || r.mes > 12) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. Digite un mes valido (1-12): ";
            }

            cout << "Dia: ";
            while (!(cin >> r.dia) || r.dia < 1 || r.dia > 31) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. Digite un dia valido (1-31): ";
            }

            cout << "Ganancia: ";
            while (!(cin >> r.ganancia) || r.ganancia < 0) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. La ganancia no puede ser negativa: ";
            }

            ofstream escritura("ganancias.txt", ios::app);
            escritura << fixed << setprecision(2);
            escritura << r.anio << " " << r.mes << " " << r.dia << " " << r.ganancia << endl;
            escritura.close();

            cout << "\nRegistro guardado correctamente." << endl;
            cout << "Escriba ESC para volver: ";
            cin >> comando;

            if (comando == "ESC" || comando == "esc")
                continue;

            break;
        }

        case 2:
        {

            cout << "\nEntraste al sistema de fidelidad" << endl;
            // Solicitar nombre del cliente
            string nombreCliente;
            cout << "\nIngrese un solo nombre del cliente (sin espacios): ";
            cin >> nombreCliente;
            // Obtener fecha actual para calcular años de fidelidad
            time_t t = time(0);
            tm* now = localtime(&t);
            int anioActual = now->tm_year + 1900;
            int mesActual = now->tm_mon + 1;
            int diaActual = now->tm_mday;
            // Variables para lectura de archivo y cálculo de fidelidad
            string nomArchivo;
            int anioReg = 0, mesReg = 0, diaReg = 0;
            bool clienteEncontrado = false;
            int aniosFidelidadReales = 0;
            //  Leer archivo para verificar si el client ya existe y calcular años de fidelidad
            ifstream archivoLectura("clientes.txt");
            if (archivoLectura.is_open()) {
                while (archivoLectura >> nomArchivo >> anioReg >> mesReg >> diaReg) {
                    if (nomArchivo == nombreCliente) {
                        clienteEncontrado = true;
                        break;
                    }
                }
                archivoLectura.close();
            }

            if (clienteEncontrado) {
                aniosFidelidadReales = anioActual - anioReg;
                if (mesActual < mesReg || (mesActual == mesReg && diaActual < diaReg)) {
                    aniosFidelidadReales--;
                }
                if (aniosFidelidadReales < 0) aniosFidelidadReales = 0;

                cout << "\n[BD] Cliente encontrado. Primera compra: " << diaReg << "/" << mesReg << "/" << anioReg << endl;
                cout << "[BD] Anios de fidelidad calculados: " << aniosFidelidadReales << endl;
            }
            else {
                cout << "\n[BD] Cliente nuevo detectado. Guardando registro hoy: " << diaActual << "/" << mesActual << "/" << anioActual << endl;
                ofstream archivoEscritura("clientes.txt", ios::app);
                archivoEscritura << nombreCliente << " " << anioActual << " " << mesActual << " " << diaActual << endl;
                archivoEscritura.close();

                aniosFidelidadReales = 0;
            }

            Cliente cliente1(nombreCliente, aniosFidelidadReales);
            int opcionCategoria2 = 0;
            // Menú de opciones para el sistema de fidelidad
            while (opcionCategoria2 != 3) {
                cout << "\n=== SISTEMA DE FIDELIDAD Y MANTENIMIENTO DEL TALLER ===" << endl;
                cout << "1. Comprar neumaticos nuevos" << endl;
                cout << "2. Registrar visita al taller (Aviso: Ocupas comprar llantas primero)" << endl;
                cout << "3. Volver al menu principal" << endl;
                cout << "Elige una opcion: ";

                while (!(cin >> opcionCategoria2) || opcionCategoria2 < 1 || opcionCategoria2 > 3) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Opcion no valida. Digite un numero del 1 al 3: ";
                }

                if (opcionCategoria2 == 1) {
                    double km;
                    int terreno;
                    cout << "Ingresa el kilometraje actual del vehiculo: ";
                    while (!(cin >> km) || km < 0 || km > 1000000) {
                        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Dato ilogico. Ingrese un kilometraje valido (0 - 1000000): ";
                    }
                    cout << "Tipo de uso principal (1: Urbano, 2: Rural/Irregular): ";
                    while (!(cin >> terreno) || (terreno != 1 && terreno != 2)) {
                        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Opcion no valida. Digite 1 o 2: ";
                    }
                    cliente1.comprarLlanta(km, terreno);
                }
                else if (opcionCategoria2 == 2) {
                    double km;
                    cout << "Ingresa el kilometraje actual del vehiculo en esta visita: ";
                    while (!(cin >> km) || km < 0 || km > 1000000) {
                        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Dato ilogico. Ingrese un kilometraje valido: ";
                    }
                    cliente1.registrarVisita(km);
                }
            }
            break;
        }

        case 3:
        {
            int subOpcion = 0;
            do {
                cout << "\n=== ENTORNO: GESTION DE INVENTARIO ===" << endl;
                cout << "1. Ver estado del inventario actual" << endl;
                cout << "2. Registrar / Insertar una pieza (Datos de prueba)" << endl;
                cout << "3. Simular solicitud de pieza para reparacion (Flujo)" << endl;
                cout << "4. Volver al Menu Principal" << endl;
                cout << "Seleccione una opcion: ";

                if (!(cin >> subOpcion)) {
                    cout << "Por favor, ingrese un numero valido." << endl;
                    limpiarBufferGlobal();
                    continue;
                }

                switch (subOpcion) {
                case 1:
                    taller.mostrarInventario();
                    break;

                case 2: {
                    string id, nombre;
                    int stock, punto_orden, cant_ordenar;
                    double precio;

                    cout << "\n--- REGISTRAR DATOS DE PRUEBA ---" << endl;
                    cout << "Ingrese ID de la pieza (ej: REF-99): ";
                    limpiarBufferGlobal();
                    getline(cin, id);
                    cout << "Ingrese nombre del repuesto: ";
                    getline(cin, nombre);
                    cout << "Stock inicial: ";
                    cin >> stock;
                    cout << "Punto de orden (Umbral minimo): ";
                    cin >> punto_orden;
                    cout << "Cantidad a comprar en reabastecimiento (+N unidades): ";
                    cin >> cant_ordenar;
                    cout << "Precio estimado ($): ";
                    cin >> precio;

                    taller.registrarPieza(id, nombre, stock, punto_orden, cant_ordenar, precio);
                    cout << "\n[!] Pieza registrada con exito.\n" << endl;
                    break;
                }

                case 3: {
                    string id;
                    cout << "\nIngrese el ID de la pieza necesaria para la reparacion: ";
                    limpiarBufferGlobal();
                    getline(cin, id);

                    if (taller.existePieza(id)) {
                        taller.procesarNecesidadPieza(id);
                    }
                    else {
                        cout << "[-] El ID ingresado no existe. Pruebe primero la opcion 1.\n" << endl;
                    }
                    break;
                }

                case 4:
                    cout << "Saliendo de la gestion de inventario..." << endl;
                    break;

                default:
                    cout << "Opcion invalida, intente de nuevo.\n" << endl;
                }

            } while (subOpcion != 4);

            break;
        }

        case 4:
        {
            cout << "\nEntraste a Registro Vehiculos" << endl;

            cout << "========================================================" << endl;
            cout << "        VEHICULOS ACTUALMENTE EN EL REGISTRO DEL TALLER  " << endl;
            cout << "========================================================" << endl;
            cout << "1. Placa: BCD-123  |  Toyota Corolla  |  Km: 125000" << endl;
            cout << "2. Placa: FGH-456  |  Hyundai Accent  |  Km: 45000" << endl;
            cout << "3. Placa: JKL-789  |  Nissan Sentra   |  Km: 88000" << endl;
            cout << "========================================================\n" << endl;

            string placa, marca;
            int kmActual;
            int presionActual;

            int intervalos[4] = { 5000, 40000, 20000, 40000 };
            int ultimosCambios[4];
            int kmFaltantes[4];
            string nombresServicios[4] = { "Cambio de Aceite", "Cambio de Llantas", "Cambio de Refrigerante", "Cambio de Liquido de Frenos" };

            cout << ">>> INGRESE EL NUEVO VEHICULO QUE ENTRA AL TALLER <<<" << endl;
            cout << "Placa: ";
            cin >> placa;

            cout << "Marca/Modelo: ";
            cin.ignore();
            getline(cin, marca);

            cout << "Kilometraje actual: ";
            while (!(cin >> kmActual) || kmActual < 0 || kmActual > 1000000) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. Kilometraje actual valido (0 - 1000000): ";
            }

            cout << " Historial de ultimos mantenimientos " << endl;
            for (int i = 0; i < 4; i++) {
                cout << "Km del ultimo " << nombresServicios[i] << ": ";
                while (!(cin >> ultimosCambios[i]) || ultimosCambios[i] < 0 || ultimosCambios[i] > kmActual) {
                    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Error. El cambio no puede ser negativo ni mayor al kilometraje actual (" << kmActual << "): ";
                }
            }

            cout << "Presion actual de las llantas (PSI): ";
            while (!(cin >> presionActual) || presionActual < 0 || presionActual > 80) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Dato ilogico. Ingrese una presion valida (0 - 80 PSI): ";
            }

            for (int i = 0; i < 4; i++) {
                int kmPasados = kmActual - ultimosCambios[i];
                kmFaltantes[i] = intervalos[i] - kmPasados;
            }

            cout << "   REPORTE DE DIAGNOSTICO: " << placa << endl;
            cout << "=========================================" << endl;
            cout << "Vehiculo: " << marca << " | Km Actual: " << kmActual << " km\n" << endl;

            for (int i = 0; i < 4; i++) {
                cout << "* " << nombresServicios[i] << ": ";
                if (kmFaltantes[i] <= 0) {
                    cout << "REQUERIDO YA (Excedido por " << (kmFaltantes[i] * -1) << " km)" << endl;
                }
                else {
                    cout << "Faltan " << kmFaltantes[i] << " km." << endl;
                }
            }

            cout << "* Presion de Llantas: ";
            if (presionActual < 32) {
                cout << "BAJA (" << presionActual << " PSI). Inflar a 32 PSI." << endl;
            }
            else {
                cout << "CORRECTA (" << presionActual << " PSI)." << endl;
            }
            cout << "-----------------------------------------" << endl;

            int indiceMasProximo = 0;
            int menorKilometraje = kmFaltantes[0];

            for (int i = 1; i < 4; i++) {
                if (kmFaltantes[i] < menorKilometraje) {
                    menorKilometraje = kmFaltantes[i];
                    indiceMasProximo = i;
                }
            }

            cout << ">>> SERVICIO MAS PROXIMO / URGENTE: <<<" << endl;
            cout << "-> " << nombresServicios[indiceMasProximo] << endl;
            if (menorKilometraje <= 0) {
                cout << "   Estado: VENCIDO por " << (menorKilometraje * -1) << " km." << endl;
            }
            else {
                cout << "   Estado: Le quedan " << menorKilometraje << " km." << endl;
            }
            cout << "=========================================" << endl;

            break;
        }

        case 5:
            cout << "Programa finalizado." << endl;
            return 0;

        default:
            cout << "Opcion invalida." << endl;
            break;
        }
    }
}