#include "Global.h"
#include "lks32mc08x_MCPWM.h"

const uint8_t BLDC_Table[6][3] = {
    {1u, 0u, 0u},
    {1u, 1u, 0u},
    {0u, 1u, 0u},
    {0u, 1u, 1u},
    {0u, 0u, 1u},
    {1u, 0u, 1u},
};

MotorTelemetry Motor = {
    .state = MOTOR_STATE_STOP,
    .direction = MOTOR_DIRECTION_CW,
    .algorithm = MOTOR_ALGORITHM_BLDC,
    .loop_mode = MOTOR_CONTROL_LOOP_OPEN,
    .sensor_type = MOTOR_SENSOR_HALL,
    .observer_model = MOTOR_OBSERVER_RK4,
    .duty_cycle = {200u, 200u, 200u},
    .speed_rps = 0.0f,
    .position_deg = 0.0f,
    .target_speed_rps = 0.0f,
    .target_position_deg = 0.0f,
};

void ApplyPhase(uint16_t a, uint16_t b, uint16_t c)
{
    const uint16_t pulse_a = a ?  Motor.duty_cycle.phase_a : 0u;
    const uint16_t pulse_b = b ?  Motor.duty_cycle.phase_b : 0u;
    const uint16_t pulse_c = c ?  Motor.duty_cycle.phase_c : 0u;

    MCPWM_TH00 = -(int16_t)pulse_a;
    MCPWM_TH01 =  (int16_t)pulse_a;
    MCPWM_TH10 = -(int16_t)pulse_b;
    MCPWM_TH11 =  (int16_t)pulse_b;
    MCPWM_TH20 = -(int16_t)pulse_c;
    MCPWM_TH21 =  (int16_t)pulse_c;
}