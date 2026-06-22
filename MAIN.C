#include <stdio.h>
#include "funciones.h"
int main() {
Vehiculo inventario[100];
int cont = 0;
int opcion;
CargarArchivo(inventario, &cont);
do {
opcion = menu();
switch (opcion) {
case 1:
IngresarVehiculo(inventario, &cont);
GuardarArchivo(inventario, cont);
break;
case 2:
MostrarInventario(inventario, cont);
break;
case 3:
BuscarPreferencias(inventario, cont);
break;
case 4:
RegistrarVenta(inventario, cont);
GuardarArchivo(inventario, cont);
break;
case 5:
printf("Saliendo y guardando datos...\n");
GuardarArchivo(inventario, cont);
break;
}
} while (opcion != 5);
return 0;
}