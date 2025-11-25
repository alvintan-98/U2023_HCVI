#include <Unison.h>

EnumM<TM_RESULT> resultsProcessingFunction(FloatS myFloat, IntS myInt, FloatS &myResult)
{
    myResult = myFloat * myInt;
    if (myResult == 32)
    {
        return TM_PASS;
    }
    else
    {
        return TM_FAIL;
    }
}

