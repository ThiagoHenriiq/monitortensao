#ifndef GRIDLOGGER_H
#define GRIDLOGGER_H

#include "stm32f1xx_hal.h"

// Pin definitions (adjust based on your board)
#define ZERO_CROSS_PIN GPIO_PIN_0
#define ZERO_CROSS_PORT GPIOA
#define ADC_CHANNEL ADC_CHANNEL_0  // PA0 for ADC

// Timer definitions for 4.16ms delay (60Hz, 90 degrees phase shift)
#define TIMER_INSTANCE TIM2
#define TIMER_PRESCALER 72  // Assuming 72MHz clock, 1us per tick
#define TIMER_PERIOD 4160   // 4.16ms

// UART for logging
#define UART_INSTANCE USART1

// PRODIST thresholds for 127V nominal (adjust for 220V if needed)
#define VOLTAGE_ADEQUATE_MIN 118.0f
#define VOLTAGE_ADEQUATE_MAX 133.0f
#define VOLTAGE_PRECARIOUS_LOW_MIN 110.0f
#define VOLTAGE_PRECARIOUS_LOW_MAX 118.0f
#define VOLTAGE_PRECARIOUS_HIGH_MIN 133.0f
#define VOLTAGE_PRECARIOUS_HIGH_MAX 138.0f
#define VOLTAGE_CRITICAL_LOW_MAX 110.0f
#define VOLTAGE_CRITICAL_HIGH_MIN 138.0f

// Voltage divider scaling: V_rms = (ADC_value / 4095) * 3.3 * (R1+R2)/R2 * (1/sqrt(2))
// Assuming ADC 12-bit, 3.3V ref, R1=100k, R2=1k, peak to RMS factor
#define ADC_TO_VOLTAGE_SCALE (3.3f / 4095.0f * 101.0f / 0.7071f)  // Approximate

// Data structures
typedef enum {
    VOLTAGE_ADEQUATE,
    VOLTAGE_PRECARIOUS,
    VOLTAGE_CRITICAL
} VoltageClass;

typedef struct {
    float min_voltage;
    float max_voltage;
    float sum_voltage;
    uint32_t count;
    VoltageClass current_class;
} VoltageLog;

extern VoltageLog voltage_log;

#endif // GRIDLOGGER_H