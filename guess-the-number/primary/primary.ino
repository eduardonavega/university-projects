int button_pin = 7;
int Estado = 0;
int lastButtonState = 0;
unsigned long lastDebounceTime = 0;
long DebounceDelay = 50;
int aleatorio = 0;
int tentativas = 0;
bool jogo_ativo = false;

void setup() {
  Serial.begin(9600);
  pinMode(button_pin, INPUT_PULLUP);
  for (int i = 8; i < 13; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, HIGH);  // Acende todos os LEDs
  }
  randomSeed(analogRead(A0));
}

void loop() {
  int button_state = !digitalRead(button_pin);
  if (button_state != lastButtonState) {
    lastDebounceTime = millis();
    lastButtonState = button_state;
  }
  if ((millis() - lastDebounceTime) > DebounceDelay) {
    if (button_state != Estado) {
      Estado = button_state;
      if (Estado == 1) {
        novoJogo();
      }
    }
  }

  if (Serial.available()) {
    int valor = Serial.read();
    if (jogo_ativo && valor == aleatorio) {
      jogo_ativo = false;
      Serial.write('Y');
      for (int i = 8; i < 13; i++) {
        digitalWrite(i, 1);
      }
    }
    else if (jogo_ativo) {
      tentativas++;
      if (tentativas == 3) {
        novoJogo();
      } else {
        Serial.write('N');
      }
    }
  }
}

void novoJogo() {
  aleatorio = random(1, 32);
  tentativas = 0;
  jogo_ativo = true;
  LEDacesos(aleatorio, 8);
  Serial.write('S');
}



void LEDacesos(int valor, int led) {
  for (int i = 0; i < 5; i++) {
    digitalWrite(led + i, ((valor >> i) & 1));
  }
}
