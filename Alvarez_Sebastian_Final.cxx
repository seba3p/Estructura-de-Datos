//Uso de ia: https://claude.ai/share/e7850ce9-b49e-4bf4-9a84-4fd37320db6e
//  Examen Final - Ordenamiento y Busqueda (Unidad 5)Sebastian Alvarez
//  Inventario del kiosco

#include <iostream>
#include <string>
#include <iomanip>   // setw, left, right (para alinear la tabla)
#include <cstdlib>   // exit

#ifdef _WIN32
#include <windows.h> // solo se incluye en Windows, para activar los colores
#endif

using namespace std;

// CONSTANTES
const int MAX_PRODUCTOS = 15;   // tamano de los arreglos
const int MIN_PRODUCTOS = 5;    // minimo de productos a cargar
const int CODIGO_MIN = 1000;
const int CODIGO_MAX = 9999;
const int NOMBRE_MIN = 3;       // largo minimo del nombre
const int NOMBRE_MAX = 15;      // largo maximo del nombre
const int STOCK_MIN = 0;
const int STOCK_MAX = 500;
const int ANCHO = 60;           // ancho de los recuadros

// Secuencias ANSI para los colores
const string RESET    = "\033[0m";
const string ROJO     = "\033[31m"; //errores y "no encontrado"
const string VERDE    = "\033[32m"; //intercambios y mensajes de exito
const string AMARILLO = "\033[33m"; //elementos que se estan comparando
const string CIAN     = "\033[36m"; //producto encontrado
const string GRIS     = "\033[90m"; //parte del arreglo descartada (busqueda binaria)


// PROTOTIPOS
void activarColores();
void limpiarPantalla();
void encabezado(string titulo);
void mostrarError(string mensaje);
string leerLinea();
int leerEntero(string mensaje, int minimo, int maximo);
string leerNombre(string mensaje);
bool existeCodigo(const int codigos[], int cargados, int codigo);
void cargarDatos(int codigos[], string nombres[], int stocks[], int cantidad);
void mostrarTabla(const int codigos[], const string nombres[], const int stocks[],
                int cantidad, int pos1 = -1, int pos2 = -1, string color = "");
void mostrarTablaBinaria(const int codigos[], const string nombres[], const int stocks[],
                        int cantidad, int bajo, int central, int alto);
void mostrarContadores(int comparaciones, int intercambios);
void pausar(bool &pasoAPaso);
void pausarSimple();
void intercambiar(int codigos[], string nombres[], int stocks[], int i, int j);
void ordenarBurbuja(int codigos[], string nombres[], int stocks[], int cantidad,
                    int &comparaciones, int &intercambios, bool &pasoAPaso);
int buscarSecuencial(const int codigos[], int cantidad, int buscado, int &comparaciones);
int buscarSecuencialNombre(const string nombres[], int cantidad, string buscado, int &comparaciones);
int buscarBinaria(const int codigos[], const string nombres[], const int stocks[],
                int cantidad, int buscado, int &comparaciones, bool &pasoAPaso);
void mostrarProducto(int codigo, string nombre, int stock, int posicion);
void mostrarResumenFinal(int compOrd, int swapOrd, int busquedas, int encontradas,
                int totalSec, int totalBin);


//  FUNCIONES DE PANTALLA

