#define VERSION 1

#if VERSION == 1

//Esta es una version de prueba de git

#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Macro registers access

#define HWREG32(x) (*((volatile unsigned int *)(x)))

// Macro para gpio_init2026
#define GPIO_INPUT(pin) \
    gpio_init2026(pin, false, false, GPIO_DEFAULT)

#define GPIO_INPUT_PU(pin) \
    gpio_init2026(pin, false, false, GPIO_PULLUP)

#define GPIO_INPUT_PD(pin) \
    gpio_init2026(pin, false, false, GPIO_PULLDOWN)    

#define GPIO_OUTPUT_P(pin) \
    gpio_init2026(pin, true, false, GPIO_PULLUP)
#define GPIO_OUTPUT_N(pin) \
    gpio_init2026(pin, true, true, GPIO_PULLDOWN)

// GPIO REGISTERS

// GPIO ENABLE
#define GPIO_ENABLE        HWREG32(0x3FF44020)  //Enable control for GPIO output

// GPIO OUTPUT CONTROL
#define GPIO_OUT_W1TS      HWREG32(0x3FF44008)  //Set
#define GPIO_OUT_W1TC      HWREG32(0x3FF4400C)  //Clear

#define GPIO_IN            HWREG32(0x3FF4403C)  //Input status

// Mascaras para configuración de pines de entrada
// Mascara al registro GPIO_MUX_REGS[pin]

#define FUN_IE   (1 << 9)   // Habilitar función de entrada
#define PULL_WPU (1 << 8)   // Habilitar resistencia de pull-up
#define PULL_WPD (1 << 7)   // Habilitar resistencia de pull-down

// IOMUX REGISTERS

const uint32_t GPIO_MUX_REGS[] = {
    0x3FF49044, 0x3FF49088, 0x3FF49040, 0x3FF49084, // 0-3
    0x3FF49048, 0x3FF4904C, 0x3FF49060, 0x3FF49064, // 4-7
    0x3FF49068, 0x3FF4906C, 0x3FF49070, 0x3FF49074, // 8-11
    0x3FF49030, 0x3FF49034, 0x3FF49038, 0x3FF4903C, // 12-15
    0x3FF49020, 0x3FF49024, 0x3FF49070, 0x3FF49074  // 16-19
};

// Enums y typedefs

 // Pines GPIO
enum {
    P0,  P1,  P2,  P3,  P4,  P5,  P6,  P7,  P8,  P9,
    P10, P11, P12, P13, P14, P15, P16, P17, P18, P19,
    P20, P21, P22, P23, P24, P25, P26, P27, P28, P29,
    P30, P31, P32, P33, P34, P35, P36, P37, P38, P39
};

typedef enum {
    GPIO_DEFAULT = -1,
    GPIO_FLOATING,
    GPIO_PULLUP,
    GPIO_PULLDOWN
} pull_mode_t;

// Prototipos de funciones
volatile unsigned int* gpio_get_mux(int pin);
void gpio_init2026(uint8_t pin, bool is_output, bool logic, pull_mode_t pull_mode);
void gpio_config_in(int pin, pull_mode_t pull);
void gpio_config_out(int pin, bool logic);
bool gpio_read(int pin);
void gpio_write(int pin, bool value);

// Main

