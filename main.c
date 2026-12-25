/*
Projeto: Papai Noel em C
Finalidade: Brincadeira / experimento festivo de Natal no console do Windows,
sem finalidade produtiva ou funcionalidade específica.

O que faz:
- Exibe uma arte em Braille/Unicode em buffer alternativo (\033[?1049h).
- Alterna cores natalinas (vermelho, verde e branco) com status inferior.
- Reproduz o refrão de "Jingle Bells" via Beep() com controle por EIGHTH_MS.

Observações:
- Pensado para Windows (Win32 API + sequências ANSI em UTF-8).
- Encerramento via Ctrl + C.

Referências e créditos:
- Melodia/frequências: https://bluegrays.com/en/blog/jingle-bells-arduino-code-buzzer
- Referência de arte: https://www.asciiart.eu/holiday-and-events/christmas/santa-claus
- Apoio de IA: Gemini (versão gratuita)
*/

#include <stdio.h>
#include <windows.h>

#define NOTE_C5 523
#define NOTE_D5 587
#define NOTE_E5 659
#define NOTE_F5 698
#define NOTE_G5 784
#define EIGHTH_MS 250

typedef struct {
    int freq;
    int dur_ms;
    const char *nota_nome;
} Nota;

static volatile BOOL rodando = TRUE;
static BOOL usar_ansi = FALSE;
static BOOL audio_habilitado = TRUE;
static HANDLE console_out = INVALID_HANDLE_VALUE;
static CONSOLE_SCREEN_BUFFER_INFO estado_console;
static CONSOLE_CURSOR_INFO estado_cursor;
static BOOL estado_console_valido = FALSE;
static BOOL estado_cursor_valido = FALSE;
static DWORD modo_console_original = 0;
static BOOL modo_console_valido = FALSE;

static const int jingle_freqs[] = {
    NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
    NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5, NOTE_E5,
    NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
    NOTE_E5, NOTE_D5, NOTE_D5, NOTE_E5, NOTE_D5, NOTE_G5,
    NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
    NOTE_E5, NOTE_G5, NOTE_C5, NOTE_D5, NOTE_E5,
    NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_F5, NOTE_E5, NOTE_E5, NOTE_E5, NOTE_E5,
    NOTE_G5, NOTE_G5, NOTE_F5, NOTE_D5, NOTE_C5
};

static const unsigned char jingle_beats[] = {
    2, 2, 4, 2, 2, 4,
    2, 2, 3, 1, 8,
    2, 2, 3, 1, 2, 2, 2, 1, 1,
    2, 2, 2, 2, 4, 4,
    2, 2, 4, 2, 2, 4,
    2, 2, 3, 1, 8,
    2, 2, 3, 1, 2, 2, 2, 1, 1,
    2, 2, 2, 2, 8
};

static const char *nome_da_nota(int freq) {
    switch (freq) {
        case NOTE_C5: return "Do5";
        case NOTE_D5: return "Re5";
        case NOTE_E5: return "Mi5";
        case NOTE_F5: return "Fa5";
        case NOTE_G5: return "Sol5";
        default:      return "Pausa";
    }
}

static WORD atributo_cor(int indice) {
    /* Cores equivalentes às usadas nas sequências ANSI originais. */
    switch (indice % 3) {
        case 0: return FOREGROUND_RED | FOREGROUND_INTENSITY;
        case 1: return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        default: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    }
}

static void restaurar_terminal(void) {
    if (console_out != INVALID_HANDLE_VALUE) {
        if (usar_ansi) {
            printf("\033[0m\033[?25h\033[?1049l");
            fflush(stdout);
        }
        if (modo_console_valido) {
            SetConsoleMode(console_out, modo_console_original);
        }
        if (!usar_ansi) {
            if (estado_console_valido) {
                SetConsoleTextAttribute(console_out, estado_console.wAttributes);
                SetConsoleCursorPosition(console_out, estado_console.dwCursorPosition);
            }
            if (estado_cursor_valido) {
                SetConsoleCursorInfo(console_out, &estado_cursor);
            }
        }
    }
}

