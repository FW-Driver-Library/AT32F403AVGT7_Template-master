#include "stdbool.h"
#include "key_handle.h"
#include "beep_handle.h"
#include "BE02_HANDLE.h"
static EVENT KEY_HANDLE_EVENT = END_EVENT;

KEY_EVENT key_event[KEY_NUMBER];
static KEY keys[];
static KEY_VALUE get_ch1();
static KEY_VALUE get_ch2();
static KEY_VALUE get_ch3();

static void get_event(void)
{
    static bool set_done = false;

    if (get_ch1() == K_RELEASE &&
            get_ch2() == K_RELEASE &&
            get_ch3() == K_RELEASE)
    {
        set_done = false;
    }

    /* scan key begin */
    for (uint8_t i = 0; i < KEY_NUMBER; i++)
    {
        key_event[i] = key_event_check(&keys[i], LONG_PRESS_TIME);
    }

    /* scan key end */
    if (set_done == false)
    {
        if (key_event[0] == KE_PRESS)
        {
            if (ssi02.page == DUAL_WORK_PAGE ||
                ssi02.page == SINGLE_WORK_PAGE ||
                ssi02.page == CURVE_PAGE ||
                ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = GET_CHANNEL_1;
            }

            sbeep.cmd = BEEP_SHORT;
            set_done = TRUE;
        }
        else if (key_event[1] == KE_PRESS)
        {
               if (ssi02.page == DUAL_WORK_PAGE ||
                ssi02.page == SINGLE_WORK_PAGE ||
                ssi02.page == CURVE_PAGE ||
                ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = GET_CHANNEL_2;
            }

            sbeep.cmd = BEEP_SHORT;
            set_done = TRUE;
        }
        else if (key_event[2] == KE_PRESS)
        {
            if (ssi02.page == DUAL_WORK_PAGE ||
                ssi02.page == SINGLE_WORK_PAGE ||
                ssi02.page == CURVE_PAGE ||
                ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = GET_CHANNEL_3;
            }

            sbeep.cmd = BEEP_SHORT;
            set_done = TRUE;
        }
        else if (key_event[0] == KE_LONG_PRESS)
        {
            if (ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = SET_CHANNEL_1;
            }

            sbeep.cmd = BEEP_LONG;
            set_done = TRUE;
        }
        else if (key_event[1] == KE_LONG_PRESS)
        {
           if (ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = SET_CHANNEL_2;
            }

            sbeep.cmd = BEEP_LONG;
            set_done = TRUE;
        }
        else if (key_event[2] == KE_LONG_PRESS)
        {
            if (ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE)
            {
                KEY_HANDLE_EVENT = SET_CHANNEL_3;
            }

            sbeep.cmd = BEEP_LONG;
            set_done = TRUE;
        }
    }
}

static void event_handle(void)
{
    static int8_t delay_time = 0;

    switch (KEY_HANDLE_EVENT)
    {


    case SET_CHANNEL_1:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch1_set_temp = ssi02.S1.set_temp;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch1_set_temp = ssi02.S2.set_temp;
            }
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch1_set_temp_f_display = ssi02.S1.set_temp_f_display;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch1_set_temp_f_display = ssi02.S2.set_temp_f_display;
            }
        }

        KEY_HANDLE_EVENT = GET_CHANNEL_1;
        break;

    case SET_CHANNEL_2:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch2_set_temp = ssi02.S1.set_temp;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch2_set_temp = ssi02.S2.set_temp;
            }
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch2_set_temp_f_display = ssi02.S1.set_temp_f_display;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch2_set_temp_f_display = ssi02.S2.set_temp_f_display;
            }
        }

        KEY_HANDLE_EVENT = GET_CHANNEL_2;
        break;

    case SET_CHANNEL_3:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch3_set_temp = ssi02.S1.set_temp;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch3_set_temp = ssi02.S2.set_temp;
            }
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.select_state == SELECT_S1)
            {
                ssi02.S1.ch3_set_temp_f_display = ssi02.S1.set_temp_f_display;
            }
            else if (ssi02.select_state == SELECT_S2)
            {
                ssi02.S2.ch3_set_temp_f_display = ssi02.S2.set_temp_f_display;
            }
        }

        KEY_HANDLE_EVENT = GET_CHANNEL_3;
        break;

    case GET_CHANNEL_1:
        if (ssi02.select_state == SELECT_S1)
        {
            ssi02.S1.last_set_temp = ssi02.S1.channel;
            ssi02.S1.channel = 1;
            ssi02.S1.set_temp = ssi02.S1.ch1_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
            }
        }
        else if (ssi02.select_state == SELECT_S2)
        {
            ssi02.S2.last_set_temp = ssi02.S2.channel;
            ssi02.S2.channel = 1;
            ssi02.S2.set_temp = ssi02.S2.ch1_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
            }
        }

        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case GET_CHANNEL_2:
        if (ssi02.select_state == SELECT_S1)
        {
            ssi02.S1.last_set_temp = ssi02.S1.channel;
            ssi02.S1.channel = 2;
            ssi02.S1.set_temp = ssi02.S1.ch2_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
            }
        }
        else if (ssi02.select_state == SELECT_S2)
        {
            ssi02.S2.last_set_temp = ssi02.S2.channel;
            ssi02.S2.channel = 2;
            ssi02.S2.set_temp = ssi02.S2.ch2_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
            }
        }

        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case GET_CHANNEL_3:
        if (ssi02.select_state == SELECT_S1)
        {
            ssi02.S1.last_set_temp = ssi02.S1.channel;
            ssi02.S1.channel = 3;
            ssi02.S1.set_temp = ssi02.S1.ch3_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
            }
        }
        else if (ssi02.select_state == SELECT_S2)
        {
            ssi02.S2.last_set_temp = ssi02.S2.channel;
            ssi02.S2.channel = 3;
            ssi02.S2.set_temp = ssi02.S2.ch3_set_temp;

            if (ssi02.fuction.temp_unit == FAHRENHEIT)
            {
                ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
            }
        }

        KEY_HANDLE_EVENT = END_EVENT;
        break;



    case END_EVENT:
        break;
    }
}

