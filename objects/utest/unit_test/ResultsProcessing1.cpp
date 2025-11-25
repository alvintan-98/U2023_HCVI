#include <Unison.h>

EnumM<TM_RESULT> resultsProcessingFunction(FloatS myFloat, IntS myInt)
{
    FloatS result = myFloat * myInt;
    if (result == 32)
    {
        return TM_FAIL;
    }
    else
    {
        return TM_PASS;
    }
}

