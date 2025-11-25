/*****************************************************************************************

  Module : CheckOverride.cxx
  Purpose: UserFunction file CheckOverride

*****************************************************************************************/

#include "CheckOverride.hxx"
#include "CheckOverride.mid"


boolean CheckOverride::Execute(void)
{
    EV_FILTER_TYPE OverrideState;
    int OverrideStatus;

    OverrideState = EV_CURTP->GetFailOverRideFilter();
    switch (OverrideState) {
      case EV_FILTER_ON      :
      case EV_FILTER_AS_TRIG : OverrideStatus = 1; break;
      case EV_FILTER_OFF     : OverrideStatus = 0; break;
      default                : OverrideStatus = 1; break;
    }
    return (boolean)OverrideStatus;    // default return; need to replace by programmer
}

void CheckOverride::ProgramLoad(void)
{
}

void CheckOverride::ProgramUnLoad(void)
{
}

void CheckOverride::ProcessStart(void)
{
}

void CheckOverride::ProcessEnd(void)
{
}

void CheckOverride::ResetRecover(void)
{
}

const char* CheckOverride::CompileDate ()
{
        return __DATE__ " " __TIME__;
}
