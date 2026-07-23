// Pines
#define JOY1_Y A0
#define JOY2_Y A1
#define PIN_POWER 22

const int filaPins[8] = {3, 4, 5, 6, 7, 8, 9, 10};     // catodos
const int colPins[8] = {31, 32, 33, 34, 35, 36, 37, 38}; // anodos

// pines display
const int SEG_J1[7] = {23, 24, 25, 26, 27, 28, 29}; // Jugador 1
const int SEG_J2[7] = {39, 40, 41, 42, 43, 44, 45}; // Jugador 2

//patron display de 7 segmentos (anodo comun)
const bool NUMEROS[6][7] = {
  {0,0,0,0,0,0,0},     // 0 
  {1,0,0,1,1,1,1},     // 1
  {0,0,1,0,0,1,0},     // 2
  {0,0,0,0,1,1,0},     // 3
  {1,0,0,1,1,0,0},     // 4
  {0,1,0,0,1,0,0}      // 5
};


enum EstadoJuego { INICIO, JUGANDO, PUNTO_ANOTADO, FIN };
EstadoJuego estado = INICIO;

int pelotaX = 4, pelotaY = 3;
int dirX = 1, dirY = 0;
int raqueta1 = 2, raqueta2 = 2;
int puntaje1 = 0, puntaje2 = 0;

bool matriz[8][8] = {0};
bool sistemaEncendido = false;
bool estadoAnteriorPower = HIGH;

unsigned long tRefresco = 0;
unsigned long tPelota = 0;
unsigned long tRaquetas = 0;
const unsigned long intervaloPelota = 200;
const unsigned long intervaloRaquetas = 400;

void setup() {
  pinMode(PIN_POWER, INPUT_PULLUP);
  
  // pines matriz led
  for (int i = 0; i < 8; i++) {
    pinMode(filaPins[i], OUTPUT);
    pinMode(colPins[i], OUTPUT);
    digitalWrite(filaPins[i], LOW);
    digitalWrite(colPins[i], HIGH);
  }
  
  // pines de displays 7 segmentos
  for (int i = 0; i < 7; i++) {
    pinMode(SEG_J1[i], OUTPUT);
    pinMode(SEG_J2[i], OUTPUT);
    digitalWrite(SEG_J1[i], LOW);
    digitalWrite(SEG_J2[i], LOW);
  }
  
  // inicializar displays
  MostrarPuntaje(0, 0);
}

void MostrarPuntaje(int p1, int p2) {
  //puntaje rango [0-5]
  if (p1 < 0 || p1 > 5) p1 = 0;
  if (p2 < 0 || p2 > 5) p2 = 0;

  // mostrar puntaje jugador 1
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG_J1[i], NUMEROS[p1][i]);
  }

  // mostrar puntaje jugador 2
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEG_J2[i], NUMEROS[p2][i]);
  }
}


void loop() {
  unsigned long ahora = millis();
  bool powerActual = digitalRead(PIN_POWER);
  static bool enEspera = false;

  if (powerActual == LOW && estadoAnteriorPower == HIGH) {
    sistemaEncendido = !sistemaEncendido;
    estadoAnteriorPower = LOW;
    if (sistemaEncendido) {
      estado = INICIO;
      puntaje1 = puntaje2 = 0;
      ResetearPelota();
    } else {
      estado = INICIO;
    }
  } else if (powerActual == HIGH) {
    estadoAnteriorPower = HIGH;
  }

  if (!sistemaEncendido) {
    LimpiarMatriz();
    MostrarPuntaje(0, 0);
    return;
  }

  if (ahora - tRefresco > 1) {
    ActualizarMatriz();
    tRefresco = ahora;
  }

  //puntajes en los displays
  MostrarPuntaje(puntaje1, puntaje2);

  switch (estado) {
    case INICIO:
      DibujarPantallaInicio();
      if (powerActual == LOW && !enEspera) {
        estado = JUGANDO;
        enEspera = true;
      }
      if (powerActual == HIGH) enEspera = false;
      break;

    case JUGANDO:
      if (ahora - tRaquetas > intervaloRaquetas) {
        LeerJoysticks();
        tRaquetas = ahora;
      }
      if (ahora - tPelota > intervaloPelota) {
        MoverPelota();
        tPelota = ahora;
      }
      DibujarObjetos();
      break;

    case PUNTO_ANOTADO:
      if (ahora - tPelota > 1000) {
        if (puntaje1 >= 5 || puntaje2 >= 5) {
          estado = FIN;
        } else {
          ResetearPelota();
          estado = JUGANDO;
        }
        tPelota = ahora;
      }
      break;

    case FIN:
      if (puntaje1 > puntaje2) {
        LimpiarMatriz();
        matriz[3][3] = 1; // gana jigador 1 un led
      } else {
        LimpiarMatriz();
        matriz[3][2] = 1;
        matriz[3][4] = 1; // gana jugador 2 dos leds
        
      }
      if (powerActual == LOW && !enEspera) {
        sistemaEncendido = false;
        estado = INICIO;
        enEspera = true;
      }
      if (powerActual == HIGH) enEspera = false;
      break;
  }
}

