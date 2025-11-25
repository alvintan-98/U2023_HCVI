#include <Unison.h>

EnumM<TM_RESULT> resultsProcessingFunction(IntS myInt2, FloatS myFloat2, BoolS myBool2)
{
    FloatS value = myFloat2 * myInt2;
    EnumM<TM_RESULT> result;

    if (value == 32)
    {
        result = TM_PASS;
    }
    else
    {
        result = TM_FAIL;
    }

    if (myBool2 == false)
    {
        if (result == TM_PASS)
        {
            result = TM_FAIL;
        }
        else
        {
            result = TM_PASS;
        }
    }

    return result;
}

