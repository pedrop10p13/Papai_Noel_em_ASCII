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

static void restaurar_terminal(void) {
    printf("\033[0m\033[?25h\033[?1049l");
    fflush(stdout);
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

    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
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

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD topo = {0, 0};

    printf("\033[?1049h\033[?25l"); // Tela alternativa (sem empilhar) + esconde cursor

    int passo = 0;
    while (rodando) {
        const char *estilo = estilos[passo % total_estilos];
        int idx = passo % total_notas;
        int freq = jingle_freqs[idx];
        int duracao_total = (int)jingle_beats[idx] * EIGHTH_MS;
        int duracao_som = duracao_total * 9 / 10;
        int pausa = duracao_total - duracao_som;
        const char *nota_nome = nome_da_nota(freq);

        if (hOut != INVALID_HANDLE_VALUE) {
            SetConsoleCursorPosition(hOut, topo);
        }

        printf("\033[?7l%s", estilo);
        for (int i = 0; i < total_linhas; i++) {
            printf("%s\033[K\n", papai_noel[i]);
        }
        printf("\033[?7h");

        // Status embaixo sincronizado com a nota atual
        printf("\nFELIZ NATAL!  |  ♪ Tocando: Jingle Bells (%s)\033[K\033[0m\n", nota_nome);
        fflush(stdout);

        if (freq > 0 && rodando) {
            Beep(freq, duracao_som);
        }
        if (pausa > 0 && rodando) {
            Sleep(pausa);
        }
        passo++;
    }

    restaurar_terminal();
    return 0;
}
