<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:083344,100:0D9488&height=180&section=header&text=SEB%20%7C%202026&fontSize=44&fontColor=FFFFFF&fontAlignY=36" alt="SEB | 2026" width="100%">

<h3>Projetos de Sistemas Embarcados</h3>

<p>Programação em C para o STM32F103C8 desenvolvida durante o curso Técnico em Desenvolvimento de Sistemas da <strong>ETE FMC</strong></p>

<p>
<img src="https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="C">
<img src="https://img.shields.io/badge/STM32F103C8-03234B?style=for-the-badge&logo=stmicroelectronics&logoColor=white" alt="STM32F103C8">
<img src="https://img.shields.io/badge/STM32CubeIDE-0D9488?style=for-the-badge" alt="STM32CubeIDE">
</p>

<p>
<a href="#sobre">📘 Sobre</a> · <a href="#projetos">📚 Projetos</a> · <a href="#estrutura">📂 Estrutura</a> · <a href="#execucao">▶️ Execução</a> · <a href="#autor">👤 Autor</a>
</p>

</div>

---

<a id="sobre"></a>

## 📘 Sobre o repositório

**SEB_2k26** reúne 12 projetos e acompanha as práticas de Sistemas Embarcados de 2026. As primeiras atividades exploram botões e LEDs. Nas seguintes, o mesmo microcontrolador desenha imagens em um display, envia teclas por USB e mede o tempo entre um sinal de largada e a reação do operador.

### 🎓 Contexto acadêmico

| Informação  | Descrição                                                           |
| :---------- | :------------------------------------------------------------------ |
| Instituição | Escola Técnica de Eletrônica “Francisco Moreira da Costa” (ETE FMC) |
| Curso       | Técnico em Desenvolvimento de Sistemas                              |
| Disciplina  | Sistemas Embarcados (2026)                                          |
| Professora  | Ana Letícia Gomes Gonçalves                                         |
| Aluno       | Iury Gonçalves de Souza                                             |

---

<a id="projetos"></a>

## 📚 Projetos da disciplina

| Projeto                                           | O que o firmware faz                                                                                           | Conceito principal                   |
| :------------------------------------------------ | :------------------------------------------------------------------------------------------------------------- | :----------------------------------- |
| [01 · Teste da placa](01-TestePlaca/)             | Aciona pares de LEDs conforme o botão pressionado.                                                             | Entradas e saídas digitais           |
| [02 · Teste do display](02-TesteDisplay/)         | Desenha texto e linhas no display ST7735.                                                                      | Comunicação SPI                      |
| [03 · Semáforo](03-Semaforo/)                     | Mantém ou alterna dois LEDs conforme a combinação dos sensores.                                                | Lógica de controle                   |
| [04 · Temperaturas](04-Temperaturas/)             | Ajusta uma temperatura simulada entre −10 e 50 graus e sinaliza os limites com LED e buzzer.                   | Leitura de comandos e limites        |
| [05 · Dado](05-Dado/)                             | Sorteia um valor de 1 a 6 e o exibe em binário com três LEDs.                                                  | Números pseudoaleatórios e bits      |
| [06 · Acoplamento](06-Acoplamento/)               | Usa três cliques para sincronizar o sistema e abre uma janela de 400 ms para o comando de acoplamento.         | Medição de tempo com `HAL_GetTick()` |
| [07 · Animação no display](07-DisplayGIF/)        | Exibe em sequência cinco quadros RGB565 de 64 × 64 pixels.                                                     | Animação por quadros                 |
| [08 · Teste de Stroop](08-StroopTest/)            | Exibe palavras em cores diferentes do significado e registra as respostas dadas pelos botões.                  | Interface gráfica e pontuação        |
| [09 · Teclado USB](09-TecladoUSB/)                | Converte combinações de dois botões em setas ou espaço.                                                        | Relatórios USB HID                   |
| [10 · Interrupções](10-Interrupcoes/)             | Registra a entrada e a saída dos atendimentos para observar quando um botão interrompe o atendimento de outro. | EXTI, prioridade e preempção         |
| [11 · Simulador de F1](11-SimuladorF1/)           | Simula as luzes da largada, detecta queimadas e mede o tempo de reação do piloto.                              | Interrupções e cronometragem         |
| [12 · Simulador de natação](12-SimuladorNatacao/) | Organiza cinco ciclos de 15 segundos e calcula a folga entre cada chegada e o fim do ciclo.                    | Temporização e média                 |

---

<a id="estrutura"></a>

## 📂 Organização dos arquivos

Cada pasta numerada é um projeto independente do STM32CubeIDE. O arquivo `.ioc` descreve a configuração de pinos, clocks e periféricos. A execução começa em `Core/Src/main.c`. Nos simuladores de F1 e natação, a lógica da atividade fica em `app.c`.

```text
11-SimuladorF1/
├── 11-SimuladorF1.ioc
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   └── app.h
│   └── Src/
│       ├── main.c
│       └── app.c
└── Drivers/
```

Os projetos 02, 07 e 08 incluem o driver do display em `Core/Src/ST7735/`. No projeto 09, `USB_DEVICE/` reúne a configuração USB e `Middlewares/` contém a implementação da classe HID.

---

<a id="execucao"></a>

## ▶️ Como executar

1. Clone o repositório:

    ```powershell
    git clone https://github.com/iury-igd1/SEB_2k26.git
    cd SEB_2k26
    ```

2. No **STM32CubeIDE**, abra **File → Import → General → Existing Projects into Workspace**. Em **Select root directory**, escolha a pasta clonada e marque o projeto desejado.
3. Selecione o projeto no **Project Explorer** e use **Project → Build Project** para compilar.
4. Para testar na placa, consulte a pinagem no `.ioc` do projeto, conecte os periféricos da atividade e o programador compatível com SWD, como o **ST-LINK**. Inicie em **Debug** e use **Resume** para executar.

---

## 🧩 Conceitos praticados

| Área           | Aplicação                                                             |
| :------------- | :-------------------------------------------------------------------- |
| GPIO           | Leitura de botões com pull-up e acionamento de LEDs e buzzer          |
| Temporização   | Janelas de resposta, atrasos e cálculo de intervalos em milissegundos |
| SPI e gráficos | Desenho de texto, pixels e imagens RGB565 no ST7735                   |
| USB HID        | Representação de teclas e modificadores em relatórios                 |
| Interrupções   | Captura de eventos por borda e observação do aninhamento de callbacks |
| Depuração      | Inspeção de variáveis, contadores e tempos de reação no STM32CubeIDE  |

---

<a id="autor"></a>

## 👤 Autor

**Iury Gonçalves de Souza**  
Curso Técnico em Desenvolvimento de Sistemas · **ETE FMC** · **2026**

<p>
<a href="https://github.com/iury-igd1">
<img src="https://img.shields.io/badge/GitHub-iury--igd1-181717?style=for-the-badge&logo=github&logoColor=white" alt="Perfil de Iury no GitHub">
</a>
</p>

<div align="center">

<sub>Sistemas Embarcados · Repositório acadêmico · ETE FMC</sub>

</div>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:083344,100:0D9488&height=90&section=footer" alt="" width="100%">
