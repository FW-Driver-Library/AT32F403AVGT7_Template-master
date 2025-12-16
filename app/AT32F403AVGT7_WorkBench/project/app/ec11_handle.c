#include "ec11_handle.h"
#include "BE02_HANDLE.h"
#include "beep_handle.h"


void ec11_event_handle(void);
void ec11_get_event(void);
static ec11_event_e ec11_handle_event = EC11_END_EVENT;
EC11_AnalyzeResult analyze_result;




void ec11_handle(void)
{
    EC11_ScanResult scan_result = EC11_Scan(&sec11);
    analyze_result = EC11_Analyze(&sec11, scan_result);
    ec11_get_event();
    ec11_event_handle();
}



void ec11_get_event(void)
{
    static bool first_in = false;

    switch (analyze_result)
    {
    case EC11_ANALYZE_CW:
        if (ssi02.page >= SELECT_SET_WORK_PAGE && ssi02.page <= SELECT_EXIT_MENU_PAGE)
        {
            ec11_handle_event = PAGE_ADD;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == CURVE_PAGE) && ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_ADD;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == CURVE_PAGE) && ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_ADD;
        }
        else if (ssi02.page == SINGLE_WORK_PAGE && ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_ADD;
        }
        else if (ssi02.page == SINGLE_WORK_PAGE && ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_ADD;
        }
        else if (ssi02.page == SET_WORK_PAGE)
        {
            ec11_handle_event = SET_WORK_MODE;
        }
        else if (ssi02.page == SET_UNIT_PAGE)
        {
            ec11_handle_event = SET_TEMP_UNIT;
        }
        else if (ssi02.page == SET_TEMP_CAL_RETURN_PAGE)
        {
            ssi02.page = SET_S1_TEMP_CAL_PAGE; 
        }
        else if (ssi02.page == SET_S1_TEMP_CAL_PAGE)
        {
            if (ssi02.set_cal == SET_S1_CAL)
            {
                ec11_handle_event = SET_S1_CAL_TEMP_ADD;
            }
            else if (ssi02.set_cal == SET_NONE)
            {
                ssi02.page = SET_S2_TEMP_CAL_PAGE;
            }  
        } 
        else if (ssi02.page == SET_S2_TEMP_CAL_PAGE) 
        {
            if (ssi02.set_cal == SET_S2_CAL)
            {
                ec11_handle_event = SET_S2_CAL_TEMP_ADD;
            }
            else if (ssi02.set_cal == SET_NONE)
            {
                ssi02.page = SET_TEMP_CAL_RETURN_PAGE;
            }
        }
        else if (ssi02.page == SET_SPEAK_PAGE)
        {
            ec11_handle_event = SET_SPEAK_MODE;
        }
        else if (ssi02.page == SET_TEMP_LOCK_PAGE)
        {
            ec11_handle_event = SET_TEMP_LOCK;
        }
        else if (ssi02.page == SET_SLEEP_RETURN_PAGE)
        {
            ssi02.page = SET_S1_SLEEP_PAGE;
        }
        else if (ssi02.page == SET_S1_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_S1_SLEEP)
            {
                ec11_handle_event = SET_S1_SLEEP_TIME_ADD;
            }
            else if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ssi02.page = SET_S2_SLEEP_PAGE;
            }
        }
        else if (ssi02.page == SET_S2_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_S2_SLEEP)
            {
                ec11_handle_event = SET_S2_SLEEP_TIME_ADD;
            }
            else if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ssi02.page = SET_SLEEP_RETURN_PAGE;
            }
        }
        else if (ssi02.page == SET_RESET_RETURN_PAGE)
        {
            ssi02.page = SET_RESET_CONFIRN_PAGE;
        }

        sbeep.cmd = BEEP_SHORT;
        break;

    case EC11_ANALYZE_CCW:
        if (ssi02.page >= SELECT_SET_WORK_PAGE && ssi02.page <= SELECT_EXIT_MENU_PAGE)
        {
            ec11_handle_event = PAGE_REDUCE;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == CURVE_PAGE) && ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_REDUCE;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == CURVE_PAGE) && ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_REDUCE;
        }
        else if (ssi02.page == SINGLE_WORK_PAGE && ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_REDUCE;
        }
        else if (ssi02.page == SINGLE_WORK_PAGE && ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_REDUCE;
        }
        else if (ssi02.page == SET_WORK_PAGE)
        {
            ec11_handle_event = SET_WORK_MODE;
        }
        else if (ssi02.page == SET_UNIT_PAGE)
        {
            ec11_handle_event = SET_TEMP_UNIT;
        }
        else if (ssi02.page == SET_TEMP_CAL_RETURN_PAGE)
        {
            ssi02.page = SET_S2_TEMP_CAL_PAGE;
        }
		else if (ssi02.page == SET_S2_TEMP_CAL_PAGE)
        {
            if (ssi02.set_cal == SET_S2_CAL)
            {
                ec11_handle_event = SET_S2_CAL_TEMP_REDUCE;
            }
            else if (ssi02.set_cal == SET_NONE)
            {
                ssi02.page = SET_S1_TEMP_CAL_PAGE;
            }
        }
        else if (ssi02.page == SET_S1_TEMP_CAL_PAGE)
        {
            if (ssi02.set_cal == SET_S1_CAL)
            {
                ec11_handle_event = SET_S1_CAL_TEMP_REDUCE;
            }
            else if (ssi02.set_cal == SET_NONE)
            {
                ssi02.page = SET_TEMP_CAL_RETURN_PAGE;
            }
        }

        else if (ssi02.page == SET_SPEAK_PAGE)
        {
            ec11_handle_event = SET_SPEAK_MODE;
        }
        else if (ssi02.page == SET_TEMP_LOCK_PAGE)
        {
            ec11_handle_event = SET_TEMP_LOCK;
        }
        else if (ssi02.page == SET_SLEEP_RETURN_PAGE)
        {
            ssi02.page = SET_S2_SLEEP_PAGE;
        }
		else if (ssi02.page == SET_S2_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_S2_SLEEP)
            {
                ec11_handle_event = SET_S2_SLEEP_TIME_REDUCE;
            }
            else if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ssi02.page = SET_S1_SLEEP_PAGE;
            }
        }
        else if (ssi02.page == SET_S1_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_S1_SLEEP)
            {
                ec11_handle_event = SET_S1_SLEEP_TIME_REDUCE;
            }
            else if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ssi02.page = SET_SLEEP_RETURN_PAGE;
            }
        }
        else if (ssi02.page == SET_RESET_CONFIRN_PAGE)
        {
            ssi02.page = SET_RESET_RETURN_PAGE;
        }

        sbeep.cmd = BEEP_SHORT;
        break;

    case EC11_ANALYZE_FAST_CW:
        if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE) &&
                ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_ADD_FIVE;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE) &&
                 ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_ADD_FIVE;
        }
        else if (ssi02.page == SET_S1_TEMP_CAL_PAGE &&
                 ssi02.set_cal == SET_S1_CAL)
        {
            ec11_handle_event = SET_S1_CAL_TEMP_ADD_FIVE;
        }
        else if (ssi02.page == SET_S2_TEMP_CAL_PAGE &&
                 ssi02.set_cal == SET_S2_CAL)
        {
            ec11_handle_event = SET_S2_CAL_TEMP_ADD_FIVE;
        }
        else if (ssi02.page == SET_S1_SLEEP_PAGE &&
                 ssi02.set_sleep == SET_S1_SLEEP)
        {
            ec11_handle_event = SET_S1_SLEEP_TIME_ADD_FIVE;
        }
        else if (ssi02.page == SET_S2_SLEEP_PAGE &&
                 ssi02.set_sleep == SET_S2_SLEEP)
        {
            ec11_handle_event = SET_S2_SLEEP_TIME_ADD_FIVE;
        }

        break;

    case EC11_ANALYZE_FAST_CCW:
        if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE) &&
                ssi02.select_state == SELECT_S1)
        {
            ec11_handle_event = S1_TEMP_REDUCE_FIVE;
        }
        else if ((ssi02.page == DUAL_WORK_PAGE || ssi02.page == SINGLE_WORK_PAGE || ssi02.page == CURVE_PAGE) &&
                 ssi02.select_state == SELECT_S2)
        {
            ec11_handle_event = S2_TEMP_REDUCE_FIVE;
        }
        else if (ssi02.page == SET_S1_TEMP_CAL_PAGE &&
                 ssi02.set_cal == SET_S1_CAL)
        {
            ec11_handle_event = SET_S1_CAL_TEMP_REDUCE_FIVE;
        }
        else if (ssi02.page == SET_S2_TEMP_CAL_PAGE &&
                 ssi02.set_cal == SET_S2_CAL)
        {
            ec11_handle_event = SET_S2_CAL_TEMP_REDUCE_FIVE;
        }
        else if (ssi02.page == SET_S1_SLEEP_PAGE &&
                 ssi02.set_sleep == SET_S1_SLEEP)
        {
            ec11_handle_event = SET_S1_SLEEP_TIME_REDUCE_FIVE;
        }
        else if (ssi02.page == SET_S2_SLEEP_PAGE &&
                 ssi02.set_sleep == SET_S2_SLEEP)
        {
            ec11_handle_event = SET_S2_SLEEP_TIME_REDUCE_FIVE;
        }

        break; 

    case EC11_ANALYZE_SHORT_CLICK:
        if (ssi02.page != DUAL_WORK_PAGE &&
                ssi02.page != SINGLE_WORK_PAGE &&
                ssi02.page != CURVE_PAGE &&
                ssi02.page != SELECT_EXIT_MENU_PAGE &&
                ssi02.page != SET_RESET_CONFIRN_PAGE &&
                ssi02.page != SET_S1_TEMP_CAL_PAGE &&
                ssi02.page != SET_S2_TEMP_CAL_PAGE &&
                ssi02.page != SET_S1_SLEEP_PAGE &&
                ssi02.page != SET_S2_SLEEP_PAGE)
        {
            ec11_handle_event = ENTER_SETS;
        }
        else if (ssi02.page == SELECT_EXIT_MENU_PAGE)
        {
            ec11_handle_event = EXIT_MENU;
        }
        else if (ssi02.page == DUAL_WORK_PAGE || ssi02.page == CURVE_PAGE)
        {
            ec11_handle_event = HANDLE_SELECT;
        }
        else if (ssi02.page == SET_RESET_CONFIRN_PAGE)
        {
            ec11_handle_event = RESET_BE02_VALUE;
        }
        else if (ssi02.page == SET_S1_TEMP_CAL_PAGE)
        {
            if (ssi02.set_cal == SET_NONE)
            {
                ec11_handle_event = SELECT_S1_CAL;
            }
            else
            {
                ec11_handle_event = SELECT_NONE_CAL;
            }
        }
        else if (ssi02.page == SET_S2_TEMP_CAL_PAGE)
        {
            if (ssi02.set_cal == SET_NONE)
            {
                ec11_handle_event = SELECT_S2_CAL;
            }
            else
            {
                ec11_handle_event = SELECT_NONE_CAL;
            }
        }
        else if (ssi02.page == SET_S1_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ec11_handle_event = SELECT_S1_SLEEP;
            }
            else
            {
                ec11_handle_event = SELECT_NONE_SLEEP;
            }
        }
        else if (ssi02.page == SET_S2_SLEEP_PAGE)
        {
            if (ssi02.set_sleep == SET_NONE_SLEEP)
            {
                ec11_handle_event = SELECT_S2_SLEEP;
            }
            else
            {
                ec11_handle_event = SELECT_NONE_SLEEP;
            }
        }

        sbeep.cmd = BEEP_SHORT;
        break;

    case EC11_ANALYZE_DOUBLE_CLICK:
        if (ssi02.page == SINGLE_WORK_PAGE   ||
                ssi02.page == DUAL_WORK_PAGE ||
                ssi02.page == CURVE_PAGE)
        {
            if (ssi02.page == SINGLE_WORK_PAGE ||  ssi02.page == DUAL_WORK_PAGE)
            {
                ssi02.page = CURVE_PAGE;
                ssi02.work_mode = WORK_CURVE;
            }
            else if (ssi02.page == CURVE_PAGE)
            {
                ssi02.page = DUAL_WORK_PAGE;
                ssi02.work_mode = WORK_NORMAL;
            }

            sbeep.cmd = BEEP_SHORT;
        }

        break;

    case EC11_ANALYZE_LONG_PRESS:
#if 1
        if (first_in == false)
        {
            first_in = true;

            if (ssi02.page == DUAL_WORK_PAGE ||
                    ssi02.page == SINGLE_WORK_PAGE ||
                    ssi02.page == CURVE_PAGE)
            {
                ec11_handle_event = ENTER_MENU;
            }
            else if (ssi02.page >= SELECT_SET_WORK_PAGE && ssi02.page <= SELECT_EXIT_MENU_PAGE)
            {
                ec11_handle_event = EXIT_MENU;
            }

            sbeep.cmd = BEEP_LONG;
        }

#endif
        break;

    case EC11_ANALYZE_LONG_RELEASE:
        first_in = false;
        break;

    case EC11_ANALYZE_KEY_CW:
        // 按下并顺时针旋转
        break;

    case EC11_ANALYZE_KEY_CCW:
        // 按下并逆时针旋转
        break;

    default:
        // 无动作或未处理的动作
        break;
    }

    if (analyze_result != EC11_ANALYZE_NO_ACTION &&
        analyze_result != EC11_ANALYZE_SHORT_CLICK)
    {
        if (ssi02.select_state == SELECT_S1 && ssi02.S1.handle_state == SLEEP)
        {
            ssi02.S1.handle_state = WAKEN;
        }
        else if (ssi02.S1.handle_state == WAKEN)
        {
            ssi02.S1.waken_time_count = 0;
        }

        if (ssi02.select_state == SELECT_S2 && ssi02.S2.handle_state == SLEEP)
        {
            ssi02.S2.waken_time_count = 0;
            ssi02.S2.handle_state = WAKEN;
        }
        else if (ssi02.S2.handle_state == WAKEN)
        {
            ssi02.S2.waken_time_count = 0;
        } 
    }
}