void app_main(void)
{

    GPIO_INPUT_PU(P18); 
    GPIO_INPUT_PU(P19); 
    GPIO_OUTPUT_N(P12); 
    GPIO_OUTPUT_N(P13); 
    GPIO_OUTPUT_N(P14); 

    while(1){
        // BOTON GPIO18
        if(!gpio_read(P18)){
            gpio_write(P12, false);   // ENCENDER
        }
            
        else
            gpio_write(P12, true);  // APAGAR

        // BOTON GPIO19
        if(!gpio_read(P19)){
            gpio_write(P13, false);   // ENCENDER
        }
           
        else
            gpio_write(P13, true);  // APAGAR

        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

// Definicion de funciones de configuración y control GPIO

/*****************************************************************
 * gpio_init2026()
 * Inicialización general
 *****************************************************************/

void gpio_init2026(uint8_t pin, bool is_output, bool logic, pull_mode_t pull_mode)
{
    if (is_output) {
        gpio_config_out(pin, logic);
    } else {
        gpio_config_in(pin, pull_mode);
    }
}

/*****************************************************************
 * gpio_config_in(pin, pull_mode)
 *****************************************************************/

void gpio_config_in(int pin, pull_mode_t pull_mode)
{
    uint32_t reg;

    reg = GPIO_MUX_REGS[pin];

    // Deshabilitar salida
    GPIO_ENABLE &= ~(1 << pin);

    // INPUT ENABLE
    HWREG32(reg) |= FUN_IE; 
    
    // Configurar resistencia de pull-up o pull-down
    if (pull_mode == 1)
        HWREG32(reg) |= PULL_WPU;
    else if (pull_mode == 2) 
        HWREG32(reg) |= PULL_WPD;
    else {
        HWREG32(reg) &= ~PULL_WPU;
        HWREG32(reg) &= ~PULL_WPD;
    }
}

/*****************************************************************
 * gpio_config_out(pin)
 *****************************************************************/

void gpio_config_out(int pin, bool logic)
{
    uint32_t reg;
    reg = GPIO_MUX_REGS[pin];

    // INPUT DISABLE
    HWREG32(reg) &= ~FUN_IE;

    // LIMPIAR MCU_SEL[14:12]
    HWREG32(reg) &= ~(0x7 << 12);

    // MCU_SEL = 2 (GPIO)
    HWREG32(reg) |= (0x2 << 12);

    // Habilitar salida
    GPIO_ENABLE |= (1 << pin);
    gpio_write(pin, logic);
}

/*****************************************************************
 * gpio_read(pin)
 *****************************************************************/

bool gpio_read(int pin)
{
    return (GPIO_IN & (1 << pin)) ? true : false;
}

/*****************************************************************
 * gpio_write(pin, value)
 *****************************************************************/

void gpio_write(int pin, bool value)
{
    if(value)
        GPIO_OUT_W1TS = (1 << pin);
    else
        GPIO_OUT_W1TC = (1 << pin);
}

#endif

#if VERSION == 2
#include <stdio.h>
#include <stdbool.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

// --- MAPA DE REGISTROS ---
const uint32_t GPIO_MUX_REGS[] = {
    0x3FF49044, 0x3FF49088, 0x3FF49040, 0x3FF49084, // 0-3
    0x3FF49048, 0x3FF4904C, 0x3FF49060, 0x3FF49064, // 4-7
    0x3FF49068, 0x3FF4906C, 0x3FF49070, 0x3FF49074, // 8-11
    0x3FF49030, 0x3FF49034, 0x3FF49038, 0x3FF4903C, // 12-15
    0x3FF49020, 0x3FF49024, 0x3FF49070, 0x3FF49074  // 16-19
};

#define PULL_WPU (1 << 8)
#define PULL_WPD (1 << 7)
#define FUN_IE   (1 << 9)

#define HWREG32(x) (*((volatile uint32_t *)(x)))
#define GPIO_ENABLE (HWREG32(0x3FF44020))
#define GPIO_OUT_W1TS (HWREG32(0x3FF44008)) 
#define GPIO_OUT_W1TC (HWREG32(0x3FF4400C))
#define GPIO_IN (HWREG32(0x3FF4403C))

void gpio_config_in (int pin, int pull_mode){
    GPIO_ENABLE &= ~(1 << pin); 
    uint32_t mux_addr = GPIO_MUX_REGS[pin];
    HWREG32(mux_addr) |= FUN_IE; 
    
    if (pull_mode == 1){
        HWREG32(mux_addr) |= PULL_WPU;
    } else if (pull_mode == 2){ 
        HWREG32(mux_addr) |= PULL_WPD;
    }
}

void gpio_config_out(int pin){
    uint32_t reg;
    reg = GPIO_MUX_REGS[pin];

    // INPUT DISABLE
    HWREG32(reg) &= ~FUN_IE;

    // LIMPIAR MCU_SEL[14:12]
    HWREG32(reg) &= ~(0x7 << 12);

    // MCU_SEL = 2 (GPIO)
    HWREG32(reg) |= (0x2 << 12);

    GPIO_ENABLE |= (1 << pin);
}

bool gpio_read(int pin){
    return (GPIO_IN & (1 << pin)) != 0; 
}

void gpio_write(int pin, bool valor){
    if (valor) GPIO_OUT_W1TS = (1 << pin);
    else GPIO_OUT_W1TC = (1 << pin);
}

void gpio_init2026 (void){
    gpio_config_in(18, 1);
    gpio_config_in(19, 1);

    int rgb[] = {12, 13, 14};
    for(int i = 0; i < 3; i++){
        gpio_config_out(rgb[i]);
        gpio_write(rgb[i], 1); 
    }

    int leds[] = {2, 4, 5, 16, 17};
    for(int i = 0; i < 5; i++){
        gpio_config_out(leds[i]); 
        gpio_write(leds[i], 0); 
    }
}

void app_main(void)
{   
    gpio_init2026();

    bool btn1_state = true;
    bool btn1_last = true;
    bool btn2_state = true;
    bool btn2_last = true;

    bool leds_state = false;
    bool RGB_state = false;
    bool state4 = false;

    while(1) {
        btn1_state = gpio_read(18);
        btn2_state = gpio_read(19);

        if (btn1_state == false && btn1_last == true) {
            leds_state = !leds_state;
            RGB_state = !RGB_state;

            gpio_write(2, leds_state); 
            gpio_write(12, !RGB_state); 
        }

        if (btn2_state == false && btn2_last == true) {
            state4 = !state4;
            gpio_write(4, state4);
        }

        btn1_last = btn1_state;
        btn2_last = btn2_state;

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

#endif