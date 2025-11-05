#include <stdio.h>
#include <string.h>
#include "inventario.h"

void ingresarProductos(char nombres[][MAX_NOMBRE], float precios[], int *cantidad) {
    printf("¿Cuántos productos desea ingresar? (máximo %d): ", MAX_PRODUCTOS);
    scanf("%d", cantidad);
    
    if (*cantidad > MAX_PRODUCTOS) *cantidad = MAX_PRODUCTOS;
    
    for (int i = 0; i < *cantidad; i++) {
        printf("\nProducto %d:\n", i + 1);
        printf("Nombre: ");
        scanf(" %[^\n]", nombres[i]);
        printf("Precio: $");
        #include <stdio.h>
        #include <string.h>
        #include "inventario.h"

        void ingresarProductos(char nombres[][MAX_NOMBRE], float precios[], int *cantidad) {
            char buffer[128];
            int n = 0;

            printf("¿Cuántos productos desea ingresar? (máximo %d): ", MAX_PRODUCTOS);
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                *cantidad = 0;
                return;
            }
            if (sscanf(buffer, "%d", &n) != 1) {
                *cantidad = 0;
                return;
            }

            if (n < 0) n = 0;
            if (n > MAX_PRODUCTOS) {
                printf("Se acepta un máximo de %d productos. Se cargarán los primeros %d.\n", MAX_PRODUCTOS, MAX_PRODUCTOS);
                n = MAX_PRODUCTOS;
            }

            *cantidad = n;

            for (int i = 0; i < *cantidad; i++) {
                printf("\nProducto %d:\n", i + 1);
                printf("Nombre: ");
                if (fgets(nombres[i], MAX_NOMBRE, stdin) == NULL) {
                    nombres[i][0] = '\0';
                } else {
                    size_t len = strlen(nombres[i]);
                    if (len > 0 && nombres[i][len - 1] == '\n') nombres[i][len - 1] = '\0';
                }

                printf("Precio: $");
                if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                    precios[i] = 0.0f;
                } else {
                    if (sscanf(buffer, "%f", &precios[i]) != 1) {
                        precios[i] = 0.0f;
                    }
                }
            }
        }

        float calcularTotal(float precios[], int cantidad) {
            float total = 0;
            for (int i = 0; i < cantidad; i++) {
                total += precios[i];
            }
            return total;
        }

        void encontrarExtremos(char nombres[][MAX_NOMBRE], float precios[], int cantidad) {
            if (cantidad <= 0) {
                printf("No hay productos cargados.\n");
                return;
            }

            int indiceMasCaro = 0, indiceMasBarato = 0;

            for (int i = 1; i < cantidad; i++) {
                if (precios[i] > precios[indiceMasCaro]) {
                    indiceMasCaro = i;
                }
                if (precios[i] < precios[indiceMasBarato]) {
                    indiceMasBarato = i;
                }
            }

            printf("\nProducto más caro: %s - $%.2f\n", nombres[indiceMasCaro], precios[indiceMasCaro]);
            printf("Producto más barato: %s - $%.2f\n", nombres[indiceMasBarato], precios[indiceMasBarato]);
        }

        float calcularPromedio(float precios[], int cantidad) {
            if (cantidad <= 0) return 0.0f;
            return calcularTotal(precios, cantidad) / cantidad;
        }

        void buscarProducto(char nombres[][MAX_NOMBRE], float precios[], int cantidad) {
            char busqueda[MAX_NOMBRE];
            char buffer[128];

            if (cantidad <= 0) {
                printf("No hay productos cargados.\n");
                return;
            }

            printf("\nIngrese el nombre del producto a buscar: ");
            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                printf("Entrada inválida.\n");
                return;
            }
            /* eliminar salto final */
            size_t blen = strlen(buffer);
            if (blen > 0 && buffer[blen - 1] == '\n') buffer[blen - 1] = '\0';
            strncpy(busqueda, buffer, MAX_NOMBRE - 1);
            busqueda[MAX_NOMBRE - 1] = '\0';

            for (int i = 0; i < cantidad; i++) {
                if (strcmp(nombres[i], busqueda) == 0) {
                    printf("Producto encontrado: %s - $%.2f\n", nombres[i], precios[i]);
                    return;
                }
            }
            printf("Producto no encontrado.\n");
        }
