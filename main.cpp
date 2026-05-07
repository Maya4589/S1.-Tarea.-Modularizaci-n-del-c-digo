#define _CRT_SECURE_NO_WARNINGS

#include <cstdio>
#include <cstring>

struct Producto {
    char nombre[50];
    char codigo[20];
    int cantidad;
    float precio;
};

const int MAX_PRODUCTOS = 100;

// PROTOTIPOS
void mostrarMenu();
void agregarProducto(Producto inventario[], int& totalProductos);
void listarProductos(Producto inventario[], int totalProductos);
void actualizarCantidad(Producto inventario[], int totalProductos);
void generarReporte(Producto inventario[], int totalProductos);
int buscarProducto(Producto inventario[], int totalProductos, const char codigo[]);

int main() {

    Producto inventario[MAX_PRODUCTOS] = {
        {"Teclado Mecanico", "P001", 10, 45.50f},
        {"Raton Inalambrico", "P002", 3, 15.00f},
        {"Monitor 24 Pulgadas", "P003", 4, 120.00f},
        {"Cable HDMI", "P004", 20, 5.00f},
        {"Auriculares Bluetooth", "P005", 5, 35.00f}
    };

    int totalProductos = 5;
    int opcion;

    do {

        mostrarMenu();

        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n');
            opcion = 0;
        }

        switch (opcion) {

        case 1:
            agregarProducto(inventario, totalProductos);
            break;

        case 2:
            listarProductos(inventario, totalProductos);
            break;

        case 3:
            actualizarCantidad(inventario, totalProductos);
            break;

        case 4:
            generarReporte(inventario, totalProductos);
            break;

        case 5:
            printf("\nSaliendo del sistema. !Hasta pronto!\n");
            break;

        default:
            printf("\n-> Error: Opcion invalida.\n");
        }

    } while (opcion != 5);

    return 0;
}

// FUNCION PARA MOSTRAR MENU
void mostrarMenu() {

    printf("\n==========================================\n");
    printf("   SISTEMA DE GESTION - GADGETXPRESS\n");
    printf("==========================================\n");
    printf("1. Agregar producto\n");
    printf("2. Listar productos\n");
    printf("3. Actualizar cantidad\n");
    printf("4. Reporte de bajo inventario\n");
    printf("5. Salir\n");
    printf("Ingrese una opcion: ");
}

// FUNCION DE AYUDA PARA BUSCAR PRODUCTO
int buscarProducto(Producto inventario[], int totalProductos, const char codigo[]) {

    for (int i = 0; i < totalProductos; i++) {

        if (strcmp(inventario[i].codigo, codigo) == 0) {
            return i;
        }
    }

    return -1;
}

// FUNCION PARA AGREGAR PRODUCTOS
void agregarProducto(Producto inventario[], int& totalProductos) {

    if (totalProductos >= MAX_PRODUCTOS) {
        printf("-> Error: Inventario lleno.\n");
        return;
    }

    Producto nuevo;

    printf("\n--- AGREGAR PRODUCTO ---\n");

    printf("Nombre: ");
    scanf(" %[^\n]", nuevo.nombre);

    printf("Codigo: ");
    scanf("%19s", nuevo.codigo);

    // Verificar si el codigo ya existe
    if (buscarProducto(inventario, totalProductos, nuevo.codigo) != -1) {
        printf("-> Error: Ya existe un producto con ese codigo.\n");
        return;
    }

    printf("Cantidad: ");
    scanf("%d", &nuevo.cantidad);

    printf("Precio: ");
    scanf("%f", &nuevo.precio);

    inventario[totalProductos] = nuevo;
    totalProductos++;

    printf("-> Producto agregado correctamente.\n");
}

// FUNCION PARA LISTAR PRODUCTOS
void listarProductos(Producto inventario[], int totalProductos) {

    printf("\n--- LISTA DE PRODUCTOS ---\n");

    for (int i = 0; i < totalProductos; i++) {

        printf("Codigo: %-5s | Producto: %-25s | Stock: %-3d | Precio: $%.2f\n",
            inventario[i].codigo,
            inventario[i].nombre,
            inventario[i].cantidad,
            inventario[i].precio);
    }
}

// FUNCION PARA ACTUALIZAR CANTIDAD
void actualizarCantidad(Producto inventario[], int totalProductos) {

    char codigo[20];
    int nuevaCantidad;

    printf("\n--- ACTUALIZAR CANTIDAD ---\n");
    printf("Ingrese el codigo del producto: ");
    scanf("%19s", codigo);

    int posicion = buscarProducto(inventario, totalProductos, codigo);

    if (posicion == -1) {

        printf("-> Error: Producto no encontrado.\n");
        return;
    }

    printf("Producto encontrado: %s\n", inventario[posicion].nombre);
    printf("Cantidad actual: %d\n", inventario[posicion].cantidad);

    printf("Ingrese nueva cantidad: ");
    scanf("%d", &nuevaCantidad);

    inventario[posicion].cantidad = nuevaCantidad;

    printf("-> Cantidad actualizada correctamente.\n");
}

// FUNCION PARA GENERAR REPORTE
void generarReporte(Producto inventario[], int totalProductos) {

    bool hayBajoInventario = false;

    printf("\n--- REPORTE DE BAJO INVENTARIO ---\n");

    for (int i = 0; i < totalProductos; i++) {

        if (inventario[i].cantidad < 5) {

            printf("Codigo: %-5s | Producto: %-25s | Stock: %-3d | Precio: $%.2f\n",
                inventario[i].codigo,
                inventario[i].nombre,
                inventario[i].cantidad,
                inventario[i].precio);

            hayBajoInventario = true;
        }
    }

    if (!hayBajoInventario) {
        printf("-> Todos los productos tienen suficiente stock.\n");
    }
}