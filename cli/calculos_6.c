#include "definir_6.h"

int pedirOpcMenu() 
{
    int opcMenu;
    int valido = 0;
    printf("PROGRAMA PARA TIENDA>>>>>>>>>>>>>>>>>>\n");
    printf("1. AGREGAR PRODUCTOS:(maximo %d)\n", MAX_PRODUCTOS);
    printf("2. CALCULAR EL PRECIO TOTAL DEL INVENTARIO\n");
    printf("3. ENCONTRAR EL PRODUCTO MAS CARO Y MAS BARATO\n");
    printf("4. CALCULAR EL PRECIO PROMEDIO DE LOS PRODUCTOS\n");
    printf("5. DAR PRECIO DE UN PRODUCTO\n");

    do 
    {
        printf("elija una opcion: ");
        if (scanf("%d", &opcMenu) != 1 || opcMenu < 1 || opcMenu > 5) 
        {
            printf("Error, ingrese solo numeros del 1 al 5\n");
            while (getchar() != '\n');
        } 
        else 
        {
            valido = 1;
        }
    } while (valido == 0);

    while (getchar() != '\n');
    return opcMenu;
}

int pedirContinuar() 
{
    int opcion;
    int valido = 0;
    do 
    {
        printf("¿Desea volver al menu principal? 1 = si, 0 = no: ");
        if (scanf("%d", &opcion) != 1 || (opcion != 0 && opcion != 1)) 
        {
            printf("   Error, ingrese solo 1 si o 0 No\n");
            while (getchar() != '\n');
        } 
        else 
        {
            valido = 1;
        }
    } while (valido == 0);

    while (getchar() != '\n');
    return opcion;
}

int caso1(int actual, char nombres_productos[][50], char id[][50], float precios[], int stock[]) 
{
    int contador = actual;
    int continuarCase1;
    int valido_case1 = 0;
    printf("\n... INGRESO DE PRODUCTOS ...\n");

    do 
    {
        if (contador >= MAX_PRODUCTOS) 
        {
            printf("%d productos registrados, no puede ingresar mas\n", contador);  
            break;  
        }

        printf("\nProductos %d:\n", contador + 1);

        // ID 
        int idValido = 0;
        do 
        {
            printf("   ID del producto: ");
            if (fgets(id[contador], 50, stdin) != NULL) 
            {
                id[contador][strcspn(id[contador], "\n")] = '\0';
                if (strlen(id[contador]) > 0) idValido = 1;
                else printf("   Error, el ID no puede estar vacio\n");
            } 
        } while (idValido == 0);

        // Nombre 
        int nombreValido = 0;
        do 
        {
            printf("   Nombre del producto: ");
            if (fgets(nombres_productos[contador], 50, stdin) != NULL) 
            {
                nombres_productos[contador][strcspn(nombres_productos[contador], "\n")] = '\0';
                if (strlen(nombres_productos[contador]) > 0) 
                {
                    nombreValido = 1;
                }
                else 
                {
                    printf("   Error, el nombre no puede estar vacio\n");  
                }
            } 
        } while (nombreValido == 0);

        // Precio
        float precio;
        int precioValido = 0;
        do {
            printf("   Precio debe ser (mayor a 0): ");  
            if (scanf("%f", &precio) == 1 && precio > 0) {
                precios[contador] = precio;
                precioValido = 1;
            } 
            else 
            {
                printf("   Error, precio invalido, debe ser un numero mayor a 0\n");  
                while (getchar() != '\n');
            }
        } while (precioValido == 0);

        while (getchar() != '\n');

        // Stock
        int stockValido = 0;
        int cantidadStock;
        do 
        {
            printf("   Stock inicial debes ser (mayor a 0): ");  
            if (scanf("%d", &cantidadStock) == 1 && cantidadStock > 0) {
                stock[contador] = cantidadStock;
                stockValido = 1;
            } 
            else 
            {
                printf("   Error, stock inválido debe ser un número entero mayor a 0.\n");  
                while (getchar() != '\n');
            }
        } while (stockValido == 0);

        while (getchar() != '\n');

        contador++;
        printf("   Agregado. Total: %d\n", contador);

        if (contador < MAX_PRODUCTOS) {
            int continuarValido = 0;
            do 
            {
                printf("\n¿Desea ingresar otro producto? (1=Sí, 0=No): ");  
                if (scanf("%d", &continuarCase1) == 1 && (continuarCase1 == 0 || continuarCase1 == 1)) 
                {
                    continuarValido = 1;
                } 
                else 
                {
                    printf("   Error, ingrese solo 1 o 0.\n");  
                    while (getchar() != '\n');
                }
            } while (!continuarValido);

            while (getchar() != '\n');

            if (continuarCase1 == 0) 
            {
                valido_case1 = 1;
            }
        } 
        else 
        {
            valido_case1 = 1;  
        }

    } while (valido_case1 == 0);

    printf("\nIngreso finalizado %d productos registrados\n", contador);
    return contador;
}

