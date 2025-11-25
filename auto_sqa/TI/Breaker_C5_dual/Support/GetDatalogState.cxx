/*****************************************************************************************

  Module : GetDatalogState.cxx
  Purpose: UserFunction file GetDatalogState

 *****************************************************************************************/

#include "GetDatalogState.hxx"
#include "GetDatalogState.mid"


#define False 0
#define True  1

EV_FILTER_TYPE DlogMode;
boolean        DlogFlag;

boolean GetDatalogState::Execute(void) 
{
    if (Enable) {
        DlogMode = EV_CURTP->GetDlogFilter();

/*  defined in 'ev_enum.hxx'
enum EV_FILTER_TYPE  { 
    EV_FILTER_ON,             0  
    EV_FILTER_FAIL_ONLY,      1
    EV_FILTER_AS_TRIG,        2
    EV_FILTER_OFF,            3
    EV_FILTER_FAIL_FUNPAT,    4
    EV_FILTER_FAIL_FUNWAV,    5
    EV_FILTER_LAST_TYPE       6
};
*/
	switch (DlogMode) {
            case EV_FILTER_OFF       : DlogFlag = False;  /* fprintf(stderr, "DatalogMode is %i\n", DlogMode); */  break;
            case EV_FILTER_ON        : DlogFlag = True;   /* fprintf(stderr, "DatalogMode is %i\n", DlogMode); */  break;
            case EV_FILTER_FAIL_ONLY : DlogFlag = True;   /* fprintf(stderr, "DatalogMode is %i\n", DlogMode); */  break;
            case EV_FILTER_AS_TRIG   : DlogFlag = True;   /* fprintf(stderr, "DatalogMode is %i\n", DlogMode); */  break;
            default                  : DlogFlag = False;  break;
	}
	return DlogFlag;
    }
    return False;
}

void GetDatalogState::ProgramLoad(void) 
{
}

void GetDatalogState::ProgramUnLoad(void) 
{
}

void GetDatalogState::ProcessStart(void) 
{
}

void GetDatalogState::ProcessEnd(void) 
{
}

void GetDatalogState::ResetRecover(void) 
{
}


const char* GetDatalogState::CompileDate ()
{
	return __DATE__ " " __TIME__;
}
