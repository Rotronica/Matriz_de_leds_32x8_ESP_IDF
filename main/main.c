/*
    Autot: Rotronica
    Descripción: Ejemplo de uso de la biblioteca de mensajes con scroll continuo en un MAX7219
    se utilza una matriz de leds de 32x8 (4 cascadas) para mostrar un mensaje largo que se desplaza de derecha a izquierda de forma infinita.
    El mensaje se almacena en un buffer extendido que contiene el mensaje original, seguido de
*/
#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include "max7219.h"
#include "Mensajes.h"

#ifndef APP_CPU_NUM
#define APP_CPU_NUM PRO_CPU_NUM
#endif

#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(4, 0, 0)
#define HOST    HSPI_HOST
#else
#define HOST    SPI2_HOST
#endif

#define CASCADE_SIZE 4  // Número de módulos MAX7219 en cascada (cada uno controla 8 columnas)
#define MOSI_PIN 13     // Pin GPIO para MOSI (SPI Data)
#define CS_PIN 15       // Pin GPIO para CS (Chip Select)
#define CLK_PIN 14      // Pin GPIO para CLK (SPI Clock)
#define SCREEN_WIDTH 32 // Ancho de la pantalla en columnas (4 módulos x 8 columnas cada uno)
#define WORD_SPACE 8    // Espacio en columnas entre el final del mensaje y el inicio de la siguiente repetición para un scroll suave

static const char *TAG = "MAIN";    
static uint8_t *extended_buffer = NULL;
static uint16_t total_buffer_width = 0;

// Tarea principal que inicializa el SPI, el MAX7219, crea el mensaje y realiza el scroll continuo
void task(void *pvParameter)
{
    // Inicializar SPI
    spi_bus_config_t cfg = {
        .mosi_io_num = MOSI_PIN,
        .miso_io_num = -1,
        .sclk_io_num = CLK_PIN,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 0,
        .flags = 0
    };
    ESP_ERROR_CHECK(spi_bus_initialize(HOST, &cfg, 1)); // Revisa el resultado de la inicialización del bus SPI

    // Inicializar MAX7219
    max7219_t dev = {
        .cascade_size = CASCADE_SIZE,
        .digits = 0,
        .mirrored = false
    };
    ESP_ERROR_CHECK(max7219_init_desc(&dev, HOST, MAX7219_MAX_CLOCK_SPEED_HZ, CS_PIN));
    ESP_ERROR_CHECK(max7219_init(&dev));
    max7219_set_brightness(&dev, 10);
    
    // Inicializar biblioteca de mensajes
    mensajes_init();
    
    // Crear mensaje
    mensaje_t *msg = mensajes_crear("HOLA QUE TAL TU DIA? HELLO, HOW WAS YOUR DAY? OLA, COMO FOI SEU DIA? CODIGO ESP-IDF EN COMENTARIOS!!", WORD_SPACE);
    if (!msg) {
        ESP_LOGE(TAG, "Error al crear mensaje");
        return;
    }
    
    // Mostrar información de depuración
    mensajes_debug_print(msg);
    
    ESP_LOGI(TAG, "Buffer width: %d columnas", msg->buffer_width);
    ESP_LOGI(TAG, "Texto: '%s' (%d caracteres)", msg->text, msg->length);
    
    // Crear buffer extendido para scroll infinito
    extended_buffer = mensajes_get_extended_buffer(msg, SCREEN_WIDTH);
    if (!extended_buffer) {
        ESP_LOGE(TAG, "Error al crear buffer extendido");
        mensajes_liberar(msg);
        return;
    }
    
    // El tamaño total del buffer ahora es: msg->buffer_width + SCREEN_WIDTH + msg->buffer_width
    total_buffer_width = msg->buffer_width + SCREEN_WIDTH + msg->buffer_width;
    
    int offset = 0;
    int max_offset = msg->buffer_width + SCREEN_WIDTH;  // Podemos desplazarnos hasta el inicio de la segunda copia
    
    ESP_LOGI(TAG, "Iniciando scroll continuo - Offset max: %d", max_offset);
    ESP_LOGI(TAG, "Buffer total: %d columnas", total_buffer_width);
    
    while (1)
    {
        // Mostrar frame actual
        for (int modulo = 0; modulo < CASCADE_SIZE; modulo++) {
            int start_col = offset + (modulo * 8);
            uint8_t image[8] = {0};
            
            for (int fila = 0; fila < 8; fila++) {
                uint8_t row_data = 0;
                int row_idx = fila * total_buffer_width;
                
                for (int col = 0; col < 8; col++) {
                    int buffer_col = start_col + col;
                    // Asegurar que no nos salimos del buffer
                    if (buffer_col >= 0 && buffer_col < total_buffer_width) {
                        if (extended_buffer[row_idx + buffer_col]) {
                            row_data |= (1 << (7 - col));
                        }
                    }
                }
                image[fila] = row_data;
            }
            
            max7219_draw_image_8x8(&dev, modulo * 8, image);
        }
        
        vTaskDelay(pdMS_TO_TICKS(70));
        
        offset++;
        
        // Scroll infinito: cuando llegamos al final, reiniciamos al inicio
        // pero como tenemos dos copias, la transición es invisible
        if (offset >= max_offset) {
            offset = 0;
            ESP_LOGD(TAG, "Ciclo completado, reiniciando offset");
        }
    }
    
    // Liberar recursos (nunca se alcanza en este ejemplo)
    free(extended_buffer);
    mensajes_liberar(msg);
}

void app_main()
{
    xTaskCreatePinnedToCore(task, "task", 4096, NULL, 5, NULL, APP_CPU_NUM);
}