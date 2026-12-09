/*
Auteur: Dennis de Fouw
Bedrijf: Hogeschool Utrecht
Project: Software Ontwikkeling
Datum eerste versie: 01-12-2026
Datum laatste versie: 08-12-2026
Beschrijving:

*/

//user includes
#include "API_layer.h"
#include <stdlib.h>
//Define statements

//global variables

//functions
// Verplichte functies (moet aanwezig zijn in de API):
int API_draw_text 	    (int x_lup, int y_lup, int color, char *text, char *fontname, int fontsize, int fontstyle, int reserved) // fontsize:1 small, 2 big
{
    return 0;
}

// Deze functie is gebaseerd op het Bresenham's lijn algoritme, dat een efficiënte manier biedt om lijnen te tekenen op een raster (zoals een computerscherm) door alleen gehele getallen te gebruiken. 
// Het algoritme bepaalt welke pixels het dichtst bij de theoretische lijn liggen en activeert die pixels om een visueel representatieve lijn te creëren.  
int API_draw_line(int x_1, int y_1, int x_2, int y_2,
                  int color, int weight, int reserved)
{
    (void)reserved;  // momenteel niet gebruikt

    // Bepalen afstand tussen x en y coördinaten en de richting van de lijn
    int dx = abs(x_2 - x_1);
    int dy = abs(y_2 - y_1);

    // richting van de lijn (positief of negatief) voor zowel x als y
    int sx = (x_1 < x_2) ? 1 : -1;
    int sy = (y_1 < y_2) ? 1 : -1;
    // Foutmarge voor de Bresenham's lijn algoritme, lijn valt namelijk niet precies op de pixelgrenzen, dus we moeten een foutmarge bijhouden.
    int error = dx - dy;

    // bereken start- en eindpunt voor de lijndikte
    int start = -(weight / 2);
    int end   = start + weight - 1;

    while (1) {
        // Offset van de x en de y ten opzichte van de huidige pixel om de lijndikte te creëren
        // Loop door de offsets en teken de pixels
        // Eersy de y-offset, dan de x-offset, zodat we een vierkantje van pixels tekenen rondom de huidige pixel
        for (int oy = start; oy <= end; oy++) {
            for (int ox = start; ox <= end; ox++) {
                // pixel coördinaten met offset ophogen
                int px = x_1 + ox;
                int py = y_1 + oy;
                    UB_VGA_SetPixel((uint16_t)px,(uint16_t)py,(uint8_t)color);
            }

        }

        // break als we het eindpunt hebben bereikt
        if (x_1 == x_2 && y_1 == y_2) {
            break;
        }

        // Aan de hand van de fout checken welke riching we op moeten gaan, en de fout bijwerken
        int error2 = 2 * error;

        if (error2 > -dy) {
            error -= dy;
            x_1 += sx;
        }

        if (error2 < dx) {
            error += dx;
            y_1 += sy;
        }
    }

    return 0;
}


// int API_draw_rectangle 	(int x, int y, int width, int height, int color, int filled, int reserved, int reserved); // e.g.: weight, bordercolor
// {
//     return 0;
// }

int API_draw_bitmap 	(int x_lup, int y_lup, int bm_nr)
{
    return 0;
}

int API_clearscreen 	(int color)
{
  uint16_t xp,yp;

  for(yp = 0; yp < VGA_DISPLAY_Y; yp++) 
    {
    for(xp = 0; xp < VGA_DISPLAY_X; xp++) 
        {
        UB_VGA_SetPixel(xp, yp, color);
        }
    }
    return 0;
}


//Optionele functies (bonuspunten):
int API_wait	     	(int msecs)
{
    return 0;
}
int API_repeat_commands	(int nr_previous_commands, int iterations, int reserved)
{
    return 0;
}  

int API_draw_circle 	(int x, int y, int radius, int color, int reserved)
{
    return 0;
}

int API_draw_figure 	(int x_1, int y_1, int x_2, int y_2, int x_3, int y_3, int x_4, int y_4, int x_5, int y_5, int color, int reserved)
{
    return 0;
}

//main function
