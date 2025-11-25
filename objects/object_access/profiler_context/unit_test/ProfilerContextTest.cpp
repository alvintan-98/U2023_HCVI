// ****************************** Unison ***************************************

#include <unit_test/LtxSutMacros.h>
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <Profiler/RT_List.hxx>

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"

using namespace std;
using namespace boost;
using namespace UTL_Tracer;

// ***************************************************************************** 

struct NullType {};

UnisonData::context_type ctx = {0};
bool Traced = false;

template<size_t N, class T = NullType>
struct Functor
{
    void operator()(std::vector<size_t> & vec)
    {
        ProfilerTimer timer1(__PRETTY_FUNCTION__,__FILE__,__LINE__, 0); vec.push_back(__LINE__);
        {
            UTL::ProfilerDisableContext _context;
            ProfilerTimer timer2(__PRETTY_FUNCTION__,__FILE__,__LINE__, 0);
            {
                UTL::ProfilerDisableContext _context;
                ProfilerTimer timer3(__PRETTY_FUNCTION__,__FILE__,__LINE__, 0);
            }
        }
        T()(vec);
    }
};

template<size_t N>
struct Functor<N,NullType>
{
    void operator()(std::vector<size_t> & vec)
    {
        ProfilerTimer timer1(__PRETTY_FUNCTION__,__FILE__,__LINE__, 0); vec.push_back(__LINE__);
        UTL::ProfilerDisableContext _context;
        ProfilerTimer timer2(__PRETTY_FUNCTION__,__FILE__,__LINE__, 0);
    }
};

TEST(Trace1)
{
    ProfilerControl::toReset();
    CHECK(ProfilerControl::isEmpty());
    ProfilerControl::toEnable();
    std::vector<size_t> lines;
    Functor<0,Functor<1,Functor<2> > >()(lines);
    RT_List * rt = ProfilerControl::RTList();
    CHECK(rt);

    // lines contains 3 values for the above enabled profiler times (the lines with vec.push_back)
    // because the first ProfilerTimer executes twice (for Functor 0 and 1), and the 2nd executes once (for Functor 2)

    // The other profiler timers are disabled by the contexts

    // Because the profiler timers get executed twice - once for construction, then again when destroyed,
    // we'll have 3 values - but 6 timers, looking like: 1,2,3,3,2,1, if 1,2,3 are theoretical line numbers
    // 
    // Create a new vector with the line numbers in this format:

    std::vector<size_t> allLines(lines);
    std::vector<size_t>::reverse_iterator rit = lines.rbegin();

    for (; rit != lines.rend(); ++rit)
    {
        allLines.push_back(*rit);
    }

    // Test that the line numbers match between the collected lines and the ProfilerTimer:

    std::vector<size_t>::iterator lit = allLines.begin();
    Iterator_Ptr it( rt->create_iterator() );
    for( it->beginning(); !it->at_end(); it->forward() )
    {
        const Region_Info * info = static_cast<const Region_Info*>(it->current_item());
        CHECK_EQUAL(*lit, info->line());
        ++lit;
    }
    CHECK(lit == allLines.end());
    ProfilerControl::toDisable();
}

// *****************************************************************************

#include <dev/UTLDriverManager.h>

bool PreSetup()
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

bool PostSetup()
{
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, PostSetup);


