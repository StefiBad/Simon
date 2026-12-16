//Definición de botones (se pueden cambiar a voluntad)
#define buttonRed 13
#define buttonBlue 12
#define buttonYellow 11
#define buttonGreen 10

//Definición de pines (se pueden cambiar a voluntad)
#define pinLedRed 5
#define pinLedBlue 4
#define pinLedYellow 3
#define pinLedGreen 2

const int SECUENCE_SIZE = 10;
int waitForButton();

int count = 0;
int debounceDelay = 20;  //En milisegundos
unsigned long debounceTime = 0;
const int botones[4] = { buttonRed, buttonBlue, buttonGreen, buttonYellow };
const int leds[4] = { pinLedRed, pinLedBlue, pinLedGreen, pinLedYellow };
bool buttonsStates[4] = { 0, 0, 0, 0 };
int secuencia[SECUENCE_SIZE];
int sequenceLength = 0;

void setup() {
  //Botones
  for (int i = 0; i < 4; i++) {
    pinMode(botones[i], INPUT);
  }
  //Pines
  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
  }
  Serial.begin(9600);
  randomSeed(analogRead(A0));
}

void loop() {

  if (sequenceLength >= SECUENCE_SIZE) {
    juegoGanado();  //crea una bonita animación!
    Serial.println("JUEGO GANADO");
    sequenceLength = 0;
    randomSeed(analogRead(A0));
    delay(2000);
    return;
  }
  delay(2000);
  Serial.println("MOSTRANDO SECUENCIA");
  //Serial.println(SECUENCE_SIZE);
  //Serial.println(sequenceLength);
  //Añadir un nuevo paso aleatorio a la secuencia (valores de 0 a 3)
  secuencia[sequenceLength] = random(0, 4);
  sequenceLength++;
  mostrarSecuencia();
  Serial.println("FIN MOSTRAR SECUENCIA");
  int playerStep = 0;
  while (playerStep < sequenceLength) {
    int botonPulsado = waitForButton();
    Serial.print("JUEGO BOTON PULSADO: ");
    Serial.println(botonPulsado);
    //Comprobar si el botón pulsado es el correcto
    if (botonPulsado == secuencia[playerStep]) {
      // Encender LED y sonar tono correspondiente al acierto
      digitalWrite(leds[botonPulsado], HIGH);
      //tone(buzzerPin, tonos[botonPulsado], 200);
      delay(200);
      digitalWrite(leds[botonPulsado], LOW);
      delay(100);

      playerStep++;
    } else {
      //Error: el jugador falló
      juegoPerdido(); //Otra animación similar
      Serial.println("JUEGO PERDIDO");
      sequenceLength = 0;          // Reiniciar juego
      randomSeed(analogRead(A0));  // generamos nueva semilla
      delay(2000);
      return;
    }
  }
}
//Función para obtener el índice del botón presionado
int waitForButton() {
  while (true) {
    for (int i = 0; i < 4; i++) {
      int reading = digitalRead(botones[i]);

      if (reading != buttonsStates[i]) {
        buttonsStates[i] = reading;
        debounceTime = millis();
      }
      if (reading == HIGH && millis() - debounceTime > debounceDelay) {
        while (digitalRead(botones[i]) == HIGH) {
        };
        buttonsStates[i] = LOW;
        debounceTime = millis();
        return i;
      }
    }
  }
}

void juegoPerdido() {
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(100);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(100);
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(100);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(100);
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(100);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(100);
}

void juegoGanado() {
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(100);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(100);
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(300);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(300);
  digitalWrite(leds[0], 1);
  digitalWrite(leds[1], 1);
  digitalWrite(leds[2], 1);
  digitalWrite(leds[3], 1);
  delay(300);
  digitalWrite(leds[0], 0);
  digitalWrite(leds[1], 0);
  digitalWrite(leds[2], 0);
  digitalWrite(leds[3], 0);
  delay(300);
}

void mostrarSecuencia() {
  for (int i = 0; i < sequenceLength; i++) {
    digitalWrite(leds[secuencia[i]], 1);
    delay(500);
    digitalWrite(leds[secuencia[i]], 0);
    delay(200);
  }
}