void ResetearPelota() {
  pelotaX = 4;
  pelotaY = 3;
  dirX = (puntaje1 > puntaje2) ? -1 : 1;
  dirY = 0;
}

void MoverPelota() {
  int nx = pelotaX + dirX;
  int ny = pelotaY + dirY;

  if (ny < 0 || ny > 7) {
    dirY = -dirY;
    ny = pelotaY + dirY;
  }

  if (nx == 0 && ny >= raqueta1 - 1 && ny <= raqueta1 + 1) {
    dirX = 1;
    dirY = (ny == raqueta1) ? 0 : (ny < raqueta1 ? -1 : 1);
  } else if (nx == 7 && ny >= raqueta2 - 1 && ny <= raqueta2 + 1) {
    dirX = -1;
    dirY = (ny == raqueta2) ? 0 : (ny < raqueta2 ? -1 : 1);
  } else if (nx < 0) {
    puntaje2++;
    estado = PUNTO_ANOTADO;
    tPelota = millis();
    return;
  } else if (nx > 7) {
    puntaje1++;
    estado = PUNTO_ANOTADO;
    tPelota = millis();
    return;
  }

  pelotaX = nx;
  pelotaY = ny;
}

void LeerJoysticks() {
  int joy1 = analogRead(JOY1_Y);
  int joy2 = analogRead(JOY2_Y);
  if (joy1 > 700 && raqueta1 < 6) raqueta1++;
  else if (joy1 < 300 && raqueta1 > 1) raqueta1--;
  if (joy2 > 700 && raqueta2 < 6) raqueta2++;
  else if (joy2 < 300 && raqueta2 > 1) raqueta2--;
}

void DibujarObjetos() {
  LimpiarMatriz();
  matriz[pelotaY][pelotaX] = 1;
  for (int dy = -1; dy <= 1; dy++) {
    if (raqueta1 + dy >= 0 && raqueta1 + dy < 8) matriz[raqueta1 + dy][0] = 1;
    if (raqueta2 + dy >= 0 && raqueta2 + dy < 8) matriz[raqueta2 + dy][7] = 1;
  }
}

void DibujarPantallaInicio() {
  LimpiarMatriz();
  for (int y = 1; y < 7; y++) matriz[y][1] = 1;
  matriz[1][2] = 1; matriz[1][3] = 1;
  matriz[2][3] = 1; matriz[3][2] = 1; matriz[3][3] = 1;
  for (int y = 1; y < 7; y++) matriz[y][5] = 1;
  matriz[1][6] = 1; matriz[6][6] = 1;
}

void ActualizarMatriz() {
  static int fila = 0;
  for (int i = 0; i < 8; i++) digitalWrite(colPins[i], LOW);
  digitalWrite(filaPins[fila], HIGH);
  fila = (fila + 1) % 8;
  for (int col = 0; col < 8; col++)
    digitalWrite(colPins[col], matriz[fila][col] ? HIGH : LOW);
  digitalWrite(filaPins[fila], LOW);
}

void LimpiarMatriz() {
  for (int f = 0; f < 8; f++)
    for (int c = 0; c < 8; c++)
      matriz[f][c] = 0;
}
