int button_pin1 = 7;  // Botão de incremento
int button_pin2 = 6;  // Botão de tentativa
int Estado_1 = 0; // Variável que começa desligada
int lastButtonState_1 = 0; // Variável que começa desligada
unsigned long lastDebounceTime_1 = 0; // Variável dos debounces dos botões
long DebounceDelay_1 = 50; // Atraso dos debounces dos botões
int Estado_2 = 0; // Variável que começa desligada
int lastButtonState_2 = 0; // Variável que começa desligada
unsigned long lastDebounceTime_2 = 0; // Variável dos debounces dos botões
long DebounceDelay_2 = 50;  // Atraso dos debounces dos botões
byte contador = 0; // Contador
char valor; // Variável que armazena os valores lidos
int jogo = 0; // Variável que começa desligada
void setup() {
  Serial.begin(9600); // Inicia a comunicação com uma taxa de 9600 bps
  pinMode(button_pin1, INPUT_PULLUP); // Botão de incremento com pullup ativado
  pinMode(button_pin2, INPUT_PULLUP); // Botão de tentativa com pullup ativado
  for (int i = 8; i <= 12; i++) { // Loop que percorre os LEDs ligados entre os pinos 8 e 12 das digital ports
    pinMode(i, OUTPUT); // Configura os pinos como outputs
    digitalWrite(i, HIGH);  // Acende todos os LEDs
  }
}
void loop() {
  if (Serial.available()) { // Verifica se há dados disponíveis na porta serial para leitura
    valor = Serial.read(); // Lê um caracter da serial port e armazena-o na variável 'valor'
    if (valor == 'Y') { //  Verifica se o valor lido em valor é igual a 'Y'
      for (int i = 8; i < 13; i++) { // Inicia um loop
        digitalWrite(i, 1);  // Acende todos os LEDs
        contador = 0; // Define a variável 'contador' como 0
      }
    }
    if (valor == 'N') { // Verifica se o valor lido em valor é igual a 'N'
      for (int i = 8; i < 13; i++) { // Inicia um loop
        digitalWrite(i, 0);  // Apaga todos os LEDs
        contador = 0; // Define a variável 'contador' como 0
      }
    }
  }

  if (valor == 'S') { // Verifica se o valor lido em valor é igual a 'S'
    for (int i = 0; i < 3; i++) { // Inicia um loop
      Piscar(8, 9, 10, 11, 12); // Inicia o void piscar
    }
    contador = 0;
    valor = 'A'; // Para de piscar os LEDs
  }

  if (valor == 'N' or valor == 'A') { // Verifica se o valor lido em valor é igual a 'N' ou 'A'

    int button_state1 = !digitalRead(button_pin1); // Lê o botão conectado ao botão de incremento e inverte o valor (!) para lidar com botões conectados em pullup
    if (button_state1 != lastButtonState_1) { // Verifica se o estado do button_state1 é diferente do último estado armazenado em 'lastButtonState_1'
      lastDebounceTime_1 = millis();
      lastButtonState_1 = button_state1;
    }
    if ((millis() - lastDebounceTime_1) > DebounceDelay_1) { // Verifica se o tempo decorrido desde o último debounce é maior do que o 'DebounceDelay_1'
      if (button_state1 != Estado_1) { //  Verifica se o estado do botão button_state1 é diferente do estado armazenado em 'Estado_1'
        Estado_1 = button_state1; //  Atualiza 'Estado1' com o valor de 'button_state1'
        if (Estado_1 == 1) { // Verifica se o novo estado 'Estado_1' do botão é igual a 1, ou seja, quando está a ser pressionado
          contador = contador % 31 + 1; //  Incrementa o valor da variável 'contador'
          LEDacesos(contador, 8); // Inicia a função 'LEDacesos'
        }
      }
    }

    int button_state2 = !digitalRead(button_pin2); //  Lê o estado do botão conectado ao botão de tentativa
    if (button_state2 != lastButtonState_2) { // Verifica se o estado do button_state2 é diferente do último estado armazenado em 'lastButtonState_2'
      lastDebounceTime_2 = millis(); //  Atualiza 'lastDebounceTime_2' com o valor atual de millis() para os debounces
      lastButtonState_2 = button_state2;
    }
    if ((millis() - lastDebounceTime_2) > DebounceDelay_2) { // Verifica se o tempo decorrido desde o último debounce é maior do que o 'DebounceDelay_2'
      if (button_state2 != Estado_2) { //  Verifica se o estado do botão button_state1 é diferente do estado armazenado em 'Estado_2'
        Estado_2 = button_state2; //  Atualiza 'Estado_2' com o valor de 'button_state2'
        if (Estado_2 == 1) { // Verifica se o novo estado 'Estado2' do botão é igual a 1, ou seja, quando está a ser pressionado
          valor = 'E';
          Serial.write(contador); // Envia o valor da variável 'contador' pela serial port para o arduino mestre
        }
      }
    }
  }
}



void LEDacesos(int valor, int LED) { // Função
  for (int i = 0; i < 5; i++) { // Início de um loop for que vai de 0 a 4 (ou seja, executa 5 vezes, pois i varia de 0 a 4).
    digitalWrite(LED + i, ((valor >> i) & 1)); // Calcula o pino do LED atual somando 'LED' com i, desloca o 'valor' para a direita em i bits e faz um AND do valor deslocado com 1
  }
}
void Piscar(int a, int b, int c, int d, int e) { // Função
  digitalWrite(a, 1); // Acende o LED
  digitalWrite(b, 1); // Acende o LED
  digitalWrite(c, 1); // Acende o LED
  digitalWrite(d, 1); // Acende o LED
  digitalWrite(e, 1); // Acende o LED
  delay(500); // Espera 0.5 segundos
  digitalWrite(a, 0); // Apaga o LED
  digitalWrite(b, 0); // Apaga o LED
  digitalWrite(c, 0); // Apaga o LED
  digitalWrite(d, 0); // Apaga o LED
  digitalWrite(e, 0); // Apaga o LED
  delay(500); // Espera 0.5 segundos
}
