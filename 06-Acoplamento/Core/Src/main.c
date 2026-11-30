/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>
#include <time.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define LER_BOTAO HAL_GPIO_ReadPin(BOTAO_GPIO_Port, BOTAO_Pin)

#define LED_AMARELO_ON  HAL_GPIO_WritePin(LED_AMARELO_GPIO_Port, LED_AMARELO_Pin, GPIO_PIN_SET)
#define LED_AMARELO_OFF HAL_GPIO_WritePin(LED_AMARELO_GPIO_Port, LED_AMARELO_Pin, GPIO_PIN_RESET)
#define LER_LED_AMARELO HAL_GPIO_ReadPin(LED_AMARELO_GPIO_Port, LED_AMARELO_Pin)

#define LED_VERDE_ON  HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_SET)
#define LED_VERDE_OFF HAL_GPIO_WritePin(LED_VERDE_GPIO_Port, LED_VERDE_Pin, GPIO_PIN_RESET)
#define LER_LED_VERDE HAL_GPIO_ReadPin(LED_VERDE_GPIO_Port, LED_VERDE_Pin)

#define LED_VERMELHO_ON  HAL_GPIO_WritePin(LED_VERMELHO_GPIO_Port, LED_VERMELHO_Pin, GPIO_PIN_SET)
#define LED_VERMELHO_OFF HAL_GPIO_WritePin(LED_VERMELHO_GPIO_Port, LED_VERMELHO_Pin, GPIO_PIN_RESET)
#define LER_LED_VERMELHO HAL_GPIO_ReadPin(LED_VERMELHO_GPIO_Port, LED_VERMELHO_Pin)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint32_t t1, t2, t3, intervalo1, intervalo2, seed;
GPIO_PinState botao, estadoAnterior = 1, estadoAtual = 1;
GPIO_PinState ledAmarelo, ledVerde, ledVermelho;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
void piscarLedVerde(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	// ETAPA 1 - Sincronização do relógio pelos três cliques do operador
    estadoAnterior = LER_BOTAO;
    estadoAtual = estadoAnterior;

    LED_AMARELO_ON;
    ledAmarelo = LER_LED_AMARELO;

    int contador = 1;

    // Cada transição de solto para pressionado registra um instante: t1, t2 ou t3
    while (contador <= 3) {
      estadoAtual = LER_BOTAO;

      if (estadoAnterior == 1 && estadoAtual == 0) {
        if (contador == 1) {
          t1 = HAL_GetTick();
        }
        if (contador == 2) {
          t2 = HAL_GetTick();
        }
        if (contador == 3) {
          t3 = HAL_GetTick();
        }
        contador++;
      }
      estadoAnterior = estadoAtual;
    }

    // Os intervalos entre os três cliques formam a semente usada para sortear o tempo de alinhamento
    intervalo1 = t2 - t1;
    intervalo2 = t3 - t2;
    seed = intervalo1 + intervalo2;

    LED_AMARELO_OFF;
    ledAmarelo = LER_LED_AMARELO;

    srand(seed);
    uint32_t tempo = (rand() % 2001) + 1000;
    uint32_t inicioAlinhamento = HAL_GetTick();

    _Bool antecipou = 0;
    estadoAnterior = LER_BOTAO;

    // O amarelo permanece apagado durante a espera sorteada
    // Um novo clique antes do verde caracteriza antecipação
    while ((HAL_GetTick() - inicioAlinhamento) < tempo) {
      estadoAtual = LER_BOTAO;

      if (estadoAnterior == GPIO_PIN_SET && estadoAtual == GPIO_PIN_RESET) {
        antecipou = 1;
        break;
      }

      estadoAnterior = estadoAtual;
    }

    // ETAPA 2 - Abertura da janela de oportunidade de 400 ms
    uint32_t inicioJanela = 0;
    uint32_t instanteClique = 0;
    _Bool clique = 0;

    if (!antecipou) {
      // Um botão já segurado não deve contar como novo pressionamento.
      GPIO_PinState anteriorReacao = LER_BOTAO;

      LED_VERDE_ON;
      ledVerde = LER_LED_VERDE;

      inicioJanela = HAL_GetTick();

      while (1) {
        botao = LER_BOTAO;
        uint32_t agora = HAL_GetTick();

        // Uma reação de exatamente 400 ms ainda é válida. A janela expira no primeiro tick acima desse limite
        if ((agora - inicioJanela) > 400)
        {
          break;
        }

        if (anteriorReacao == GPIO_PIN_SET && botao == GPIO_PIN_RESET)
        {
          instanteClique = agora;
          clique = 1;
          break;
        }
        anteriorReacao = botao;
      }
      LED_VERDE_OFF;
      ledVerde = LER_LED_VERDE;
    }

    // ETAPA 3 - Verificação do resultado e sinalização de sucesso ou erro de missão
    if (clique) {
      // A reação é medida desde a abertura da janela até a detecção do clique
      uint32_t tempoReacao = instanteClique - inicioJanela;

      if (tempoReacao <= 400) {
        piscarLedVerde();
        piscarLedVerde();
        piscarLedVerde();
        piscarLedVerde();
      }
      else {
        LED_VERMELHO_ON;
        ledVermelho = LER_LED_VERMELHO;
      }
    }
    // Sem clique válido: o operador antecipou o comando ou deixou a janela expirar
    else {
      LED_VERMELHO_ON;
      ledVermelho = LER_LED_VERMELHO;
    }

    // Aguarda um segundo após a sinalização do resultado e inicia uma nova sincronização
    HAL_Delay(1000);
    LED_VERMELHO_OFF;
    ledVermelho = LER_LED_VERMELHO;
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType =
      RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LED_VERDE_Pin | LED_AMARELO_Pin | LED_VERMELHO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : BOTAO_Pin */
  GPIO_InitStruct.Pin = BOTAO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BOTAO_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_VERDE_Pin LED_AMARELO_Pin LED_VERMELHO_Pin */
  GPIO_InitStruct.Pin = LED_VERDE_Pin | LED_AMARELO_Pin | LED_VERMELHO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */
// Executa uma piscada de sucesso: 250 ms aceso e 250 ms apagado
void piscarLedVerde(void) {
  LED_VERDE_ON;
  HAL_Delay(250);
  LED_VERDE_OFF;
  HAL_Delay(250);
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
