# Sistema de Gerenciamento Elétrico Residencial de Baixo Custo com ESP32

Repositório oficial do Trabalho de Conclusão de Curso (TCC) do Curso Técnico Integrado em Automação Industrial — **IFMG Campus Itabirito (2026)**.

* **Autores:** [Breno Gurgel Braga Vieira](https://github.com/m1ratsu), [Davi Marques Brandão](https://github.com/davi-mb-crypto), [João Vitor Torres Lima](https://github.com/JoaoVT-X) e [Wilson Neto Jesus Dias](https://github.com/Wilson-teno).
* **Orientadores:** Prof. Marcelo de Oliveira Queiroz e Profa. Josiane Aparecida de Freitas.

## Sobre o Projeto 
O projeto consiste no desenvolvimento e validação em maquete física (escala 1:14) de um sistema de automação e gerenciamento elétrico residencial de baixo custo baseado no microcontrolador **ESP32 DevKit V1** e integrado à plataforma **Blynk IoT**.

O sistema permite o acionamento remoto sincronizado em tempo real (Web e Mobile) de iluminação, carga em corrente alternada (127 V AC via relé) e acessos mecânicos (portão e trancas), além da telemetria simulada de consumo energético em Watts com registro histórico em nuvem.

## Funcionalidades
* **Iluminação independente:** acionamento remoto de 6 pontos em LED (V1 a V6).
* **Acionamento de carga AC:** controle de lâmpada residencial 127 V AC via módulo relé isolado (V10).
* **Portão automatizado:** movimentação suave e não-bloqueante com parada intermediária, inversão automática de sentido e filtro contra acionamento acidental na inicialização (V7).
* **Trancas eletrônicas:** controle independente de duas trancas via micro servomotores (V8 e V9).
* **Telemetria de consumo:** cálculo lógico da potência ativa em Watts enviado periodicamente para o gráfico histórico no Blynk (V0).
* **Provisionamento dinâmico:** configuração de rede Wi-Fi via `Blynk.Edgent` sem necessidade de regravar credenciais no código.

## Hardware Utilizado
* 1x Microcontrolador ESP32 DevKit V1 (30 pinos)
* 3x Micro Servomotores SG90 (Portão e Trancas)
* 1x Módulo Relé 5V (HW-307 / JQC3F-5VDC-C)
* 6x LEDs + 6x Resistores de 330 Ω
* 1x Fonte externa 5V dedicada para os servomotores (com GND comum ao ESP32)
* Maquete em MDF (1:14) + base de prototipagem impressa em 3D (Creality CR-10 SE)

## Mapeamento de Pinos (Pinout)

| Componente | GPIO (ESP32) | Pino Virtual (Blynk) |
| :--- | :---: | :---: |
| Telemetria de Consumo (W) | — | `V0` |
| LED 1 a LED 6 (Iluminação) | `2, 4, 5, 18, 19, 21` | `V1` a `V6` |
| Servo 1 — Portão Principal | `13` | `V7` |
| Servo 2 — Tranca 1 | `12` | `V8` |
| Servo 3 — Tranca 2 | `14` | `V9` |
| Módulo Relé (Lâmpada 127V AC) | `23` | `V10` |

## Como Executar
1. Instale a **Arduino IDE** e adicione o pacote de placas da **Espressif (ESP32)**.
2. No Gerenciador de Bibliotecas, instale:
   * `Blynk` (versão mais recente)
   * `ESP32Servo` e `ServoEasing`
3. Crie um *Device Template* no **Blynk.Console** com os *Datastreams* `V0` a `V10`.
4. Insira seu `BLYNK_TEMPLATE_ID` e `BLYNK_TEMPLATE_NAME` no topo do arquivo `.ino`.
5. Selecione a placa **ESP32 Dev Module** e faça o upload via cabo Micro-USB/Type-C. 
