#include "libreria.h"
#include "libreria.c"


int main(void) {
    int opcion;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Ingresar libro\n");
        printf("2. Vender libro\n");
        printf("3. Actualizar inventario\n");
        printf("4. Buscar libro por titulo\n");
        printf("5. Revisar caja\n");
        printf("6. Mostrar todos los libros\n");
        printf("0. Salir\n");

        opcion = leer_entero("Seleccione una opcion: ", 0, 6);

        switch (opcion) {
            case 1:
                ingresar_libro();
                break;
            case 2:
                vender_libro();
                break;
            case 3:
                actualizar_inventario();
                break;
            case 4:
                buscar_libro();
                break;
            case 5:
                revisar_caja();
                break;
            case 6:
                mostrar_todos_los_libros();
                break;
            case 0:
                printf("Programa finalizado.\n");
                break;
        }
    } while (opcion != 0);

    return 0;
}