#include "basic_functions.h"
#include "button_led_config.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>

void uprintf(char* str) {
    uint16_t len = 0;
    while (str[len] != '\0') {  // Länge der Zeichenkette ermitteln
        len++;
    }
    
    uint8_t buffer[len];  // Puffer mit der gleichen Länge wie die Zeichenkette
    for (uint16_t i = 0; i < len; i++) {
        buffer[i] = str[i];  // Zeichen in den Puffer kopieren
    }

    HAL_UART_Transmit(&huart2, buffer, len, HAL_MAX_DELAY);  // Den gesamten Puffer auf einmal senden
}

// Umwandlung einer Zahl in eine Zeichenkette
void number_to_string(int num, char* buffer) {
    int i = 0;
    int isNegative = 0;

    // Handle 0 speziell
    if (num == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        buffer[i + 1] = '\r';  // Carriage Return (Cursor ans Zeilenanfang)
        buffer[i + 2] = '\n';  // '\n' hinzufügen für Zeilenumbruch
        buffer[i + 3] = '\0';  // Nullterminator setzen
        return;
    }

    // Handle negative Zahlen
    if (num < 0) {
        isNegative = 1;
        num = -num;
    }

    // Zahl in den Puffer umwandeln
    while (num != 0) {
        int rem = num % 10;
        buffer[i++] = rem + '0';  // Rest in Zeichen umwandeln
        num = num / 10;
    }

    // Negative Zahl mit Minuszeichen behandeln
    if (isNegative) {
        buffer[i++] = '-';
    }

    // String umkehren
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }

    // Füge '\r' und '\n' hinzu
    buffer[i++] = '\r';  // Cursor an den Anfang der Zeile setzen
    buffer[i++] = '\n';  // Zeilenumbruch hinzufügen
    buffer[i] = '\0';  // Nullterminator setzen
}

void custom_pwm_frequency(uint16_t delay_ms, uint8_t index) {

    if (index >= num_leds) {
        return;
    }

    uint32_t time_now = HAL_GetTick();

    if (time_now - ledConfigs[index].time >= delay_ms) {
        HAL_GPIO_TogglePin(ledConfigs[index].port, ledConfigs[index].pin);
        ledConfigs[index].time = time_now;
    }
}
