/*
Intecap
Curso: Desarrollador Junior
Nombre: Fabricio Garcia
Proyecto: SistemaControlEquipos
Fecha: 15-06-26
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Equipo{
    int codigo;
    char nombre[40];
    char marca[20];
    char responsable[40];
    char estado[20];
    float precio;
};

void registrarEquipo(){
    FILE *archivo = fopen("equipos.txt", "a");
    if (archivo == NULL)
    {
        printf("\nError al abrir el archivo.\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        return;
    }

    struct Equipo e;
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

void mostrarEquipos(){
    FILE *archivo = fopen("equipos.txt", "r");
    if (archivo == NULL)
    {
        printf("\nNo hay equipos registrados aun o no existen en los archivos\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        return;
    }

    struct Equipo e;
    int contador = 0;

    printf("\n----- EQUIPOS REGISTRADOS -----\n");
    printf("%-8s %-20s %-15s %-20s %-12s %-10s\n", "CODIGO", "NOMBRE", "MARCA", "RESPONSABLE", "ESTADO", "PRECIO");
    printf("-------------------------------------------------------------------------------------------\n");

    while (fscanf(archivo, "%d;%[^;\n];%[^;\n];%[^;\n];%[^;\n];%f\n",&e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF)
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

void buscarEquipo(){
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
    struct Equipo e;

    printf("\n--- Buscar Equipo por Codigo ---\n");
    printf("Ingrese el codigo a buscar: ");
    scanf("%d", &codigoBuscar);

    while (fscanf(archivo, "%d;%[^;\n];%[^;\n];%[^;\n];%[^;\n];%f\n",&e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF)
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

void modificarEquipo(){
    FILE *archivo = fopen("equipos.txt", "r");
    FILE *temporal = fopen("temporal.txt", "w");

    if (archivo == NULL)
    {
        printf("\nNo hay equipos registrados aun\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        if (temporal != NULL)
            fclose(temporal);
        return;
    }

    int modificarCodigo;
    int encontrado = 0;
    struct Equipo e;

    printf("\n--- Modificar Informacion de Equipo ---\n");
    printf("Ingrese el codigo del equipo que desea modificar: ");
    scanf("%d", &modificarCodigo);

    while (fscanf(archivo, "%d;%[^;\n];%[^;\n];%[^;\n];%[^;\n];%f\n",&e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF)
    {
        if (e.codigo == modificarCodigo)
        {
            encontrado = 1;
            printf("\nEquipo encontrado actual\nNombre: %s\n", e.nombre);
            printf("\n--- Ingrese los nuevos datos ---\n");

            printf("Nuevo nombre del equipo: ");
            fflush(stdin);
            gets(e.nombre);

            printf("Nueva marca: ");
            gets(e.marca);

            printf("Nuevo responsable asignado: ");
            gets(e.responsable);

            printf("Nuevo estado del equipo: ");
            gets(e.estado);

            printf("Nuevo precio: ");
            scanf("%f", &e.precio);
        }
        fprintf(temporal, "%d;%s;%s;%s;%s;%.2f\n", e.codigo, e.nombre, e.marca, e.responsable, e.estado, e.precio);
    }

    fclose(archivo);
    fclose(temporal);

    remove("equipos.txt");
    rename("temporal.txt", "equipos.txt");

    if (encontrado){
        printf("\nInformacion actualizada con exito\n");
    }else{
        printf("\nEl equipo con el codigo %d no existe\n", modificarCodigo);
    }
    printf("Presione Enter para continuar...");
    fflush(stdin);
    getchar();
}

void eliminarEquipo() {
    FILE *archivo = fopen("equipos.txt", "r");
    FILE *temporal = fopen("temporal.txt", "w");

    if (archivo == NULL) {
        printf("\nNo hay equipos registrados aun\n");
        printf("Presione Enter para continuar...");
        fflush(stdin); getchar();
        if (temporal != NULL) fclose(temporal);
        return;
    }

    int codigoEliminar;
    int encontrado = 0;
    struct Equipo e;

    printf("\n--- Eliminar Registro de Equipo ---\n");
    printf("Ingrese el codigo del equipo a eliminar: ");
    scanf("%d", &codigoEliminar);

    while (fscanf(archivo, "%d;%[^;\n];%[^;\n];%[^;\n];%[^;\n];%f\n", 
           &e.codigo, e.nombre, e.marca, e.responsable, e.estado, &e.precio) != EOF) {
        
        if (e.codigo != codigoEliminar) {
            fprintf(temporal, "%d;%s;%s;%s;%s;%.2f\n", e.codigo, e.nombre, e.marca, e.responsable, e.estado, e.precio);
        } else {
            encontrado = 1;
        }
    }

    fclose(archivo);
    fclose(temporal);

    remove("equipos.txt");
    rename("temporal.txt", "equipos.txt");

    if (encontrado) {
        printf("\nEquipo eliminado correctamente del sistema\n");
    } else {
        printf("\nEl equipo con el codigo %d no existe\n", codigoEliminar);
    }

    printf("Presione Enter para continuar...");
    fflush(stdin); 
    getchar();
}

int main(){
    int opcion;

    do{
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
        printf("\nCerrando el sistema...\n");
        break;
        default:
        printf("\nOpcion no valida. Seleccione unicamente del 1 al 6\n");
        printf("Presione Enter para continuar...");
        fflush(stdin);
        getchar();
        }
    } while (opcion != 6);

    return 0;
}