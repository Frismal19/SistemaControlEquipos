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
    printf("Sistema de Control de Equipos Iniciado.\n");
    return 0;
}