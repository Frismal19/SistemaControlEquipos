#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int codigo;
    char nombre[40];
    char marca[20];
    char responsable[40];
    char estado[20];
    float precio;
} Equipo;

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