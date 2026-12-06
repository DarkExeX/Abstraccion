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
    if (lista->datos == NULL) {
        printf("La lista no esta disponible.\n");
        return;
    }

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
        if (lista.datos[i] == valor) {
            return i;
        }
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

    for (int i = posicion; i < lista->n - 1; i++) {
        lista->datos[i] = lista->datos[i + 1];
    }

    lista->n--;
    printf("Elemento eliminado.\n");
}

// MOSTRAR LISTA
void mostrarLista(Lista lista) {
    printf("\nElementos de la lista: ");

    for (int i = 0; i < lista.n; i++) {
        printf("%d ", lista.datos[i]);
    }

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

                if (posicion != -1) {
                    printf("Elemento encontrado en la posicion %d.\n",
                           posicion);
                } else {
                    printf("Elemento no encontrado.\n");
                }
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

// ESCRIBIR ARCHIVO CSV
void escribirCSV(char nombre[], int edad, float promedio,
                 int calificaciones[], int n,
                 int arreglo[], int m, Lista lista) {

    FILE *archivo = fopen("datos.csv", "w");

    if (archivo == NULL) {
        printf("Error al crear el archivo.\n");
        return;
    }

    fprintf(archivo, "Datos basicos:\n");
    fprintf(archivo, "Nombre: %s, Edad: %d, Promedio: %.2f\n",
            nombre, edad, promedio);

    fprintf(archivo, "\nArreglos:\n");
    fprintf(archivo, "Calificaciones: ");

    for (int i = 0; i < n; i++) {
        fprintf(archivo, "%d ", calificaciones[i]);
    }

    fprintf(archivo, "\n");

    fprintf(archivo, "\nCreados arreglos:\n");
    fprintf(archivo, "Valores: ");

    for (int i = 0; i < m; i++) {
        fprintf(archivo, "%d ", arreglo[i]);
    }

    fprintf(archivo, "\n");

    fprintf(archivo, "\nADT:\n");
    fprintf(archivo, "Lista: ");

    for (int i = 0; i < lista.n; i++) {
        fprintf(archivo, "%d ", lista.datos[i]);
    }

    fprintf(archivo, "\n");

    fclose(archivo);

    printf("\nLos datos han sido guardados correctamente.\n");
}

// LEER ARCHIVO CSV
void leerCSV() {
    FILE *archivo = fopen("datos.csv", "r");
    char linea[500];

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return;
    }

    printf("\n--- CONTENIDO DEL ARCHIVO ---\n");

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        printf("%s", linea);
    }

    fclose(archivo);
}

// FUNCION PRINCIPAL
int main() {
    char nombre[50];
    int edad;
    float promedio;

    printf("Ingresa tu nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    printf("Ingresa tu edad: ");
    scanf("%d", &edad);

    printf("Ingresa tu promedio: ");
    scanf("%f", &promedio);

    // ARREGLO DE CALIFICACIONES
    int n;

    printf("\n¿Cuantas calificaciones deseas ingresar? ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Cantidad no valida.\n");
        return 1;
    }

    int *calificaciones = malloc(n * sizeof(int));

    if (calificaciones == NULL) {
        printf("Error al reservar memoria.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Calificacion %d: ", i + 1);
        scanf("%d", &calificaciones[i]);
    }

    // ARREGLO CREADO DINAMICAMENTE
    int m;

    printf("\n¿Cuantos valores deseas ingresar? ");
    scanf("%d", &m);

    if (m <= 0) {
        printf("Cantidad no valida.\n");
        free(calificaciones);
        return 1;
    }

    int *arreglo = malloc(m * sizeof(int));

    if (arreglo == NULL) {
        printf("Error al reservar memoria.\n");
        free(calificaciones);
        return 1;
    }

    for (int i = 0; i < m; i++) {
        printf("Valor %d: ", i + 1);
        scanf("%d", &arreglo[i]);
    }

    // CREAR Y UTILIZAR ADT
    Lista lista;
    inicializarLista(&lista);

    if (lista.datos == NULL) {
        free(calificaciones);
        free(arreglo);
        return 1;
    }

    menuLista(&lista);

    // GUARDAR Y LEER ARCHIVO
    escribirCSV(nombre, edad, promedio,
                calificaciones, n, arreglo, m, lista);

    leerCSV();

    // LIBERAR MEMORIA
    free(calificaciones);
    free(arreglo);
    free(lista.datos);

    return 0;
}
