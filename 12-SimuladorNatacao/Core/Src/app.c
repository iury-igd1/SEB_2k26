/*
 * app.c
 *
 *  Created on: Nov 16, 2026
 *      Author: Alunos
 */

#include "main.h"
#include "app.h"

// Defines para simplificar comandos de Read e Write
#define LER_B1 HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin)
#define LER_B2 HAL_GPIO_ReadPin(B2_GPIO_Port, B2_Pin)
#define LER_B3 HAL_GPIO_ReadPin(B3_GPIO_Port, B3_Pin)

#define LED1_ON  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET)
#define LED1_OFF HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET)
#define LED2_ON  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET)
#define LED2_OFF HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET)
#define LED3_ON  HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET)
#define LED3_OFF HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET)

// Variáveis
uint32_t inicioSerie; // Tick de início do ciclo atual, em ms
uint32_t somaTempos = 0; // Acumulador usado no cálculo da média das folgas
uint32_t mediaTempos; // Resultado da divisão do acumulador por cinco

int totalSeries; // Número do ciclo atual dentro da série, de 1 a 5

volatile _Bool b1Pressionado = 0; // Flag para verificar se b1 foi pressionado
volatile _Bool perdeu = 1; // Verifica se perdeu o ciclo

// 0 = chegada desabilitada, 1 = janela aberta
volatile int largada = 0; // Estado consultado por B1

volatile uint32_t folgaMs; // Folga em um ciclo (15s - tempo usado)
volatile uint32_t passou; // Quanto tempo passou em um ciclo, dentro da interrupção
volatile uint32_t tempo; // Quanto tempo passou em um ciclo
volatile uint32_t restanteMs; // Quanto falta em um ciclo
static volatile uint32_t instanteChegada; // Instante do primeiro toque
volatile uint32_t folga[5]; // Folga registrada em cada um dos cinco ciclos

// Uma piscada completa mantém os três LEDs acesos por 300 ms e apagados por outros 300 ms
void piscarLeds(void) {
  LED1_ON;
  LED2_ON;
  LED3_ON;
  HAL_Delay(300);
  LED1_OFF;
  LED2_OFF;
  LED3_OFF;
  HAL_Delay(300);
}

// Sinaliza a saída com duas piscadas, avança o número do ciclo e registra o tick inicial da janela de 15 segundos
void sinalSaida(void) {
  largada = 0;
  LED1_OFF; // Garante que os LEDs comecem apagados
  LED2_OFF;
  LED3_OFF;
  HAL_Delay(100);

  largada = 0; // Largada não iniciada
  piscarLeds();
  piscarLeds();

  totalSeries++;
  b1Pressionado = 0;
  perdeu = 1;
  inicioSerie = HAL_GetTick(); // Registra o momento do início do ciclo
  largada = 1;
}

// Exibe a folga: três LEDs a partir de 4.000 ms, dois de 1.000 a 3.999 ms e um abaixo de 1.000 ms
void mostrarFolga(uint32_t folgaMs) {
  if (folgaMs >= 4000) {
    // Acende os 3 LEDs
    LED1_ON;
    LED2_ON;
    LED3_ON;
  }
  else if (folgaMs >= 1000) {
    // Acende 2 LEDs
    LED1_ON;
    LED2_ON;
    LED3_OFF;
  }
  else {
    // Acende 1 LED
    LED1_ON;
    LED2_OFF;
    LED3_OFF;
  }
}

// Trata B1 conforme o estado do ciclo
// Na janela aberta, registra o tempo desde a saída e calcula a folga
// No estado de prazo encerrado, grava zero
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == B1_Pin && largada == 1 && !b1Pressionado) {
    instanteChegada = HAL_GetTick();
    b1Pressionado = 1;
  }
}

// Ao detectar B2, executa cinco ciclos consecutivos. Depois da série, volta a consultar os comandos no laço principal
void App_Loop(void) {
  if (LER_B2 == GPIO_PIN_RESET) {
    // Iniciar série
    totalSeries = 0;
    for (int j = 0; j <= 4; j++) {
      // 5 ciclos por série
      sinalSaida();

      // Mantém a duração do ciclo mesmo quando B1 registra uma chegada antecipada
      // Ao ultrapassar 15.000 ms, sinaliza a perda se nenhuma chegada foi aceita
      for (;;) {
        tempo = HAL_GetTick() - inicioSerie;

        if (tempo > INTERVALO_MS) {
          largada = 0;
        }

        restanteMs = (tempo < INTERVALO_MS) ? INTERVALO_MS - tempo : 0;

        if (b1Pressionado && perdeu) {
          passou = instanteChegada - inicioSerie;

          if (passou <= INTERVALO_MS) {
            folgaMs = INTERVALO_MS - passou;
            folga[totalSeries - 1] = folgaMs;
            perdeu = 0;
            largada = 0;
            mostrarFolga(folgaMs);
          }
        }

        if (tempo > INTERVALO_MS) {
          break;
        }
      }

      if (perdeu) {
        folgaMs = 0;
        folga[totalSeries - 1] = 0;

        for (int i = 0; i < 5; i++) {
          piscarLeds();
        }

        HAL_Delay(1000);
      }
    }

    LED1_OFF; // Garante que os LEDs terminem apagados
    LED2_OFF;
    LED3_OFF;
  }

  if (LER_B3 == GPIO_PIN_RESET) {
	// Calcula a média das cinco folgas, incluindo zero para os ciclos perdidos
    somaTempos = folga[0] + folga[1] + folga[2] + folga[3] + folga[4]; // Soma os tempos
    mediaTempos = somaTempos / 5; // Calcula a média

    mostrarFolga(mediaTempos); // Exibe a avaliação por dois segundos

    HAL_Delay(2000);
    LED1_OFF;
    LED2_OFF;
    LED3_OFF;
  }
}

// Ponto de inicialização chamado pelo main
void App_Init(void) {
}
