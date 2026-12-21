#include <math.h>

// ======================================================
// PINES - SENSOR ULTRASONICO IZQUIERDO

#define TRIG_IZQ 7
#define ECHO_IZQ 6

// ======================================================
// PINES - SENSOR ULTRASONICO DERECHO

#define TRIG_DER 11
#define ECHO_DER 12

// ======================================================
// PINES - L298N

// Motor izquierdo
#define IN1 2
#define IN2 3

// Motor derecho
#define IN3 4
#define IN4 5

// Si usas ENA y ENB conectados al Arduino:
#define ENA 9
#define ENB 10


// ======================================================
// CONFIGURACION

// Distancia maxima considerada para normalizar
const float DISTANCIA_MAX = 60.0;

// Velocidad de motores
const int VELOCIDAD = 180;

// Umbrales para interpretar la ANN
const float UMBRAL_GIRO = 0.5;
const float UMBRAL_DIRECCION = -0.5;


// ======================================================
// PESOS ENTRENADOS
// ANN [2, 3, 2]

// Entrada -> capa oculta
// fila 0 = bias
// fila 1 = sensor izquierdo
// fila 2 = sensor derecho

float W0[3][3] = {

  { 0.24345589, -7.36025342,  7.29348750},

  {-1.20050639,  2.74007467, -9.99041859},

  { 1.12342409, 10.10496235, -2.74190342}

};


// Capa oculta -> salida
//
// fila 0 = bias
// fila 1 = neurona 1
// fila 2 = neurona 2
// fila 3 = neurona 3
//
// columna 0 = giro
// columna 1 = direccion

float W1[4][2] = {

  { 0.04622780,  2.74729269},

  {-0.23461172,  3.23416993},

  { 2.55746692,  2.44660483},

  { 2.56276971, -4.58498113}

};


// ======================================================
// FUNCION DE ACTIVACION

float activacion(float x) {

  return tanh(x);

}


// ======================================================
// MEDIR DISTANCIA CON HC-SR04

float medirDistancia(int trig, int echo) {

  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(trig, LOW);

  long duracion = pulseIn(echo, HIGH, 30000);

  // Si no recibe eco
  if (duracion == 0) {

    return DISTANCIA_MAX;

  }

  float distancia = duracion * 0.0343 / 2.0;

  // Limitar distancia máxima
  if (distancia > DISTANCIA_MAX) {

    distancia = DISTANCIA_MAX;

  }

  return distancia;

}


// ======================================================
// NORMALIZAR DISTANCIA
//
// 0 = muy cerca
// 1 = lejos

float normalizar(float distancia) {

  if (distancia < 0) {

    distancia = 0;

  }

  if (distancia > DISTANCIA_MAX) {

    distancia = DISTANCIA_MAX;

  }

  return distancia / DISTANCIA_MAX;

}


// ======================================================
// RED NEURONAL
// FORWARD PROPAGATION

void calcularANN(
  float x1,
  float x2,
  float &giro,
  float &direccion
) {

  // ---------------------------------------------
  // CAPA DE ENTRADA
  // ---------------------------------------------

  float entrada[3];

  entrada[0] = 1.0;   // Bias
  entrada[1] = x1;    // Sensor izquierdo
  entrada[2] = x2;    // Sensor derecho


  // ---------------------------------------------
  // CAPA OCULTA
  // ---------------------------------------------

  float oculta[4];

  // Bias
  oculta[0] = 1.0;

  for (int j = 0; j < 3; j++) {

    float suma = 0;

    for (int i = 0; i < 3; i++) {

      suma += entrada[i] * W0[i][j];

    }

    oculta[j + 1] = activacion(suma);

  }


  // ---------------------------------------------
  // CAPA DE SALIDA
  // ---------------------------------------------

  float salida[2];

  for (int j = 0; j < 2; j++) {

    float suma = 0;

    for (int i = 0; i < 4; i++) {

      suma += oculta[i] * W1[i][j];

    }

    salida[j] = activacion(suma);

  }


  giro = salida[0];
  direccion = salida[1];

}


