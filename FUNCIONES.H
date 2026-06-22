#ifndef FUNCIONES_H
#define FUNCIONES_H
typedef struct {
char placa[50];
char marca[50];
char tipo[50];
char condicion[50];
float precio;
int disponible;
} Vehiculo;
int ValidarEnteroConRango(int a, int b);
float ValidarFloatConRango(float a, float b);
void LeerCadena(char cadena[], int a);
int menu();
void CargarArchivo(Vehiculo inventario[], int *cont);
void GuardarArchivo(Vehiculo inventario[], int cont);
void IngresarVehiculo(Vehiculo inventario[], int *cont);
void MostrarInventario(Vehiculo inventario[], int cont);
void BuscarPreferencias(Vehiculo inventario[], int cont);
void RegistrarVenta(Vehiculo inventario[], int cont);
#endif