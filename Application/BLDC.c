#include <stddef.h>
#include "BLDC.h"

static bool bldc_is_config_valid(const BLDC_CommutationConfig *config)
{
	return (config != NULL) && (config->table != NULL) && (config->apply_phase != NULL) &&
		   (config->step_count > 0U);
}

static bool bldc_handle_is_ready(const BLDC_CommutationHandle *handle)
{
	return (handle != NULL) && bldc_is_config_valid(&handle->config);
}

bool BLDC_Commutation_Init(BLDC_CommutationHandle *handle,
						   const BLDC_CommutationConfig *config)
{
	if ((handle == NULL) || !bldc_is_config_valid(config))
	{
		return false;
	}

	handle->config = *config;
	handle->current_step = 0U;
	handle->direction = MOTOR_DIRECTION_CW;

	Motor.direction = handle->direction;
	Motor.state = MOTOR_STATE_RUN;

	return true;
}

void BLDC_Commutation_SetDirection(BLDC_CommutationHandle *handle, MotorDirection direction)
{
	if (!bldc_handle_is_ready(handle))
	{
		return;
	}

	handle->direction = direction;
	Motor.direction = direction;
}

void BLDC_Commutation_Step(BLDC_CommutationHandle *handle)
{
	if (!bldc_handle_is_ready(handle))
	{
		return;
	}

	const uint32_t step_count = handle->config.step_count;
	if (step_count == 0U)
	{
		return;
	}

    if (handle->direction == MOTOR_DIRECTION_CW)
	{
		handle->current_step = (handle->current_step + 1U) % step_count;
	}
	else
	{
		handle->current_step = (handle->current_step + step_count - 1U) % step_count;
	}
}

void BLDC_Commutation_Apply(const BLDC_CommutationHandle *handle)
{
	if (!bldc_handle_is_ready(handle))
	{
		return;
	}

    const uint32_t index = handle->current_step % handle->config.step_count;
    const uint8_t *phase = handle->config.table[index];

	handle->config.apply_phase(phase[0], phase[1], phase[2]);
}

void BLDC_Commutation_Reset(BLDC_CommutationHandle *handle, uint32_t step)
{
	if (!bldc_handle_is_ready(handle))
	{
		return;
	}

	handle->current_step = step % handle->config.step_count;
}

uint32_t BLDC_Commutation_GetStep(const BLDC_CommutationHandle *handle)
{
	if (!bldc_handle_is_ready(handle))
	{
		return 0U;
	}

	return handle->current_step;
}

