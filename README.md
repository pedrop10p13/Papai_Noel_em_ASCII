# Papai Noel em C (Terminal + Jingle Bells)

Brincadeira natalina em C para o console do Windows que exibe um Papai Noel em Braille/Unicode alternando cores (vermelho, verde e branco) em buffer alternativo, acompanhada de uma barra de status e do refrão de *Jingle Bells* via `Beep()`.

## Prévia

<img width="32%" height="1017" alt="Captura de tela 2026-12-24 215424" src="https://github.com/user-attachments/assets/a1098292-41ac-411e-9614-527951ed0625" />
<img width="32%" height="1018" alt="Captura de tela 2026-12-24 215400" src="https://github.com/user-attachments/assets/f2e686bf-143f-42da-9b2d-1a398e94c566" />
<img width="32%" height="1013" alt="Captura de tela 2026-12-24 215450" src="https://github.com/user-attachments/assets/fd2fa4b9-4664-4be1-8c21-39c93726044d" />


## Funcionalidades
- Renderização em UTF-8 com suporte a sequências ANSI (incluindo fallback para `ENABLE_VIRTUAL_TERMINAL_PROCESSING`).
- Loop de animação sem empilhamento de quadros (`\033[?1049h`, `SetConsoleCursorPosition` e limpeza por linha).
- Reprodução do refrão de *Jingle Bells* (51 notas) com controle de andamento por `EIGHTH_MS` e pausa entre notas repetidas.
- Encerramento limpo com restauração do terminal via `Ctrl + C` (`SetConsoleCtrlHandler`).
- Exibição da nota atual e da mensagem `FELIZ NATAL!` na parte inferior.

## Compilação e execução (Windows)
Compile com `gcc` (MinGW / Code::Blocks):

```bash
gcc -Wall -Wextra main.c -o papai_noel.exe
./papai_noel.exe
```

Para encerrar, pressione `Ctrl + C`.

## Créditos e referências
- **Frequências e durações (*Jingle Bells*):** [BlueGrays — Jingle Bells Arduino Code for a Buzzer](https://bluegrays.com/en/blog/jingle-bells-arduino-code-buzzer)
- **Referência de arte ASCII:** [ASCII Art EU — Santa Claus](https://www.asciiart.eu/holiday-and-events/christmas/santa-claus)
- **Assistência de IA:** Desenvolvido com apoio do **Gemini (versão gratuita)** para adaptação do código em C, depuração no terminal e estruturação da documentação.
