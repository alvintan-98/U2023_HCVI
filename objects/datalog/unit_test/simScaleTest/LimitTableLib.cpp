#include <Unison.h>

TMResultM dlog_func( LimitStruct Limit )
{
    TMResultM Result = TM_NOTEST;
    
    FloatM1D meas (2,0);
    
    ArrayOfBasicVar dlog(2);
    dlog[0] = meas;
    dlog[1] = MATH.Sum(meas);
    
    Result = DLOG.ArrayLS( dlog, Limit );
    
    return Result;
}