void caso2(int numProductos, float precios[], int stock[]) 
{
    if (numProductos == 0) 
    {
        printf("Error, no hay productos registrados vaya a la opcion 1 primero\n");
        return;
    }

    float total = 0.0f;
    for (int i = 0; i < numProductos; i++) 
    {
        total += precios[i] * stock[i];
    }
    printf("Precio total del inventario (valor): $%.2f\n", total);
}

void caso3(int numProductos, float precios[], char nombres_productos[][50], char id[][50], int stock[]) 
{
    if (numProductos == 0) 
    {
        printf("Error, no hay productos registrados vaya a la opcion 1 primero\n");
        return;
    }

    float precioMin = precios[0];
    float precioMax = precios[0];

    for (int i = 1; i < numProductos; i++) 
    {
        if (precios[i] < precioMin) precioMin = precios[i];
        if (precios[i] > precioMax) precioMax = precios[i];
    }

    printf("\n+-------------------- MÁS CAROS ($%.2f) --------------------+\n", precioMax);
    printf("| ID       | Nombre               | Precio | Stock |\n");
    printf("|----------|-----------------------|--------|-------|\n");
    for (int i = 0; i < numProductos; i++) 
    {
        if (precios[i] == precioMax) 
        {
            printf("| %-8s | %-21s | $%6.2f | %-5d |\n", id[i], nombres_productos[i], precios[i], stock[i]);
        }
    }
    printf("+------------------------------------------------------------+\n");

    printf("\n+-------------------- MÁS BARATOS ($%.2f) -------------------+\n", precioMin);
    printf("| ID       | Nombre                | Precio | Stock |\n");
    printf("|----------|-----------------------|--------|-------|\n");
    for (int i = 0; i < numProductos; i++) 
    {
        if (precios[i] == precioMin) 
        {
            printf("| %-8s | %-21s | $%6.2f | %-5d |\n", id[i], nombres_productos[i], precios[i], stock[i]);
        }
    }
    printf("+------------------------------------------------------------+\n");
}

void caso4(int numProductos, float precios[]) 
{
    if (numProductos == 0) 
    {
        printf("Error, no hay productos registrados vaya a la opcion 1 primero\n");
        return;
    }

    float total = 0.0f;
    for (int i = 0; i < numProductos; i++) 
    {
        total += precios[i];
    }

    float promedio = total / numProductos;
    printf("El precio promedio unitario de los productos: $%.2f\n", promedio);
}

void caso5(int numProductos, char nombres_productos[][50], char id[][50], int stock[], float precios[]) 
{
    if (numProductos == 0) 
    {
        printf("Error, no hay productos registrados vaya a la opcion 1 primero.\n");
        return;
    }
    
    printf("\n+--------------------------------------------+\n");
    printf("| Lista de Productos                         |\n");
    printf("+------+----------+----------------------+-------+\n");
    printf("|  #   | ID       | Nombre                | Stock |\n");
    printf("+------+----------+----------------------+-------+\n");
    for (int i = 0; i < numProductos; i++) 
    {
        printf("| %3d  | %-8s | %-22s | %5d |\n", i, id[i], nombres_productos[i], stock[i]);
    }
    printf("+------+----------+----------------------+-------+\n");
    printf("\n");

    int pv;
    int valido_pv = 0; 
    do 
    {
        printf("Seleccione el indice del producto del cual quiere conocer el precio (#): ");
        if (scanf("%d", &pv) == 1 && pv >= 0 && pv < numProductos) 
        {  
            valido_pv = 1;
        } 
        else 
        {
            printf("Error, seleccion invalida debe ser un numero entre 0 y %d.\n", numProductos - 1);
            while (getchar() != '\n');  
        }
    } while (valido_pv == 0);

    while (getchar() != '\n');
    printf("ID DEL producto [%s] nomb_producto: %s: Precio $%.2f, Stock: %d unidades\n", id[pv], nombres_productos[pv], precios[pv], stock[pv]);
}