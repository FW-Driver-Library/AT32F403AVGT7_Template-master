#include <stdbool.h>
#include "flash_handle.h"
#include "BE02_HANDLE.h"
static void get_data_from_b(void);
static void get_data_from_a(void);
static void get_reset_data(void);
static uint16_t data_check_len(uint32_t address, uint8_t len);
static uint16_t data_check(uint32_t address);
static void check_data_all(void);

void flash_handle(void)
{
#if 1
    static flash_handle_t sflash;
    static bool first_start_flag = FALSE;
    /* last handle data */
    static float last_s1_set_temp = 0;
    static int8_t last_s1_cal_210_temp = 0;
	static int8_t last_s1_cal_245_temp = 0;
    static float last_s1_ch1_set_temp = 0;
    static float last_s1_ch2_set_temp = 0;
    static float last_s1_ch3_set_temp = 0;
    static float last_s1_sleep_time = 0;
    static float last_s2_set_temp = 0;
    static int8_t last_s2_cal_210_temp = 0;
	static int8_t last_s2_cal_245_temp = 0;
    static float last_s2_ch1_set_temp = 0;
    static float last_s2_ch2_set_temp = 0;
    static float last_s2_ch3_set_temp = 0;
    static float last_s2_sleep_time = 0;
    /* last function data */
    static unit_e last_unit = CELSIUS;
    static beep_e last_beep = BEEP_ON;
    static lock_e last_lock = LOCK;
    /* last other data */
    static work_mode_e last_show_mode = WORK_NORMAL;
    static uint16_t flash_version = 0;
    static uint8_t flash_count = 0;
    static uint16_t a_ver;
    static uint16_t b_ver;

    switch (sflash.state)
    {
    case FLASH_START:
        if (FALSE == first_start_flag)
        {
			#if 1
            /* check area b and area b data  */
            if (data_check_len(A_LAST_S1_SET_TEMP_ADDRESS, FLASH_MENBER) != 0xFFFF
                    && data_check_len(B_LAST_S1_SET_TEMP_ADDRESS, FLASH_MENBER) != 0xFFFF)
            {
                /* compare a and b */
                a_ver = flash_read_halfword(A_FLASH_VERSION_ADDRESS);
                b_ver = flash_read_halfword(B_FLASH_VERSION_ADDRESS);

                /* get data */
                if (a_ver > b_ver)
                {
                    get_data_from_a();
                }
                else
                {
                    get_data_from_b();
                }
            }
            /* check area a data  */
            else if (data_check_len(A_LAST_S1_SET_TEMP_ADDRESS, FLASH_MENBER) != 0xFFFF)
            {
                get_data_from_a();
            }
            /* check area b data  */
            else if (data_check_len(B_LAST_S1_SET_TEMP_ADDRESS, FLASH_MENBER) != 0xFFFF)
            {
                get_data_from_b();
            }
            else
            {
                get_reset_data();
            }

            check_data_all();
			
			last_s1_set_temp     = ssi02.S1.set_temp;      
            last_s1_cal_210_temp   = ssi02.S1.cal_210_temp;      
			last_s1_cal_245_temp  = ssi02.S1.cal_245_temp;      
            last_s1_ch1_set_temp = ssi02.S1.ch1_set_temp;  
            last_s1_ch2_set_temp = ssi02.S1.ch2_set_temp;  
            last_s1_ch3_set_temp = ssi02.S1.ch3_set_temp;  
            last_s1_sleep_time   = ssi02.S1.set_sleep_time;    
            last_s2_set_temp     = ssi02.S2.set_temp;      
            last_s2_cal_210_temp     = ssi02.S2.cal_210_temp;      
			last_s2_cal_245_temp     = ssi02.S2.cal_245_temp;        
            last_s2_ch1_set_temp = ssi02.S2.ch1_set_temp;  
            last_s2_ch2_set_temp = ssi02.S2.ch2_set_temp;  
            last_s2_ch3_set_temp = ssi02.S2.ch3_set_temp;  
            last_s2_sleep_time   = ssi02.S2.set_sleep_time;    
            last_unit            = ssi02.fuction.temp_unit;
            last_beep            = ssi02.fuction.beep;     
            last_lock            = ssi02.fuction.temp_lock;
            last_show_mode       = ssi02.work_mode;
			
#endif
            
            first_start_flag  = TRUE;
            /* system run */
        }
        else
        {
            sflash.state = FLASH_HANDLE_DATA;
            break;
        }

        break;

    case FLASH_HANDLE_DATA:
        if ( 
            last_s1_set_temp     != ssi02.S1.set_temp       || \
            last_s1_cal_210_temp     != ssi02.S1.cal_210_temp       || \
		    last_s1_cal_245_temp     != ssi02.S1.cal_245_temp       || \
            last_s1_ch1_set_temp != ssi02.S1.ch1_set_temp   || \
            last_s1_ch2_set_temp != ssi02.S1.ch2_set_temp   || \
            last_s1_ch3_set_temp != ssi02.S1.ch3_set_temp   || \
            last_s1_sleep_time   != ssi02.S1.set_sleep_time || \
            last_s2_cal_210_temp     != ssi02.S2.cal_210_temp       || \
		    last_s2_cal_245_temp     != ssi02.S2.cal_245_temp       || \
            last_s2_ch1_set_temp != ssi02.S2.ch1_set_temp   || \
            last_s2_ch2_set_temp != ssi02.S2.ch2_set_temp   || \
            last_s2_ch3_set_temp != ssi02.S2.ch3_set_temp   || \
            last_s2_sleep_time   != ssi02.S2.set_sleep_time || \
            last_unit            != ssi02.fuction.temp_unit || \
            last_beep            != ssi02.fuction.beep      || \
            last_lock            != ssi02.fuction.temp_lock || \
            last_show_mode       != ssi02.work_mode
        )
        {
            flash_unlock();

            if (flash_count % 2 != FALSE)
            {
				flash_sector_erase(A_LAST_S1_SET_TEMP_ADDRESS);
			
				flash_halfword_program(A_LAST_S1_SET_TEMP_ADDRESS,ssi02.S1.set_temp);
				flash_halfword_program(A_LAST_S1_CAL_210_TEMP_ADDRESS,ssi02.S1.cal_210_temp);
				flash_halfword_program(A_LAST_S1_CAL_245_TEMP_ADDRESS,ssi02.S1.cal_245_temp);
				flash_halfword_program(A_LAST_S1_CH1_SET_TEMP_ADDRESS,ssi02.S1.ch1_set_temp);
				flash_halfword_program(A_LAST_S1_CH2_SET_TEMP_ADDRESS,ssi02.S1.ch2_set_temp);
				flash_halfword_program(A_LAST_S1_CH3_SET_TEMP_ADDRESS,ssi02.S1.ch3_set_temp);
				flash_halfword_program(A_LAST_S1_SLEEP_TIME_ADDRESS,ssi02.S1.set_sleep_time * 10);
				
				flash_halfword_program(A_LAST_S2_SET_TEMP_ADDRESS,ssi02.S2.set_temp);
				flash_halfword_program(A_LAST_S2_CAL_210_TEMP_ADDRESS,ssi02.S2.cal_210_temp);
			    flash_halfword_program(A_LAST_S2_CAL_245_TEMP_ADDRESS,ssi02.S2.cal_245_temp);
				flash_halfword_program(A_LAST_S2_CH1_SET_TEMP_ADDRESS,ssi02.S2.ch1_set_temp);
				flash_halfword_program(A_LAST_S2_CH2_SET_TEMP_ADDRESS,ssi02.S2.ch2_set_temp);
				flash_halfword_program(A_LAST_S2_CH3_SET_TEMP_ADDRESS,ssi02.S2.ch3_set_temp);
				flash_halfword_program(A_LAST_S2_SLEEP_TIME_ADDRESS,ssi02.S2.set_sleep_time * 10);

            }
            else
            {
				flash_sector_erase(B_LAST_S1_SET_TEMP_ADDRESS);

				flash_halfword_program(B_LAST_S1_SET_TEMP_ADDRESS,ssi02.S1.set_temp);
				flash_halfword_program(B_LAST_S1_CAL_210_TEMP_ADDRESS,ssi02.S1.cal_210_temp);
				flash_halfword_program(B_LAST_S1_CAL_245_TEMP_ADDRESS,ssi02.S1.cal_245_temp);
				flash_halfword_program(B_LAST_S1_CH1_SET_TEMP_ADDRESS,ssi02.S1.ch1_set_temp);
				flash_halfword_program(B_LAST_S1_CH2_SET_TEMP_ADDRESS,ssi02.S1.ch2_set_temp);
				flash_halfword_program(B_LAST_S1_CH3_SET_TEMP_ADDRESS,ssi02.S1.ch3_set_temp);
				flash_halfword_program(B_LAST_S1_SLEEP_TIME_ADDRESS,ssi02.S1.set_sleep_time * 10);
				
				flash_halfword_program(B_LAST_S2_SET_TEMP_ADDRESS,ssi02.S2.set_temp);
				flash_halfword_program(B_LAST_S2_CAL_210_TEMP_ADDRESS,ssi02.S2.cal_210_temp);
				flash_halfword_program(B_LAST_S2_CAL_245_TEMP_ADDRESS,ssi02.S2.cal_245_temp);
				flash_halfword_program(B_LAST_S2_CH1_SET_TEMP_ADDRESS,ssi02.S2.ch1_set_temp);
				flash_halfword_program(B_LAST_S2_CH2_SET_TEMP_ADDRESS,ssi02.S2.ch2_set_temp);
				flash_halfword_program(B_LAST_S2_CH3_SET_TEMP_ADDRESS,ssi02.S2.ch3_set_temp);
				flash_halfword_program(B_LAST_S2_SLEEP_TIME_ADDRESS,ssi02.S2.set_sleep_time * 10);
            }

			last_s1_set_temp     = ssi02.S1.set_temp;      
            last_s1_cal_210_temp     = ssi02.S1.cal_210_temp; 
            last_s1_cal_245_temp     = ssi02.S1.cal_245_temp;      
            last_s1_ch1_set_temp = ssi02.S1.ch1_set_temp;  
            last_s1_ch2_set_temp = ssi02.S1.ch2_set_temp;  
            last_s1_ch3_set_temp = ssi02.S1.ch3_set_temp;  
            last_s1_sleep_time   = ssi02.S1.set_sleep_time;    
            last_s2_set_temp     = ssi02.S2.set_temp;      
            last_s2_cal_210_temp     = ssi02.S2.cal_210_temp;
            last_s2_cal_245_temp     = ssi02.S2.cal_245_temp;      
            last_s2_ch1_set_temp = ssi02.S2.ch1_set_temp;  
            last_s2_ch2_set_temp = ssi02.S2.ch2_set_temp;  
            last_s2_ch3_set_temp = ssi02.S2.ch3_set_temp;  
            last_s2_sleep_time   = ssi02.S2.set_sleep_time;  
			
            sflash.state ++;
            break;
        }

        break;

    case FLASH_GENERAL_DATA:
        if (flash_count % 2 != FALSE)
        {
			flash_halfword_program(A_LAST_TEMP_UNIT_ADDRESS,ssi02.fuction.temp_unit);
			flash_halfword_program(A_LAST_BEEP_ADDRESS,ssi02.fuction.beep);
			flash_halfword_program(A_LAST_LOCK_ADDRESS,ssi02.fuction.temp_lock);
			flash_halfword_program(A_LAST_SHOW_MODE_ADDRESS,ssi02.work_mode);
        }
        else
        {
			flash_halfword_program(B_LAST_TEMP_UNIT_ADDRESS,ssi02.fuction.temp_unit);
			flash_halfword_program(B_LAST_BEEP_ADDRESS,ssi02.fuction.beep);
			flash_halfword_program(B_LAST_LOCK_ADDRESS,ssi02.fuction.temp_lock);
			flash_halfword_program(B_LAST_SHOW_MODE_ADDRESS,ssi02.work_mode);
        }

		    last_unit            = ssi02.fuction.temp_unit;
            last_beep            = ssi02.fuction.beep;     
            last_lock            = ssi02.fuction.temp_lock;
            last_show_mode       = ssi02.work_mode;
        sflash.state++;
        break;

    case FLASH_FINSH:

        /* flash version */
        if (flash_count % 2 != FALSE)
        {
            flash_halfword_program(A_FLASH_VERSION_ADDRESS, flash_version);
        }
        else
        {
            flash_halfword_program(B_FLASH_VERSION_ADDRESS, flash_version);
        }

        flash_version++;
        flash_count++;
        flash_lock();
        sflash.state = FLASH_HANDLE_DATA;
        break;
    }

#endif
}

