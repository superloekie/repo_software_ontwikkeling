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

#include "main.h"
#include "stm32f4xx_hal_uart.h"
#include "usart.h"
#include "user_interface.h"

char invoer_gebruiker[1024] = {0};

void serial_tekst(void)
{
    printf(
        "kies van de volgende commando’s en geef daarvan de bijbehorende parameters op:\n"
        "lijn, x, y, x’, y’, kleur, dikte\n"
        "rechthoek, x_lup, y_lup, breedte, hoogte, kleur, gevuld (1,0) [als 1: rand (1px) met kleur]\n"
        "tekst, x, y, kleur, tekst, fontnaam (arial, consolas), fontgrootte (1,2), fontstijl (normaal, vet, cursief)\n"
        "bitmap, nr, x-lup, y-lup  [tenminste: pijl (in 4 richtingen), smiley (boos, blij)]\n"
        "clearscherm, kleur\n"
        "wacht, msecs\n"
        "herhaal, aantal (laatst uitgevoerde commando’s), hoevaak (herhalen)\n"
        "cirkel, x, y, radius, kleur\n"
        "figuur, x1,y1, x2,y2, x3,y3, x4,y4, x5,y5, kleur\n"
    );
}

void serial_user_input(void)
{
    HAL_StatusTypeDef status = HAL_UARTEx_ReceiveToIdle_DMA(&huart2, (uint8_t *)invoer_gebruiker, sizeof(invoer_gebruiker));
    
    if (status != HAL_OK)
    {
        printf("DMA startfout: %d\r\n", (int)status);
    }
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart == &huart2)
    {
        printf("Received: %.*s\n", Size, invoer_gebruiker);
        HAL_UARTEx_ReceiveToIdle_DMA(&huart2, (uint8_t *)invoer_gebruiker, sizeof(invoer_gebruiker));
    }
}