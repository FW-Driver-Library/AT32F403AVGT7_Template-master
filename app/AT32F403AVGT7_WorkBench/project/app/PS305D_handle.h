#ifndef __BE02_HANDLE_H
#define __BE02_HANDLE_H

#include <stdbool.h>
#include <string.h>
#include "at32f403a_407_wk_config.h"

typedef enum
{
	NO_OCP_MODE = 0,
	ONCE_OCP_MODE,
	CONT_OCP_MODE,
} ocp_mode_e;

typedef enum
{
	NO_OUTPUT = 0,
	OUTPUT,
} work_mode_e;


typedef struct
{
	uint16_t dac_voltage_data;
	uint16_t last_dac_voltage_data;
	
	uint16_t dac_current_data;
	uint16_t last_dac_current_data;
	
	uint16_t adc_voltage_data;
	uint16_t last_adc_voltage_data;
	
	uint16_t adc_current_data;
	uint16_t last_adc_current_data;
	
	uint16_t usb_voltage_data;
	uint16_t last_usb_voltage_data;
	
	uint16_t usb_current_data;
	uint16_t last_usb_current_data;
	
	uint16_t typec_voltage_data;
	uint16_t last_typec_voltage_data;
	
	uint16_t typec_current_data;
	uint16_t last_typec_current_data;
	
	uint16_t set_voltage_data;
	uint16_t last_set_voltage_data;
	
	uint16_t set_current_data;
	uint16_t last_set_current_data;
	
	uint16_t ch1_set_voltage_data;
	uint16_t last_ch1_set_voltage_data;
	
	uint16_t ch1_set_current_data;
	uint16_t last_ch1_set_current_data;
	
	uint16_t ch2_set_voltage_data;
	uint16_t last_ch2_set_voltage_data;
	
	uint16_t ch2_set_current_data;
	uint16_t last_ch2_set_current_data;
	
	uint16_t ch3_set_voltage_data;
	uint16_t last_ch3_set_voltage_data;
	
	uint16_t ch3_set_current_data;
	uint16_t last_ch3_set_current_data;
	
	uint16_t ch4_set_voltage_data;
	uint16_t last_ch4_set_voltage_data;
	
	uint16_t ch4_set_current_data;
	uint16_t last_ch4_set_current_data;
	
	
	
	
} System_parameters_t;

typedef struct
{
	bool voltage_limit_flag;
	bool current_limit_flag;
	bool speak_gate;
	bool lock_gate;
	
} General_parameters_t;


typedef struct
{
	System_parameters_t system_parameters;
	General_parameters_t General_parameters;
	
	ocp_mode_e ocp_mode;
	ocp_mode_e last_ocp_mode;
	
	work_mode_e work_mode;
	work_mode_e last_work_mode;

} PS305D_t;

extern PS305D_t ps305d;

void PS305D_init(PS305D_t *fwps305d);

#endif
