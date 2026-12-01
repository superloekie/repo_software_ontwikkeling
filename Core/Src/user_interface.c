/*
Auteur: Shayan Kaftari
Bedrijf: HU
Startdatum: 1-12-2026
Einddatum:
beschrijving: in deze file staan alle commando’s die de gebruiker kan gebruiken in de user interface. 
De commando’s worden in een string gezet en vervolgens doorgegeven aan de functie die de commando’s uitvoert. 
hieronder staan de commando’s die de gebruiker kan gebruiken in de user interface.

lijn, x, y, x’, y’, kleur, dikte
rechthoek, x_lup, y_lup, breedte, hoogte, kleur, gevuld (1,0) [als 1: rand (1px) met kleur]
tekst, x, y, kleur, tekst, fontnaam (arial, consolas), fontgrootte (1,2), fontstijl (normaal, vet, cursief)
bitmap, nr, x-lup, y-lup  [tenminste: pijl (in 4 richtingen), smiley (boos, blij)]
clearscherm, kleur

Bonus-commando’s:
wacht, msecs
herhaal, aantal (laatst uitgevoerde commando’s), hoevaak (herhalen)
cirkel, x, y, radius, kleur
figuur, x1,y1, x2,y2, x3,y3, x4,y4, x5,y5, kleur
*/

#include <user_interface.h>

char lijn[256] = {0};
char rechthoek[256] = {0};
char tekst[256] = {0};
char bitmap[256] = {0};
char clearscherm[256] = {0};
char wacht[256] = {0};
char herhaal[256] = {0};
char cirkel[256] = {0};
char figuur[256] = {0};

switch (input_data.type)
{
    case LIJN:
        //code to draw line
        snprintf(lijn, sizeof(lijn), "LIJN %d %d %d %d %s %d", input_data.x, input_data.y, input_data.x1, input_data.y1, input_data.kleur, input_data.dikte);
        break;
    case RECHTHOEK:
        //code to draw rectangle
        snprintf(rechthoek, sizeof(rechthoek), "RECHTHOEK %d %d %d %d %s %d", input_data.x_lup, input_data.y_lup, input_data.breedte, input_data.hoogte, input_data.kleur, input_data.gevuld);
        break;
    case TEKST:
        //code to draw text
        snprintf(tekst, sizeof(tekst), "TEKST %d %d %s %s %s %d %s", input_data.x, input_data.y, input_data.kleur, input_data.tekst, input_data.fontnaam, input_data.fontgrootte, input_data.fontstijl);
        break;
    case BITMAP:
        //code to draw bitmap
        snprintf(bitmap, sizeof(bitmap), "BITMAP %d %d %d", input_data.nr, input_data.x_lup, input_data.y_lup);
        break;
    case CLEARSCREEN:
        //code to clear screen
        snprintf(clearscherm, sizeof(clearscherm), "CLEARSCREEN %s", input_data.kleur);
        break;
    case WACHT:
        //code to wait
        snprintf(wacht, sizeof(wacht), "WACHT %d", input_data.msecs);
        break;
    case HERHAAL:
        //code to repeat
        snprintf(herhaal, sizeof(herhaal), "HERHAAL %d %d", input_data.aantal, input_data.hoevaak);
        break;
    case CIRKEL:
        //code to draw circle
        snprintf(cirkel, sizeof(cirkel), "CIRKEL %d %d %d %d", input_data.x, input_data.y, input_data.radius, input_data.kleur);
        break;
    case FIGUUR:
        //code to draw figure
        snprintf(figuur, sizeof(figuur), "FIGUUR %d %d %d %d %d %d %d %d %d %d", input_data.x1, input_data.y1, input_data.x2, input_data.y2, input_data.x3, input_data.y3, input_data.x4, input_data.y4, input_data.x5, input_data.y5, input_data.kleur);
        break;
    default:
        //error handling for invalid input type
        break;
}