static void get_data_from_a(void)
{
    /* get handle data */
    ssi02.S1.set_temp        = flash_read_halfword(A_LAST_S1_SET_TEMP_ADDRESS);
    ssi02.S1.cal_210_temp        = flash_read_halfword(A_LAST_S1_CAL_210_TEMP_ADDRESS);
	ssi02.S1.cal_245_temp        = flash_read_halfword(A_LAST_S1_CAL_245_TEMP_ADDRESS);
    ssi02.S1.ch1_set_temp    = flash_read_halfword(A_LAST_S1_CH1_SET_TEMP_ADDRESS);
    ssi02.S1.ch2_set_temp    = flash_read_halfword(A_LAST_S1_CH2_SET_TEMP_ADDRESS);
    ssi02.S1.ch3_set_temp    = flash_read_halfword(A_LAST_S1_CH3_SET_TEMP_ADDRESS);
    ssi02.S1.set_sleep_time  = flash_read_halfword(A_LAST_S1_SLEEP_TIME_ADDRESS);
	ssi02.S1.set_sleep_time  = ssi02.S1.set_sleep_time / 10;
    ssi02.S2.set_temp        = flash_read_halfword(A_LAST_S2_SET_TEMP_ADDRESS);
    ssi02.S2.cal_210_temp        = flash_read_halfword(A_LAST_S2_CAL_210_TEMP_ADDRESS);
	ssi02.S2.cal_245_temp        = flash_read_halfword(A_LAST_S2_CAL_245_TEMP_ADDRESS);
    ssi02.S2.ch1_set_temp    = flash_read_halfword(A_LAST_S2_CH1_SET_TEMP_ADDRESS);
    ssi02.S2.ch2_set_temp    = flash_read_halfword(A_LAST_S2_CH2_SET_TEMP_ADDRESS);
    ssi02.S2.ch3_set_temp    = flash_read_halfword(A_LAST_S2_CH3_SET_TEMP_ADDRESS);
    ssi02.S2.set_sleep_time  = flash_read_halfword(A_LAST_S2_SLEEP_TIME_ADDRESS);
	ssi02.S2.set_sleep_time  = ssi02.S2.set_sleep_time / 10;
    /* get function data */
    ssi02.fuction.temp_unit = flash_read_halfword(A_LAST_TEMP_UNIT_ADDRESS);
    ssi02.fuction.beep      = flash_read_halfword(A_LAST_BEEP_ADDRESS);
    ssi02.fuction.temp_lock = flash_read_halfword(A_LAST_LOCK_ADDRESS);
    /* get other data */
    ssi02.work_mode         = flash_read_halfword(A_LAST_SHOW_MODE_ADDRESS);
}


