#include <stdio.h>
#include <string.h>
#include "funciones.h"
int ValidarEnteroConRango(int a, int b){
int n=0, aux=0;
do
{
aux=scanf("%i",&n);
while (getchar()!='\n');
if (aux!=1||n<a||n>b)
{
printf("Error: Datos invalidos\n");
printf(">> ");
}
} while (aux!=1||n<a||n>b);
return n;
}
float ValidarFloatConRango(float a, float b){
float n=0;
int aux=0;
do
{
aux=scanf("%f",&n);
while (getchar()!='\n');
if (aux!=1||n<a||n>b)
{
printf("Error: Datos invalidos\n");
printf(">> ");
}
} while (aux!=1||n<a||n>b);
return n;
}
void LeerCadena(char placas[], int a){
int len=0;
fgets(placas,a,stdin);
len=strlen(placas)-1;
placas[len]='\0';
}
int menu(){
int opc;
printf("\n--- CONCESIONARIA RUEDAS DE ORO ---\n");
printf("1. Ingreso de vehiculos al inventario\n");
printf("2. Visualizacion general de datos\n");
printf("3. Buscar vehiculos por preferencias\n");
printf("4. Registrar venta\n");
printf("5. Salir\n");
printf("Seleccione una opcion: ");
opc=ValidarEnteroConRango(1, 5);
return opc;
}
void CargarArchivo(Vehiculo inventario[], int *cont){
FILE *archivo = fopen("inventario.dat", "rb");
if(archivo != NULL){
fread(cont, sizeof(int), 1, archivo);
fread(inventario, sizeof(Vehiculo), *cont, archivo);
fclose(archivo);
}
}
void GuardarArchivo(Vehiculo inventario[], int cont){
FILE *archivo = fopen("inventario.dat", "wb");
if(archivo != NULL){
fwrite(&cont, sizeof(int), 1, archivo);
fwrite(inventario, sizeof(Vehiculo), cont, archivo);
fclose(archivo);
}
}
void IngresarVehiculo (Vehiculo inventario[], int *cont){
printf("Ingrese la placa del vehiculo %d: ",(*cont+1));
LeerCadena(inventario[*cont].placa, 50);
printf("Ingrese la marca del vehiculo (Ej. Chevrolet): ");
LeerCadena(inventario[*cont].marca, 50);
printf("Ingrese el tipo del vehiculo (Ej. camioneta): ");
LeerCadena(inventario[*cont].tipo, 50);
printf("Ingrese la condicion (nuevo/usado): ");
LeerCadena(inventario[*cont].condicion, 50);
printf("Ingrese el precio del vehiculo: ");
inventario[*cont].precio = ValidarFloatConRango(0, 100000);
inventario[*cont].disponible = 1;
(*cont)++;
printf("Vehiculo registrado con exito.\n");
}
void MostrarInventario(Vehiculo inventario[], int cont){
if (cont==0)
{
printf("No existen valores para mostrar\n");
return;
}
printf("\nEstado\tPrecio\t\tMarca\t\tTipo\t\tCondicion\tPlaca\n");
for (int i = 0; i < cont; i++)
{
printf("%d\t%.2f\t%s\t\t%s\t\t%s\t\t%s\n", inventario[i].disponible, inventario[i].precio, inventario[i].marca, inventario[i].tipo, inventario[i].condicion, inventario[i].placa);
printf("------------------------------------------------------------------------------------\n");
}
}
void BuscarPreferencias(Vehiculo inventario[], int cont){
char tipoBuscado[50];
char marcaBuscada[50];
char condicionBuscada[50];
float presupuesto;
int encontrados = 0;
if (cont==0)
{
printf("Primero ingrese vehiculos al inventario\n");
return;
}
printf("--- Preferencias del Cliente ---\n");
printf("Ingrese tipo de vehiculo deseado (Ej. camioneta): ");
LeerCadena(tipoBuscado, 50);
printf("Ingrese marca deseada (Ej. Chevrolet): ");
LeerCadena(marcaBuscada, 50);
printf("Ingrese condicion deseada (nuevo/usado): ");
LeerCadena(condicionBuscada, 50);
printf("Ingrese el presupuesto maximo: ");
presupuesto = ValidarFloatConRango(0, 100000);
printf("\n--- Resultados de Busqueda ---\n");
for (int i = 0; i < cont; i++)
{
if (inventario[i].disponible == 1 &&
strcmp(inventario[i].tipo, tipoBuscado) == 0 &&
strcmp(inventario[i].marca, marcaBuscada) == 0 &&
strcmp(inventario[i].condicion, condicionBuscada) == 0 &&
inventario[i].precio <= presupuesto)
{
printf("- Placa: %s | %s %s %s | Precio: $%.2f\n", inventario[i].placa, inventario[i].marca, inventario[i].tipo, inventario[i].condicion, inventario[i].precio);
encontrados++;
}
}
if(encontrados == 0){
printf("No se han encontrado similitudes para este cliente.\n");
}
}
void RegistrarVenta(Vehiculo inventario[], int cont){
char placaBuscada[50];
int indice=-1;
if (cont==0)
{
printf("Primero ingrese vehiculos\n");
return;
}
printf("Ingrese la placa del vehiculo a vender: ");
LeerCadena(placaBuscada,50);
for (int i = 0; i < cont; i++)
{
if (inventario[i].disponible == 1 && strcmp(inventario[i].placa, placaBuscada) == 0)
{
indice = i;
break;
}
}
if (indice != -1)
{
inventario[indice].disponible = 0;
printf("Venta realizada. El vehiculo ha sido sacado del inventario.\n");
}else{
printf("Vehiculo no encontrado o ya ha sido vendido.\n");
}
}