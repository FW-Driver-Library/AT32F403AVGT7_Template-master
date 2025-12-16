#ifndef _KEY_HANDLE_H
#define _KEY_HANDLE_H
#include "key.h"
#define KEY_TASK_TIME          20

typedef enum
{
	

	GET_CHANNEL_1,
	GET_CHANNEL_2,
	GET_CHANNEL_3,
	
	SET_CHANNEL_1,
	SET_CHANNEL_2,
	SET_CHANNEL_3,
	
    END_EVENT,

} EVENT;

void key_handle(void);
#endif
