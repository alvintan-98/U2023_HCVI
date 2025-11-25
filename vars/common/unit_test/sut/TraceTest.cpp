// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <unit_test/LtxSutMacros.h>
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <Profiler/ProfilerControl.hxx>
#include <boost/type_traits/is_same.hpp>
#include <boost/utility/enable_if.hpp>

using namespace std;
using namespace boost;
using namespace UTL_Tracer;

// ***************************************************************************** 

struct NullType {};

UnisonData::context_type ctx {};
bool Traced = false;

template<size_t N, class T = NullType>
struct Functor
{
    void operator()()
    {
        IMPORT_UT_CONTEXT();
        if (!Traced)
        {
            Traced = true;
            ctx.FILE = __FILE__;
            ctx.FUNC = __PRETTY_FUNCTION__;
            ctx.LINE = 38;
        }

        UTL_TRACE_BIFS_SSITE();

        {
            const UnisonData::context_type & ctxCpy = UnisonData::context();
            CHECK_EQUAL(ctx.FILE,ctxCpy.FILE);
            CHECK_EQUAL(ctx.FUNC,ctxCpy.FUNC);
            CHECK_EQUAL(ctx.LINE,ctxCpy.LINE);
        }
        T()();
    }
};

template<size_t N>
struct Functor<N,NullType>
{
    void operator()()
    {
        IMPORT_UT_CONTEXT();
        UTL_TRACE_BIFS_SSITE();
        {
            const auto & ctxCpy = UnisonData::context();
            CHECK_EQUAL(ctx.FILE,ctxCpy.FILE);
            CHECK_EQUAL(ctx.FUNC,ctxCpy.FUNC);
            CHECK_EQUAL(ctx.LINE,ctxCpy.LINE);
        }
    }
};

TEST(ProfilerStart)
{
    ProfilerControl::toEnable();
    ProfilerTimer::enable();
}

TEST(Trace1)
{
    Functor<0,Functor<1,Functor<2> > >()();
    {
        const auto & ctxCpy = UnisonData::context();
        CHECK(ctxCpy.FILE == NULL);
        CHECK(ctxCpy.FUNC == NULL);
        CHECK_EQUAL(0,ctxCpy.LINE);
    }
}

TEST(ProfilerEnd)
{
    ProfilerControl::toPresent();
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


