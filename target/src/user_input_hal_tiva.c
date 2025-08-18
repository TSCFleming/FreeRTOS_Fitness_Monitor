#include "user_input_hal.h"
#include "buttons4.h"

#include <stdbool.h>

bool SelectPreviousScreen(void)
{
    if (checkButton(RIGHT) == PUSHED){
        return true;
    }
    return false;
}