static void get_data_from_b(void)
{
    /* get handle data */
    ssi02.S1.set_temp        = flash_read_halfword(B_LAST_S1_SET_TEMP_ADDRESS);
    ssi02.S1.cal_210_temp        = flash_read_halfword(B_LAST_S1_CAL_210_TEMP_ADDRESS);
	ssi02.S1.cal_245_temp        = flash_read_halfword(B_LAST_S1_CAL_245_TEMP_ADDRESS);
    ssi02.S1.ch1_set_temp    = flash_read_halfword(B_LAST_S1_CH1_SET_TEMP_ADDRESS);
    ssi02.S1.ch2_set_temp    = flash_read_halfword(B_LAST_S1_CH2_SET_TEMP_ADDRESS);
    ssi02.S1.ch3_set_temp    = flash_read_halfword(B_LAST_S1_CH3_SET_TEMP_ADDRESS);
    ssi02.S1.set_sleep_time  = flash_read_halfword(B_LAST_S1_SLEEP_TIME_ADDRESS);
	ssi02.S1.set_sleep_time  = ssi02.S1.set_sleep_time / 10;
    ssi02.S2.set_temp        = flash_read_halfword(B_LAST_S2_SET_TEMP_ADDRESS);
    ssi02.S2.cal_210_temp        = flash_read_halfword(B_LAST_S2_CAL_210_TEMP_ADDRESS);
	ssi02.S2.cal_245_temp        = flash_read_halfword(B_LAST_S2_CAL_245_TEMP_ADDRESS);
    ssi02.S2.ch1_set_temp    = flash_read_halfword(B_LAST_S2_CH1_SET_TEMP_ADDRESS);
    ssi02.S2.ch2_set_temp    = flash_read_halfword(B_LAST_S2_CH2_SET_TEMP_ADDRESS);
    ssi02.S2.ch3_set_temp    = flash_read_halfword(B_LAST_S2_CH3_SET_TEMP_ADDRESS);
    ssi02.S2.set_sleep_time   = flash_read_halfword(B_LAST_S2_SLEEP_TIME_ADDRESS);
	ssi02.S2.set_sleep_time  = ssi02.S2.set_sleep_time / 10;
    /* get function data */
    ssi02.fuction.temp_unit = flash_read_halfword(B_LAST_TEMP_UNIT_ADDRESS);
    ssi02.fuction.beep      = flash_read_halfword(B_LAST_BEEP_ADDRESS);
    ssi02.fuction.temp_lock = flash_read_halfword(B_LAST_LOCK_ADDRESS);
    /* get other data */
    ssi02.work_mode         = flash_read_halfword(B_LAST_SHOW_MODE_ADDRESS);
}