// ======================================================
// FUNCIONES DE MOVIMIENTO
// ======================================================

void avanzar() {

  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

}


void retroceder() {

  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}


void girarDerecha() {

  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);

  // Motor izquierdo adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Motor derecho atrás
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

}


void girarIzquierda() {

  analogWrite(ENA, VELOCIDAD);
  analogWrite(ENB, VELOCIDAD);

  // Motor izquierdo atrás
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Motor derecho adelante
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

}


void detener() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

}


// ======================================================
// INTERPRETAR SALIDA DE LA ANN
// ======================================================

void tomarDecision(
  float giro,
  float direccion
) {

  // ---------------------------------------------
  // RETROCEDER
  // ---------------------------------------------

  if (direccion < UMBRAL_DIRECCION) {

    Serial.println("ACCION: RETROCEDER");

    retroceder();

    delay(350);

    detener();

    delay(100);

  }

  // ---------------------------------------------
  // GIRAR DERECHA
  // ---------------------------------------------

  else if (giro > UMBRAL_GIRO) {

    Serial.println("ACCION: GIRAR DERECHA");

    girarDerecha();

  }

  // ---------------------------------------------
  // GIRAR IZQUIERDA
  // ---------------------------------------------

  else if (giro < -UMBRAL_GIRO) {

    Serial.println("ACCION: GIRAR IZQUIERDA");

    girarIzquierda();

  }

  // ---------------------------------------------
  // AVANZAR
  // ---------------------------------------------

  else {

    Serial.println("ACCION: AVANZAR");

    avanzar();

  }

}


// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(9600);


  // Sensores

  pinMode(TRIG_IZQ, OUTPUT);
  pinMode(ECHO_IZQ, INPUT);

  pinMode(TRIG_DER, OUTPUT);
  pinMode(ECHO_DER, INPUT);


  // L298N

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);


  detener();

  Serial.println("==================================");
  Serial.println("CARRITO CON ANN");
  Serial.println("2 ULTRASONICOS + L298N");
  Serial.println("==================================");

}


// ======================================================
// LOOP
// ======================================================

void loop() {

  // ====================================================
  // 1. LEER SENSOR IZQUIERDO
  // ====================================================

  float distanciaIzquierda =
    medirDistancia(TRIG_IZQ, ECHO_IZQ);


  // Evitamos interferencia entre sensores

  delay(40);


  // ====================================================
  // 2. LEER SENSOR DERECHO
  // ====================================================

  float distanciaDerecha =
    medirDistancia(TRIG_DER, ECHO_DER);


  // ====================================================
  // 3. NORMALIZAR
  // ====================================================

  float x1 =
    normalizar(distanciaIzquierda);

  float x2 =
    normalizar(distanciaDerecha);


  // ====================================================
  // 4. CALCULAR ANN
  // ====================================================

  float giro;
  float direccion;

  calcularANN(
    x1,
    x2,
    giro,
    direccion
  );


  // ====================================================
  // 5. MOSTRAR RESULTADOS
  // ====================================================

  Serial.println();
  Serial.println("----------------------------------");

  Serial.print("Distancia IZQ: ");
  Serial.print(distanciaIzquierda);
  Serial.println(" cm");

  Serial.print("Distancia DER: ");
  Serial.print(distanciaDerecha);
  Serial.println(" cm");


  Serial.print("Entrada X1: ");
  Serial.println(x1, 3);

  Serial.print("Entrada X2: ");
  Serial.println(x2, 3);


  Serial.print("ANN Giro: ");
  Serial.println(giro, 3);

  Serial.print("ANN Direccion: ");
  Serial.println(direccion, 3);


  // ====================================================
  // 6. TOMAR DECISION
  // ====================================================

  tomarDecision(
    giro,
    direccion
  );


  delay(100);

}