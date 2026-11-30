#include "libreria.h"

typedef struct {
    int codigo;
    char titulo[MAX_TEXTO];
    char autor[MAX_TEXTO];
    double precio;
    int stock;
    long long vendidos;
} Libro;

static Libro libros[MAX_LIBROS];
static int cantidad_libros = 0;
static int siguiente_codigo = 1000;
static double ingreso_total = 0.0;
static long long cantidad_ventas = 0;
static long long libros_vendidos = 0;

static void quitar_espacios(char *texto) {
    size_t inicio = 0;
    size_t fin = strlen(texto);

    while (inicio < fin && isspace((unsigned char)texto[inicio])) {
        inicio++;
    }
    while (fin > inicio && isspace((unsigned char)texto[fin - 1])) {
        fin--;
    }

    memmove(texto, texto + inicio, fin - inicio);
    texto[fin - inicio] = '\0';
}

static void leer_linea(const char *mensaje, char *destino, size_t tamano) {
    for (;;) {
        printf("%s", mensaje);

        if (fgets(destino, (int)tamano, stdin) == NULL) {
            printf("\n");
            exit(EXIT_SUCCESS);
        }

        size_t largo = strlen(destino);
        if (largo > 0 && destino[largo - 1] == '\n') {
            destino[largo - 1] = '\0';
        } else {
            int caracter;
            while ((caracter = getchar()) != '\n' && caracter != EOF) {
                /* Vaciar el resto de la línea. */
            }
        }

        quitar_espacios(destino);
        if (destino[0] != '\0') {
            return;
        }
        printf("El valor no puede estar vacio.\n");
    }
}

static int solo_espacios(const char *texto) {
    while (*texto != '\0') {
        if (!isspace((unsigned char)*texto)) {
            return 0;
        }
        texto++;
    }
    return 1;
}

static int leer_entero(const char *mensaje, int minimo, int maximo) {
    char linea[100];

    for (;;) {
        char *fin;
        leer_linea(mensaje, linea, sizeof(linea));
        errno = 0;
        long valor = strtol(linea, &fin, 10);

        if (errno == 0 && fin != linea && solo_espacios(fin) &&
            valor >= minimo && valor <= maximo) {
            return (int)valor;
        }

        printf("Ingrese un numero entero entre %d y %d.\n", minimo, maximo);
    }
}

static double leer_precio(const char *mensaje) {
    char linea[100];

    for (;;) {
        char *fin;
        leer_linea(mensaje, linea, sizeof(linea));
        errno = 0;
        double valor = strtod(linea, &fin);

        if (errno == 0 && fin != linea && solo_espacios(fin) &&
            isfinite(valor) && valor >= 0.0) {
            return valor;
        }

        printf("Ingrese un precio valido mayor o igual a 0.\n");
    }
}

static int leer_si_no(const char *mensaje) {
    char linea[20];

    for (;;) {
        leer_linea(mensaje, linea, sizeof(linea));
        if (tolower((unsigned char)linea[0]) == 's' && linea[1] == '\0') {
            return 1;
        }
        if (tolower((unsigned char)linea[0]) == 'n' && linea[1] == '\0') {
            return 0;
        }
        printf("Responda s o n.\n");
    }
}

