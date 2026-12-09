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

    // Lijn
    int x;
    int y;
    int x2;
    int y2;
    int dikte;

    // Rechthoek
    int x_lup;
    int y_lup;
    int breedte;
    int hoogte;
    int gevuld;

    // Tekst
    int fontnaam;
    int fontgrootte;
    int fontstijl;

    // Bitmap
    int nr;

    // Clearscherm
    int kleur;

    // Wacht
    int msecs;

    // Herhaal
    int aantal;
    int hoevaak;

    // Cirkel
    int radius;

    // Figuur
    int x1;
    int y1;
    int x3;
    int y3;
    int x4;
    int y4;
    int x5;
    int y5;
};

extern struct input_vars input_data;