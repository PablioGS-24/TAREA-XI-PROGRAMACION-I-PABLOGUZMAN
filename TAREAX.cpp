#include <iostream>
#include <fstream>
using namespace std;

// ===============================
// STRUCT
// ===============================
struct Producto{
    int codigo;
    char nombre[40];
    char categoria[30];
    int stock;
    float precio;
    bool activo;
};

// ===============================
// FUNCIONES
// ===============================

void menu();
void registrarProducto();
void listarProductos();

// ===============================
// MAIN
// ===============================

int main(){
    menu();
    return 0;
}

// ===============================
// MENÚ
// ===============================

void menu() {
    int opcion;
    do {
        cout << "\n==============================";
        cout << "\n  SISTEMA DE PRODUCTOS";
        cout << "\n==============================";

        cout << "\n1. Registrar producto";
        cout << "\n2. Listar productos";
        cout << "\n3. Salir";
        cout << "\n\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                registrarProducto();
                break;
            case 2:
                listarProductos();
                break;
            case 3:
                cout << "\nPrograma finalizado.\n";
                break;
            default:
                cout << "\nOpcion invalida.\n";
        }
    } while(opcion != 3);
}

// ===============================
// REGISTRAR PRODUCTO
// ===============================

void registrarProducto(){
    Producto producto;
    ofstream archivo("productos.dat", ios::binary | ios::app);

    if(!archivo){
        cout << "Error al abrir el archivo...";
        return;
    }

    cout << "\n========== REGISTRO ==========";
    cout << "\nID => ";
    cin >> producto.codigo;
    cin.ignore();

    cout << "Nombre => ";
    cin.getline(producto.nombre, 40);
    cout << "Categoria => ";
    cin.getline(producto.categoria, 30);

    //ESCRITURA BINARIA
    archivo.write((char*)&producto, sizeof(producto));
    archivo.close();
    cout << "\nProducto Registrado\n";
}

// ===============================
// LISTAR PRODUCTO
// ===============================

void listarProductos(){
    Producto p;
    ifstream archivo("productos.dat", ios::binary);
    if(!archivo){
        cout << "\nError, no existe tal informacion....";
        return;
    }

    cout << "\n========== LISTADO ==========\n";
    while(archivo.read((char*)&p, sizeof(p))){
        cout << "\n-------------------";
        cout << "\nCODIGO => " << p.codigo;
        cout << "\nNOMBRE => " << p.nombre;
        cout << "\nCATEGORIA => " << p.categoria;
    }
    archivo.close();
}