static BOOL WINAPI ao_receber_sinal(DWORD tipo_sinal) {
    if (tipo_sinal == CTRL_C_EVENT || tipo_sinal == CTRL_BREAK_EVENT || tipo_sinal == CTRL_CLOSE_EVENT) {
        rodando = FALSE;
        restaurar_terminal();
        return TRUE;
    }
    return FALSE;
}

static void habilitar_ansi_utf8(void) {
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
    DWORD modo;

    console_out = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(CP_UTF8);

    if (console_out == INVALID_HANDLE_VALUE || console_out == NULL) {
        return;
    }

    estado_console_valido = GetConsoleScreenBufferInfo(console_out, &estado_console);
    estado_cursor_valido = GetConsoleCursorInfo(console_out, &estado_cursor);

    if (GetConsoleMode(console_out, &modo)) {
        modo_console_original = modo;
        modo_console_valido = TRUE;
    }
    if (modo_console_valido &&
        SetConsoleMode(console_out, modo | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        usar_ansi = TRUE;
    } else {
        /* Fallback Win32: cores, cursor e posicionamento sem sequências ANSI. */
        usar_ansi = FALSE;
        if (estado_cursor_valido) {
            CONSOLE_CURSOR_INFO cursor = estado_cursor;
            cursor.bVisible = FALSE;
            SetConsoleCursorInfo(console_out, &cursor);
        }
    }
}

static void posicionar_inicio(void) {
    if (usar_ansi) {
        printf("\033[H\033[?7l");
    } else {
        COORD inicio = {0, 0};
        SetConsoleCursorPosition(console_out, inicio);
    }
}

static void desenhar_linha(const char *linha, int indice_cor) {
    if (usar_ansi) {
        printf("%s\033[K\n", linha);
    } else {
        DWORD escritos;
        CONSOLE_SCREEN_BUFFER_INFO info;
        DWORD largura = 0;
        SetConsoleTextAttribute(console_out, atributo_cor(indice_cor));
        printf("%s", linha);
        fflush(stdout);
        if (GetConsoleScreenBufferInfo(console_out, &info)) {
            largura = (DWORD)(info.dwSize.X - info.dwCursorPosition.X);
            if (largura > 0) {
                FillConsoleOutputCharacterA(console_out, ' ', largura, info.dwCursorPosition, &escritos);
            }
        }
        printf("\n");
    }
}

static void preparar_status(void) {
    if (usar_ansi) {
        printf("\033[?7h\n\033[0mFELIZ NATAL!  |  ");
    } else {
        SetConsoleTextAttribute(console_out, estado_console_valido ? estado_console.wAttributes : (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE));
        printf("\nFELIZ NATAL!  |  ");
    }
}

int main(void) {
    habilitar_ansi_utf8();
    SetConsoleCtrlHandler(ao_receber_sinal, TRUE);

    const char *papai_noel[] = {
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⣠⠤⠤⠴⠶⠶⠒⠒⠚⠉⠛⠲⢶⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⡤⠶⠚⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠻⢶⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡶⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠛⠷⣦⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⠏⠀⠀⠀⠀⠀⣺⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⣷⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡴⠃⠀⠀⠀⠀⢀⣴⠋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⠀⢀⣀⣀⣀⣀⠀⠀⠀⠈⢿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡼⠁⠀⠀⠀⠀⣴⠟⠁⠀⠀⠀⠀⠀⠀⠀⣀⠀⠀⢀⡴⣯⠿⠛⣋⡽⠛⠉⠉⠀⠈⠻⠿⡧⠶⣤⣤⣿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡟⠀⠀⠀⠀⢠⡾⠁⠀⠀⠀⠀⠀⠀⠀⢐⣻⡷⠟⠉⠉⠀⠀⠀⠈⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠩⢽⣗⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⡏⠀⠀⠀⠀⣠⡟⠀⠀⠀⠀⢀⣀⡶⠿⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣽⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⡟⠀⠀⠀⠀⢠⡟⠀⠀⠀⢀⣴⣿⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢈⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⠁⠀⠀⠀⠀⣾⠇⠀⠀⣤⣬⢺⡿⠚⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡀⣀⣠⣤⢤⠀⡀⠀⠀⢀⠀⠀⠀⠀⢸⣿⡀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⢰⠇⠀⠀⠀⠀⢸⡏⠀⢀⠴⡋⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣤⡖⣻⣿⣿⠒⠛⠟⠋⠁⠈⠙⠛⠒⣿⣛⠶⣼⣆⠀⠀⠀⠀⢻⣿⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⣾⠀⠀⠀⠀⠀⢸⡇⢠⢟⡿⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⣤⣾⠟⠛⠉⠀⠀⠈⢳⡄⠀⠀⠀⠀⠀⣴⠋⠉⠈⠙⠻⣝⣷⣰⡄⠀⢸⣯⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⠀⠀⠀⠸⣷⣺⠋⠀⠀⠀⠀⠀⠀⠀⠀⡀⢠⡟⡿⠁⣤⡤⠶⠤⠤⠤⠞⠃⠀⠀⠀⠀⠀⠙⠒⠒⠛⠓⠲⣜⣿⡟⢷⡄⣾⣿⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⢠⡏⠀⠀⠀⠀⠀⠀⡹⠁⠀⠀⠀⠀⠀⠀⠀⠀⣸⣿⣿⣿⡿⠋⠀⢀⣤⣤⣀⠀⠀⠀⠀⠀⠀⠀⠀⣴⣤⣶⡒⠦⣄⠀⢹⡇⢠⡟⠛⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⣇⣤⠀⠀⠀⠀⠀⠀⠀⣷⡟⠁⢹⡟⠁⣠⢟⣭⣤⣄⠈⠻⣆⠀⠀⠀⠀⠀⣾⡾⠛⣿⣷⡄⠈⢳⡄⡇⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⠀⠛⣿⣀⣀⠀⠀⠀⣀⢠⡟⠀⢠⡟⠀⢀⡏⣀⣽⣿⣿⡇⠀⠘⣇⠀⠀⠀⠀⣿⡇⢿⣿⠿⠃⢀⣈⣟⣷⡌⠳⢤⣀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠈⣷⠀⠀⠀⠀⠀⠀⠀⠊⣿⣿⠀⠀⣰⣿⣾⡁⠀⠸⣇⠀⣸⣄⣘⣛⣿⣋⣀⣀⣠⠾⠀⠀⠀⠀⢿⠓⠶⠷⠶⠞⢉⡿⠛⠉⠓⠲⣞⠁⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⢿⡆⠀⠀⠀⠀⠀⠀⠀⠉⣿⣶⣇⣿⢿⣌⠱⠦⢤⣼⡟⠁⣸⡿⢏⡉⠉⠉⠉⠁⠀⢀⣀⣀⡤⠼⠷⠶⣤⠀⠀⣸⠷⢤⡀⠀⠀⠈⢶⣄⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠈⣿⡀⠀⠀⠀⠀⠀⠀⢀⣙⣋⣿⠇⢸⠏⢓⡲⠟⢿⡵⠊⠁⠀⣀⢽⣆⠀⠀⠀⠀⣎⠁⠀⠀⠀⠀⠀⢘⣦⡀⠃⠀⠀⣹⠀⠀⠀⠈⡍⢷⣄⡀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣧⠀⠀⠀⠀⠀⠀⢸⠉⠉⠁⠠⣾⡶⠋⠁⠀⡸⠁⠀⠀⠀⢿⡀⠁⠀⢀⣠⠖⠛⠓⠒⠲⠦⣴⠶⠋⠉⠉⠓⠒⠊⠉⠀⠀⠀⠀⣇⠀⠙⢷⡄⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⡆⠀⠀⠀⠀⠀⠈⠳⣀⣠⣾⠋⠀⠀⠀⣹⡇⠀⠀⠀⠀⠀⠙⠶⠖⠋⠁⠀⠀⠀⠀⠀⠀⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⠀⠀⠀⠹⣆⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣿⡀⠀⠀⠀⠀⠀⠀⣈⠟⠁⠀⠀⠀⠈⠹⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⡾⠉⠆⠀⠀⠀⠹⣆⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⠀⣠⠟⠀⠀⠀⠀⠀⠀⠀⠹⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⢄⣴⣦⣿⣷⣿⣷⣦⣽⣦⢤⣀⣰⡶⠒⠋⠁⠀⠀⠀⠀⠀⠀⠀⢹⡆",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⢠⡟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠳⣤⣀⣀⣀⣀⣠⡤⠖⠛⠿⣆⡈⠉⠉⠻⢿⣿⣿⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢧",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡇⠀⠀⠀⠀⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⠁⠈⠉⠉⠉⠉⠀⠀⠀⢰⡈⠙⠶⠤⠤⠤⠿⠟⠀⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣼⡇⠀⠀⠀⣰⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢣⡀⠀⣤⡄⠀⢀⣶⢠⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘",
        "⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⢠⣿⡇⠀⠀⣰⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠓⠾⵵⠖⠋⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣦",
        "⠀⠀⠀⠀⠀⠀⡠⠊⠈⠢⠞⠀⠙⠶⣺⣿⣸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇",
        "⠀⠀⢀⠒⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠓⠾⣷⣴⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇",
        "⠀⢀⠔⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⢿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⡇",
        "⠀⢐⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢲⣻⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⠀",
        "⡏⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⢿⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣤⠠⠃⠀",
        "⠀⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡶⢼⠇⢳⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⠃⠀⠀",
        "⢸⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⡾⠀⠀⠹⣄⠀⠀⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⠟⠀⠀⠀⠀",
        "⠀⠻⣇⣠⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣼⠃⠀⠀⠀⠀⠈⠳⣄⣹⢧⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⢆⡴⠋⠀⠀⠀⠀⠀",
        "⠀⠀⠈⠛⢮⣦⣤⣀⠀⠀⠀⠀⠀⠀⢀⣼⡷⠁⠀⠀⠀⠀⠀⠀⠀⠈⠙⠯⠽⢷⣄⠀⢲⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⢀⡞⠀⠀⣴⣞⡻⢾⡀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠘⠷⠶⠾⠧⠴⣫⡿⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠻⢦⣯⡳⣦⡀⠀⠀⠀⠀⠸⡆⠀⠀⠀⠀⠀⠀⠹⣌⣇⠀⠸⣯⡿⠀⠀⣷⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⠀⠙⠳⢦⣄⣀⠀⢻⣦⠀⠀⠀⠀⡀⠀⠈⠉⠉⠉⠉⠀⠀⠀⣿⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠉⠛⠞⠳⢤⡀⠀⠙⠦⣄⣀⠀⠀⠀⢀⣠⠼⠃⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠓⠶⠤⠤⠭⠿⠟⠋⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀",
        "⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠠⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠠⠀⠀⠀⠀⠰⠶⡖⡒⢦⣆⣀⣀⢀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀"
    };
    int total_linhas = (int)(sizeof(papai_noel) / sizeof(papai_noel[0]));
    int total_notas = (int)(sizeof(jingle_freqs) / sizeof(jingle_freqs[0]));

    const char *estilos[] = {
        "\033[1;31;40m", // Vermelho brilhante
        "\033[1;32;40m", // Verde brilhante
        "\033[1;97;40m"  // Branco brilhante
    };
    int total_estilos = 3;

    if (usar_ansi) {
        printf("\033[?1049h\033[?25l");
    }

    int passo = 0;
    while (rodando) {
        int idx = passo % total_notas;
        int freq = jingle_freqs[idx];
        int duracao_total = (int)jingle_beats[idx] * EIGHTH_MS;
        int duracao_som = duracao_total * 9 / 10;
        int pausa = duracao_total - duracao_som;
        const char *nota_nome = nome_da_nota(freq);

        posicionar_inicio();
        if (usar_ansi) {
            printf("%s", estilos[passo % total_estilos]);
        }
        for (int i = 0; i < total_linhas; i++) {
            desenhar_linha(papai_noel[i], passo % total_estilos);
        }

        /* Status embaixo sincronizado com a nota atual. */
        preparar_status();
        printf("♪ Tocando: Jingle Bells (%s)", nota_nome);
        if (usar_ansi) {
            printf("\033[K\033[0m\n\033[?7h");
        } else {
            printf("\n");
        }
        fflush(stdout);

        if (freq > 0 && rodando && audio_habilitado) {
            if (!Beep((DWORD)freq, (DWORD)duracao_som)) {
                audio_habilitado = FALSE;
            }
        }
        if (pausa > 0 && rodando) {
            Sleep(pausa);
        }
        passo++;
    }

    restaurar_terminal();
    return 0;
}
