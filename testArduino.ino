#include <Servo.h>

#define SOLO_CSV 1  

int POTEN = A0;
int lectura = 0;
int LED_R = 9;
int LED_G = 10;
int LED_B = 11;
int LED_ROJO = 6;
int LED_VERDE = 3;
int LED_AMARILLO = 5;
Servo serv_motor;
int SERVO_PIN = 8;

const float R_TOTAL = 50000.0;
const float R_CARGA = 1000.0;

void grafica(const char* label, float valor, float maxValor) {
#if SOLO_CSV == 0
  int barras = map(valor * 1000, 0, maxValor * 1000, 0, 20);
  if (barras < 0) barras = 0;
  if (barras > 20) barras = 20;

  Serial.print(label);
  Serial.print(" [");

  for (int i = 0; i < barras; i++) Serial.print("#");
  for (int i = barras; i < 20; i++) Serial.print(" ");

  Serial.println("]");
#endif
}

void setColor(int r, int g, int b) {
  analogWrite(LED_R, 255 - r);
  analogWrite(LED_G, 255 - g);
  analogWrite(LED_B, 255 - b);
}

String controlarRGBporRangos(int valor) {
  String color = "";

  if (valor < 256) {
    setColor(0, 255, 0);
    color = "Verde";
#if SOLO_CSV == 0
    Serial.println("RGB -> Verde");
#endif
  }
  else if (valor < 512) {
    setColor(255, 255, 0);
    color = "Amarillo";
#if SOLO_CSV == 0
    Serial.println("RGB -> Amarillo");
#endif
  }
  else if (valor < 768) {
    setColor(255, 128, 0);
    color = "Naranja";
#if SOLO_CSV == 0
    Serial.println("RGB -> Naranja");
#endif
  }
  else {
    setColor(255, 0, 0);
    color = "Rojo";
#if SOLO_CSV == 0
    Serial.println("RGB -> Rojo");
#endif
  }

  return color;
}

void semaforo(int intensidad) {
  static unsigned long tiempoAnterior = 0;
  static int estado = 0;
  unsigned long ahora = millis();

  if (ahora - tiempoAnterior >= 5000) {
    tiempoAnterior = ahora;
    estado = (estado + 1) % 3;
  }

  analogWrite(LED_ROJO, 0);
  analogWrite(LED_VERDE, 0);
  analogWrite(LED_AMARILLO, 0);

  if (estado == 0) analogWrite(LED_ROJO, intensidad);
  else if (estado == 1) analogWrite(LED_VERDE, intensidad);
  else analogWrite(LED_AMARILLO, intensidad);
}

int moverServo(int valorPot) {
  int angulo = map(valorPot, 0, 1023, 0, 180);
  serv_motor.write(angulo);

#if SOLO_CSV == 0
  Serial.print("Servo -> ");
  Serial.print(angulo);
  Serial.println(" grados");
#endif

  return angulo;
}

void mostrarVIR_visual(float voltaje, float R_arriba, float R_abajo, float corriente, float potencia) {
#if SOLO_CSV == 0
  Serial.println("----- VIR + Potencia -----");

  Serial.print("Voltaje (V): ");
  Serial.print(voltaje, 3);

  Serial.print(" | R_arriba (Ω): ");
  Serial.print(R_arriba, 1);

  Serial.print(" | R_abajo (Ω): ");
  Serial.print(R_abajo, 1);

  Serial.print(" | Corriente (mA): ");
  Serial.print(corriente * 1000, 3);

  Serial.print(" | Potencia (mW): ");
  Serial.println(potencia * 1000, 3);

  grafica("V", voltaje, 5.0);
  grafica("I (mA)", corriente * 1000, 5.0);
  grafica("P (mW)", potencia * 1000, 25.0);

  Serial.println("---------------------------");
#endif  
}

void setup() {
  pinMode(POTEN, INPUT);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);

  serv_motor.attach(SERVO_PIN);

  Serial.begin(9600);
}

void loop() {
  lectura = analogRead(POTEN);
  int intensidad = map(lectura, 0, 1023, 0, 255);

  float voltaje = lectura * (5.0 / 1023.0);
  float R_arriba = R_TOTAL * (lectura / 1023.0);
  float R_abajo = R_TOTAL - R_arriba;
  float corriente = voltaje / R_CARGA;
  float potencia = voltaje * corriente;

#if SOLO_CSV == 0
  Serial.print("Potenciómetro: ");
  Serial.print(lectura);
  Serial.print(" | PWM: ");
  Serial.println(intensidad);
#endif

  String color = controlarRGBporRangos(lectura);
  semaforo(intensidad);
  int angulo = moverServo(lectura);

  mostrarVIR_visual(voltaje, R_arriba, R_abajo, corriente, potencia);

#if SOLO_CSV == 1
  Serial.print(millis()); Serial.print(",");
  Serial.print(lectura); Serial.print(",");
  Serial.print(voltaje, 3); Serial.print(",");
  Serial.print(R_arriba, 1); Serial.print(",");
  Serial.print(R_abajo, 1); Serial.print(",");
  Serial.print(corriente * 1000, 3); Serial.print(",");
  Serial.print(potencia * 1000, 3); Serial.print(",");
  Serial.print(intensidad); Serial.print(",");
  Serial.print(angulo); Serial.print(",");
  Serial.println(color);
#endif

  delay(200);
}