// Activa los colores ANSI solo en Windows 10/11
void activarColores() {
#ifdef _WIN32
    #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
    #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
    #endif
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    GetConsoleMode(consola, &modo);
    SetConsoleMode(consola, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

// Borra la pantalla
void limpiarPantalla() {
    cout << "\033[2J\033[H";
}

// Limpia la pantalla y dibuja el titulo dentro de un recuadro.
void encabezado(string titulo) {
    limpiarPantalla();
    string linea = "+" + string(ANCHO - 2, '=') + "+";
    int espacios = (ANCHO - 2 - (int)titulo.length()) / 2;
    if (espacios < 0) espacios = 0;
    int resto = ANCHO - 2 - espacios - (int)titulo.length();
    if (resto < 0) resto = 0;
    cout << linea << "\n";
    cout << "|" << string(espacios, ' ') << titulo << string(resto, ' ') << "|\n";
    cout << linea << "\n\n";
}

// Muestra un mensaje de error en rojo
void mostrarError(string mensaje) {
    cout << ROJO << "  [ERROR] " << mensaje << RESET << "\n";
}

// Muestra el contador de comparaciones e intercambios
void mostrarContadores(int comparaciones, int intercambios) {
    cout << "\n------------------------------------------------------------\n";
    cout << "Comparaciones acumuladas: " << comparaciones
        << "   |   Intercambios acumulados: " << intercambios << "\n";
}

// Espera ENTER. Si el usuario escribe S y ENTER se desactiva el modo
void pausar(bool &pasoAPaso) {
    cout << "\nENTER para seguir (o S + ENTER para saltar hasta el final): ";
    string texto = leerLinea();
    if (texto == "s" || texto == "S") {
        pasoAPaso = false;
    }
}

// Pausa comun: solo espera ENTER
void pausarSimple() {
    cout << "\nPresiona ENTER para continuar...";
    leerLinea();
}

// Muestra los tres arreglos como una tabla, con el indice de cada fila.

void mostrarTabla(const int codigos[], const string nombres[], const int stocks[],
                int cantidad, int pos1, int pos2, string color) {
    cout << "+-----+--------+-----------------+-------+\n";
    cout << "| Pos | Codigo | Nombre          | Stock |\n";
    cout << "+-----+--------+-----------------+-------+\n";
    for (int i = 0; i < cantidad; i++) {
        bool resaltar = (i == pos1 || i == pos2);
        if (resaltar) cout << color;
        cout << "| " << setw(3) << i << " | " << setw(6) << codigos[i]
            << " | " << left << setw(15) << nombres[i] << right
            << " | " << setw(5) << stocks[i] << " |";
        if (resaltar) cout << RESET;
        cout << "\n";
    }
    cout << "+-----+--------+-----------------+-------+\n";
}

// Tabla para la busqueda binaria:
//  - fuera de [bajo, alto]  -> gris (parte descartada)
//  - elemento central       -> amarillo
//  - al costado se marca donde estan bajo, central y alto
void mostrarTablaBinaria(const int codigos[], const string nombres[], const int stocks[],
                        int cantidad, int bajo, int central, int alto) {
    cout << "+-----+--------+-----------------+-------+\n";
    cout << "| Pos | Codigo | Nombre          | Stock |\n";
    cout << "+-----+--------+-----------------+-------+\n";
    for (int i = 0; i < cantidad; i++) {
        if (i < bajo || i > alto) cout << GRIS;        // descartado
        else if (i == central) cout << AMARILLO;       // el que comparo
        cout << "| " << setw(3) << i << " | " << setw(6) << codigos[i]
            << " | " << left << setw(15) << nombres[i] << right
            << " | " << setw(5) << stocks[i] << " |";
        cout << RESET;
        if (i == bajo) cout << " <- bajo";
        if (i == central) cout << " <- central";
        if (i == alto) cout << " <- alto";
        cout << "\n";
    }
    cout << "+-----+--------+-----------------+-------+\n";
}

// Muestra un producto encontrado con todos sus datos
void mostrarProducto(int codigo, string nombre, int stock, int posicion) {
    cout << CIAN;
    cout << "  Producto encontrado en la posicion " << posicion << ":\n";
    cout << "    Codigo: " << codigo << "\n";
    cout << "    Nombre: " << nombre << "\n";
    cout << "    Stock : " << stock << " unidades\n";
    cout << RESET;
}

// Lectura y validacion
string leerLinea() {
    string linea;
    if (!getline(cin, linea)) {
        cout << "\nSe cerro la entrada de datos. Fin del programa.\n";
        exit(0);
    }
    return linea;
}

// Pide un numero entero entre minimo y maximo y NO sale hasta que
// el usuario escriba algo valido (la variable "valido" controla el bucle).
// Las validaciones van en una cadena if / else if: apenas una falla,
// se muestra su error y las demas no se revisan.
int leerEntero(string mensaje, int minimo, int maximo) {
    int valor = 0;
    bool valido = false;

    while (!valido) {
        cout << mensaje;
        string texto = leerLinea();

        // reviso si todos los caracteres son digitos
        bool soloDigitos = true;
        for (int i = 0; i < (int)texto.length(); i++) {
            if (texto[i] < '0' || texto[i] > '9') {
                soloDigitos = false;
            }
        }

        if (texto.empty()) {
            // 1) dato vacio
            mostrarError("No puedes dejar el dato vacio.");
        } else if (!soloDigitos) {
            // 2) hay algo que no es un digito
            mostrarError("Ingresa solo numeros enteros positivos (sin letras, espacios ni signos).");
        } else if (texto.length() > 6) {
            // 3) demasiados digitos: ya esta fuera de rango
            //    (ademas evita que el numero desborde un int)
            cout << ROJO << "  [ERROR] Ingresa un numero entre " << minimo
                << " y " << maximo << "." << RESET << "\n";
        } else {
            // 4) convierto el texto a numero (digito por digito)
            valor = 0;
            for (int i = 0; i < (int)texto.length(); i++) {
                valor = valor * 10 + (texto[i] - '0');
            }

            // 5) rango
            if (valor < minimo || valor > maximo) {
                cout << ROJO << "  [ERROR] Ingresa un numero entre " << minimo
                    << " y " << maximo << "." << RESET << "\n";
            } else {
                valido = true;   // paso todas las validaciones
            }
        }
    }
    return valor;
}

// Pide un nombre: una sola palabra, de NOMBRE_MIN a NOMBRE_MAX caracteres.
// Misma idea que leerEntero: bucle con bandera + cadena de if / else if.
string leerNombre(string mensaje) {
    string texto = "";
    bool valido = false;

    while (!valido) {
        cout << mensaje;
        texto = leerLinea();

        // reviso si tiene espacios o tabuladores (tiene que ser una sola palabra)
        bool tieneEspacios = false;
        for (int i = 0; i < (int)texto.length(); i++) {
            if (texto[i] == ' ' || texto[i] == '\t') {
                tieneEspacios = true;
            }
        }
        int largo = (int)texto.length();

        if (texto.empty()) {
            mostrarError("No puedes dejar el nombre vacio.");
        } else if (tieneEspacios) {
            mostrarError("El nombre debe ser una sola palabra, sin espacios.");
        } else if (largo < NOMBRE_MIN || largo > NOMBRE_MAX) {
            cout << ROJO << "  [ERROR] El nombre debe tener entre " << NOMBRE_MIN
                << " y " << NOMBRE_MAX << " caracteres." << RESET << "\n";
        } else {
            valido = true;
        }
    }
    return texto;
}

// Revisa si un codigo ya fue cargado en las primeras "cargados" posiciones.
bool existeCodigo(const int codigos[], int cargados, int codigo) {
    for (int i = 0; i < cargados; i++) {
        if (codigos[i] == codigo) {
            return true;
        }
    }
    return false;
}
// ============================================================
//  CARGA DE DATOS
// ============================================================
void cargarDatos(int codigos[], string nombres[], int stocks[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        encabezado("CARGA DE DATOS");
        cout << "Producto " << (i + 1) << " de " << cantidad << "\n\n";

        // Codigo: valido el rango (en leerEntero) y que no se repita
        int codigo;
        bool repetido;
        do {
            codigo = leerEntero("Codigo (1000 a 9999): ", CODIGO_MIN, CODIGO_MAX);
            repetido = existeCodigo(codigos, i, codigo); // solo reviso los ya cargados
            if (repetido) {
                cout << ROJO << "  [ERROR] El codigo " << codigo
                    << " ya fue cargado." << RESET << "\n";
            }
        } while (repetido);
        codigos[i] = codigo;

        nombres[i] = leerNombre("Nombre (una palabra, 3 a 15 letras): ");
        stocks[i] = leerEntero("Stock (0 a 500): ", STOCK_MIN, STOCK_MAX);
    }
}

// ============================================================
//  ORDENAMIENTO
// ============================================================

void intercambiar(int codigos[], string nombres[], int stocks[], int i, int j) {
    int auxCodigo = codigos[i];
    codigos[i] = codigos[j];
    codigos[j] = auxCodigo;

    string auxNombre = nombres[i];
    nombres[i] = nombres[j];
    nombres[j] = auxNombre;

    int auxStock = stocks[i];
    stocks[i] = stocks[j];
    stocks[j] = auxStock;
}

void ordenarBurbuja(int codigos[], string nombres[], int stocks[], int cantidad,
                    int &comparaciones, int &intercambios, bool &pasoAPaso) {
    bool huboCambio = true;
    int pasada = 0;

    while (huboCambio && pasada < cantidad - 1) {
        huboCambio = false;
        pasada++;
        
        for (int j = 0; j < cantidad - pasada; j++) {
            comparaciones++;                 
            int izq = codigos[j];            
            int der = codigos[j + 1];

            if (pasoAPaso) {
                encabezado("ORDENAMIENTO - BURBUJA MEJORADO");
                cout << "Metodo: Burbuja mejorado   |   Pasada numero " << pasada << "\n\n";
                mostrarTabla(codigos, nombres, stocks, cantidad, j, j + 1, AMARILLO);
                cout << "\nSe comparan las posiciones " << j << " y " << (j + 1) << ": ";
                cout << AMARILLO << izq << " y " << der << RESET << "\n";
                if (izq > der) {
                    cout << izq << " > " << der << " -> estan desordenados, hay que intercambiar.\n";
                } else {
                    cout << izq << " < " << der << " -> ya estan en orden, no se intercambia.\n";
                }
                mostrarContadores(comparaciones, intercambios);
                pausar(pasoAPaso);
            }

            //si estan desordenados, se intercambian
            if (izq > der) {
                intercambiar(codigos, nombres, stocks, j, j + 1);
                intercambios++;
                huboCambio = true;

                // pantalla con el resultado
                if (pasoAPaso) {
                    encabezado("ORDENAMIENTO - BURBUJA MEJORADO");
                    cout << "Metodo: Burbuja mejorado   |   Pasada numero " << pasada << "\n\n";
                    mostrarTabla(codigos, nombres, stocks, cantidad, j, j + 1, VERDE);
                    cout << "\n" << VERDE << "Se intercambian las posiciones " << j << " y " << (j + 1)
                        << " porque " << izq << " > " << der << "." << RESET << "\n";
                    mostrarContadores(comparaciones, intercambios);
                    pausar(pasoAPaso);
                }
            }
        }

        // si en toda la pasada no hubo intercambios, ya esta ordenado
        if (!huboCambio && pasoAPaso) {
            encabezado("ORDENAMIENTO - BURBUJA MEJORADO");
            cout << "Metodo: Burbuja mejorado   |   Fin de la pasada " << pasada << "\n\n";
            mostrarTabla(codigos, nombres, stocks, cantidad);
            cout << "\n" << VERDE << "En esta pasada no hubo intercambios: el arreglo ya esta ordenado."
                << RESET << "\n";
            mostrarContadores(comparaciones, intercambios);
            pausar(pasoAPaso);
        }
    }
}

// ============================================================
//  BUSQUEDAS
// ============================================================

// Busqueda SECUENCIAL por codigo: recorre desde el principio hasta
// encontrarlo. Devuelve la posicion, o -1 si no existe.
// Cada vez que consulta un elemento del arreglo cuenta una comparacion.
// "comparaciones" va por referencia para devolver el conteo a quien llama.
int buscarSecuencial(const int codigos[], int cantidad, int buscado, int &comparaciones) {
    for (int i = 0; i < cantidad; i++) {
        comparaciones++;
        if (codigos[i] == buscado) {
            return i;
        }
    }
    return -1;
}

// Busqueda SECUENCIAL por nombre (igual que la anterior pero con strings).
// Se usa secuencial porque el arreglo esta ordenado por codigo, NO por
// nombre, y la binaria solo sirve si esta ordenado por lo que se busca.
int buscarSecuencialNombre(const string nombres[], int cantidad, string buscado, int &comparaciones) {
    for (int i = 0; i < cantidad; i++) {
        comparaciones++;
        if (nombres[i] == buscado) {
            return i;
        }
    }
    return -1;
}

// Busqueda BINARIA por codigo (el arreglo DEBE estar ordenado):
//  - Miro el elemento del medio (central).
//  - Si es el buscado, termine.
//  - Si el central es menor que el buscado, el buscado esta a la derecha:
//    descarto la izquierda (bajo = central + 1).
//  - Si es mayor, esta a la izquierda: descarto la derecha (alto = central - 1).
//  - Repito hasta encontrarlo o hasta que bajo > alto (no existe).
// Muestra cada paso. Devuelve la posicion o -1.
int buscarBinaria(const int codigos[], const string nombres[], const int stocks[],
                int cantidad, int buscado, int &comparaciones, bool &pasoAPaso) {
    int bajo = 0;
    int alto = cantidad - 1;
    int paso = 0;

    while (bajo <= alto) {
        int central = (bajo + alto) / 2;
        comparaciones++;   // consulto un elemento del arreglo (el central)
        paso++;

        if (pasoAPaso) {
            encabezado("BUSQUEDA BINARIA");
            cout << "Buscando el codigo " << buscado << "   |   Paso " << paso << "\n\n";
            mostrarTablaBinaria(codigos, nombres, stocks, cantidad, bajo, central, alto);
            cout << "\nbajo = " << bajo << "   central = " << central << "   alto = " << alto << "\n";
            cout << "Comparo el central (" << codigos[central] << ") con " << buscado << ": ";

            if (codigos[central] == buscado) {
                cout << CIAN << "son iguales, lo encontre." << RESET << "\n";
            } else if (codigos[central] < buscado) {
                cout << codigos[central] << " < " << buscado
                    << " -> el buscado esta a la DERECHA.\n";
                cout << "Descarto la parte izquierda: bajo pasa a " << (central + 1) << ".\n";
            } else {
                cout << codigos[central] << " > " << buscado
                    << " -> el buscado esta a la IZQUIERDA.\n";
                cout << "Descarto la parte derecha: alto pasa a " << (central - 1) << ".\n";
            }
            cout << "\nComparaciones de la binaria hasta ahora: " << comparaciones << "\n";
            pausar(pasoAPaso);
        }

        // actualizo los limites (o devuelvo la posicion si lo encontre)
        if (codigos[central] == buscado) {
            return central;
        } else if (codigos[central] < buscado) {
            bajo = central + 1;
        } else {
            alto = central - 1;
        }
    }

    // si salio del while, bajo > alto: no hay mas donde buscar
    if (pasoAPaso) {
        encabezado("BUSQUEDA BINARIA");
        cout << "Buscando el codigo " << buscado << "\n\n";
        cout << ROJO << "bajo (" << bajo << ") es mayor que alto (" << alto
            << "): no queda nada por revisar, el codigo no existe." << RESET << "\n";
        pausar(pasoAPaso);
    }
    return -1;
}

//  RESUMEN FINAL
void mostrarResumenFinal(int compOrd, int swapOrd, int busquedas, int encontradas,
                        int totalSec, int totalBin) {
    encabezado("RESUMEN FINAL");
    cout << VERDE << "Ordenamiento" << RESET << "\n";
    cout << "  Metodo usado          : Burbuja mejorado\n";
    cout << "  Total de comparaciones: " << compOrd << "\n";
    cout << "  Total de intercambios : " << swapOrd << "\n\n";

    cout << VERDE << "Busquedas" << RESET << "\n";
    cout << "  Busquedas realizadas  : " << busquedas << "\n";
    cout << "  Encontraron el dato   : " << encontradas << "\n";
    cout << "  No lo encontraron     : " << (busquedas - encontradas) << "\n\n";

    cout << VERDE << "Comparaciones en busquedas por codigo" << RESET << "\n";
    cout << "  Busqueda secuencial   : " << totalSec << "\n";
    cout << "  Busqueda binaria      : " << totalBin << "\n\n";
    cout << "Gracias por usar el sistema del kiosco.\n";
}

//  PROGRAMA PRINCIPAL

int main() {
    activarColores();

    // Tres arreglos paralelos: la posicion i de cada uno es el MISMO producto
    int codigos[MAX_PRODUCTOS];
    string nombres[MAX_PRODUCTOS];
    int stocks[MAX_PRODUCTOS];

    // 1) CARGA
    encabezado("INVENTARIO DEL KIOSCO");
    int cantidad = leerEntero("Cantidad de productos a cargar (5 a 15): ",
                            MIN_PRODUCTOS, MAX_PRODUCTOS);

    cargarDatos(codigos, nombres, stocks, cantidad);

    // mensaje de cierre de carga + listado en el orden en que se cargo
    encabezado("CARGA FINALIZADA");
    cout << VERDE << "La carga se cerro: se cargaron " << cantidad
        << " productos." << RESET << "\n\n";
    cout << "Listado en el orden de carga:\n";
    mostrarTabla(codigos, nombres, stocks, cantidad);
    pausarSimple();

    // 2) ORDENAMIENTO
    int compOrd = 0;      // comparaciones del ordenamiento
    int swapOrd = 0;      // intercambios del ordenamiento
    bool pasoAPaso = true;

    encabezado("ORDENAMIENTO");
    cout << "Metodo elegido: Burbuja mejorado\n";
    cout << "Se ordena por codigo, de menor a mayor.\n";
    pausarSimple();

    ordenarBurbuja(codigos, nombres, stocks, cantidad, compOrd, swapOrd, pasoAPaso);

    encabezado("ORDENAMIENTO FINALIZADO");
    cout << "Metodo usado: Burbuja mejorado\n\n";
    mostrarTabla(codigos, nombres, stocks, cantidad);
    cout << "\n" << VERDE << "Total de comparaciones: " << compOrd
        << "   |   Total de intercambios: " << swapOrd << RESET << "\n";
    pausarSimple();

    // 3) MENU DE CONSULTAS
    int busquedas = 0;     // cuantas busquedas se hicieron (por codigo y por nombre)
    int encontradas = 0;   // cuantas encontraron el dato
    int totalSec = 0;      // comparaciones acumuladas de la secuencial (por codigo)
    int totalBin = 0;      // comparaciones acumuladas de la binaria (por codigo)
    int opcion = 0;

    while (opcion != 4) {
        encabezado("MENU DE CONSULTAS");
        cout << "  1. Buscar por codigo\n";
        cout << "  2. Buscar por nombre\n";
        cout << "  3. Mostrar listado\n";
        cout << "  4. Salir\n\n";
        opcion = leerEntero("Elegi una opcion (1 a 4): ", 1, 4);

        if (opcion == 1) {
            // BUSCAR POR CODIGO: secuencial y binaria
            encabezado("BUSCAR POR CODIGO");
            int buscado = leerEntero("Codigo a buscar (1000 a 9999): ", CODIGO_MIN, CODIGO_MAX);

            int compSec = 0;
            int compBin = 0;
            bool pasosBinaria = true;   // cada busqueda arranca paso a paso

            // la secuencial solo me interesa por su cantidad de comparaciones
            // (la posicion la informa la binaria, que da el mismo resultado)
            buscarSecuencial(codigos, cantidad, buscado, compSec);
            int posBin = buscarBinaria(codigos, nombres, stocks, cantidad, buscado, compBin, pasosBinaria);

            busquedas++;
            totalSec += compSec;
            totalBin += compBin;

            encabezado("RESULTADO DE LA BUSQUEDA");
            cout << "Codigo buscado: " << buscado << "\n\n";
            if (posBin != -1) {
                encontradas++;
                mostrarProducto(codigos[posBin], nombres[posBin], stocks[posBin], posBin);
            } else {
                cout << ROJO << "  El codigo " << buscado << " no existe en el inventario."
                    << RESET << "\n";
            }

            // comparaciones de cada busqueda, lado a lado
            cout << "\n+-------------------------+-------------------------+\n";
            cout << "| Secuencial              | Binaria                 |\n";
            cout << "+-------------------------+-------------------------+\n";
            cout << "| " << left << setw(10) << compSec << setw(14) << "comparaciones"
                << "| " << setw(10) << compBin << setw(14) << "comparaciones" << "|\n" << right;
            cout << "+-------------------------+-------------------------+\n";
            pausarSimple();

        } else if (opcion == 2) {
            // BUSCAR POR NOMBRE: solo secuencial
            encabezado("BUSCAR POR NOMBRE");
            string buscado = leerNombre("Nombre a buscar: ");

            int comp = 0;
            int pos = buscarSecuencialNombre(nombres, cantidad, buscado, comp);
            busquedas++;

            encabezado("RESULTADO DE LA BUSQUEDA");
            cout << "Nombre buscado: " << buscado << "\n\n";
            if (pos != -1) {
                encontradas++;
                mostrarProducto(codigos[pos], nombres[pos], stocks[pos], pos);
            } else {
                cout << ROJO << "  El nombre " << buscado << " no existe en el inventario."
                    << RESET << "\n";
            }
            cout << "\nComparaciones de la busqueda secuencial: " << comp << "\n";
            pausarSimple();

        } else if (opcion == 3) {
            // LISTADO ORDENADO
            encabezado("LISTADO ORDENADO");
            mostrarTabla(codigos, nombres, stocks, cantidad);
            pausarSimple();
        }
        // si opcion == 4, el while termina solo
    }

    // 4) RESUMEN FINAL
    mostrarResumenFinal(compOrd, swapOrd, busquedas, encontradas, totalSec, totalBin);

    return 0;
}
