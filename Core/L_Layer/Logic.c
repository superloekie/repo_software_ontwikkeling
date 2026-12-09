#include "Logic.h"
#include "stm32_ub_vga_screen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct input_vars input_data;


//Vergelijkt of de opgegeven kleur overeenkomt met de verwachting en zet het om naar een verwacht voormaat.
int kleur_omzetten(char *kleur)
{
    if (strcmp(kleur, "rood") == 0)
        return VGA_COL_RED;

    else if (strcmp(kleur, "blauw") == 0)
        return VGA_COL_BLUE;

    else if (strcmp(kleur, "groen") == 0)
        return VGA_COL_GREEN;

    else if (strcmp(kleur, "zwart") == 0)
        return VGA_COL_BLACK;

    else if (strcmp(kleur, "wit") == 0)
        return VGA_COL_WHITE;

    return -1; // Onbekende kleur
}



void logic_verwerken(char *command)
{
    char *token = strtok(command, ",");

    //Vergelijk de eerste token met een verwacht commando en maak er een Enum van.
if (strcmp(token, "lijn") == 0)
    input_data.type = LIJN;

else if (strcmp(token, "rechthoek") == 0)
    input_data.type = RECHTHOEK;

else if (strcmp(token, "tekst") == 0)
    input_data.type = TEKST;

else if (strcmp(token, "bitmap") == 0)
    input_data.type = BITMAP;

else if (strcmp(token, "clearscherm") == 0)
    input_data.type = CLEARSCREEN;

else if (strcmp(token, "wacht") == 0)
    input_data.type = WACHT;

else if (strcmp(token, "herhaal") == 0)
    input_data.type = HERHAAL;

else if (strcmp(token, "cirkel") == 0)
    input_data.type = CIRKEL;

//switch case met daar in definitie om van user input naar ram te schrijven.
//Daarnaast zit ook error handling er in doormiddel van de controleren of de opgegeven waarde past binnen het berijk
switch(input_data.type)
{
    
    case LIJN:{ //code to draw line 
        token = strtok(NULL, ","); input_data.x = atoi(token);
        token = strtok(NULL, ","); input_data.y = atoi(token);
        token = strtok(NULL, ","); input_data.x2 = atoi(token);
        token = strtok(NULL, ","); input_data.y2 = atoi(token);
        token = strtok(NULL, ","); input_data.kleur = kleur_omzetten(token);
        token = strtok(NULL, ","); input_data.dikte = atoi(token);
        break; }
        
    case RECHTHOEK:
        //code to draw rectangle
        break;
    case TEKST:
        //code to draw text
        break;
    case BITMAP:
        //code to draw bitmap
        break;
    case CLEARSCREEN:
        //code to clear screen
        break;
    case WACHT:
        //code to wait
        break;
    case HERHAAL:
        //code to repeat
        break;
    case CIRKEL:
        //code to draw circle
        break;
    case FIGUUR:
        //code to draw figure
        break;
    default:
        //error handling for invalid input type
        break;
}

}

