/*****************************************************************************************

  Module : SetDatalogMode.cxx
  Purpose: UserFunction file SetDatalogMode

 *****************************************************************************************/

#include "SetDatalogMode.hxx"
#include "SetDatalogMode.mid"


//  PortAction = Expr { String = "SetDatalogMode(UseDCFunctions, DLModes:dlOn)"; }
//  PortAction = Expr { String = "SetDatalogMode(true, DLModes:dlOff)"; }

int SetDatalogMode::Execute(void) 
{
    if (Enable) {
        switch (DL_Mode) {
            case dlOff      : EV_CURTP->SetDlogFilter(EV_FILTER_OFF);       break;
            case dlOn       : EV_CURTP->SetDlogFilter(EV_FILTER_ON);        break;
            case dlFailAll  : EV_CURTP->SetDlogFilter(EV_FILTER_FAIL_ONLY); break;
            case dlTrigger  : EV_CURTP->SetDlogFilter(EV_FILTER_AS_TRIG);   break;
            default         : break;
        }
    }
    return (int)DL_Mode;    // default return; need to replace by programmer
}

void SetDatalogMode::ProgramLoad(void) 
{
}

void SetDatalogMode::ProgramUnLoad(void) 
{
}

void SetDatalogMode::ProcessStart(void) 
{
}

void SetDatalogMode::ProcessEnd(void) 
{
}

void SetDatalogMode::ResetRecover(void) 
{
}


const char* SetDatalogMode::CompileDate ()
{
	return __DATE__ " " __TIME__;
}
