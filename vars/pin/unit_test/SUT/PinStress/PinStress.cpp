// ****************************** Unison ***************************************
// PinItegration.cpp
// Unit test code for PinM, PinML and Sites integration to enVision
// ****************************** Unison ***************************************

#include <TestProg.hxx>
// enVision include files must be first
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <utl_PinML.h>

#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"

#ifdef doCalGrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/callgrind.h"
#else
#define CALLGRIND_START_INSTRUMENTATION
#define CALLGRIND_STOP_INSTRUMENTATION
#endif

using namespace LTXC;

namespace {
    Cosmos::CpuTickTime loadTime;
}

TEST(StressPins)
{
    Cosmos::CpuTickTime startTag;    
    Loadboard *lb = (Loadboard *)TR_FindSymbol("Site1", EV_LOADBOARD);
    std::cout<<"Start StressPins: lb = 0x"<<lb
             <<",  runT="<<Cosmos::SecondsValue(startTag.time(loadTime))
             <<std::endl;
    CALLGRIND_START_INSTRUMENTATION;
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP -> SetActiveLoadboard((BaseSymbol*)lb);
        Cosmos::CpuTickTime setTime;    
        std::cout<<"  SetLoadboard dT="<<Cosmos::SecondsValue(setTime.time(startTag))<<std::endl;
        PinML AllPins("AllPins1");
        CHECK(AllPins.Valid());
        CHECK(AllPins.GetNumPins() == 12160);
        IntM1D val(AllPins.GetNumPins(), -1);
        utl_IPinML ipins = UTL_GetInternalPinML(AllPins);
        utl_IPinMLIter it1;
        utl_IRWIntM1DIter valit(val, it1);
        int cnt = 0;
        for (it1 = ipins.Begin(); !it1.End(); ++it1)
            (*valit) = cnt++;
        cnt = 0;
        for (it1 = ipins.Begin(); !it1.End(); ++it1)
            CHECK((*valit) == cnt++);
    }
    Cosmos::CpuTickTime endTag;
    CALLGRIND_STOP_INSTRUMENTATION;
    std::cout<<"   ExecTime="<<Cosmos::SecondsValue(endTag.time(startTag))
             <<",  runT="<<Cosmos::SecondsValue(endTag.time(loadTime))
             <<std::endl;
}

// ***************************************************************************** 
    
TEST(StressSites)
{
    Cosmos::CpuTickTime startTag;    
    Loadboard *lb = (Loadboard *)TR_FindSymbol("Site1024", EV_LOADBOARD);
    std::cout<<"Start StressSites: lb = 0x"<<lb
             <<",  runT="<<Cosmos::SecondsValue(startTag.time(loadTime))
             <<std::endl;
    CALLGRIND_START_INSTRUMENTATION;
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP -> SetActiveLoadboard((BaseSymbol*)lb);
        Cosmos::CpuTickTime setTime;    
        std::cout<<"  SetLoadboard dT="<<Cosmos::SecondsValue(setTime.time(startTag))<<std::endl;
        PinML AllPins("AllPins1024");
        CHECK(AllPins.Valid());
        CHECK(AllPins.GetNumPins() == 11);
        IntM1D val(AllPins.GetNumPins(), -1);
        utl_IPinML ipins = UTL_GetInternalPinML(AllPins);
        utl_IPinMLIter it1;
        utl_IRWIntM1DIter valit(val, it1);
        int cnt = 0;
        for (it1 = ipins.Begin(); !it1.End(); ++it1)
            (*valit) = cnt++;
        cnt = 0;
        for (it1 = ipins.Begin(); !it1.End(); ++it1)
            CHECK((*valit) == cnt++);
    }
    Cosmos::CpuTickTime endTag;
    CALLGRIND_STOP_INSTRUMENTATION;
    std::cout<<"   ExecTime="<<Cosmos::SecondsValue(endTag.time(startTag))
             <<",  runT="<<Cosmos::SecondsValue(endTag.time(loadTime))
             <<std::endl;
}

// ***************************************************************************** 

bool LocalSetup()
{
    Cosmos::CpuTickTime currTime;    
    std::cout<<"LocalSetup dT="<<Cosmos::SecondsValue(currTime.time(loadTime))
             <<std::endl;
    return true;
}

// ***************************************************************************** 

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("PinStress.una", LocalSetup);
