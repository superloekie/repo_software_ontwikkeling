/*
Auteur: Dennis de Fouw
Bedrijf: Hogeschool Utrecht
Project: Software Ontwikkeling
Datum eerste versie: 01-12-2026
Datum laatste versie: 10-12-2026
Beschrijving:

*/

//user includes
#include "API_layer.h"
#include <stdlib.h>
#include "Logic.h"
//Define statements

//global variables

//functions
// Verplichte functies (moet aanwezig zijn in de API):
int API_draw_text 	    (int x_lup, int y_lup, int color, char *text, char *fontname, int fontsize, int fontstyle, int reserved_text) // fontsize:1 small, 2 big
{
    return 0;
}

// Deze functie is gebaseerd op het Bresenham's lijn algoritme, 
// dat een efficiënte manier biedt om lijnen te tekenen op een raster (zoals een computerscherm) door alleen gehele getallen te gebruiken. 
// Het algoritme bepaalt welke pixels het dichtst bij de theoretische lijn liggen en activeert die pixels om een visueel representatieve lijn
//  te creëren.
// Voor het creëren van deze functie heb ik gebruik gemaakt van de volgende bron: NoBS code: Bresenham's Line Algorithm Explained Step by Step (13 september 2024)  
// De link voor deze video is: https://youtu.be/CceepU1vIKo?si=rTzGgzhQHO9J5JWD
int API_draw_line(int x_1, int y_1, int x_2, int y_2,
                  int color, int weight, int reserved_line)
{
    (void)reserved_line;  // momenteel niet gebruikt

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


int API_draw_rectangle 	(int x, int y, int width, int height, int color, int filled, int reserved_rectangle_1, int reserved_rectangle_2) // e.g.: weight, bordercolor
{
    // Geschreven met uitgangspunt dat de x en y linksboven van de rechthoek zijn, en dat de breedte en hoogte positief zijn.
    (void)reserved_rectangle_1;  // momenteel niet gebruikt
    (void)reserved_rectangle_2;  // momenteel niet gebruikt

    // berkenenen eindcoordinaat van de rechthoek
    int start_x = x;
    int end_x = x + width - 1;
    int start_y = y;
    int end_y = y + height - 1;

    if (filled) {
        // Als de rechthoek gevuld moet zijn, loop door alle pixels binnen de rechthoek en teken ze
        for (int py = start_y; py <= end_y; py++) {
            for (int px = start_x; px <= end_x; px++) {
                UB_VGA_SetPixel((uint16_t)px, (uint16_t)py, (uint8_t)color);
            }
        }
    } else {
        // Als de rechthoek niet gevuld moet zijn, teken alleen de randen
        for (int px = start_x; px <= end_x; px++) {
            UB_VGA_SetPixel((uint16_t)px, (uint16_t)start_y, (uint8_t)color); // bovenrand
            UB_VGA_SetPixel((uint16_t)px, (uint16_t)end_y, (uint8_t)color);   // onderrand
        }
        for (int py = start_y; py <= end_y; py++) {
            UB_VGA_SetPixel((uint16_t)start_x, (uint16_t)py, (uint8_t)color); // linkerrand
            UB_VGA_SetPixel((uint16_t)end_x, (uint16_t)py, (uint8_t)color);   // rechterrand
        }
    }
     return 0;
}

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
int API_repeat_commands	(int nr_previous_commands, int iterations, int reserved_repeat)
{
    return 0;
}  

//  Deze functie maakt het mogelijk om een cirkel te tekenne op het scherm door middel van het Midpoint cirkle algoritme. 
//  Het algoritme gebruikt een beslissingsparameter om te bepalen welke pixels het dichtst bij de theoretische cirkel liggen en activeert die pixels om een visueel representatieve cirkel te creëren.
//  Ik heb voor het maken van deze cirkel de volgende bron gebruikt: NoBS code: The Midpoint Circle Algorithm Explained Step by Step (13 september 2024)
//  De link voor deze video is: https://youtu.be/hpiILbMkF9w?si=7fz7CXO7fgaEfPGb
int API_draw_circle(int x, int y, int radius, int color, int reserved_circle)
{   
    // Enkel stip zetten als de radius kleiner is dan 0, return -1
    if (radius < 0) {
        return -1;
    }

    // eindpunten van de cirkel berekenen, dit zijn de x- en y-coördinaten van de rand van de cirkel die we aan het tekenen zijn
    int x_border = 0;
    int y_border = radius;
    // decision parameter, used to determine when to change the y-coordinate while drawing the circle
    int p = 1 - radius;

    while (x_border <= y_border) {
        // check op filled parameter, als deze groter is dan 0, dan wordt de cirkel gevuld
        if (reserved_circle > 0) {
            // Vul de twee verticale stroken die bij deze stap horen.
            for (int i = -y_border; i <= y_border; i++) {
                UB_VGA_SetPixel(x + x_border, y + i, color);
                UB_VGA_SetPixel(x - x_border, y + i, color);
            }

            // De gespiegelde stroken vullen ook de zijkanten van de cirkel.
            for (int i = -x_border; i <= x_border; i++) {
                UB_VGA_SetPixel(x + y_border, y + i, color);
                UB_VGA_SetPixel(x - y_border, y + i, color);
            }
        } else {
             //Hier is te zien dat er 8 verschillende pixels worden getekend voor elke berekening van de x- en y-coördinaten, 
             // dit is omdat een cirkel symmetrisch is in alle acht octanten.
            UB_VGA_SetPixel(x + x_border, y + y_border, color);
            UB_VGA_SetPixel(x - x_border, y + y_border, color);
            UB_VGA_SetPixel(x + x_border, y - y_border, color);
            UB_VGA_SetPixel(x - x_border, y - y_border, color);

            UB_VGA_SetPixel(x + y_border, y + x_border, color);
            UB_VGA_SetPixel(x - y_border, y + x_border, color);
            UB_VGA_SetPixel(x + y_border, y - x_border, color);
            UB_VGA_SetPixel(x - y_border, y - x_border, color);
        }

        // Check of de y waarde moet worden aangepast op basis van de beslissingsparameter p.(midpoint parameter)
        if (p < 0) {
            p += 2 * x_border + 1;
        } else {
            y_border--;
            p += 2*(x_border-y_border)+1;
        }
        // hoog de X-coördinaat op voor de volgende iteratie van de while-lus(dit is niet de center_x die we meegegeven hebben, 
        // maar de x-coördinaat van de rand van de cirkel die we aan het tekenen zijn)
        x_border++;
    }

    return 0;
}

int API_draw_figure 	(int x_1, int y_1, int x_2, int y_2, int x_3, int y_3, int x_4, int y_4, int x_5, int y_5, int color, int reserved_figure)
{
    return 0;
}

//main function

int API_main(struct input_vars input_data)
{
    switch(input_data.type)
{
    
    case LIJN: { //Input vars for line from string to correct datatype in struct
        API_draw_line(input_data.x_1, input_data.y_1, input_data.x_2, input_data.y_2, input_data.color, input_data.weight, input_data.reserved_line);
        break; }
        
    case RECHTHOEK: {//Input vars for Rectangle from string to correct datatype in struct
        API_draw_rectangle(input_data.x, input_data.y, input_data.width, input_data.height, input_data.color, input_data.filled, input_data.reserved_rectangle_1, input_data.reserved_rectangle_2);
        break; }

    case TEKST: {//Input vars for tekst from string to correct datatype in struct
        API_draw_text(input_data.x_lup, input_data.y_lup, input_data.color, input_data.text, input_data.fontname, input_data.fontsize, input_data.fontstyle, input_data.reserved_text);
        break; }
    
    case BITMAP: {//Input vars for Bitmap from string to correct datatype in struct
        API_draw_bitmap(input_data.x_lup, input_data.y_lup, input_data.bm_nr);
        break; }

    case CLEARSCREEN: {//Input vars for Clearscreen from string to correct datatype in struct
        API_clearscreen(input_data.color);
        break; }
  
    case WACHT: {//Input vars for Wait from string to correct datatype in struct
        API_wait(input_data.msecs);
        break; }

    case HERHAAL: {//Input vars for Repeat from string to correct datatype in struct
        API_repeat_commands(input_data.nr_previous_commands, input_data.iterations, input_data.reserved_repeat);
        break; }
        
    case CIRKEL: {//Input vars for circle from string to correct datatype in struct
        API_draw_circle(input_data.x, input_data.y, input_data.radius, input_data.color, input_data.reserved_circle);
        break; }

    case FIGUUR: {//Input vars for figure from string to correct datatype in struct
        API_draw_figure(input_data.x_1, input_data.y_1, input_data.x_2, input_data.y_2, input_data.x_3, input_data.y_3, input_data.x_4, input_data.y_4, input_data.x_5, input_data.y_5,
                            input_data.color, input_data.reserved_figure);
        break; }

    default:
        //error handling for invalid input type
        break;
}
return 0;
}