void ec11_event_handle(void)
{
    switch (ec11_handle_event)
    {
    case ENTER_MENU:
        ssi02.page = SELECT_SET_WORK_PAGE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case EXIT_MENU:
        if (ssi02.work_mode == WORK_NORMAL)
        {
            if ((ssi02.S1.handle_position == IN_POSITION && ssi02.S2.handle_position == IN_POSITION) ||
                    (ssi02.S1.handle_position == NOT_IN_POSITION && ssi02.S2.handle_position == NOT_IN_POSITION))
            {
                ssi02.page = DUAL_WORK_PAGE;
            }
            else
            {
                ssi02.page = SINGLE_WORK_PAGE;
            }
        }
        else if (ssi02.work_mode == WORK_CURVE)
        {
            ssi02.page = CURVE_PAGE;
            
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case ENTER_SETS:
        if (ssi02.page >= SELECT_SET_WORK_PAGE && ssi02.page <= SELECT_SET_TEMP_CAL_PAGE)
        {   
            ssi02.page += 11;
        }
        else if (ssi02.page >= SELECT_SET_SPEAK_PAGE && ssi02.page <= SELECT_SET_SLEEP_PAGE)
        {
            ssi02.page += 13;
        }
        else if (ssi02.page >= SELECT_SET_RESET_PAGE && ssi02.page <= SELECT_SET_RESET_PAGE)
        {
            ssi02.page += 15;
        }
        else if (ssi02.page >= SELECT_SET_VERSION_PAGE && ssi02.page <= SELECT_SET_SUPPORT_PAGE)
        {
            ssi02.page += 17;
        }
        else if (ssi02.page >= SET_WORK_PAGE && ssi02.page <= SET_TEMP_CAL_RETURN_PAGE)
        {
            ssi02.page -= 11;
        }
        else if (ssi02.page >= SET_SPEAK_PAGE && ssi02.page <= SET_SLEEP_RETURN_PAGE)
        {
            ssi02.page -= 13;
        }
        else if (ssi02.page >= SET_RESET_RETURN_PAGE && ssi02.page <= SET_RESET_RETURN_PAGE)
        {
            ssi02.page -= 15;
        }
        else if (ssi02.page >= SET_VERSION_PAGE && ssi02.page <= SET_SUPPORT_PAGE)
        {
            ssi02.page -= 17;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    
    case PAGE_ADD:
        if (ssi02.page >= SELECT_EXIT_MENU_PAGE)
        {
            ssi02.page = SELECT_SET_WORK_PAGE;
        }
        else
        {
            ssi02.page++;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case PAGE_REDUCE:
        if (ssi02.page <= SELECT_SET_WORK_PAGE)
        {
            ssi02.page = SELECT_EXIT_MENU_PAGE;
        }
        else
        {
            ssi02.page--;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case HANDLE_SELECT:
        if (ssi02.select_state >= SELECT_S2)
        {
            ssi02.select_state = SELECT_S1;
        }
        else
        {
            ssi02.select_state++;
        }

        if (ssi02.S1.handle_error != HANDLE_OK)
        {
            ssi02.select_state = SELECT_S2;
        }

        if (ssi02.S2.handle_error != HANDLE_OK)
        {
            ssi02.select_state = SELECT_S1;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S1_TEMP_ADD:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.set_temp >= MAX_SET_TEMP)
            {
                ssi02.S1.last_set_temp = 0;
                ssi02.S1.set_temp = MAX_SET_TEMP;
            }
            else
            {
                ssi02.S1.set_temp++;
            }

            ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.set_temp_f_display >= MAX_SET_TEMP_F)
            {
                ssi02.S1.last_set_temp_f_display = 0;
                ssi02.S1.set_temp_f_display = MAX_SET_TEMP_F;
            }
            else
            {
                ssi02.S1.set_temp_f_display++;
            }

            ssi02.S1.set_temp = (ssi02.S1.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S1_TEMP_REDUCE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.set_temp <= MIN_SET_TEMP)
            {
                ssi02.S1.last_set_temp = 0;
                ssi02.S1.set_temp = MIN_SET_TEMP;
            }
            else
            {
                ssi02.S1.set_temp--;
            }

            ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.set_temp_f_display <= MIN_SET_TEMP_F)
            {
                ssi02.S1.last_set_temp_f_display = 0;
                ssi02.S1.set_temp_f_display = MIN_SET_TEMP_F;
            }
            else
            {
                ssi02.S1.set_temp_f_display--;
            }

            ssi02.S1.set_temp = (ssi02.S1.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S1_TEMP_ADD_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.set_temp + 10 >= MAX_SET_TEMP)
            {
                ssi02.S1.last_set_temp = 0;
                ssi02.S1.set_temp = MAX_SET_TEMP;
            }
            else
            {
                ssi02.S1.set_temp += 10;
            }

            ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.set_temp_f_display + 50 >= MAX_SET_TEMP_F)
            {
                ssi02.S1.last_set_temp_f_display = 0;
                ssi02.S1.set_temp_f_display = MAX_SET_TEMP_F;
            }
            else
            {
                ssi02.S1.set_temp_f_display += 50;
            }

            ssi02.S1.set_temp = (ssi02.S1.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S1_TEMP_REDUCE_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.set_temp - 10 <= MIN_SET_TEMP)
            {
                ssi02.S1.last_set_temp = 0;
                ssi02.S1.set_temp = MIN_SET_TEMP;
            }
            else
            {
                ssi02.S1.set_temp -= 10;
            }

            ssi02.S1.set_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.set_temp_f_display <= MIN_SET_TEMP_F + 41)
            {
                ssi02.S1.last_set_temp_f_display = 0;
                ssi02.S1.set_temp_f_display = MIN_SET_TEMP_F;
            }
            else
            {
                ssi02.S1.set_temp_f_display -= 41;
            }

            ssi02.S1.set_temp = (ssi02.S1.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S2_TEMP_ADD:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.set_temp >= MAX_SET_TEMP)
            {
                ssi02.S2.last_set_temp = 0;
                ssi02.S2.set_temp = MAX_SET_TEMP;
            }
            else
            {
                ssi02.S2.set_temp++;
            }

            ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.set_temp_f_display >= MAX_SET_TEMP_F)
            {
                ssi02.S2.last_set_temp_f_display = 0;
                ssi02.S2.set_temp_f_display = MAX_SET_TEMP_F;
            }
            else
            {
                ssi02.S2.set_temp_f_display++;
            }

            ssi02.S2.set_temp = (ssi02.S2.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S2_TEMP_REDUCE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.set_temp <= MIN_SET_TEMP)
            {
                ssi02.S2.last_set_temp = 0;
                ssi02.S2.set_temp = MIN_SET_TEMP;
            }
            else
            {
                ssi02.S2.set_temp--;
            }

            ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.set_temp_f_display <= MIN_SET_TEMP_F)
            {
                ssi02.S2.last_set_temp_f_display = 0;
                ssi02.S2.set_temp_f_display = MIN_SET_TEMP_F;
            }
            else
            {
                ssi02.S2.set_temp_f_display--;
            }

            ssi02.S2.set_temp = (ssi02.S2.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S2_TEMP_ADD_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.set_temp + 10 >= MAX_SET_TEMP)
            {
                ssi02.S2.last_set_temp = 0;
                ssi02.S2.set_temp = MAX_SET_TEMP;
            }
            else
            {
                ssi02.S2.set_temp += 10;
            }

            ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.set_temp_f_display + 50 >= MAX_SET_TEMP_F)
            {
                ssi02.S2.last_set_temp_f_display = 0;
                ssi02.S2.set_temp_f_display = MAX_SET_TEMP_F;
            }
            else
            {
                ssi02.S2.set_temp_f_display += 50;
            }

            ssi02.S2.set_temp = (ssi02.S2.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case S2_TEMP_REDUCE_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.set_temp - 10 <= MIN_SET_TEMP)
            {
                ssi02.S2.last_set_temp = 0;
                ssi02.S2.set_temp = MIN_SET_TEMP;
            }
            else
            {
                ssi02.S2.set_temp -= 10;
            }

            ssi02.S2.set_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.set_temp_f_display - 50 <= MIN_SET_TEMP_F)
            {
                ssi02.S2.last_set_temp_f_display = 0;
                ssi02.S2.set_temp_f_display = MIN_SET_TEMP_F;
            }
            else
            {
                ssi02.S2.set_temp_f_display -= 50;
            }

            ssi02.S2.set_temp = (ssi02.S2.set_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_WORK_MODE:
        if (ssi02.work_mode == WORK_NORMAL)
        {
            ssi02.work_mode = WORK_CURVE;
        }
        else if (ssi02.work_mode == WORK_CURVE)
        {
            ssi02.work_mode = WORK_NORMAL;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_TEMP_UNIT:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            ssi02.fuction.temp_unit = FAHRENHEIT;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            ssi02.fuction.temp_unit = CELSIUS;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_S1_CAL:
        ssi02.S1.cal_temp_c_display = ssi02.S1.set_temp;
        ssi02.S1.cal_temp_f_display = ssi02.S1.set_temp_f_display;
        ssi02.set_cal = SET_S1_CAL;
        ssi02.S1.last_cal_temp_c_display = RESET_VALUE;
        ssi02.S1.last_cal_temp_f_display = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_S2_CAL:
        ssi02.S2.cal_temp_c_display = ssi02.S2.set_temp;
        ssi02.S2.cal_temp_f_display = ssi02.S2.set_temp_f_display;
        ssi02.set_cal = SET_S2_CAL;
        ssi02.S2.last_cal_temp_c_display = RESET_VALUE;
        ssi02.S2.last_cal_temp_f_display = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_NONE_CAL:
        if (ssi02.set_cal == SET_S1_CAL)
        {
            if (ssi02.S1.handle_type == TPYE_210)
            {
                ssi02.S1.cal_210_temp += ssi02.S1.set_temp - ssi02.S1.cal_temp_c_display;

                if (ssi02.S1.cal_210_temp >= MAX_CAL_TEMP)
                {
                    ssi02.S1.cal_210_temp = MAX_CAL_TEMP;
                }

                if (ssi02.S1.cal_210_temp <= MIN_CAL_TEMP)
                {
                    ssi02.S1.cal_210_temp = MIN_CAL_TEMP;
                }
            }
            else if (ssi02.S1.handle_type == TPYE_245)
            {
                ssi02.S1.cal_245_temp += ssi02.S1.set_temp - ssi02.S1.cal_temp_c_display;

                if (ssi02.S1.cal_245_temp >= MAX_CAL_TEMP)
                {
                    ssi02.S1.cal_245_temp = MAX_CAL_TEMP;
                }

                if (ssi02.S1.cal_245_temp <= MIN_CAL_TEMP)
                {
                    ssi02.S1.cal_245_temp = MIN_CAL_TEMP;
                }
            }
        }

        if (ssi02.set_cal == SET_S2_CAL)
        {
            if (ssi02.S2.handle_type == TPYE_210)
            {
                ssi02.S2.cal_210_temp += ssi02.S2.set_temp - ssi02.S2.cal_temp_c_display;

                if (ssi02.S2.cal_210_temp >= MAX_CAL_TEMP)
                {
                    ssi02.S2.cal_210_temp = MAX_CAL_TEMP;
                }

                if (ssi02.S2.cal_210_temp <= MIN_CAL_TEMP)
                {
                    ssi02.S2.cal_210_temp = MIN_CAL_TEMP;
                }
            }
            else if (ssi02.S2.handle_type == TPYE_245)
            {
                ssi02.S2.cal_245_temp += ssi02.S2.set_temp - ssi02.S2.cal_temp_c_display;

                if (ssi02.S2.cal_245_temp >= MAX_CAL_TEMP)
                {
                    ssi02.S2.cal_245_temp = MAX_CAL_TEMP;
                }

                if (ssi02.S2.cal_245_temp <= MIN_CAL_TEMP)
                {
                    ssi02.S2.cal_245_temp = MIN_CAL_TEMP;
                }
            }
        }

        ssi02.set_cal = SET_NONE;
        ssi02.S1.last_cal_temp_c_display = RESET_VALUE;
        ssi02.S1.last_cal_temp_f_display = RESET_VALUE;
        ssi02.S2.last_cal_temp_c_display = RESET_VALUE;
        ssi02.S2.last_cal_temp_f_display = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_CAL_TEMP_ADD:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.cal_temp_c_display >= ssi02.S1.set_temp + MAX_CAL_TEMP)
            {
                ssi02.S1.cal_temp_c_display = ssi02.S1.set_temp + MAX_CAL_TEMP;
            }
            else
            {
                ssi02.S1.cal_temp_c_display++;
            }

            ssi02.S1.cal_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.cal_temp_f_display >= ssi02.S1.set_temp_f_display + MAX_CAL_TEMP_F)
            {
                ssi02.S1.cal_temp_f_display = ssi02.S1.set_temp_f_display + MAX_CAL_TEMP_F;
            }
            else
            {
                ssi02.S1.cal_temp_f_display++;
            }

            ssi02.S1.cal_temp_c_display = (ssi02.S1.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_CAL_TEMP_REDUCE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.cal_temp_c_display <= ssi02.S1.set_temp + MIN_CAL_TEMP)
            {
                ssi02.S1.cal_temp_c_display = ssi02.S1.set_temp + MIN_CAL_TEMP;
            }
            else
            {
                ssi02.S1.cal_temp_c_display--;
            }

            ssi02.S1.cal_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.cal_temp_f_display <= ssi02.S1.set_temp_f_display + MIN_CAL_TEMP_F)
            {
                ssi02.S1.cal_temp_f_display = ssi02.S1.set_temp_f_display + MIN_CAL_TEMP_F;
            }
            else
            {
                ssi02.S1.cal_temp_f_display--;
            }

            ssi02.S1.cal_temp_c_display = (ssi02.S1.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_CAL_TEMP_ADD_FIVE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.cal_temp_c_display + 10 >= ssi02.S1.set_temp + MAX_CAL_TEMP)
            {
                ssi02.S1.cal_temp_c_display = ssi02.S1.set_temp + MAX_CAL_TEMP;
            }
            else
            {
                ssi02.S1.cal_temp_c_display += 10;
            }

            ssi02.S1.cal_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.cal_temp_f_display + 10 >= ssi02.S1.set_temp_f_display + MAX_CAL_TEMP_F)
            {
                ssi02.S1.cal_temp_f_display = ssi02.S1.set_temp_f_display + MAX_CAL_TEMP_F;
            }
            else
            {
                ssi02.S1.cal_temp_f_display += 10;
            }

            ssi02.S1.cal_temp_c_display = (ssi02.S1.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_CAL_TEMP_REDUCE_FIVE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S1.cal_temp_c_display - 10 <= ssi02.S1.set_temp + MIN_CAL_TEMP)
            {
                ssi02.S1.cal_temp_c_display = ssi02.S1.set_temp + MIN_CAL_TEMP;
            }
            else
            {
                ssi02.S1.cal_temp_c_display -= 10;
            }

            ssi02.S1.cal_temp_f_display = 9 * ssi02.S1.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S1.cal_temp_f_display - 10 <= ssi02.S1.set_temp_f_display + MIN_CAL_TEMP_F)
            {
                ssi02.S1.cal_temp_f_display = ssi02.S1.set_temp_f_display + MIN_CAL_TEMP_F;
            }
            else
            {
                ssi02.S1.cal_temp_f_display -= 10;
            }

            ssi02.S1.cal_temp_c_display = (ssi02.S1.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_CAL_TEMP_ADD:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.cal_temp_c_display >= ssi02.S2.set_temp + MAX_CAL_TEMP)
            {
                ssi02.S2.cal_temp_c_display = ssi02.S2.set_temp + MAX_CAL_TEMP;
            }
            else
            {
                ssi02.S2.cal_temp_c_display++;
            }

            ssi02.S2.cal_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.cal_temp_f_display >= ssi02.S2.set_temp_f_display + MAX_CAL_TEMP_F)
            {
                ssi02.S2.cal_temp_f_display = ssi02.S2.set_temp_f_display + MAX_CAL_TEMP_F;
            }
            else
            {
                ssi02.S2.cal_temp_f_display++;
            }

            ssi02.S2.cal_temp_c_display = (ssi02.S2.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_CAL_TEMP_REDUCE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.cal_temp_c_display <= ssi02.S2.set_temp + MIN_CAL_TEMP)
            {
                ssi02.S2.cal_temp_c_display = ssi02.S2.set_temp + MIN_CAL_TEMP;
            }
            else
            {
                ssi02.S2.cal_temp_c_display--;
            }

            ssi02.S2.cal_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.cal_temp_f_display <= ssi02.S2.set_temp_f_display + MIN_CAL_TEMP_F + 41)
            {
                ssi02.S2.cal_temp_f_display = ssi02.S2.set_temp_f_display + MIN_CAL_TEMP_F;
            }
            else
            {
                ssi02.S2.cal_temp_f_display --;
            }

            ssi02.S2.cal_temp_c_display = (ssi02.S2.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_CAL_TEMP_ADD_FIVE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.cal_temp_c_display + 10 >= ssi02.S2.set_temp + MAX_CAL_TEMP)
            {
                ssi02.S2.cal_temp_c_display = ssi02.S2.set_temp + MAX_CAL_TEMP;
            }
            else
            {
                ssi02.S2.cal_temp_c_display += 10;
            }

            ssi02.S2.cal_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.cal_temp_f_display + 10 >= ssi02.S2.set_temp_f_display + MAX_CAL_TEMP_F)
            {
                ssi02.S2.cal_temp_f_display = ssi02.S2.set_temp_f_display + MAX_CAL_TEMP_F;
            }
            else
            {
                ssi02.S2.cal_temp_f_display += 10;
            }

            ssi02.S2.cal_temp_c_display = (ssi02.S2.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_CAL_TEMP_REDUCE_FIVE:
        if (ssi02.fuction.temp_unit == CELSIUS)
        {
            if (ssi02.S2.cal_temp_c_display - 10 <= ssi02.S2.set_temp + MIN_CAL_TEMP)
            {
                ssi02.S2.cal_temp_c_display = ssi02.S2.set_temp + MIN_CAL_TEMP;
            }
            else
            {
                ssi02.S2.cal_temp_c_display -= 10;
            }

            ssi02.S2.cal_temp_f_display = 9 * ssi02.S2.set_temp / 5 + 32;
        }
        else if (ssi02.fuction.temp_unit == FAHRENHEIT)
        {
            if (ssi02.S2.cal_temp_f_display - 10 <= ssi02.S2.set_temp_f_display + MIN_CAL_TEMP_F + 41)
            {
                ssi02.S2.cal_temp_f_display = ssi02.S2.set_temp_f_display + MIN_CAL_TEMP_F;
            }
            else
            {
                ssi02.S2.cal_temp_f_display -= 10;
            }

            ssi02.S2.cal_temp_c_display = (ssi02.S2.cal_temp_f_display - 32) * 5 / 9;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_SPEAK_MODE:
        if (ssi02.fuction.beep == BEEP_OFF)
        {
            ssi02.fuction.beep = BEEP_ON;
        }
        else if (ssi02.fuction.beep == BEEP_ON)
        {
            ssi02.fuction.beep = BEEP_OFF;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_TEMP_LOCK:
        if (ssi02.fuction.temp_lock == LOCK)
        {
            ssi02.fuction.temp_lock = UNLOCK;
        }
        else if (ssi02.fuction.temp_lock == UNLOCK)
        {
            ssi02.fuction.temp_lock = LOCK;
        }

        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_S1_SLEEP:
        ssi02.set_sleep = SET_S1_SLEEP;
        ssi02.S1.last_set_sleep_time = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_S2_SLEEP:
        ssi02.set_sleep = SET_S2_SLEEP;
        ssi02.S2.last_set_sleep_time = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SELECT_NONE_SLEEP:
        ssi02.set_sleep = SET_NONE_SLEEP;
        ssi02.S1.last_set_sleep_time = RESET_VALUE;
        ssi02.S2.last_set_sleep_time = RESET_VALUE;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_SLEEP_TIME_ADD:
        if (ssi02.S1.set_sleep_time >= MAX_SLEEP_TIME)
        {
            ssi02.S1.set_sleep_time = MAX_SLEEP_TIME;
        }
        else
        {
            ssi02.S1.set_sleep_time+=0.1;
        }

        ssi02.S1.sleep_time_count = ssi02.S1.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_SLEEP_TIME_REDUCE:
        if (ssi02.S1.set_sleep_time <= MIN_SLEEP_TIME)
        {
            ssi02.S1.set_sleep_time = MIN_SLEEP_TIME;
        }
        else
        {
            ssi02.S1.set_sleep_time-=0.1;
        }

        ssi02.S1.sleep_time_count = ssi02.S1.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_SLEEP_TIME_ADD_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.S1.set_sleep_time + 1 >= MAX_SLEEP_TIME)
        {
            ssi02.S1.set_sleep_time = MAX_SLEEP_TIME;
        }
        else
        {
            ssi02.S1.set_sleep_time += 1;
        }

        ssi02.S1.sleep_time_count = ssi02.S1.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S1_SLEEP_TIME_REDUCE_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.S1.set_sleep_time - 1 <= MIN_SLEEP_TIME)
        {
            ssi02.S1.set_sleep_time = MIN_SLEEP_TIME;
        }
        else
        {
            ssi02.S1.set_sleep_time -= 1;
        }

        ssi02.S1.sleep_time_count = ssi02.S1.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_SLEEP_TIME_ADD:
        if (ssi02.S2.set_sleep_time >= MAX_SLEEP_TIME)
        {
            ssi02.S2.set_sleep_time = MAX_SLEEP_TIME;
        }
        else
        {
            ssi02.S2.set_sleep_time+=0.1;
        }

        ssi02.S2.sleep_time_count = ssi02.S2.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_SLEEP_TIME_REDUCE:
        if (ssi02.S2.set_sleep_time <= MIN_SLEEP_TIME)
        {
            ssi02.S2.set_sleep_time = MIN_SLEEP_TIME;
        }
        else
        {
            ssi02.S2.set_sleep_time-=0.1;
        }

        ssi02.S2.sleep_time_count = ssi02.S2.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_SLEEP_TIME_ADD_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.S2.set_sleep_time + 1 >= MAX_SLEEP_TIME)
        {
            ssi02.S2.set_sleep_time = MAX_SLEEP_TIME;
        }
        else
        {
            ssi02.S2.set_sleep_time += 1;
        }

        ssi02.S2.sleep_time_count = ssi02.S2.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case SET_S2_SLEEP_TIME_REDUCE_FIVE:
        sbeep.cmd = BEEP_SHORT;

        if (ssi02.S2.set_sleep_time - 1 <= MIN_SLEEP_TIME)
        {
            ssi02.S2.set_sleep_time = MIN_SLEEP_TIME;
        }
        else
        {
            ssi02.S2.set_sleep_time -= 1;
        }

        ssi02.S2.sleep_time_count = ssi02.S2.set_sleep_time;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case RESET_BE02_VALUE:
        ssi02.reset_flag = true;
        /* reset value */
        /* reset handle data */
        ssi02.S1.set_temp = 340;
        ssi02.S1.cal_210_temp = 0;
        ssi02.S1.cal_245_temp = 0;
        ssi02.S1.ch1_set_temp = 280;
        ssi02.S1.ch2_set_temp = 320;
        ssi02.S1.ch3_set_temp = 360;
        ssi02.S1.set_sleep_time = 0;
        ssi02.S2.set_temp = 340;
        ssi02.S2.cal_210_temp = 0;
        ssi02.S2.cal_245_temp = 0;
        ssi02.S2.ch1_set_temp = 280;
        ssi02.S2.ch2_set_temp = 320;
        ssi02.S2.ch3_set_temp = 360;
        ssi02.S2.set_sleep_time = 0;
        /* reset function data */
        ssi02.fuction.temp_unit = CELSIUS;
        ssi02.fuction.beep = BEEP_ON;
        ssi02.fuction.temp_lock = LOCK;
        /* reset other data */
        ssi02.work_mode = WORK_NORMAL;
        ec11_handle_event = EC11_END_EVENT;
        break;

    case EC11_END_EVENT:
        break;
    }
}