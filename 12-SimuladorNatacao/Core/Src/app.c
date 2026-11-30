/*
 * app.c
 *
 *  Created on: Nov 16, 2026
 *      Author: Alunos
 */

#include "main.h"
#include "app.h"

// Defines para simplificar comandos de Read e Write
#define LER_B1		HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin)
#define LER_B2		HAL_GPIO_ReadPin(B2_GPIO_Port, B2_Pin)
#define LER_B3		HAL_GPIO_ReadPin(B3_GPIO_Port, B3_Pin)
#define LED1_ON		HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET)
#define LED1_OFF	HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET)
#define LED2_ON		HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET)
#define LED2_OFF	HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET)
#define LED3_ON		HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET)
#define LED3_OFF	HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET)

// Variáveis
uint32_t inicioSerie; 		// Tempo, em ms, do início da série
uint32_t somaTempos = 0; 	// Soma dos tempos dos ciclos para calcular a média
uint32_t mediaTempos; 	 	// Média dos tempos (somaTempos / 5)

int totalSeries; // Total de ciclos em uma série (até 5)

volatile _Bool b1Pressionado = 0; // Flag para verificar se b1 foi pressionado
volatile _Bool perdeu = 1; // Verifica se perdeu o ciclo

volatile int largada = 0; // 0 = não iniciada, 1 = em andamento, 2 = passou

volatile uint32_t folga_ms; 	// Folga em um ciclo (15s - tempo usado)
volatile uint32_t passou; 		// Quanto tempo passou em um ciclo, dentro da interrupção
volatile uint32_t tempo; 		// Quanto tempo passou em um ciclo
volatile uint32_t restante_ms; 	// Quanto falta em um ciclo
volatile uint32_t folga[5]; 	// Vetor para armazenar os tempos em uma série

void piscarLeds(void) { // Função para piscar os 3 LEDs da placa
	LED1_ON;
	LED2_ON;
	LED3_ON;
	HAL_Delay(300);
	LED1_OFF;
	LED2_OFF;
	LED3_OFF;
	HAL_Delay(300);
}

void sinalSaida(void) { // Função que dá o sinal de saída
	LED1_OFF; // Garante que os LEDs comecem apagados
	LED2_OFF;
	LED3_OFF;
	HAL_Delay(100);

	largada = 0; // Largada não iniciada
	piscarLeds();
	piscarLeds();

	largada = 1; // Largada em andamento
	totalSeries++;
	inicioSerie = HAL_GetTick(); // Registra o momento do início do ciclo
}

void mostrarFolga(uint32_t folga_ms) { // Função para atribuir nota para a folga
	if (folga_ms >= 4000) { // Acende os 3 LEDs
		LED1_ON;
		LED2_ON;
		LED3_ON;
	}
	else if (folga_ms >= 1000) { // Acende 2 LEDs
		LED1_ON;
		LED2_ON;
		LED3_OFF;
	}
	else { // Acende 1 LED
		LED1_ON;
		LED2_OFF;
		LED3_OFF;
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) { // FUnção que registra o momento que B1 é apertado
	if (GPIO_Pin == B1_Pin && !b1Pressionado) {
		if (largada == 1) { // Se o ciclo está em andamento
			b1Pressionado = 1;
			passou = HAL_GetTick() - inicioSerie; // Vê quanto tempo passou
			folga_ms = INTERVALO_MS - passou; // Calcula a folga
			perdeu = 0;

			mostrarFolga(folga_ms); // Chama a função que mostra a nota do ciclo
			folga[totalSeries - 1] = folga_ms; // Registra a folga no vetor
			largada = 0; // Finaliza o ciclo
		}
		else if (largada == 2) { // Se já se passaram 15s
			b1Pressionado = 1;
			folga_ms = 0; // Folga = 0 (requisito)
			folga[totalSeries - 1] = folga_ms; // Registra a folga no vetor

			piscarLeds(); // Pisca os LEDs 5 vezes
			piscarLeds();
			piscarLeds();
			piscarLeds();
			piscarLeds();

			b1Pressionado = 0;
		}
	}
}

void App_Init(void) {
}

void App_Loop(void) { // Loop
	if (LER_B2 == GPIO_PIN_RESET) { // Iniciar série
		totalSeries = 0;
		for (int j = 0; j <= 4; j++) { // 5 ciclos por série
			perdeu = 1;
			sinalSaida();

			while (1) {
				tempo = HAL_GetTick() - inicioSerie; // Conta o tempo que já passou
				restante_ms = INTERVALO_MS - tempo;
				if (tempo > INTERVALO_MS) { // Se passaram 15s
					largada = 2;
					b1Pressionado = 0;

					if (perdeu == 1) {
						folga[totalSeries - 1] = 0; // Registra a folga no vetor

						piscarLeds();
						piscarLeds();
						piscarLeds();
						piscarLeds();
						piscarLeds();
						HAL_Delay(1000);
					}

					break;
				}
			}
		}

		LED1_OFF; // Garante que os LEDs terminem apagados
		LED2_OFF;
		LED3_OFF;
	}

	if (LER_B3 == GPIO_PIN_RESET) { // Calcular média da série
		somaTempos = folga[0] + folga[1] + folga[2] + folga[2] + folga[4]; // Soma os tempos
		mediaTempos = somaTempos / 5; // Calcula a média

		mostrarFolga(mediaTempos); // Mostra a nota

		HAL_Delay(2000);
		LED1_OFF;
		LED2_OFF;
		LED3_OFF;
	}
}
