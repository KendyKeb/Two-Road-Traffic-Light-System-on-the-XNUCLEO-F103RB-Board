#include "button.h"

void Button_Init(void)
{
    /* TODO: Confirm button polarity and configure the USER button as input. */
}

void Button_Scan(void)
{
    /* TODO: Add periodic sampling and debounce after polarity is verified. */
}

bool Button_IsPressed(ButtonId button)
{
    (void)button;
    /* TODO: Read the configured input without assuming active-high/low. */
    return false;
}

bool Button_WasPressed(ButtonId button)
{
    (void)button;
    /* TODO: Report a debounced press event once per button press. */
    return false;
}
