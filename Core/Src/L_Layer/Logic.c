//switch case met daar in definitie om van user input naar ram te schrijven.
//Daarnaast zit ook error handling er in doormiddel van de controleren of de opgegeven waarde past binnen het berijk

switch(input_data.type)
{
    case LIJN:
        //code to draw line
        break;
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