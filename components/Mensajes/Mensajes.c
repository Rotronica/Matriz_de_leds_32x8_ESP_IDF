/**
 * @file mensajes.c
 * @brief Implementación de la biblioteca de mensajes
 */

#include "mensajes.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <esp_log.h>

static const char *TAG = "MENSAJES";

/*============================================================================
 * Fuente de caracteres (definiciones de letras)
 *============================================================================*/

// Letras mayúsculas
static const uint8_t letter_A[8] __attribute__((unused)) = {0b00111000, 0b01101100, 0b11000110, 0b11000110, 0b11111110, 0b11000110, 0b11000110, 0b11000110};
static const uint8_t letter_B[8] __attribute__((unused)) = {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11000110, 0b11000110, 0b11000110, 0b11111100};
static const uint8_t letter_C[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b01100110, 0b00111100};
static const uint8_t letter_D[8] __attribute__((unused)) = {0b11111000, 0b11001100, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11001100, 0b11111000};
static const uint8_t letter_E[8] __attribute__((unused)) = {0b11111110, 0b11000000, 0b11000000, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11111110};
static const uint8_t letter_F[8] __attribute__((unused)) = {0b11111110, 0b11000000, 0b11000000, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11000000};
static const uint8_t letter_G[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b11000000, 0b11000000, 0b11001110, 0b11000110, 0b01100110, 0b00111110};
static const uint8_t letter_H[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b11000110, 0b11111110, 0b11111110, 0b11000110, 0b11000110, 0b11000110};
static const uint8_t letter_I[8] __attribute__((unused)) = {0b01111110, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b01111110};
static const uint8_t letter_J[8] __attribute__((unused)) = {0b00011110, 0b00001100, 0b00001100, 0b00001100, 0b00001100, 0b11001100, 0b11001100, 0b01111000};
static const uint8_t letter_K[8] __attribute__((unused)) = {0b11000110, 0b11001100, 0b11011000, 0b11110000, 0b11110000, 0b11011000, 0b11001100, 0b11000110};
static const uint8_t letter_L[8] __attribute__((unused)) = {0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11111110};
static const uint8_t letter_M[8] __attribute__((unused)) = {0b11000110, 0b11101110, 0b11111110, 0b11010110, 0b11000110, 0b11000110, 0b11000110, 0b11000110};
static const uint8_t letter_N[8] __attribute__((unused)) = {0b11000110, 0b11100110, 0b11110110, 0b11011110, 0b11001110, 0b11000110, 0b11000110, 0b11000110};
static const uint8_t letter_O[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b00111100};
static const uint8_t letter_P[8] __attribute__((unused)) = {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11000000};
static const uint8_t letter_Q[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b11000110, 0b11000110, 0b11000110, 0b11010110, 0b01101110, 0b00111100};
static const uint8_t letter_R[8] __attribute__((unused)) = {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11011000, 0b11001100, 0b11000110, 0b11000110};
static const uint8_t letter_S[8] __attribute__((unused)) = {0b01111100, 0b11000110, 0b11000000, 0b01111100, 0b00000110, 0b00000110, 0b11000110, 0b01111100};
static const uint8_t letter_T[8] __attribute__((unused)) = {0b11111110, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000};
static const uint8_t letter_U[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01111100};
static const uint8_t letter_V[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01101100, 0b00111000};
static const uint8_t letter_W[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11010110, 0b11111110, 0b11101110, 0b11000110};
static const uint8_t letter_X[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b01101100, 0b00111000, 0b00111000, 0b01101100, 0b11000110, 0b11000110};
static const uint8_t letter_Y[8] __attribute__((unused)) = {0b11000110, 0b11000110, 0b11000110, 0b01101100, 0b00111000, 0b00111000, 0b00111000, 0b00111000};
static const uint8_t letter_Z[8] __attribute__((unused)) = {0b11111110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b01100000, 0b11000000, 0b11111110};

// Números
static const uint8_t number_0[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01100110, 0b00111100};
static const uint8_t number_1[8] __attribute__((unused)) = {0b00011000, 0b00111000, 0b01111000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b01111110};
static const uint8_t number_2[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b01100000, 0b01111110};
static const uint8_t number_3[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b00000110, 0b00011100, 0b00000110, 0b00000110, 0b01100110, 0b00111100};
static const uint8_t number_4[8] __attribute__((unused)) = {0b00001100, 0b00011100, 0b00111100, 0b01101100, 0b11001100, 0b11111110, 0b00001100, 0b00001100};
static const uint8_t number_5[8] __attribute__((unused)) = {0b01111110, 0b01100000, 0b01100000, 0b01111100, 0b00000110, 0b00000110, 0b01100110, 0b00111100};
static const uint8_t number_6[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b01100000, 0b01111100, 0b01100110, 0b01100110, 0b01100110, 0b00111100};
static const uint8_t number_7[8] __attribute__((unused)) = {0b01111110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b00110000, 0b00110000, 0b00110000};
static const uint8_t number_8[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b01100110, 0b00111100, 0b01100110, 0b01100110, 0b01100110, 0b00111100};
static const uint8_t number_9[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b01100110, 0b00111110, 0b00000110, 0b00000110, 0b01100110, 0b00111100};

