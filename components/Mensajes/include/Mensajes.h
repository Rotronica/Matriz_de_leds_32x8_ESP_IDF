/**
 * @author Rodrigo C.C
 * @file mensajes.h
 * @brief Biblioteca para gestión de mensajes en matriz LED 32x8
 * 
 * Este módulo proporciona funciones para crear y gestionar mensajes
 * con scroll horizontal para matriz LED basada en MAX7219.
 * 
 * @author Tu Nombre
 * @date 2024
 */

#ifndef MENSAJES_H
#define MENSAJES_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/*============================================================================
 * Constantes y definiciones
 *============================================================================*/

#define LETTER_WIDTH 8      /**< Ancho de cada letra en columnas */
#define SCREEN_HEIGHT 8     /**< Alto de la pantalla en filas */

/**
 * @brief Estructura para definir un carácter personalizado
 */
typedef struct {
    const char ascii;           /**< Carácter ASCII (opcional, para referencia) */
    const uint8_t matrix[8];    /**< Matriz 8x8 del carácter */
} char_info_t;

/**
 * @brief Estructura para gestionar un mensaje completo
 */
typedef struct {
    const char *text;           /**< Texto del mensaje */
    uint8_t length;             /**< Longitud del mensaje en caracteres */
    uint8_t *buffer;            /**< Buffer del mensaje (matriz 8xN) */
    uint16_t buffer_width;      /**< Ancho del buffer en columnas */
    uint16_t word_space;        /**< Espacio después del mensaje */
} mensaje_t;

/*============================================================================
 * Declaración de fuentes de caracteres
 *============================================================================*/

/**
 * @brief Fuente completa de caracteres disponibles
 * 
 * Incluye letras mayúsculas, números y símbolos comunes.
 * Cada carácter es una matriz de 8x8.
 */
extern const char_info_t font_completa[];

/**
 * @brief Número de caracteres en la fuente
 */
extern const uint16_t FONT_SIZE;

/*============================================================================
 * Funciones de inicialización y gestión
 *============================================================================*/

/**
 * @brief Inicializa el sistema de mensajes
 * 
 * Debe llamarse antes de usar cualquier otra función del módulo.
 */
void mensajes_init(void);

/**
 * @brief Crea un nuevo mensaje a partir de un texto
 * 
 * @param texto Texto a mostrar (ej: "HOLA MUNDO")
 * @param espacio_columnas Espacio en columnas después del mensaje
 * @return mensaje_t* Puntero al mensaje creado, o NULL si error
 * 
 * @note El mensaje creado debe ser liberado con mensajes_liberar()
 */
mensaje_t* mensajes_crear(const char *texto, uint16_t espacio_columnas);

/**
 * @brief Libera la memoria de un mensaje
 * 
 * @param msg Puntero al mensaje a liberar
 */
void mensajes_liberar(mensaje_t *msg);

/**
 * @brief Obtiene el buffer extendido para scroll
 * 
 * @param msg Mensaje fuente
 * @param screen_width Ancho de la pantalla en columnas
 * @return uint8_t* Buffer extendido (screen_width + ancho_mensaje + espacio)
 * 
 * @note El buffer retornado debe ser liberado con free()
 */
uint8_t* mensajes_get_extended_buffer(const mensaje_t *msg, uint16_t screen_width);

/**
 * @brief Busca un carácter en la fuente
 * 
 * @param c Carácter a buscar
 * @return const uint8_t* Matriz 8x8 del carácter, o NULL si no encontrado
 */
const uint8_t* mensajes_buscar_caracter(char c);

/*============================================================================
 * Funciones de utilidad
 *============================================================================*/

/**
 * @brief Convierte un texto a buffer de matriz
 * 
 * @param texto Texto de entrada
 * @param espacio_columnas Espacio a añadir al final
 * @param ancho_buffer Puntero para devolver el ancho calculado
 * @return uint8_t* Buffer con la matriz 8xN, o NULL si error
 * 
 * @note El buffer retornado debe ser liberado con free()
 */
uint8_t* mensajes_texto_a_buffer(const char *texto, uint16_t espacio_columnas, uint16_t *ancho_buffer);

/**
 * @brief Imprime información de depuración de un mensaje
 * 
 * @param msg Mensaje a depurar
 */
void mensajes_debug_print(const mensaje_t *msg);

#ifdef __cplusplus
}
#endif

#endif // MENSAJES_H