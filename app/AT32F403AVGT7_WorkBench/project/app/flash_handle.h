#ifndef __OUTPUT_H
#define __OUTPUT_H
#include "flash.h"
#define FLASH_TASK_TIME            5
#define DATA_SIZE                  2
#define FLASH_MENBER               19



/* a area data address */
/* handle data */
#define A_LAST_S1_SET_TEMP_ADDRESS           	           (0x08000000 + 1024 * 254)
#define A_LAST_S1_CAL_210_TEMP_ADDRESS                     A_LAST_S1_SET_TEMP_ADDRESS + DATA_SIZE  
#define A_LAST_S1_CAL_245_TEMP_ADDRESS                     A_LAST_S1_CAL_210_TEMP_ADDRESS + DATA_SIZE  
#define A_LAST_S1_CH1_SET_TEMP_ADDRESS                     A_LAST_S1_CAL_245_TEMP_ADDRESS + DATA_SIZE
#define A_LAST_S1_CH2_SET_TEMP_ADDRESS                     A_LAST_S1_CH1_SET_TEMP_ADDRESS + DATA_SIZE
#define A_LAST_S1_CH3_SET_TEMP_ADDRESS                     A_LAST_S1_CH2_SET_TEMP_ADDRESS + DATA_SIZE
#define A_LAST_S1_SLEEP_TIME_ADDRESS                       A_LAST_S1_CH3_SET_TEMP_ADDRESS + DATA_SIZE

#define A_LAST_S2_SET_TEMP_ADDRESS                         A_LAST_S1_SLEEP_TIME_ADDRESS + DATA_SIZE  
#define A_LAST_S2_CAL_210_TEMP_ADDRESS                     A_LAST_S2_SET_TEMP_ADDRESS + DATA_SIZE  
#define A_LAST_S2_CAL_245_TEMP_ADDRESS                     A_LAST_S2_CAL_210_TEMP_ADDRESS + DATA_SIZE   
#define A_LAST_S2_CH1_SET_TEMP_ADDRESS                     A_LAST_S2_CAL_245_TEMP_ADDRESS + DATA_SIZE 
#define A_LAST_S2_CH2_SET_TEMP_ADDRESS                     A_LAST_S2_CH1_SET_TEMP_ADDRESS + DATA_SIZE
#define A_LAST_S2_CH3_SET_TEMP_ADDRESS                     A_LAST_S2_CH2_SET_TEMP_ADDRESS + DATA_SIZE
#define A_LAST_S2_SLEEP_TIME_ADDRESS                       A_LAST_S2_CH3_SET_TEMP_ADDRESS + DATA_SIZE
/* function data */
#define A_LAST_TEMP_UNIT_ADDRESS                           A_LAST_S2_SLEEP_TIME_ADDRESS + DATA_SIZE
#define A_LAST_BEEP_ADDRESS                                A_LAST_TEMP_UNIT_ADDRESS + DATA_SIZE
#define A_LAST_LOCK_ADDRESS                                A_LAST_BEEP_ADDRESS + DATA_SIZE
/* other data */
#define A_LAST_SHOW_MODE_ADDRESS                           A_LAST_LOCK_ADDRESS + DATA_SIZE
#define A_FLASH_VERSION_ADDRESS                            A_LAST_SHOW_MODE_ADDRESS + DATA_SIZE                         

/* b area data address */
/* handle data */
#define B_LAST_S1_SET_TEMP_ADDRESS           	           (0x08000000 + 1024 * 255)
#define B_LAST_S1_CAL_210_TEMP_ADDRESS                         B_LAST_S1_SET_TEMP_ADDRESS + DATA_SIZE  
#define B_LAST_S1_CAL_245_TEMP_ADDRESS                         B_LAST_S1_CAL_210_TEMP_ADDRESS + DATA_SIZE  
#define B_LAST_S1_CH1_SET_TEMP_ADDRESS                     B_LAST_S1_CAL_245_TEMP_ADDRESS + DATA_SIZE
#define B_LAST_S1_CH2_SET_TEMP_ADDRESS                     B_LAST_S1_CH1_SET_TEMP_ADDRESS + DATA_SIZE
#define B_LAST_S1_CH3_SET_TEMP_ADDRESS                     B_LAST_S1_CH2_SET_TEMP_ADDRESS + DATA_SIZE
#define B_LAST_S1_SLEEP_TIME_ADDRESS                       B_LAST_S1_CH3_SET_TEMP_ADDRESS + DATA_SIZE
		                                                  
#define B_LAST_S2_SET_TEMP_ADDRESS                         B_LAST_S1_SLEEP_TIME_ADDRESS + DATA_SIZE  
#define B_LAST_S2_CAL_210_TEMP_ADDRESS                         B_LAST_S2_SET_TEMP_ADDRESS + DATA_SIZE  
#define B_LAST_S2_CAL_245_TEMP_ADDRESS                         B_LAST_S2_CAL_210_TEMP_ADDRESS + DATA_SIZE  
#define B_LAST_S2_CH1_SET_TEMP_ADDRESS                     B_LAST_S2_CAL_245_TEMP_ADDRESS + DATA_SIZE 
#define B_LAST_S2_CH2_SET_TEMP_ADDRESS                     B_LAST_S2_CH1_SET_TEMP_ADDRESS + DATA_SIZE
#define B_LAST_S2_CH3_SET_TEMP_ADDRESS                     B_LAST_S2_CH2_SET_TEMP_ADDRESS + DATA_SIZE
#define B_LAST_S2_SLEEP_TIME_ADDRESS                       B_LAST_S2_CH3_SET_TEMP_ADDRESS + DATA_SIZE
/* function data */                                      
#define B_LAST_TEMP_UNIT_ADDRESS                           B_LAST_S2_SLEEP_TIME_ADDRESS + DATA_SIZE
#define B_LAST_BEEP_ADDRESS                                B_LAST_TEMP_UNIT_ADDRESS + DATA_SIZE
#define B_LAST_LOCK_ADDRESS                                B_LAST_BEEP_ADDRESS + DATA_SIZE
/* other data */                                           
#define B_LAST_SHOW_MODE_ADDRESS                           B_LAST_LOCK_ADDRESS + DATA_SIZE
#define B_FLASH_VERSION_ADDRESS                            B_LAST_SHOW_MODE_ADDRESS + DATA_SIZE  

typedef enum
{
    FLASH_START = 0,
    FLASH_HANDLE_DATA,
    FLASH_GENERAL_DATA,
    FLASH_FINSH,
} flash_state_t;


typedef struct
{
    flash_state_t state;
} flash_handle_t;

void flash_handle(void);

#endif