static int titulo_igual(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static int buscar_por_titulo(const char *titulo) {
    for (int i = 0; i < cantidad_libros; i++) {
        if (titulo_igual(libros[i].titulo, titulo)) {
            return i;
        }
    }
    return -1;
}

static int buscar_por_codigo(int codigo) {
    for (int i = 0; i < cantidad_libros; i++) {
        if (libros[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

static void mostrar_libro(const Libro *libro) {
    printf("\nCodigo: %d\n", libro->codigo);
    printf("Titulo: %s\n", libro->titulo);
    printf("Autor:  %s\n", libro->autor);
    printf("Precio: $%.2f\n", libro->precio);
    printf("Stock:  %d\n", libro->stock);
    printf("Vendidos: %lld\n", libro->vendidos);
}

static void alertar_stock(const Libro *libro) {
    if (libro->stock <= 2) {
        printf("ALERTA: queda poco stock de \"%s\" (stock: %d).\n",
               libro->titulo, libro->stock);
    }
}

static void ingresar_libro(void) {
    if (cantidad_libros >= MAX_LIBROS) {
        printf("No hay espacio para ingresar mas libros.\n");
        return;
    }

    Libro *libro = &libros[cantidad_libros];

    do {
        libro->codigo = leer_entero("Codigo: ", 1, 1000000000);
        if (buscar_por_codigo(libro->codigo) != -1) {
            printf("El codigo ya existe. Ingrese otro codigo.\n");
        } else {
            break;
        }
    } while (1);

    leer_linea("Titulo: ", libro->titulo, sizeof(libro->titulo));
    leer_linea("Autor: ", libro->autor, sizeof(libro->autor));
    libro->precio = leer_precio("Precio: ");
    libro->stock = leer_entero("Stock: ", 0, 1000000000);
    libro->vendidos = 0;

    cantidad_libros++;
    printf("Libro ingresado. Codigo: %d\n", libro->codigo);
    alertar_stock(libro);
}

static void vender_libro(void) {
    char titulo[MAX_TEXTO];
    leer_linea("Titulo del libro: ", titulo, sizeof(titulo));

    int indice = buscar_por_titulo(titulo);
    if (indice == -1) {
        printf("No se encontro el libro.\n");
        return;
    }

    Libro *libro = &libros[indice];
    mostrar_libro(libro);

    if (libro->stock == 0) {
        printf("No hay unidades disponibles para vender.\n");
        return;
    }

    int unidades = leer_entero("Unidades a vender: ", 1, libro->stock);
    int es_profesor = leer_si_no("¿El cliente es profesor? (s/n): ");

    double precio_sin_descuento = libro->precio;
    double descuento = (es_profesor && unidades >= 3) ? 0.10 : 0.0;
    double precio_con_descuento = precio_sin_descuento * (1.0 - descuento);
    double total = precio_con_descuento * unidades;

    printf("\nLibro: %s\n", libro->titulo);
    printf("Precio por unidad sin descuento: $%.2f\n", precio_sin_descuento);
    printf("Precio por unidad con descuento: $%.2f\n", precio_con_descuento);
    printf("Unidades: %d\n", unidades);
    printf("Total de la venta: $%.2f\n", total);

    libro->stock -= unidades;
    libro->vendidos += unidades;
    ingreso_total += total;
    cantidad_ventas++;
    libros_vendidos += unidades;

    printf("Venta realizada.\n");
    alertar_stock(libro);
}

static void actualizar_inventario(void) {
    char titulo[MAX_TEXTO];
    leer_linea("Titulo del libro: ", titulo, sizeof(titulo));

    int indice = buscar_por_titulo(titulo);
    if (indice == -1) {
        printf("No se encontro el libro.\n");
        return;
    }

    Libro *libro = &libros[indice];
    printf("Stock actual de \"%s\": %d\n", libro->titulo, libro->stock);
    libro->stock = leer_entero("Ingrese el nuevo stock: ", 0, 1000000000);
    printf("Inventario actualizado.\n");
    alertar_stock(libro);
}

static void buscar_libro(void) {
    char titulo[MAX_TEXTO];
    leer_linea("Titulo del libro: ", titulo, sizeof(titulo));

    int indice = buscar_por_titulo(titulo);
    if (indice == -1) {
        printf("No se encontro el libro.\n");
        return;
    }

    mostrar_libro(&libros[indice]);
}

static void revisar_caja(void) {
    printf("\n--- Resumen de caja ---\n");
    printf("Ingreso total: $%.2f\n", ingreso_total);
    printf("Ventas realizadas: %lld\n", cantidad_ventas);
    printf("Libros vendidos: %lld\n", libros_vendidos);

    int mejor = -1;
    for (int i = 0; i < cantidad_libros; i++) {
        if (libros[i].vendidos > 0 &&
            (mejor == -1 || libros[i].vendidos > libros[mejor].vendidos)) {
            mejor = i;
        }
    }

    if (mejor == -1) {
        printf("Libro mas vendido: aun no hay ventas.\n");
    } else {
        printf("Libro mas vendido: %s (%lld unidades)\n",
               libros[mejor].titulo, libros[mejor].vendidos);
    }
}

static void mostrar_todos_los_libros(void) {
    if (cantidad_libros == 0) {
        printf("No hay libros ingresados.\n");
        return;
    }

    printf("\n--- Inventario ---\n");
    for (int i = 0; i < cantidad_libros; i++) {
        mostrar_libro(&libros[i]);
    }
}