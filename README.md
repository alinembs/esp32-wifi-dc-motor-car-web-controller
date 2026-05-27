# ESP32 Controlador Wi‑Fi (Car-Robot)

Projeto para controlar **dois motores DC** de um robô a partir de uma interface web servida diretamente pelo **ESP32** (modo Access Point + WebServer). A página permite:

- **Direção**: Frente / Voltar / Esquerda / Direita
- **Parar**
- **Ajuste de velocidade** via slider (1–255)

---

## Funcionalidades

1. **Servidor HTTP no ESP32**
   - Serve `index.html` e os ícones (PNG) a partir do **SPIFFS**.
   - Endpoints para comandos de direção e velocidade.

2. **Controle PWM (velocidade)**
   - A velocidade é ajustada por PWM usando `ledcWrite()`.

3. **Controle de direção por pinos IN**
   - Direção define níveis nos pinos IN1/IN2 e IN3/IN4 de cada ponte H.

4. **Wi‑Fi em Access Point (AP)**
   - O ESP32 cria uma rede Wi‑Fi própria e anuncia via mDNS.

---

## Estrutura do projeto

- `src/main.cpp`
  - Função `setup()` inicializa motores, SPIFFS, Wi‑Fi AP e o servidor web.
  - `loop()` chama `server.handleClient()`.

- `include/WifiServerConfiguration.h`
  - Configura SSID/senha do AP.
  - Inicializa SPIFFS e mDNS.
  - Define rotas HTTP:
    - `/` (carrega `index.html`)
    - `/controle?direcao=...`
    - `/slider?value=...`
    - Rotas de ícones PNG (`/frente.png`, `/esquerda.png`, etc.)

- `include/DC_Motors.h`
  - Inicialização dos canais PWM (`ledcSetup` / `ledcAttachPin`).
  - Rotinas de direção: `Para_Frente`, `Para_Tras`, `Para_Esq`, `Para_Dir`.
  - Rotina de parada: `Stop`.

- `data/index.html`
  - Interface web (botões com ícones + slider de velocidade).

- `data/icons/*.png`
  - Imagens usadas na UI.

---

## Interface Web

A interface é servida em:

- `http://<IP_DO_ESP32>/`

Padrões da UI (conforme `index.html`):

- Botões chamam JavaScript que faz requisições:
  - Direção: `GET /controle?direcao=Frente|Voltar|Esquerda|Direita|Parar`
  - Velocidade: `GET /slider?value=<1..255>`

---

## Arquitetura (ASCII)

```text
                 +---------------------------+
                 |        Browser/PC        |
                 |  UI (index.html + JS)   |
                 +-------------+-------------+
                               |
                               | HTTP GET
                               | /controle?direcao=...
                               | /slider?value=...
                               v
                 +---------------------------+
                 |        ESP32 WebServer   |
                 |   (WebServer port 80)    |
                 +------+--------------------+
                        |
        Serve HTML/PNG |
        via SPIFFS     |
                        v
                 +---------------------------+
                 |   SPIFFS (filesystem flash) |
                 | index.html + icons PNG      |
                 +---------------------------+
                        |
                        | chama funções de controle
                        v
                 +---------------------------+
                 |     Controle de Motores   |
                 | include/DC_Motors.h       |
                 | - ledcSetup/AttachPin     |
                 | - ledcWrite (PWM)        |
                 | - digitalWrite (direção) |
                 +-------------+-------------+
                               |
                               v
                     +---------------------+
                     | Driver ponte H /   |
                     | Motores DC (2)     |
                     +---------------------+

Wi‑Fi: ESP32 em AP (SSID definido no código) + mDNS para facilitar acesso.
```

---

## Como configurar e rodar

### 1) Pré-requisitos

- ESP32 com framework **Arduino** via PlatformIO.
- Instale/ajuste bibliotecas padrão do Arduino (WebServer, WiFi, ESPmDNS, SPIFFS).

### 2) Ajuste de Wi‑Fi (no código)

No `include/WifiServerConfiguration.h`:

- `ssid` = `"Wifi_Robot"`
- `password` = `"0123456789"`

Conecte seu celular/PC nessa rede criada pelo ESP32.

### 3) Fazer upload do firmware (PlatformIO)

Com o projeto aberto no PlatformIO:

- Compilar e gravar para a placa definida em `platformio.ini`:
  - `board = esp32doit-devkit-v1`

### 4) Preparar SPIFFS (HTML/ícones)

Os arquivos web ficam em `data/` (ex.: `index.html` e `data/icons/*.png`).

- Garanta que esses assets sejam carregados no SPIFFS do ESP32 durante a configuração/build (dependendo do fluxo do PlatformIO usado no seu ambiente).

### 5) Usar a interface

1. Ligue o ESP32.
2. Conecte em `Wifi_Robot`.
3. Acesse o servidor web em `http://<IP_DO_ESP32>/`.
4. Use os botões para direção e o slider para velocidade.

---

### 👥 Colaboradores

As seguintes pessoas contribuíram para o desenvolvimento deste projeto:

<table> <tr> <td align="center"> <a href="https://github.com/alinembs"> <img src="https://avatars.githubusercontent.com/alinembs" width="100px;" alt="Foto da Aline Mariana no GitHub"/><br> <sub><b>Aline Mariana Barros Silva</b></sub> </a> </td> </tr> </table>