// Símbolos y espacio
static const uint8_t symbol_space[8] = {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000};
static const uint8_t symbol_exclamation[8] __attribute__((unused)) = {0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00000000, 0b00011000, 0b00000000};
static const uint8_t symbol_question[8] __attribute__((unused)) = {0b00111100, 0b01100110, 0b00000110, 0b00001100, 0b00011000, 0b00000000, 0b00011000, 0b00000000};
static const uint8_t symbol_dot[8] __attribute__((unused)) = {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00011000, 0b00011000};
static const uint8_t symbol_comma[8] __attribute__((unused)) = {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00011000, 0b00011000, 0b00110000};
static const uint8_t symbol_minus[8] __attribute__((unused)) = {0b00000000, 0b00000000, 0b00000000, 0b01111110, 0b00000000, 0b00000000, 0b00000000, 0b00000000};

/*============================================================================
 * Tabla de fuentes completa
 *============================================================================*/

const char_info_t font_completa[] = {
    // Mayúsculas
    {'A', {0b00111000, 0b01101100, 0b11000110, 0b11000110, 0b11111110, 0b11000110, 0b11000110, 0b11000110}},
    {'B', {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11000110, 0b11000110, 0b11000110, 0b11111100}},
    {'C', {0b00111100, 0b01100110, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b01100110, 0b00111100}},
    {'D', {0b11111000, 0b11001100, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11001100, 0b11111000}},
    {'E', {0b11111110, 0b11000000, 0b11000000, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11111110}},
    {'F', {0b11111110, 0b11000000, 0b11000000, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11000000}},
    {'G', {0b00111100, 0b01100110, 0b11000000, 0b11000000, 0b11001110, 0b11000110, 0b01100110, 0b00111110}},
    {'H', {0b11000110, 0b11000110, 0b11000110, 0b11111110, 0b11111110, 0b11000110, 0b11000110, 0b11000110}},
    {'I', {0b01111110, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b01111110}},
    {'J', {0b00011110, 0b00001100, 0b00001100, 0b00001100, 0b00001100, 0b11001100, 0b11001100, 0b01111000}},
    {'K', {0b11000110, 0b11001100, 0b11011000, 0b11110000, 0b11110000, 0b11011000, 0b11001100, 0b11000110}},
    {'L', {0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11000000, 0b11111110}},
    {'M', {0b11000110, 0b11101110, 0b11111110, 0b11010110, 0b11000110, 0b11000110, 0b11000110, 0b11000110}},
    {'N', {0b11000110, 0b11100110, 0b11110110, 0b11011110, 0b11001110, 0b11000110, 0b11000110, 0b11000110}},
    {'O', {0b00111100, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b01100110, 0b00111100}},
    {'P', {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11000000, 0b11000000, 0b11000000, 0b11000000}},
    {'Q', {0b00111100, 0b01100110, 0b11000110, 0b11000110, 0b11000110, 0b11010110, 0b01101110, 0b00111100}},
    {'R', {0b11111100, 0b11000110, 0b11000110, 0b11111100, 0b11011000, 0b11001100, 0b11000110, 0b11000110}},
    {'S', {0b01111100, 0b11000110, 0b11000000, 0b01111100, 0b00000110, 0b00000110, 0b11000110, 0b01111100}},
    {'T', {0b11111110, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000}},
    {'U', {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01111100}},
    {'V', {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01101100, 0b00111000}},
    {'W', {0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b11010110, 0b11111110, 0b11101110, 0b11000110}},
    {'X', {0b11000110, 0b11000110, 0b01101100, 0b00111000, 0b00111000, 0b01101100, 0b11000110, 0b11000110}},
    {'Y', {0b11000110, 0b11000110, 0b11000110, 0b01101100, 0b00111000, 0b00111000, 0b00111000, 0b00111000}},
    {'Z', {0b11111110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b01100000, 0b11000000, 0b11111110}},
    
    // Números
    {'0', {0b00111100, 0b01100110, 0b11000110, 0b11000110, 0b11000110, 0b11000110, 0b01100110, 0b00111100}},
    {'1', {0b00011000, 0b00111000, 0b01111000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b01111110}},
    {'2', {0b00111100, 0b01100110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b01100000, 0b01111110}},
    {'3', {0b00111100, 0b01100110, 0b00000110, 0b00011100, 0b00000110, 0b00000110, 0b01100110, 0b00111100}},
    {'4', {0b00001100, 0b00011100, 0b00111100, 0b01101100, 0b11001100, 0b11111110, 0b00001100, 0b00001100}},
    {'5', {0b01111110, 0b01100000, 0b01100000, 0b01111100, 0b00000110, 0b00000110, 0b01100110, 0b00111100}},
    {'6', {0b00111100, 0b01100110, 0b01100000, 0b01111100, 0b01100110, 0b01100110, 0b01100110, 0b00111100}},
    {'7', {0b01111110, 0b00000110, 0b00001100, 0b00011000, 0b00110000, 0b00110000, 0b00110000, 0b00110000}},
    {'8', {0b00111100, 0b01100110, 0b01100110, 0b00111100, 0b01100110, 0b01100110, 0b01100110, 0b00111100}},
    {'9', {0b00111100, 0b01100110, 0b01100110, 0b00111110, 0b00000110, 0b00000110, 0b01100110, 0b00111100}},
    
    // Símbolos
    {' ', {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000}},
    {'!', {0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00011000, 0b00000000, 0b00011000, 0b00000000}},
    {'?', {0b00111100, 0b01100110, 0b00000110, 0b00001100, 0b00011000, 0b00000000, 0b00011000, 0b00000000}},
    {'.', {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00011000, 0b00011000}},
    {',', {0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00000000, 0b00011000, 0b00011000, 0b00110000}},
    {'-', {0b00000000, 0b00000000, 0b00000000, 0b01111110, 0b00000000, 0b00000000, 0b00000000, 0b00000000}},
};

