#ifndef __GLOBAL_H
#define __GLOBAL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern volatile uint64_t Systick_ms;
extern volatile uint64_t Hall_Count;
extern volatile float Hall_Speed;

extern const uint8_t BLDC_Table[6][3];

typedef enum {
    MOTOR_STATE_STOP = 0,
    MOTOR_STATE_RUN,
    MOTOR_STATE_ERROR,
    MOTOR_STATE_STALL,
} MotorState;

typedef enum {
    MOTOR_DIRECTION_CW = 0,
    MOTOR_DIRECTION_CCW,
} MotorDirection;

typedef enum {
    MOTOR_ALGORITHM_BLDC = 0,
    MOTOR_ALGORITHM_FOC,
} MotorControlAlgorithm;

typedef enum {
    MOTOR_CONTROL_LOOP_OPEN = 0,
    MOTOR_CONTROL_LOOP_CLOSED,
} MotorControlLoop;

typedef enum {
    MOTOR_SENSORLESS_COMPENSATION = 0,
    MOTOR_SENSORLESS_ADC_BEMF,
    MOTOR_SENSOR_HALL,
    MOTOR_SENSOR_INCREMENTAL_ENCODER,
    MOTOR_SENSOR_ABSOLUTE_ENCODER,
} MotorSensorType;

typedef enum {
    MOTOR_OBSERVER_RK4 = 0,
    MOTOR_OBSERVER_SLIDING_MODE,
    MOTOR_OBSERVER_HIGH_FREQ_INJECTION,
} MotorObserverModel;

typedef struct{
    uint16_t phase_a;
    uint16_t phase_b;
    uint16_t phase_c;
}MotorDuty;

typedef struct {
    MotorState state;
    MotorDirection direction;
    MotorControlAlgorithm algorithm;
    MotorControlLoop loop_mode;
    MotorSensorType sensor_type;
    MotorObserverModel observer_model;
    MotorDuty duty_cycle;
    float speed_rps;
    float position_deg;
    float target_speed_rps;
    float target_position_deg;
} MotorTelemetry;

extern MotorTelemetry Motor;

void ApplyPhase(uint16_t a, uint16_t b, uint16_t c);

#ifdef __cplusplus
}
#endif

#endif /* __GLOBAL_H */
