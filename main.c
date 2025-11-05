#include <stdio.h>
#include "inventario.h"

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    float precios[MAX_PRODUCTOS];
    int cantidad = 0;
    int opcion;
    
    printf("=== SISTEMA DE INVENTARIO ===\n\n");
    
    ingresarProductos(nombres, precios, &cantidad);
    
    do {
        printf("\n=== MENÚ ===\n");
        printf("1. Calcular precio total\n");
        printf("2. Encontrar producto más caro y más barato\n");
        printf("3. Calcular precio promedio\n");
        printf("4. Buscar producto por nombre\n");
        printf("5. Salir\n");
        printf("Opción: ");
        {
            char _buf[64];
            if (fgets(_buf, sizeof(_buf), stdin) == NULL) {
                opcion = 0;
            } else if (sscanf(_buf, "%d", &opcion) != 1) {
                opcion = 0;
            }
        }
        
        switch(opcion) {
            case 1:
                printf("\nPrecio total del inventario: $%.2f\n", calcularTotal(precios, cantidad));
                break;
            case 2:
                encontrarExtremos(nombres, precios, cantidad);
                break;
            case 3:
                printf("\nPrecio promedio: $%.2f\n", calcularPromedio(precios, cantidad));
                break;
            case 4:
                buscarProducto(nombres, precios, cantidad);
                break;
            case 5:
                printf("¡Hasta luego!\n");
                break;
            default:
                printf("Opción inválida.\n");
        }
    } while(opcion != 5);
    
    return 0;
}
