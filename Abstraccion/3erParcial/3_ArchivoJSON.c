#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ESTRUCTURA DEL ADT LISTA
typedef struct {
    int *datos;
    int n;
    int capacidad;
} Lista;

// INICIALIZAR LISTA
void inicializarLista(Lista *lista) {
    lista->n = 0;
    lista->capacidad = 2;
    lista->datos = malloc(lista->capacidad * sizeof(int));

    if (lista->datos == NULL) {
        printf("Error al crear la lista.\n");
        lista->capacidad = 0;
    }
}

// INSERTAR ELEMENTOS
void insertar(Lista *lista, int valor) {
    if (lista->datos == NULL)
        return;

    if (lista->n == lista->capacidad) {
        int nuevaCapacidad = lista->capacidad * 2;
        int *temp = realloc(lista->datos,
                            nuevaCapacidad * sizeof(int));

        if (temp == NULL) {
            printf("No se pudo ampliar la lista.\n");
            return;
        }

        lista->datos = temp;
        lista->capacidad = nuevaCapacidad;
    }

    lista->datos[lista->n] = valor;
    lista->n++;
}

// BUSCAR ELEMENTO
int buscar(Lista lista, int valor) {
    for (int i = 0; i < lista.n; i++) {
        if (lista.datos[i] == valor)
            return i;
    }

    return -1;
}

// ELIMINAR ELEMENTO
void eliminar(Lista *lista, int valor) {
    int posicion = buscar(*lista, valor);

    if (posicion == -1) {
        printf("Elemento no encontrado.\n");
        return;
    }

    for (int i = posicion; i < lista->n - 1; i++)
        lista->datos[i] = lista->datos[i + 1];

    lista->n--;
    printf("Elemento eliminado.\n");
}

// MOSTRAR LISTA
void mostrarLista(Lista lista) {
    printf("\nElementos de la lista: ");

    for (int i = 0; i < lista.n; i++)
        printf("%d ", lista.datos[i]);

    printf("\n");
}

// MENU DEL ADT
void menuLista(Lista *lista) {
    int opcion, valor;

    do {
        printf("\n--- MENU ADT LISTA ---\n");
        printf("1. Insertar\n");
        printf("2. Buscar\n");
        printf("3. Eliminar\n");
        printf("4. Mostrar\n");
        printf("5. Salir\n");
        printf("Selecciona una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Ingresa un valor: ");
                scanf("%d", &valor);
                insertar(lista, valor);
                break;

            case 2: {
                printf("Ingresa el valor a buscar: ");
                scanf("%d", &valor);

                int posicion = buscar(*lista, valor);

                if (posicion != -1)
                    printf("Elemento encontrado en la posicion %d.\n",
                           posicion);
                else
                    printf("Elemento no encontrado.\n");

                break;
            }

            case 3:
                printf("Ingresa el valor a eliminar: ");
                scanf("%d", &valor);
                eliminar(lista, valor);
                break;

            case 4:
                mostrarLista(*lista);
                break;

            case 5:
                printf("Saliendo del menu...\n");
                break;

            default:
                printf("Opcion no valida.\n");
        }

    } while (opcion != 5);
}

// ESCRIBIR ARCHIVO JSON
void escribirJSON(char nombre[], int edad, float promedio,
                  int calificaciones[], int n,
                  int arreglo[], int m, Lista lista) {

    FILE *archivo = fopen("datos.json", "w");

    if (archivo == NULL) {
        printf("Error al crear el archivo.\n");
        return;
    }

    fprintf(archivo, "{\n");

    fprintf(archivo, "  \"Datos basicos\": {\n");
    fprintf(archivo, "    \"Nombre\": \"%s\",\n", nombre);
    fprintf(archivo, "    \"Edad\": %d,\n", edad);
    fprintf(archivo, "    \"Promedio\": %.2f\n", promedio);
    fprintf(archivo, "  },\n");

    fprintf(archivo, "  \"Arreglos\": {\n");
    fprintf(archivo, "    \"Calificaciones\": [");

    for (int i = 0; i < n; i++) {
        fprintf(archivo, "%d", calificaciones[i]);

        if (i < n - 1)
            fprintf(archivo, ", ");
    }

    fprintf(archivo, "]\n");
    fprintf(archivo, "  },\n");

    fprintf(archivo, "  \"Creados arreglos\": [");

    for (int i = 0; i < m; i++) {
        fprintf(archivo, "%d", arreglo[i]);

        if (i < m - 1)
            fprintf(archivo, ", ");
    }

    fprintf(archivo, "],\n");

    fprintf(archivo, "  \"ADT\": [");

    for (int i = 0; i < lista.n; i++) {
        fprintf(archivo, "%d", lista.datos[i]);

        if (i < lista.n - 1)
            fprintf(archivo, ", ");
    }

    fprintf(archivo, "]\n");

    fprintf(archivo, "}\n");

    fclose(archivo);
    printf("\nDatos guardados correctamente.\n");
}

// LEER ARCHIVO JSON
void leerJSON() {
    FILE *archivo = fopen("datos.json", "r");
    char linea[500];

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return;
    }

    printf("\n--- CONTENIDO DEL ARCHIVO JSON ---\n");

    while (fgets(linea, sizeof(linea), archivo) != NULL)
        printf("%s", linea);

    fclose(archivo);
}

// FUNCION PRINCIPAL
int main() {
    char nombre[50];
    int edad, n, m;
    float promedio;

    printf("Ingresa tu nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    printf("Ingresa tu edad: ");
    scanf("%d", &edad);

    printf("Ingresa tu promedio: ");
    scanf("%f", &promedio);

    // ARREGLO DE CALIFICACIONES
    printf("\n¿Cuantas calificaciones deseas ingresar? ");
    scanf("%d", &n);

    if (n <= 0)
        return 1;

    int *calificaciones = malloc(n * sizeof(int));

    if (calificaciones == NULL)
        return 1;

    for (int i = 0; i < n; i++) {
        printf("Calificacion %d: ", i + 1);
        scanf("%d", &calificaciones[i]);
    }

    // ARREGLO DINAMICO
    printf("\n¿Cuantos valores deseas ingresar? ");
    scanf("%d", &m);

    if (m <= 0) {
        free(calificaciones);
        return 1;
    }

    int *arreglo = malloc(m * sizeof(int));

    if (arreglo == NULL) {
        free(calificaciones);
        return 1;
    }

    for (int i = 0; i < m; i++) {
        printf("Valor %d: ", i + 1);
        scanf("%d", &arreglo[i]);
    }

    // ADT
    Lista lista;
    inicializarLista(&lista);

    if (lista.datos == NULL) {
        free(calificaciones);
        free(arreglo);
        return 1;
    }

    menuLista(&lista);

    // GUARDAR Y LEER ARCHIVO
    escribirJSON(nombre, edad, promedio,
                 calificaciones, n, arreglo, m, lista);

    leerJSON();

    // LIBERAR MEMORIA
    free(calificaciones);
    free(arreglo);
    free(lista.datos);

    return 0;
}
