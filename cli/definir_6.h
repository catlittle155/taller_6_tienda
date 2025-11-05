#ifndef DEFINIR_6_H
#define DEFINIR_6_H

#include <stdio.h>
#include <string.h>

#define MAX_PRODUCTOS 10

int pedirOpcMenu();
int pedirContinuar();
int caso1(int actual, char nombres_productos[][50], char id[][50], float precios[], int stock[]);
void caso2(int numProductos, float precios[], int stock[]);
void caso3(int numProductos, float precios[], char nombres_productos[][50], char id[][50], int stock[]);
void caso4(int numProductos, float precios[]);
void caso5(int numProductos, char nombres_productos[][50], char id[][50], int stock[], float precios[]);

#endif // DEFINIR_6_H