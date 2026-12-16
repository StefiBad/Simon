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

int waitForButton();

int count = 0;
int debounceDelay = 20;  //En milisegundos
unsigned long debounceTime = 0;
const int botones[4] = { buttonRed, buttonBlue, buttonGreen, buttonYellow };
const int leds[4] = { pinLedRed, pinLedBlue, pinLedGreen, pinLedYellow };
bool buttonsStates[4] = { 0, 0, 0, 0 };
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
}

void loop() {
  int secuencia[20];
  randomSeed(analogRead(A0));
  for(int i = 0; i < 20; i++){
    secuencia[i] = random(4);
    Serial.print(secuencia[i]);
        Serial.print(" ");

  }

  
  for(int i = 0; i < 20; i++){
    digitalWrite(leds[secuencia[i]], 1);
    delay(1000);
    digitalWrite(leds[secuencia[i]], 0);
    delay(1000);
    //int pressedButton = waitForbutton();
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