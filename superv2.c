#include <stdio.h>
#include <string.h>
#include "colors.h"

typedef struct{
    char Origen[50];
    char poderes[100];
    char debilidades[100];
    char archienemigo[80];
}ficha_tecnica;

typedef struct{
    int ID;
    char nombre[80];
    float peso;
    float altura;
    char saga[10];
    int estado;
    ficha_tecnica ficha;
}super;

// prototipos
void registro(super heroe[], int tam);
void buscar_por_id(super personajes[], int *cantidad);
void mensajes();
int valid_int();
float valid_float();
void imprimir_tabla_super(super personajes[], int cantidad);

// MAIN
int main()
{   
    int opc, n;

    printf(YELLOW"Cuantos superheroes ingresara (1-10): ");
    do {
        n = valid_int();
    } while (n < 1 || n > 10);

    super pe[10];

    registro(pe, n);

    do {
        mensajes();
        opc = valid_int();

        switch (opc)
        {
        case 1:
            imprimir_tabla_super(pe, n);
            break;
        case 2:
            buscar_por_id(pe, &n);
            break;
        }
    } while (opc != 0);

    return 0;
}

// MENÚ
void mensajes()
{
    printf(RESET GRAY"\n1) Lista de superheroes\n");
    printf("2) Buscar / Editar / Eliminar\n");
    printf("0) SALIR\n"RESET);
}

// VALIDACIONES
int valid_int ()
{
    int valor;
    while (scanf("%d", &valor) != 1) {
        printf(RESET RED"ERROR: Ingrese un numero valido: "RESET);
        while (getchar() != '\n');
    }
    return valor;
}

float valid_float ()
{
    float valor;
    while (scanf("%f", &valor) != 1) {
        printf(RESET RED"ERROR: Ingrese un numero valido: "RESET);
        while (getchar() != '\n');
    }
    return valor;
}

// REGISTRO CON ID ÚNICO
void registro(super heroe[],int tam)
{
    for (int i = 0; i < tam; i++)
    {
        printf(GREEN"\n--- Superheroe %d ---\n", i+1);

        int repetido;
        do {
            repetido = 0;
            printf("ID: ");
            heroe[i].ID = valid_int();

            for (int j = 0; j < i; j++) {
                if (heroe[j].ID == heroe[i].ID) {
                    printf(RED"ID repetido!\n"GREEN);
                    repetido = 1;
                }
            }
        } while (repetido);

        getchar();

        printf("Nombre: ");
        fgets(heroe[i].nombre, 80, stdin);
        heroe[i].nombre[strcspn(heroe[i].nombre,"\n")] = 0;

        printf("Peso: ");
        heroe[i].peso = valid_float();

        printf("Altura: ");
        heroe[i].altura = valid_float();
        getchar();

        printf("Saga: ");
        fgets(heroe[i].saga, 10, stdin);
        heroe[i].saga[strcspn(heroe[i].saga,"\n")] = 0;

        printf("Origen: ");
        fgets(heroe[i].ficha.Origen,50,stdin);
        heroe[i].ficha.Origen[strcspn(heroe[i].ficha.Origen,"\n")] = 0;

        printf("Poderes: ");
        fgets(heroe[i].ficha.poderes,100,stdin);
        heroe[i].ficha.poderes[strcspn(heroe[i].ficha.poderes,"\n")] = 0;

        printf("Debilidades: ");
        fgets(heroe[i].ficha.debilidades,100,stdin);
        heroe[i].ficha.debilidades[strcspn(heroe[i].ficha.debilidades,"\n")] = 0;

        printf("Archienemigo: ");
        fgets(heroe[i].ficha.archienemigo,80,stdin);
        heroe[i].ficha.archienemigo[strcspn(heroe[i].ficha.archienemigo,"\n")] = 0;

        do {
            printf("Estado (1=SI, 0=NO): ");
            heroe[i].estado = valid_int();
        } while (heroe[i].estado != 0 && heroe[i].estado != 1);
    }
}

// BUSCAR + EDITAR + ELIMINAR
void buscar_por_id(super personajes[], int *cantidad) {

    printf(RESET YELLOW"Ingrese ID: ");
    int id = valid_int();

    int pos = -1;

    for (int i = 0; i < *cantidad; i++) {
        if (personajes[i].ID == id) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf(RED"No encontrado.\n"RESET);
        return;
    }

    super *p = &personajes[pos];

    printf(GREEN"\nNombre: %s\n", p->nombre);
    printf("Estado: %s\n", p->estado ? "Habilitado" : "No/Hbilitado");

    printf(YELLOW"\n1) Cambiar estado\n2) Eliminar\n0) Salir\n");
    int opc = valid_int();

    if (opc == 1) {
        printf("Nuevo estado (1/0): ");
        p->estado = valid_int();
    }
    else if (opc == 2) {
        for (int i = pos; i < (*cantidad)-1; i++) {
            personajes[i] = personajes[i+1];
        }
        (*cantidad)--;

        printf(RED"Eliminado correctamente.\n"RESET);
    }
}

// TABLA SIMPLE
void imprimir_tabla_super(super personajes[], int cantidad) {

    printf(RESET BLUE"\n%-5s %-15s %-10s %-10s %-10s %-6s\n",
           "ID","Nombre","Peso","Altura","Saga","Estado");

    for (int i = 0; i < cantidad; i++) {
        printf("%-5d %-15s %-10.2f %-10.2f %-10s %-6s\n",
               personajes[i].ID,
               personajes[i].nombre,
               personajes[i].peso,
               personajes[i].altura,
               personajes[i].saga,
               personajes[i].estado ? "Habilitado" : "No Habilitado"RESET);
    }
}