#ifndef __BLDC_H
#define __BLDC_H

#include <stdbool.h>
#include "Global.h"

typedef struct
{
	const uint8_t (*table)[3];                                 // 六步换向表指针
	uint32_t step_count;                                       // 共有几步
	void (*apply_phase)(uint16_t a, uint16_t b, uint16_t c);   // 输出执行回调
} BLDC_CommutationConfig;

typedef struct
{
	BLDC_CommutationConfig config;
	uint32_t current_step;
	MotorDirection direction;
} BLDC_CommutationHandle;

bool BLDC_Commutation_Init(BLDC_CommutationHandle *handle,
						   const BLDC_CommutationConfig *config);
void BLDC_Commutation_SetDirection(BLDC_CommutationHandle *handle, MotorDirection direction);
void BLDC_Commutation_Step(BLDC_CommutationHandle *handle);
void BLDC_Commutation_Apply(const BLDC_CommutationHandle *handle);
void BLDC_Commutation_Reset(BLDC_CommutationHandle *handle, uint32_t step);
uint32_t BLDC_Commutation_GetStep(const BLDC_CommutationHandle *handle);

#endif /* __BLDC_H */