static void get_reset_data(void)
{
    /* get handle data */
    ssi02.S1.set_temp        = 340;
    ssi02.S1.cal_210_temp        = 0;
	ssi02.S1.cal_245_temp        = 0;
    ssi02.S1.ch1_set_temp    = 280;
    ssi02.S1.ch2_set_temp    = 320;
    ssi02.S1.ch3_set_temp    = 360;
    ssi02.S1.set_sleep_time  = 0;
    ssi02.S2.set_temp        = 340;
    ssi02.S2.cal_210_temp        = 0;
	ssi02.S2.cal_245_temp        = 0;
    ssi02.S2.ch1_set_temp    = 280;
    ssi02.S2.ch2_set_temp    = 320;
    ssi02.S2.ch3_set_temp    = 360;
    ssi02.S2.set_sleep_time  = 0;
    /* get function data */
    ssi02.fuction.temp_unit = CELSIUS;
    ssi02.fuction.beep      = BEEP_ON;
    ssi02.fuction.temp_lock = LOCK;
    /* get other data */
    ssi02.work_mode         = WORK_NORMAL;
}


static uint16_t data_check(uint32_t address)
{
    static uint16_t data;
    data = flash_read_halfword(address);

    if (data == 0xffff)
    {
        return FALSE;
    }
    else
    {
        return data;
    }
}


