/*
 * app.c
 *
 *  Created on: Nov 9, 2026
 *      Author: iuryg
 */

#include "main.h"
#include "app.h"
#include <stdlib.h>

// Leitura dos botões
#define LER_B1 HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin)
#define LER_B2 HAL_GPIO_ReadPin(B2_GPIO_Port, B2_Pin)
#define LER_B3 HAL_GPIO_ReadPin(B3_GPIO_Port, B3_Pin)

// Comandos dos LEDs
#define LED1_ON  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET)
#define LED1_OFF HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET)
#define LED2_ON  HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET)
#define LED2_OFF HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET)
#define LED3_ON  HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET)
#define LED3_OFF HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET)

// Variáveis da aplicação
volatile _Bool b1Pressionado = 0, queimou;

volatile int largada = 0;
/*
 * largada == 0: nenhuma tentativa ativa
 * largada == 1: luzes em sequência
 * largada == 2: luzes apagadas, aguardando B1
 */

volatile uint32_t pilotoSaiu;

uint32_t tempoApagar;
uint32_t fimLargada;
uint32_t tempoReacao;
uint32_t tempos[NUM_LARGADAS];
uint32_t somaTempos;
uint32_t media;

int tentativas = 0;
int validos = 0;

/* Acende LED1, LED2 e LED3 com intervalos de 1 segundo.
   Depois espera o tempo aleatório e apaga todos. */
void sequenciaLargada(void)
{
    LED1_ON;
    HAL_Delay(1000);

    if (queimou) {
        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
        return;
    }

    LED2_ON;
    HAL_Delay(1000);

    if (queimou) {
        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
        return;
    }

    LED3_ON;
    HAL_Delay(tempoApagar);

    if (queimou) {
        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
        return;
    }

    LED1_OFF;
    LED2_OFF;
    LED3_OFF;
}

/* Mostra a nota de uma reação ou da média por 2 segundos. */
void mostrarNota(uint32_t tempo_ms)
{
    if (tempo_ms < 250) {
        LED1_ON;
        LED2_ON;
        LED3_ON;

        HAL_Delay(2000);

        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
    }
    else if (tempo_ms < 401) {
        LED1_ON;
        LED2_ON;
        LED3_OFF;

        HAL_Delay(2000);

        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
    }
    else {
        LED1_ON;
        LED2_OFF;
        LED3_OFF;

        HAL_Delay(2000);

        LED1_OFF;
        LED2_OFF;
        LED3_OFF;
    }
}

/* A HAL chama esta função quando ocorre a interrupção de B1. */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == B1_Pin && !b1Pressionado) {
        if (largada == 1) {
            /* B1 antes de as luzes apagarem: queimou. */
            queimou = 1;
            b1Pressionado = 1;
        }
        else if (largada == 2) {
            /* Primeiro toque válido após o apagamento. */
            pilotoSaiu = HAL_GetTick();
            b1Pressionado = 1;
        }
    }
}

/* Executada repetidamente pelo while(1) de main.c. */
void App_Loop(void)
{
    /* B2 inicia uma tentativa, até o limite de cinco. */
    if (LER_B2 == GPIO_PIN_RESET && tentativas < NUM_LARGADAS) {
        while (LER_B2 == GPIO_PIN_RESET) {
            /* Espera soltar B2. */
        }

        srand(HAL_GetTick());

        /* Sorteia de 1000 a 3000 ms, inclusive. */
        tempoApagar = (rand() % 2001) + 1000;

        largada = 1;
        b1Pressionado = 0;
        queimou = 0;

        sequenciaLargada();

        largada = 2;
        fimLargada = HAL_GetTick();

        if (!queimou) {
            while (!b1Pressionado) {
                /* Espera a interrupção de B1 marcar a flag. */
            }
        }

        if (queimou) {
            /* Três LEDs piscam cinco vezes. */
            for (int i = 0; i < 5; i++) {
                LED1_ON;
                LED2_ON;
                LED3_ON;

                HAL_Delay(500);

                LED1_OFF;
                LED2_OFF;
                LED3_OFF;

                HAL_Delay(500);
            }
        }
        else {
            tempoReacao = pilotoSaiu - fimLargada;

            tempos[validos] = tempoReacao;
            validos++;

            mostrarNota(tempoReacao);
        }

        /* Queimada também conta como tentativa. */
        tentativas++;
        largada = 0;
    }

    /* B3 mostra a nota da média dos tempos válidos. */
    if (LER_B3 == GPIO_PIN_RESET) {
        while (LER_B3 == GPIO_PIN_RESET) {
            /* Espera soltar B3. */
        }

        somaTempos = 0;

        for (int i = 0; i < validos; i++) {
            somaTempos += tempos[i];
        }

        if (validos != 0) {
            media = somaTempos / validos;
            mostrarNota(media);
        }
    }
}

/* Executada uma vez, antes do while(1). */
void App_Init(void)
{
}
