#ifndef INVENTARIO_H
#define INVENTARIO_H

#define MAX_PRODUCTOS 10
#define MAX_NOMBRE 50

void ingresarProductos(char nombres[][MAX_NOMBRE], float precios[], int *cantidad);
float calcularTotal(float precios[], int cantidad);
void encontrarExtremos(char nombres[][MAX_NOMBRE], float precios[], int cantidad);
float calcularPromedio(float precios[], int cantidad);
void buscarProducto(char nombres[][MAX_NOMBRE], float precios[], int cantidad);

#endif
