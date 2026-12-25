# Papai Noel em C (Terminal + Jingle Bells)

Brincadeira natalina em C para o console do **Windows**. O programa desenha um Papai Noel usando caracteres Braille/Unicode, alterna as cores vermelho, verde e branco e reproduz o refrão de *Jingle Bells* usando `Beep()`.

> **Importante:** apesar do nome do repositório, o desenho não é ASCII tradicional. Ele utiliza caracteres Unicode do bloco Braille. Para a arte aparecer corretamente, use um terminal com fonte que contenha esses caracteres e suporte a UTF-8.

## Prévia

<img width="32%" height="1017" alt="Captura de tela 2026-12-24 215424" src="https://github.com/user-attachments/assets/a1098292-41ac-411e-9614-527951ed0625" />
<img width="32%" height="1018" alt="Captura de tela 2026-12-24 215400" src="https://github.com/user-attachments/assets/f2e686bf-143f-42da-9b2d-1a398e94c566" />
<img width="32%" height="1013" alt="Captura de tela 2026-12-24 215450" src="https://github.com/user-attachments/assets/fd2fa4b9-4664-4be1-8c21-39c93726044d" />

## Funcionalidades

- Desenho em caracteres Braille/Unicode com saída configurada para UTF-8.
- Alternância de cores natalinas (vermelho, verde e branco).
- Animação no mesmo espaço do console, sem acumular quadros.
- Tentativa de habilitar sequências ANSI/VT no console do Windows.
- **Fallback Win32:** se o console não aceitar sequências ANSI/VT, o programa usa funções nativas do Windows para posicionar o cursor, aplicar cores e redesenhar a arte.
- Reprodução do refrão de *Jingle Bells* por `Beep()`. Se a reprodução de áudio falhar, a animação continua sem som.
- Encerramento com `Ctrl + C`, com tentativa de restaurar as configurações do terminal.
- Exibição da nota atual e da mensagem `FELIZ NATAL!`.

## Requisitos

- Windows 10 ou superior recomendado.
- GCC para Windows (MinGW-w64) ou Code::Blocks com compilador GCC configurado.
- Terminal com suporte a UTF-8 e uma fonte que contenha os caracteres Braille para visualizar a arte corretamente.

O programa usa a API Win32 (`windows.h`), portanto **não foi desenvolvido para Linux ou macOS**.

## Compilação e execução pelo terminal

Abra o terminal na pasta que contém `main.c` e execute:

```bash
gcc -std=c11 -Wall -Wextra -O2 main.c -o papai_noel.exe
```

Depois, execute no Prompt de Comando ou PowerShell:

```powershell
.\papai_noel.exe
```

Para encerrar, pressione `Ctrl + C`.

## Visual Studio Code

1. Instale o GCC para Windows (MinGW-w64) e adicione a pasta `bin` do compilador ao `PATH`.
2. Abra a pasta do projeto no VS Code.
3. Abra o terminal integrado e execute os comandos de compilação e execução acima.

O VS Code é o editor; quem compila o programa é o GCC instalado no Windows.

## Code::Blocks

Abra Marry_Christmas.cbp no Code::Blocks e compile e execute o projeto. É necessário que o Code::Blocks esteja instalado com o compilador GCC/MinGW configurado.

## Observações

- A aparência dos caracteres Braille depende da fonte e do terminal utilizados.
- A reprodução de `Beep()` depende do suporte de áudio do Windows; se não estiver disponível, o desenho continua sendo exibido.
- O modo de fallback garante cores e posicionamento usando a API Win32, mas não utiliza a tela alternativa ANSI.
- O programa altera a página de código de saída do console para UTF-8 durante a execução.

## Créditos e referências

- **Frequências e durações (*Jingle Bells*):** [BlueGrays — Jingle Bells Arduino Code for a Buzzer](https://bluegrays.com/en/blog/jingle-bells-arduino-code-buzzer)
- **Referência de arte:** [ASCII Art EU — Santa Claus](https://www.asciiart.eu/holiday-and-events/christmas/santa-claus)
- **Assistência de IA:** Desenvolvido com apoio do Gemini (versão gratuita) para adaptação do código em C, depuração no terminal e estruturação da documentação.