const uint16_t FONT_SIZE = sizeof(font_completa) / sizeof(font_completa[0]);

/*============================================================================
 * Funciones privadas (estáticas)
 *============================================================================*/

/**
 * @brief Busca un carácter en la fuente (implementación privada)
 */
static const uint8_t* buscar_en_fuente(char c)
{
    for (int i = 0; i < FONT_SIZE; i++) {
        if (font_completa[i].ascii == c) {
            return font_completa[i].matrix;
        }
    }
    
    // Si no encuentra, devuelve espacio
    ESP_LOGW(TAG, "Carácter no encontrado: '%c' (0x%02X), usando espacio", c, c);
    return symbol_space;
}

/*============================================================================
 * Funciones públicas
 *============================================================================*/

void mensajes_init(void)
{
    ESP_LOGI(TAG, "Biblioteca de mensajes inicializada");
    ESP_LOGI(TAG, "Fuente cargada con %d caracteres", FONT_SIZE);
}

const uint8_t* mensajes_buscar_caracter(char c)
{
    return buscar_en_fuente(c);
}

uint8_t* mensajes_texto_a_buffer(const char *texto, uint16_t espacio_columnas, uint16_t *ancho_buffer)
{
    if (!texto || !ancho_buffer) {
        ESP_LOGE(TAG, "Parámetros inválidos");
        return NULL;
    }
    
    size_t len = strlen(texto);
    if (len == 0) {
        ESP_LOGE(TAG, "Texto vacío");
        return NULL;
    }
    
    // Calcular ancho total del buffer
    *ancho_buffer = len * LETTER_WIDTH + espacio_columnas;
    
    ESP_LOGI(TAG, "Creando buffer para '%s' (%d caracteres) + %d espacios = %d columnas", 
             texto, len, espacio_columnas, *ancho_buffer);
    
    // Asignar memoria para el buffer (8 filas x ancho_buffer columnas)
    uint8_t *buffer = (uint8_t*)calloc(SCREEN_HEIGHT * (*ancho_buffer), sizeof(uint8_t));
    if (!buffer) {
        ESP_LOGE(TAG, "Error al asignar memoria");
        return NULL;
    }
    
    // Llenar el buffer
    for (int i = 0; i < len; i++) {
        int start_col = i * LETTER_WIDTH;
        const uint8_t *letter_matrix = buscar_en_fuente(texto[i]);
        
        for (int fila = 0; fila < SCREEN_HEIGHT; fila++) {
            for (int bit = 0; bit < LETTER_WIDTH; bit++) {
                if (letter_matrix[fila] & (1 << (7 - bit))) {
                    // Calcular índice en el buffer lineal
                    int idx = fila * (*ancho_buffer) + start_col + bit;
                    buffer[idx] = 1;
                }
            }
        }
    }
    
    // El espacio al final ya está inicializado con ceros por calloc
    
    return buffer;
}

