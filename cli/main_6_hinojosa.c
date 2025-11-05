#include <stdio.h>
#include <string.h>
#include "definir_6.h"


char nombres_productos[MAX_PRODUCTOS][50] = {0};
char id[MAX_PRODUCTOS][50] = {0};
float precios[MAX_PRODUCTOS] = {0};
int stock[MAX_PRODUCTOS] = {0};
int numProductos = 0;

int main()
{
    int continuar;

    do
    {
        int opcMenu = pedirOpcMenu();
        switch (opcMenu)
        {
        case 1:
            numProductos = caso1(numProductos, nombres_productos, id, precios, stock);
            break;
        case 2:
            caso2(numProductos, precios, stock);
            break;
        case 3:
            caso3(numProductos, precios, nombres_productos, id, stock);
            break;
        case 4:
            caso4(numProductos, precios);
            break;
        case 5:
            caso5(numProductos, nombres_productos, id, stock, precios);
            break;
        default:
            printf("opcion invalida\n");
            break;
        }
        continuar = pedirContinuar();
    } while (continuar == 1);

    printf("saliendo del programa............\n");
    return 0;
}