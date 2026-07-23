/* Carolhina Real Vega
01/04/2025
parcial #1 */

#include <stdio.h>
#include <stdlib.h>
//prototipo de funciones
void numeros_perfectos();
void picas_fijas();
void equipaje_avion();
void mapa_tesoro();

//menu
int main() {
    int opcion;
    do {
        printf( "Menu:\n");
        printf("1. Numeros Perfectos\n");
        printf("2. Picas y Fijas\n");
        printf("3. Equipaje de Avion\n");
        printf("4. Mapa del Tesoro\n");
        printf("5. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1: numeros_perfectos(); break;
            case 2: picas_fijas(); break;
            case 3: equipaje_avion(); break;
            case 4: mapa_tesoro(); break;
            case 5: printf("Saliendo...\n"); break;
            default: printf("Opcion no volida.\n");
        }
    } while(opcion != 5);
    return 0;
}
 //NUMEROS PERFECTOS
void numeros_perfectos() {
    int min, max;
    printf("Ingrese el valor minimo: ");
    scanf("%d", &min);
    printf("Ingrese el valor maximo: ");
    scanf("%d", &max);

    for (int num = min; num <= max; num++) {
        int suma = 0;
        for (int i = 1; i < num; i++) {
            //printf("divisor:%d.\n",i);
            if (num % i == 0) {
                suma += i;
               // printf("suma:%d.\n",suma);
            }
        }
        if (suma > num)
            printf("%d es un numero abundante.\n", num);
        else if (suma < num )
            printf("%d es un numero deficiente.\n", num);
        else if (suma == num)
            printf("%d es un numero perfecto.\n", num);
    }
}
//PICA Y FIJAS
void picas_fijas() {
    int Secret = rand() % 100000;
    int intento;
    //int intento[5];
    printf("Adivina el numero de 5 digitos. Ingresa -1 para rendirte.\n");
    while (1) {
        printf("Ingresa un numero: ");
        scanf("%d", &intento);
        //scanf("%5s", intento);
        if (intento == -1) {
            printf("El numero secreto era %d.\n", Secret);
            break;
        }
        int picas = 0, fijas = 0;
        int temp_secreto = Secret;
        int temp_intento = intento;
        int digitos_secreto[5], digitos_intento[5];
        for (int i = 4; i >= 0; i--) {
            digitos_secreto[i] = temp_secreto % 10;
            digitos_intento[i] = temp_intento % 10;
            temp_secreto /= 10;
            temp_intento /= 10;
        }
        for (int i = 0; i < 5; i++) {
            if (digitos_secreto[i] == digitos_intento[i]) {
                fijas++;
            } else {
                for (int j = 0; j < 5; j++) {
                    if (i != j && digitos_secreto[j] == digitos_intento[i]) {
                        picas++;
                        break;
                    }
                }
            }
        }
        printf("%d picas, %d fijas\n", picas, fijas);
        if (fijas == 5) {
            printf("¡Ganaste! :D\n");
            break;
        }
    }
}

//EQUIPAJE DE UN AVIO
void equipaje_avion() {
    int num_maletas = 0;
    float peso, total_peso = 0;
    float max_peso = 0, min_peso = 500;
    float ganancias = 0;


    while (1) {
        printf("Ingrese el peso de la maleta (-1 para finalizar): ");
        scanf("%f", &peso);
        if (peso == -1) break;
        if (peso > 500 || total_peso + peso > 18000) {
            printf("Maleta excede el peso\n");
            continue;
        }
        num_maletas++;
        total_peso += peso;
        if (peso > max_peso) max_peso = peso;
        if (peso < min_peso) min_peso = peso;
        if (peso > 25 && peso <= 300) ganancias += peso * 1500;
        else if (peso > 300) ganancias += peso * 2500;
    }
    printf("Total de maletas: %d\n", num_maletas);
    printf("Peso maximo: %.2f kg, Peso minimo: %.2f kg\n", max_peso, min_peso);
    printf("Peso promedio: %.2f kg\n", total_peso / num_maletas);
    printf("Ganancias totales: %.2f COP\n", ganancias);
}

//MAPA DEL TESORO
void mapa_tesoro() {
    int num_instru;
    printf("Ingrese el numero de instrucciones: ");
    scanf("%d", &num_instru);

    float x = 0, y = 0;
    for (int i = 0; i < num_instru; i++) {
        char direccion[4];
        float distancia;
        printf("Ingrese la direccion y distancia (Ej: N 9.5): ");
        scanf("%s %f", direccion, &distancia);

        if (direccion[0] == 'N') y += distancia;
        if (direccion[0] == 'S') y -= distancia;
        if (direccion[0] == 'E') x += distancia;
        if (direccion[0] == 'W') x -= distancia;
    }
    printf("Resultado final: x = %f, y = %f\n", x, y); // D: no direcciones :c
}
