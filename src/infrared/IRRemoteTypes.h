#ifndef IR_REMOTE_TYPES_H
#define IR_REMOTE_TYPES_H

#include <IRProtocol.h>

#ifndef MICROS_PER_TICK
#define MICROS_PER_TICK 50
#endif

#ifndef RECORD_GAP_MICROS
#define RECORD_GAP_MICROS 8000
#endif

#define RECORD_GAP_TICKS (RECORD_GAP_MICROS / MICROS_PER_TICK)

#ifndef MARK_EXCESS_MICROS
#define MARK_EXCESS_MICROS 20
#endif

#if defined(ESP32) || defined(ARDUINO_ARCH_RP2040) || defined(PARTICLE) || defined(ARDUINO_ARCH_MBED)
#ifndef SEND_PWM_BY_TIMER
#define SEND_PWM_BY_TIMER
#endif
#endif

#include <IRremoteInt.h>

#endif
