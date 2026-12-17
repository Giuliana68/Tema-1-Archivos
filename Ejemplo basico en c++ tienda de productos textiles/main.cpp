#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Estructura base del sistema de comercio electrónico
struct Producto {
    int codigo;
    string nombre;
    string categoria;
    double precio;
    int stock;
};

// Función para guardar un producto al final del archivo (modo append)
void registrarProducto(const string& nombreArchivo) {
    ofstream archivo(nombreArchivo, ios::app);
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo para escritura.\n";
        return;
    }

    Producto p;
    cout << "\n--- REGISTRAR NUEVO PRODUCTO ---\n";
    cout << "Codigo (entero): ";
    cin >> p.codigo;
    cin.ignore(); // Limpiar buffer

    cout << "Nombre del producto: ";
    getline(cin, p.nombre);

    cout << "Categoria: ";
    getline(cin, p.categoria);

    cout << "Precio (S/): ";
    cin >> p.precio;

    cout << "Stock disponible: ";
    cin >> p.stock;

    // Guardamos separados por '|' para facilitar la lectura posterior
    archivo << p.codigo << "|"
            << p.nombre << "|"
            << p.categoria << "|"
            << p.precio << "|"
            << p.stock << "\n";

    archivo.close();
    cout << "Producto guardado correctamente en " << nombreArchivo << ".\n";
}

// Función para leer y mostrar todos los productos desde el archivo
void mostrarCatalogo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "\nNo se encontro el archivo o aun no hay productos registrados.\n";
        return;
    }

    string linea;
    cout << "\n=====================================================================\n";
    cout << left << setw(8) << "CODIGO"
         << setw(22) << "NOMBRE"
         << setw(15) << "CATEGORIA"
         << setw(12) << "PRECIO"
         << setw(8) << "STOCK" << "\n";
    cout << "=====================================================================\n";

    bool hayDatos = false;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        size_t pos1 = linea.find('|');
        size_t pos2 = linea.find('|', pos1 + 1);
        size_t pos3 = linea.find('|', pos2 + 1);
        size_t pos4 = linea.find('|', pos3 + 1);

        int codigo = stoi(linea.substr(0, pos1));
        string nombre = linea.substr(pos1 + 1, pos2 - pos1 - 1);
        string categoria = linea.substr(pos2 + 1, pos3 - pos2 - 1);
        double precio = stod(linea.substr(pos3 + 1, pos4 - pos3 - 1));
        int stock = stoi(linea.substr(pos4 + 1));

        cout << left << setw(8) << codigo
             << setw(22) << nombre
             << setw(15) << categoria
             << "S/ " << setw(9) << fixed << setprecision(2) << precio
             << setw(8) << stock << "\n";
        hayDatos = true;
    }

    if (!hayDatos) {
        cout << "El archivo esta vacio.\n";
    }
    cout << "=====================================================================\n";
    archivo.close();
}

// Función auxiliar para crear datos de ejemplo en el archivo
void cargarDatosPrueba(const string& nombreArchivo) {
    ofstream archivo(nombreArchivo); // Sobrescribe con datos limpios de prueba
    if (!archivo.is_open()) {
        cout << "Error al crear datos de prueba.\n";
        return;
    }

    archivo << "104|Chullo de Alpaca|Textiles|45.00|15\n";
    archivo << "101|Manta Tejida Puno|Textiles|120.50|8\n";
    archivo << "105|Guantes de Lana|Accesorios|25.00|30\n";
    archivo << "102|Poncho Artesanal|Ropa|180.00|5\n";
    archivo << "103|Bolso Andino|Accesorios|65.00|12\n";

    archivo.close();
    cout << "\nDatos de prueba cargados en " << nombreArchivo << ".\n";
}

int main() {
    const string ARCHIVO = "productos.txt";
    int opcion;

    do {
        cout << "\n=== SISTEMA E-COMMERCE: GESTION DE ARCHIVOS ===\n";
        cout << "1. Cargar datos iniciales de prueba (productos.txt)\n";
        cout << "2. Registrar nuevo producto en el archivo\n";
        cout << "3. Leer y mostrar catalogo desde el archivo\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cargarDatosPrueba(ARCHIVO);
                break;
            case 2:
                registrarProducto(ARCHIVO);
                break;
            case 3:
                mostrarCatalogo(ARCHIVO);
                break;
            case 0:
                cout << "Cerrando modulo de archivos...\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}