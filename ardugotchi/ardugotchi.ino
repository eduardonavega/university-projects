// Definição dos tempos de comer, brincar e dormir, LEDs e botões
float calculo_comer;
float calculo_dormir;
float calculo_brincar;

int led_comer = 11;
int led_brincar = 12;
int led_dormir = 13;

int botao_comer = 2;
int botao_brincar = 3;
int botao_dormir = 4;

// Declaração das variáveis de estado e tempo dos botões
int Estado_comer = 0;
int lastButtonState_comer = 0;
unsigned long lastDebounceTime_comer = 0;
long DebounceDelay_comer = 50;

int Estado_brincar = 0;
int lastButtonState_brincar = 0;
unsigned long lastDebounceTime_brincar = 0;
long DebounceDelay_brincar = 50;

int Estado_dormir = 0;
int lastButtonState_dormir = 0;
unsigned long lastDebounceTime_dormir = 0;
long DebounceDelay_dormir = 50;

// Variáveis de tempo e contadores
unsigned long time_dormir = millis();
unsigned long time_brincar = millis();
unsigned long time_comer = millis();
unsigned long lastMinuteCheck = millis();

float calculo_tempo_dormir = (5.0 * 60000.0) / 10.0;
float diferenca = 2.0 / 3.0;

int ldr = A0;
int penalizacoes_comer = 0;
int penalizacoes_brincar = 0;
int penalizacoes_dormir = 0;
int pontuacao = 0;
bool a_dormir = false;
unsigned long inicio_sono = 0;
unsigned long inicio_pedido_dormir = 0;
bool pede_dormir = false;

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A1));
  sortearTempos();

  // Configuração dos LEDs como saídas e botões como entradas com pull-up
  pinMode(led_dormir, OUTPUT);
  pinMode(led_brincar, OUTPUT);
  pinMode(led_comer, OUTPUT);

  pinMode(botao_dormir, INPUT_PULLUP);
  pinMode(botao_brincar, INPUT_PULLUP);
  pinMode(botao_comer, INPUT_PULLUP);
  pinMode(ldr, INPUT_PULLUP);
}

void sortearTempos() {
  calculo_comer = ((4.0 * 60000.0) + random(-60000, 60000)) / 10.0;
  calculo_dormir = ((60000 * 10.0) + random(-60000, 60000)) / 10.0;
  calculo_brincar = ((3.0 * 60000.0) + random(-60000, 60000)) / 10.0;
}

void penalizar(long atraso, int &penalizacoes) {
  while (atraso > (penalizacoes + 1) * (60000L / 2)) {
    pontuacao = pontuacao + 5;
    penalizacoes++;
  }
}

void bonificar(long atraso) {
  if ((atraso >= 0) && (atraso < (15000 / 2)) && (pontuacao > 0)) {
    pontuacao = pontuacao - 5;
  }
}

void acordar() {
  a_dormir = false;
  pede_dormir = false;
  time_comer = millis();
  time_brincar = millis();
  time_dormir = millis();
  penalizacoes_comer = 0;
  penalizacoes_brincar = 0;
  penalizacoes_dormir = 0;
  sortearTempos();
  Serial.println("O Ardugotchi acordou!");
}

