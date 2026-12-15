//Logic.h maakt een struct aan waar de input van de gebruiker opgeslagen word en onderveerdeeld in de mogelijke argumenten. deze struct kan later opgeroepen worden
//Door gebruik te maken van struct input_vars input_data

//schrijven naar de struct doe je door bijv: 
// input_data.type = LIJN;
// input_data.x0 = 10;
// input_data.y0 = 20;
// input_data.x1 = 100;
// input_data.y1 = 150;
// input_data.kleur = RED;
// input_data.dikte = 2;
#ifndef LOGIC_H
#define LOGIC_H

void logic_verwerken(char *command);


enum input_type
{
    LIJN = 0,
    RECHTHOEK = 1,
    TEKST = 2,
    BITMAP = 3,
    CLEARSCREEN = 4,

    WACHT = 5,
    HERHAAL = 6,
    CIRKEL = 7,
    FIGUUR = 8,
};

struct input_vars
{
    enum input_type type;
    int color;

    // Lijn
    int x_1;
    int y_1;
    int x_2;
    int y_2;
    int weight;
    int reserved_line;

    // Rechthoek
    int x;
    int y;
    int width;
    int height;
    int filled;
    int reserved_rectangle_1;
    int reserved_rectangle_2;

    // Tekst
    int x_lup;
    int y_lup;
    char *text;
    char *fontname;
    int fontsize;
    int fontstyle;
    int reserved_text;

    // Bitmap
    int bm_nr;

    // Clearscreen
    // Gebruikt color (hierboven)

    // Wait
    int msecs;

    // Repeat commands
    int nr_previous_commands;
    int iterations;
    int reserved_repeat;

    // Cirkel
    int radius;
    int reserved_circle;

    // Figuur
    int x_3;
    int y_3;
    int x_4;
    int y_4;
    int x_5;
    int y_5;
    int reserved_figure;
};

extern struct input_vars input_data;

#endif /* LOGIC_H */