static uint16_t data_check_len(uint32_t address, uint8_t len)
{
    volatile uint16_t data;
    uint8_t i;

    for (i = 0; i < len; i += DATA_SIZE)
    {
        data = flash_read_halfword(address + i);

        if (data == 0xFFFF)
        {
            break;
        }
    }

    return data;
}

static void check_data_all(void)
{
    /* check s1 handle data */
    if (ssi02.S1.set_temp > MAX_SET_TEMP || ssi02.S1.set_temp < MIN_SET_TEMP)
    {
        ssi02.S1.set_temp = 340;
    }

    if (ssi02.S1.cal_210_temp > MAX_CAL_TEMP || ssi02.S1.cal_210_temp < MIN_CAL_TEMP)
    {
        ssi02.S1.cal_210_temp = 0;
    }
	
	    if (ssi02.S1.cal_245_temp > MAX_CAL_TEMP || ssi02.S1.cal_245_temp < MIN_CAL_TEMP)
    {
        ssi02.S1.cal_245_temp = 0;
    }

    if (ssi02.S1.ch1_set_temp > MAX_SET_TEMP || ssi02.S1.ch1_set_temp < MIN_SET_TEMP)
    {
        ssi02.S1.ch1_set_temp = 280;
    }

    if (ssi02.S1.ch2_set_temp > MAX_SET_TEMP || ssi02.S1.ch2_set_temp < MIN_SET_TEMP)
    {
        ssi02.S1.ch2_set_temp = 320;
    }

    if (ssi02.S1.ch3_set_temp > MAX_SET_TEMP || ssi02.S1.ch3_set_temp < MIN_SET_TEMP)
    {
        ssi02.S1.ch3_set_temp = 360;
    }

    if (ssi02.S1.set_sleep_time > MAX_SLEEP_TIME || ssi02.S1.set_sleep_time < MIN_SLEEP_TIME)
    {
        ssi02.S1.set_sleep_time = 0;
    }

    /* check s2 handle data */
    if (ssi02.S2.set_temp > MAX_SET_TEMP || ssi02.S2.set_temp < MIN_SET_TEMP)
    {
        ssi02.S2.set_temp = 340;
    }

    if (ssi02.S2.cal_210_temp > MAX_CAL_TEMP || ssi02.S2.cal_210_temp < MIN_CAL_TEMP)
    {
        ssi02.S2.cal_210_temp = 0;
    }
	if (ssi02.S2.cal_245_temp > MAX_CAL_TEMP || ssi02.S2.cal_245_temp < MIN_CAL_TEMP)
    {
        ssi02.S2.cal_245_temp = 0;
    }
    if (ssi02.S2.ch1_set_temp > MAX_SET_TEMP || ssi02.S2.ch1_set_temp < MIN_SET_TEMP)
    {
        ssi02.S2.ch1_set_temp = 280;
    }

    if (ssi02.S2.ch2_set_temp > MAX_SET_TEMP || ssi02.S2.ch2_set_temp < MIN_SET_TEMP)
    {
        ssi02.S2.ch2_set_temp = 320;
    }

    if (ssi02.S2.ch3_set_temp > MAX_SET_TEMP || ssi02.S2.ch3_set_temp < MIN_SET_TEMP)
    {
        ssi02.S2.ch3_set_temp = 360;
    }

    if (ssi02.S2.set_sleep_time > MAX_SLEEP_TIME || ssi02.S2.set_sleep_time < MIN_SLEEP_TIME)
    {
        ssi02.S2.set_sleep_time = 0;
    }

    /* check function data */
    if (ssi02.fuction.temp_unit != CELSIUS && ssi02.fuction.temp_unit != FAHRENHEIT)
    {
        ssi02.fuction.temp_unit = CELSIUS;
    }

    if (ssi02.fuction.beep != BEEP_OFF && ssi02.fuction.beep != BEEP_ON)
    {
        ssi02.fuction.beep = BEEP_ON;
    }

    if (ssi02.fuction.temp_lock != LOCK && ssi02.fuction.temp_lock != UNLOCK)
    {
        ssi02.fuction.temp_lock = LOCK;
    }

    /* check other data */
    if (ssi02.work_mode != WORK_NORMAL && ssi02.work_mode != WORK_CURVE)
    {
        ssi02.work_mode = WORK_NORMAL;
    }
}