void loop() {
  if (a_dormir) {
    if (millis() - inicio_sono >= calculo_tempo_dormir) {
      acordar();
    }
    return;
  }

  // Leitura dos estados dos botões
  int novo_estado_dormir = !digitalRead(botao_dormir);
  int novo_estado_brincar = !digitalRead(botao_brincar);
  int novo_estado_comer = !digitalRead(botao_comer);

  // Chamadas das funções para cada ação
  comer(led_comer, time_comer);
  dormir(led_dormir, time_dormir);
  brincar(led_brincar, time_brincar);

  penalizar((long)(millis() - time_comer) - (long)calculo_comer, penalizacoes_comer);
  penalizar((long)(millis() - time_brincar) - (long)calculo_brincar, penalizacoes_brincar);
  if (pede_dormir) {
    penalizar(millis() - inicio_pedido_dormir, penalizacoes_dormir);
  }

  // Verificações de debounce para o botão de brincar
  if (novo_estado_brincar != lastButtonState_brincar) {
    lastDebounceTime_brincar = millis();
    lastButtonState_brincar = novo_estado_brincar;
  }
  if ((millis() - lastDebounceTime_brincar) > DebounceDelay_brincar) {
    if (novo_estado_brincar != Estado_brincar) {
      Estado_brincar = novo_estado_brincar;

      if (Estado_brincar == 1) {
        if (novo_estado_brincar == 1) {
          // Cálculo do tempo decorrido desde a última interação
          long tempo_brincar = millis() - time_brincar;
          tempo_brincar = tempo_brincar - calculo_brincar;

          // Verificação do tempo e ajuste da pontuação
          bonificar(tempo_brincar);

          // Atualização dos tempos
          time_brincar = millis();
          penalizacoes_brincar = 0;
        }
      }
    }
    lastButtonState_brincar = novo_estado_brincar;
  }

  // Verificações semelhantes para os botões de comer e dormir...
    if (novo_estado_comer != lastButtonState_comer) {
    lastDebounceTime_comer = millis();
    lastButtonState_comer = novo_estado_comer;
  }
  if ((millis() - lastDebounceTime_comer) > DebounceDelay_comer) {
    if (novo_estado_comer != Estado_comer) {
      Estado_comer = novo_estado_comer;

      if (Estado_comer == 1) {
        if (novo_estado_comer == 1) {
          long tempo_comer = millis() - time_comer;
          tempo_comer = tempo_comer - calculo_comer;

          bonificar(tempo_comer);

          time_comer = millis();
          penalizacoes_comer = 0;
        }
      }
    }

    lastButtonState_comer = novo_estado_comer;
  }

  // Verifica se houve mudança no estado do botão de dormir
  if (novo_estado_dormir != lastButtonState_dormir) {
  // Atualiza o momento da mudança de estado do botão
    lastDebounceTime_dormir = millis();
    lastButtonState_dormir = novo_estado_dormir;
  }

// Verifica se passou o tempo de debounce para o botão de dormir
  if ((millis() - lastDebounceTime_dormir) > DebounceDelay_dormir) {
  // Verifica se houve mudança no estado do botão de dormir
    if (novo_estado_dormir != Estado_dormir) {
    // Atualiza o estado do botão de dormir
      Estado_dormir = novo_estado_dormir;

    // Verifica se o Ardugotchi está tentando dormir
      if (Estado_dormir == 1) {
      // Verifica se o botão de dormir foi pressionado
        if (pede_dormir) {

        // Calcula o tempo decorrido desde a última ação de dormir
        // Ajusta o tempo considerando o tempo já definido para dormir
          long tempo_dormir = millis() - inicio_pedido_dormir;

        // Aumenta a pontuação se o Ardugotchi for dormir no tempo estabelecido
        // Diminui a pontuação se demorar a dormir e a pontuação estiver acima de zero
          bonificar(tempo_dormir);

        // Reinicia os tempos de comer, brincar e dormir
          time_comer = millis();
          time_brincar = millis();
          time_dormir = millis();
          a_dormir = true;
          inicio_sono = millis();
          digitalWrite(led_dormir, 0);
          digitalWrite(led_brincar, 0);
          digitalWrite(led_comer, 0);

        // Imprime mensagem informando que o Ardugotchi vai dormir
          Serial.println("O Ardugotchi vai dormir...");
        }

      }
    }
  // Atualiza o estado do botão de dormir
  lastButtonState_dormir = novo_estado_dormir;
  }
 // Verificação do tempo decorrido para a atualização da pontuação
  if (millis() - lastMinuteCheck >= 60000 / 2) {
    lastMinuteCheck = millis();

    // Impressão da pontuação atual
    Serial.print("Pontuação atual: ");
    Serial.println(pontuacao);
  }

  // Condição para o Ardugotchi morrer se a pontuação ultrapassar o limite
  if (pontuacao > 25) {
    Serial.println("O Ardugotchi morreu! Pontuação máxima superada (25)!");
    digitalWrite(led_dormir, 0);
    digitalWrite(led_brincar, 0);
    digitalWrite(led_comer, 0);
    while (true) {
      // Loop infinito para parar a execução do programa
    }
  }
}

// Função para simular a ação de brincar
void brincar(int led, unsigned long time) {
  if (millis() - time < calculo_brincar) {
    digitalWrite(led, 0);
  } else {
    digitalWrite(led, 1);
  }
}

// Função para simular a ação de dormir
void dormir(int led, unsigned long time) {
  if (!pede_dormir && ((analogRead(ldr) < (1.0 - diferenca) * 1024) || (millis() - time >= calculo_dormir))) {
    pede_dormir = true;
    inicio_pedido_dormir = millis();
    penalizacoes_dormir = 0;
  }
  digitalWrite(led, pede_dormir);
}

// Função para simular a ação de comer
void comer(int led, unsigned long time) {
  if (millis() - time < calculo_comer) {
    digitalWrite(led, 0);
  } else {
    digitalWrite(led, 1);
  }
}
