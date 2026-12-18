#include "input.h"

// I/O addresses//
static volatile const int *BUTTON = (volatile const int *)0x40000d0;
static volatile const int *SWITCHES = (volatile const int *)0x4000010;


// Read input //

int readButton()
{
    return *BUTTON & 1;
}

int readSwitches()
{
    return *SWITCHES & 513;
}