void key_handle(void)
{
#if 1
    static uint16_t s1_sleep_delay_time = 0;
    static uint16_t s2_sleep_delay_time = 0;
    static bool s1_wake_up_flag = false;
    static bool s2_wake_up_flag = false;

    if (get_ch1() == K_PRESS ||
            get_ch2() == K_PRESS ||
            get_ch3() == K_PRESS)
    {
        if (ssi02.select_state == SELECT_S1 && ssi02.S1.handle_state == SLEEP)
        {
            s1_wake_up_flag = true;
            s1_sleep_delay_time = 0;
            ssi02.S1.handle_state = WAKEN;
        }

        if (ssi02.select_state == SELECT_S2 && ssi02.S2.handle_state == SLEEP)
        {
            s2_wake_up_flag = true;
            s2_sleep_delay_time = 0;
            ssi02.S2.handle_state = WAKEN;
        }

        if (s1_wake_up_flag && ssi02.select_state == SELECT_S1)
        {
            s1_sleep_delay_time = 0;
        }

        if (s2_wake_up_flag && ssi02.select_state == SELECT_S2)
        {
            s2_sleep_delay_time = 0;
        }
    }

    if (s1_wake_up_flag)
    {
        s1_sleep_delay_time++;

        if (s1_sleep_delay_time >= RESET_VALUE)
        {
            s1_wake_up_flag = false;
            s1_sleep_delay_time = 0;

            if (ssi02.S1.handle_position == IN_POSITION)
            {
                ssi02.S1.handle_state = SLEEP;
            }
            else
            {
                ssi02.S1.handle_state = WORKING;
            }
        }
    }

    if (s2_wake_up_flag)
    {
        s2_sleep_delay_time++;

        if (s2_sleep_delay_time >= RESET_VALUE)
        {
            s2_wake_up_flag = false;
            s2_sleep_delay_time = 0;

            if (ssi02.S2.handle_position == IN_POSITION)
            {
                ssi02.S2.handle_state = SLEEP;
            }
            else
            {
                ssi02.S2.handle_state = WORKING;
            }
        }
    }

#endif
    get_event();
    event_handle();
}



static KEY_VALUE get_ch1()
{
    if (READ_CH1 == 0)
    {
        return K_PRESS;
    }
    else
    {
        return K_RELEASE;
    }
}

static KEY_VALUE get_ch2()
{
    if (READ_CH2 == 0)
    {
        return K_PRESS;
    }
    else
    {
        return K_RELEASE;
    }
}

static KEY_VALUE get_ch3()
{
    if (READ_CH3 == 0)
    {
        return K_PRESS;
    }
    else
    {
        return K_RELEASE;
    }
}

static KEY keys[] =
{
    {KS_RELEASE, 0, KEY_CYCLE_TIME, get_ch1},    // add1
    {KS_RELEASE, 0, KEY_CYCLE_TIME, get_ch2},    // function
    {KS_RELEASE, 0, KEY_CYCLE_TIME, get_ch3},    // reduce2

};

KEY_EVENT key_event[KEY_NUMBER] =
{
    KE_PRESS,
    KE_RELEASE,
    KE_LONG_PRESS,
    KE_LONG_RELEASE,
    KE_NONE,
};
