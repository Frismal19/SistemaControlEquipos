#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char codigo[20];
    char nombre[40];
    char marca[20];
    char responsable[40];
    char estado[20];
    float precio;
} Equipo;

void registrarEquipo()
{
    FILE *archivo = fopen("equipos.txt", "a");
    if (archivo == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        return;
    }

    Equipo e;
    printf("\n--- Registrar Nuevo Equipo ---\n");
    printf("Ingrese codigo: ");
    scanf("%d", &e.codigo);

    printf("Ingrese nombre del equipo: ");
    fflush(stdin);
    gets(e.nombre);

    printf("Ingrese marca del equipo: ");
    gets(e.marca);

    printf("Ingrese el nombre responsable del equipo: ");
    gets(e.responsable);

    printf("Ingrese estado del equipo: ");
    gets(e.estado);

    printf("Ingrese precio del equipo: Q. ");
    scanf("%f", &e.precio);
    fprintf(archivo, "%d;%s;%s;%s;%s;%.2f\n", e.codigo, e.nombre, e.marca, e.responsable, e.estado, e.precio);
    fclose(archivo);

    printf("\nEquipo registrado con exito en el archivo\n");
    printf("Presione Enter para continuar...");
    fflush(stdin);
    getchar();
}

void mostrarEquipos()
{
    FILE *archivo = fopen("equipos.txt", "r");
    if (archivo == NULL)
    {
        printf("\nNo hay equipos registrados aun o no existen en los archivos\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        return;
    }

    Equipo e;
    int contador = 0;

    printf("\n----- EQUIPOS REGISTRADOS -----\n");
    printf("%-8s %-20s %-15s %-20s %-12s %-10s\n", "CODIGO", "NOMBRE", "MARCA", "RESPONSABLE", "ESTADO", "PRECIO");
    printf("-------------------------------------------------------------------------------------------\n");

    while (fscanf(archivo, "%d;[^;\n];[^;\n];[^;\n];[^;\n];%f\n",
                  &e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF)
    {
        printf("%-8d %-20s %-15s %-20s %-12s Q%-9.2f\n", e.codigo, e.nombre, e.marca, e.responsable, e.estado, e.precio);
        contador++;
    }
    fclose(archivo);

    if (contador == 0)
    {
        printf("El archivo esta vacio\n");
    }
    else
    {
        printf("-------------------------------------------------------------------------------------------\n");
        printf("Total de equipos encontrados: %d\n", contador);
    }

    printf("\nPresione Enter para continuar...");
    fflush(stdin);
    getchar();
}

void buscarEquipo()
{
    FILE *archivo = fopen("equipos.txt", "r");
    if (archivo == NULL)
    {
        printf("\nNo hay equipos registrados aun\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        return;
    }

    int codigoBuscar;
    int encontrado = 0;
    Equipo e;

    printf("\n--- Buscar Equipo por Codigo ---\n");
    printf("Ingrese el codigo a buscar: ");
    scanf("%d", &codigoBuscar);

    while (fscanf(archivo, "%d;[^;\n];[^;\n];[^;\n];[^;\n];%f\n",
                  &e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF)
    {
        if (e.codigo == codigoBuscar)
        {
            printf("\nEquipo Encontrado\n");
            printf("Codigo: %d\n", e.codigo);
            printf("Nombre: %s\n", e.nombre);
            printf("Marca: %s\n", e.marca);
            printf("Responsable: %s\n", e.responsable);
            printf("Estado: %s\n", e.estado);
            printf("Precio: Q%.2f\n", e.precio);
            encontrado = 1;
            break;
        }
    }
    fclose(archivo);

    if (encontrado == 0)
    {
        printf("\nEl equipo con el codigo %d no se encuentra registrado\n", codigoBuscar);
    }

    printf("\nPresione Enter para continuar...");
    fflush(stdin);
    getchar();
}

int main()
{
    int opcion;

    do
    {
        system("cls");
        printf("--- Sistema de Control de Equipos ---\n");
        printf("1. Registrar equipo\n");
        printf("2. Mostrar los equipos registrados\n");
        printf("3. Buscar un equipo por codigo\n");
        printf("4. Modificar informacion de un equipo\n");
        printf("5. Eliminar un equipo\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
        case 1:
            registrarEquipo();
            break;
        case 2:
            mostrarEquipos();
            break;
        case 3:
            buscarEquipo();
            break;
        case 4:
            modificarEquipo();
            break;
        case 5:
            eliminarEquipo();
            break;
        case 6:
            printf("\nSCerrando el sistema...\n");
            break;
        default:
            printf("\nOpcion no valida. Seleccione unicamente del 1 al 6");
            fflush(stdin);
            getchar();
        }
    } while (opcion != 6);

    return 0;
}