mensaje_t* mensajes_crear(const char *texto, uint16_t espacio_columnas)
{
    if (!texto) {
        ESP_LOGE(TAG, "Texto inválido");
        return NULL;
    }
    
    // Asignar memoria para la estructura
    mensaje_t *msg = (mensaje_t*)malloc(sizeof(mensaje_t));
    if (!msg) {
        ESP_LOGE(TAG, "Error al asignar memoria para mensaje");
        return NULL;
    }
    
    // Guardar información básica
    msg->text = strdup(texto);
    msg->length = strlen(texto);
    msg->word_space = espacio_columnas;
    
    // Crear el buffer del mensaje - esto ya incluye el espacio al final
    msg->buffer = mensajes_texto_a_buffer(texto, espacio_columnas, &msg->buffer_width);
    
    if (!msg->buffer) {
        ESP_LOGE(TAG, "Error al crear buffer del mensaje");
        free((void*)msg->text);
        free(msg);
        return NULL;
    }
    
    ESP_LOGI(TAG, "Mensaje creado: '%s' (%d cols letras + %d espacio = %d cols)", 
             texto, msg->length * LETTER_WIDTH, espacio_columnas, msg->buffer_width);
    
    return msg;
}

void mensajes_liberar(mensaje_t *msg)
{
    if (msg) {
        if (msg->text) free((void*)msg->text);
        if (msg->buffer) free(msg->buffer);
        free(msg);
        ESP_LOGD(TAG, "Mensaje liberado");
    }
}

uint8_t* mensajes_get_extended_buffer(const mensaje_t *msg, uint16_t screen_width)
{
    if (!msg || !msg->buffer || screen_width == 0) {
        ESP_LOGE(TAG, "Parámetros inválidos");
        return NULL;
    }
    
    // Para scroll infinito, necesitamos al menos 2 copias del mensaje
    // Esto asegura que siempre haya contenido mientras el scroll avanza
    uint16_t extended_width = msg->buffer_width + screen_width;
    
    // Pero para scroll realmente continuo, necesitamos que el buffer sea más grande
    // Vamos a hacerlo del tamaño: mensaje + pantalla + mensaje
    uint16_t total_width = msg->buffer_width + screen_width + msg->buffer_width;
    
    ESP_LOGI(TAG, "Creando buffer extendido para scroll infinito");
    ESP_LOGI(TAG, "  - Ancho mensaje: %d", msg->buffer_width);
    ESP_LOGI(TAG, "  - Ancho pantalla: %d", screen_width);
    ESP_LOGI(TAG, "  - Buffer total: %d columnas", total_width);
    
    // Asignar memoria
    uint8_t *extended = (uint8_t*)calloc(SCREEN_HEIGHT * total_width, sizeof(uint8_t));
    if (!extended) {
        ESP_LOGE(TAG, "Error al asignar memoria para buffer extendido");
        return NULL;
    }
    
    // Copiar el mensaje DOS VECES para scroll infinito
    for (int fila = 0; fila < SCREEN_HEIGHT; fila++) {
        int extended_row_start = fila * total_width;
        int msg_row_start = fila * msg->buffer_width;
        
        // Primera copia del mensaje
        for (int col = 0; col < msg->buffer_width; col++) {
            extended[extended_row_start + col] = msg->buffer[msg_row_start + col];
        }
        
        // Segunda copia del mensaje (después del espacio de la pantalla)
        int second_copy_start = extended_row_start + msg->buffer_width + screen_width;
        for (int col = 0; col < msg->buffer_width; col++) {
            extended[second_copy_start + col] = msg->buffer[msg_row_start + col];
        }
        
        // El espacio entre las dos copias (del tamaño de la pantalla) 
        // ya está inicializado con ceros por calloc
    }
    
    ESP_LOGD(TAG, "Buffer extendido creado: %d columnas", total_width);
    
    return extended;
}

void mensajes_debug_print(const mensaje_t *msg)
{
    if (!msg) {
        printf("Mensaje: NULL\n");
        return;
    }
    
    printf("\n=== DEBUG MENSAJE ===\n");
    printf("Texto: '%s'\n", msg->text);
    printf("Longitud: %d caracteres\n", msg->length);
    printf("Ancho del buffer: %d columnas\n", msg->buffer_width);
    printf("Espacio después: %d columnas\n", msg->word_space);
    printf("Tamaño en memoria: %d bytes\n", SCREEN_HEIGHT * msg->buffer_width);
    
    // Mostrar las primeras filas del buffer
    printf("\nPrimeras 4 filas del buffer:\n");
    for (int fila = 0; fila < 4 && fila < SCREEN_HEIGHT; fila++) {
        printf("Fila %d: ", fila);
        for (int col = 0; col < 20 && col < msg->buffer_width; col++) {
            int idx = fila * msg->buffer_width + col;
            printf("%c", msg->buffer[idx] ? '#' : '.');
        }
        printf("%s\n", msg->buffer_width > 20 ? "..." : "");
    }
    printf("========================\n");
}