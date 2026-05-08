# PC Gamepad Stream + Android Touch Injector

## Visão Geral

Este projeto transforma um controle físico conectado ao PC em comandos touch no Android via WebSocket.

Fluxo:

```text
Controle físico
    ↓
SDL2 (PC)
    ↓
WebSocket Server
    ↓
Android App
    ↓
Touch Injection
    ↓
Emulador PS2 / Jogos Android
```

Objetivo principal:

* controlar emuladores Android
* evitar overlays ruins
* usar controle físico real
* baixa latência
* solução caseira e customizável

---

# Estrutura

```text
project-root/
├── pc-server/
└── android-client/
```

---

# Projeto 1 — PC Server

Captura eventos do joystick usando SDL2 e envia via WebSocket.

---

# Stack

* C++
* SDL2
* WebSocket
* ixwebsocket

---

# Dependências

## Linux

### Ubuntu/Debian

```bash
sudo apt install libsdl2-dev
```

---

# Bibliotecas

## SDL2

[SDL2](https://www.libsdl.org/?utm_source=chatgpt.com)

## ixwebsocket

[ixwebsocket](https://github.com/machinezone/IXWebSocket?utm_source=chatgpt.com)

---

# Objetivos

* detectar controles automaticamente
* enviar:

  * botões
  * triggers
  * analógicos
  * dpad
* baixa latência
* payload leve

---

# Estrutura sugerida

```text
pc-server/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── websocket.cpp
│   ├── gamepad.cpp
│   └── protocol.hpp
```

---

# Payload sugerido

## Binário (recomendado)

```cpp
struct InputPacket {
    uint8_t type;
    uint8_t code;
    int16_t value;
};
```

---

# Tipos

| Tipo   | Valor |
| ------ | ----- |
| BUTTON | 1     |
| AXIS   | 2     |
| DPAD   | 3     |

---

# Exemplo

```text
BUTTON A PRESSED
→ [1, 0, 1]
```

```text
LEFT ANALOG X = 120
→ [2, 0, 120]
```

---

# SDL2 exemplo

```cpp
SDL_Event e;

while (SDL_PollEvent(&e)) {
    if (e.type == SDL_CONTROLLERBUTTONDOWN) {
        // enviar websocket
    }
}
```

---

# Responsabilidades

## Gamepad Module

* detectar controle
* mapear inputs SDL

## WebSocket Module

* aceitar cliente Android
* enviar eventos realtime

## Protocol Module

* serialização binária

---

# Requisitos desejáveis

## Futuramente

* múltiplos controles
* compressão
* reconexão automática
* criptografia
* UDP opcional
* calibração

---

# Projeto 2 — Android Client

Recebe eventos WebSocket e injeta toques na tela.

---

# Stack Recomendada

## Melhor equilíbrio

* React Native
* Kotlin Native Module
* AccessibilityService

---

# Tecnologias

## React Native

[React Native](https://reactnative.dev/?utm_source=chatgpt.com)

## React Native WebSocket

nativo do RN.

## Android Accessibility

[Android AccessibilityService](https://developer.android.com/reference/android/accessibilityservice/AccessibilityService?utm_source=chatgpt.com)

---

# Arquitetura

```text
React Native
    ↓
WebSocket Client
    ↓
Native Module (Kotlin)
    ↓
AccessibilityService
    ↓
dispatchGesture()
```

---

# Objetivos

* ouvir websocket
* converter inputs em toques
* multitouch
* joystick virtual
* baixa latência

---

# Estrutura sugerida

```text
android-client/
├── android/
│   ├── app/
│   └── native-modules/
├── src/
│   ├── websocket/
│   ├── mapping/
│   ├── calibration/
│   └── screens/
```

---

# Mapeamento de botões

Exemplo:

```json
{
  "X": { "x": 920, "y": 540 },
  "O": { "x": 1000, "y": 620 },
  "UP": { "x": 150, "y": 500 }
}
```

---

# Fluxo

## Botão

```text
Evento websocket
→ localizar coordenada
→ touch down/up
```

---

# Analógico

```text
Analog input
→ calcular delta
→ swipe curto contínuo
```

---

# AccessibilityService

## Exemplo conceitual

```kotlin
dispatchGesture(
    gesture,
    null,
    null
)
```

---

# Native Module

## Kotlin

Responsável por:

* receber comandos do React Native
* executar touch injection

---

# React Native

Responsável por:

* websocket
* UI
* calibração
* salvar configs
* perfis

---

# Sistema de calibração

Muito importante.

Fluxo:

```text
Usuário toca botão virtual
→ salvar coordenada
→ associar ao botão físico
```

---

# Recursos futuros

## Overlay

Mostrar:

* inputs recebidos
* latência
* posição dos analógicos

---

# Melhorias futuras

## Root mode

Adicionar:

* sendevent
* uinput
* InputManager oculto

para reduzir latência.

---

# Performance esperada

| Etapa         | Latência |
| ------------- | -------- |
| SDL polling   | ~1ms     |
| WebSocket LAN | ~1-5ms   |
| RN parsing    | ~1-3ms   |
| Accessibility | ~10-30ms |

Total esperado:

```text
15ms ~ 40ms
```

Perfeitamente jogável para emuladores.

---

# Segurança

Como é uso local:

* usar LAN/Wi-Fi local
* opcionalmente autenticação simples

---

# Melhor cenário

* PC cabeado
* Android no 5GHz
* payload binário
* sem JSON
* batching mínimo

---

# MVP recomendado

## Primeira versão

### PC

* SDL2
* ixwebsocket

### Android

* React Native
* AccessibilityService
* touch mapping simples

---

# Evolução futura

## V2

* joystick analógico suave
* multitouch real
* gestures contínuas

## V3

* virtual gamepad via uinput
* root mode
* ultra baixa latência

---

# Resultado Esperado

Controle físico no PC controlando:

* iGame PS2
* emuladores Android
* jogos mobile
* apps touch

como se estivesse tocando diretamente na tela do celular.
