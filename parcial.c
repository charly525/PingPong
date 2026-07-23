#include <stdio.h>
#include <stdlib.h>

int suma_cuadrados(int inicio, int fin);
int suma_digitos_cuadrados(int inicio, int fin);
int divisores(int x);
int valor_romano(char Ingresado);
int conversion(char Romanos[], int longitud);

int main() {
    int opcion, inicio, fin;

    printf("1. Numeros romanos\n");
    printf("2. Diferencia de cuadrados\n");
    printf("3. Numeros amigos\n");
    printf("Ingrese el punto del parcial a visualizar:\n");
    scanf("%d", &opcion);

    switch(opcion) {
        case 1: {
            char Romanos[10];
            int i, longitud = 0, Num_Decimal;

            printf("Ingresa hasta 10 numeros romanos aditivos (Q para terminar):\n");

            for (i = 0; i < 10; i++) {
                char Ingresado;

                printf("Caracter %d: ", i + 1);
                scanf(" %c", &Ingresado);

                if (Ingresado == 'Q' || Ingresado == 'q') {
                    break;
                }
                if (valor_romano(Ingresado) == 0) {
                    printf("\nCaracter invalido, Intente de nuevo :D\n");
                    i--;
                } else {
                    Romanos[longitud] = Ingresado;
                    longitud++;
                }
            }

            Num_Decimal = conversion(Romanos, longitud);
            printf("El numero decimal equivalente es: %d\n", Num_Decimal);
            break;
        }

        case 2:
            printf("Ingrese el valor inicial del rango: ");
            scanf("%d", &inicio);
            printf("Ingrese el valor final del rango: ");
            scanf("%d", &fin);

            if (inicio > fin) {
                printf("Error: El valor inicial debe ser menor o igual al valor final.\n");
                return 1;
            }

            int suma1 = suma_cuadrados(inicio, fin);
            int suma2 = suma_digitos_cuadrados(inicio, fin);
            int diferencia = suma1 - suma2;

            printf("La suma de los numeros al cuadrado dentro del rango es: %d\n", suma1);
            printf("La suma de los digitos cuadrados es: %d\n", suma2);
            printf("La diferencia de las sumas es: %d\n", diferencia);
            break;

        case 3: {
            int nume, i, j;

            printf("Ingrese un numero: ");
            scanf("%d", &nume);

            int limite = nume + (nume / 2);

            printf("Parejas de números amigos en el rango [%d, %d]:\n", nume, limite);


            for (i = nume; i <= limite; i++) {
                int suma1 = divisores(i);
                for (j = nume; j <= limite; j++) {
                    int suma2 = divisores(j);

                    if (i != j && suma1 == j && suma2 == i) {
                        printf("(%d, %d)\n", i, j);
                    }
                }
            }
            break;
        }

        default:
            printf("Opción no válida. Intente nuevamente.\n");
            break;
    }

    system("pause");
    return 0;
}

// Función para calcular la suma de los cuadrados de los números en el rango
int suma_cuadrados(int inicio, int fin) {
    int suma = 0;
    for (int i = inicio; i <= fin; i++) {
        suma += i * i;
    }
    return suma;
}

// Función para calcular la suma de los dígitos al cuadrado de los números en el rango
int suma_digitos_cuadrados(int inicio, int fin) {
    int suma = 0;
    for (int i = inicio; i <= fin; i++) {
        int num = i;
        while (num > 0) {
            int digito = num % 10;
            suma += digito * digito;
            num /= 10;
        }
    }
    return suma;
}

// Función para calcular la suma de los divisores propios de un número
int divisores(int x) {
    int suma = 0;
    for (int i = 1; i < x; i++) {
        if (x % i == 0) {
            suma += i;
        }
    }
    return suma;
}

int conversion(char Romanos[], int longitud) {
    int i, Numero = 0;
    for (i = 0; i < longitud; i++) {
        Numero = Numero + valor_romano(Romanos[i]);
    }
    return Numero;
}

int valor_romano(char Ingresado) {
    if (Ingresado == 'I' || Ingresado == 'i') return 1;
    if (Ingresado == 'V' || Ingresado == 'v') return 5;
    if (Ingresado == 'X' || Ingresado == 'x') return 10;
    if (Ingresado == 'L' || Ingresado == 'l') return 50;
    if (Ingresado == 'C' || Ingresado == 'c') return 100;
    if (Ingresado == 'D' || Ingresado == 'd') return 500;
    if (Ingresado == 'M' || Ingresado == 'm') return 1000;
    return 0;
}
