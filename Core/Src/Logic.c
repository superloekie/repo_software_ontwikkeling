#include "Logic.h"
#include "stm32_ub_vga_screen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct input_vars input_data;


//Vergelijkt of de opgegeven kleur overeenkomt met de verwachting en zet het om naar een verwacht voormaat.
int kleur_omzetten(char *color)
{
    if (strcmp(color, "rood") == 0)
        return VGA_COL_RED;

    else if (strcmp(color, "blauw") == 0)
        return VGA_COL_BLUE;

    else if (strcmp(color, "groen") == 0)
        return VGA_COL_GREEN;

    else if (strcmp(color, "zwart") == 0)
        return VGA_COL_BLACK;

    else if (strcmp(color, "wit") == 0)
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
    
    case LIJN: { //Input vars for line from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x_1 = atoi(token);
        token = strtok(NULL, ","); input_data.y_1 = atoi(token);
        token = strtok(NULL, ","); input_data.x_2 = atoi(token);
        token = strtok(NULL, ","); input_data.y_2 = atoi(token);
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
        token = strtok(NULL, "/n"); input_data.weight = atoi(token);
        token = strtok(NULL, ","); input_data.reserved_line = atoi(token);
        break; }
        
    case RECHTHOEK: {//Input vars for Rectangle from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x = atoi(token);
        token = strtok(NULL, ","); input_data.y = atoi(token);
        token = strtok(NULL, ","); input_data.width = atoi(token);
        token = strtok(NULL, ","); input_data.height = atoi(token);
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
        token = strtok(NULL, ","); input_data.filled = atoi(token);
        token = strtok(NULL, ","); input_data.reserved_rectangle_1 = atoi(token);
        token = strtok(NULL, ","); input_data.reserved_rectangle_2 = atoi(token);
        break; }

    case TEKST: {//Input vars for tekst from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x_lup = atoi(token);
        token = strtok(NULL, ","); input_data.y_lup = atoi(token);
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
    //    token = strtok(NULL, ","); input_data.*text = atoi(token);
    //    token = strtok(NULL, ","); input_data.*frontname = atoi(token);
        token = strtok(NULL, ","); input_data.fontsize = atoi(token);
        token = strtok(NULL, ","); input_data.fontstyle = atoi(token);
        token = strtok(NULL, ","); input_data.reserved_text = atoi(token);
        break; }
    
    case BITMAP: {//Input vars for Bitmap from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x_lup = atoi(token);
        token = strtok(NULL, ","); input_data.y_lup = atoi(token);
        token = strtok(NULL, ","); input_data.bm_nr = atoi(token);
        break; }

    case CLEARSCREEN: {//Input vars for Clearscreen from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
        break; }
  
    case WACHT: {//Input vars for Wait from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.msecs = atoi(token);
        break; }

    case HERHAAL: {//Input vars for Repeat from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.nr_previous_commands = atoi(token);
        token = strtok(NULL, ","); input_data.iterations = atoi(token);
        token = strtok(NULL, ","); input_data.reserved_repeat = atoi(token);
        break; }
        
    case CIRKEL: {//Input vars for circle from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x = atoi(token);
        token = strtok(NULL, ","); input_data.y = atoi(token);
        token = strtok(NULL, ","); input_data.radius = atoi(token);
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
        token = strtok(NULL, ","); input_data.reserved_circle = atoi(token);
        break; }

    case FIGUUR: {//Input vars for figure from string to correct datatype in struct
        token = strtok(NULL, ","); input_data.x_1 = atoi(token);
        token = strtok(NULL, ","); input_data.y_1 = atoi(token);
        token = strtok(NULL, ","); input_data.x_2 = atoi(token);
        token = strtok(NULL, ","); input_data.y_2 = atoi(token);
        token = strtok(NULL, ","); input_data.x_3 = atoi(token);
        token = strtok(NULL, ","); input_data.y_4 = atoi(token);       
        token = strtok(NULL, ","); input_data.x_5 = atoi(token);
        token = strtok(NULL, ","); input_data.y_5 = atoi(token);    
        token = strtok(NULL, ","); input_data.color = kleur_omzetten(token);
        break; }

    default:
        //error handling for invalid input type
        break;
}

}

