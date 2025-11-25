// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <unit_test/LtxSutMacros.h>
#include "UnisonInclude.h"
#include "UnisonRelease.h"
#include <vector>
#include <algorithm>
#include <sys/time.h>
using std::cout; using std::endl;

// ***************************************************************************** 

class Timer
{
public:
    Timer(const char * txt, size_t runs = 1) : Header(txt),start(clock()),Runs(runs) { }
    ~Timer()
    {
        clock_t end = clock();
    
        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
        cout << Header << endl << "-----------------" << endl;
        cout << "Elapsed: " << elapsed << endl;
        cout << "Per run: " << ((elapsed / Runs) * 1e9) << "ns" << endl << endl;
    }
private:
    const char * Header;
    size_t Runs;
    clock_t start;
};
using namespace UTL;

TEST(Temp)
{
    FloatS1D sv(20,0);
    RWFloatS1DIter it;
    it = sv;

    it.RBegin();

    CHECK(!it.End());
    CHECK(!it.REnd());

    for(int val = 0; !it.End(); --it, ++val)
    {
        *it = val;
    }

    CHECK(it.End());
    CHECK(it.REnd());

    it.Begin();

    CHECK(!it.End());
    CHECK(!it.REnd());

    sv.Resize(10,0);

    CHECK(it.End());
    CHECK(it.REnd());

    it.Begin();
    RFloatS1DIter it2 = it;
    RFloatS1DIter it3;
    RFloatS1DIter it4;
    it4 = sv;
    it3 = it2;
    for(int val = 19; !it.End(); ++it, --val)
    {
        CHECK_EQUAL(val,*it);
    }
    for(int val = 19; !it2.End(); ++it2, --val)
    {
        CHECK_EQUAL(val,*it2);
    }
    for(int val = 19; !it3.End(); ++it3, --val)
    {
        CHECK_EQUAL(val,*it3);
    }
    it4.RBegin();
    for(int val = 10; !it4.End(); --it4, ++val)
    {
        CHECK_EQUAL(val,*it4);
    }

}

TEST(ResizeClear)
{
    {
        IntS1D sv(100);
    
        RWIntS1DIter isv = sv.Begin();
    
        sv.Resize(50);
        CHECK(isv.End());
    
        isv = sv.Begin();
    
        sv.Clear();

        CHECK(isv.End());
    }
    {
        IntS2D sv(10,10);
    
        RWIntS2DIter isv = sv.Begin();
    
        sv.Resize(5,5);
        CHECK(isv.End());
    
        isv = sv.Begin();
    
        sv.Clear();

        CHECK(isv.End());
    }
    {
        IntSL sl(10);

        IntSLIter is1 = sl.Begin();
        IntSLIter is2 = sl.Begin();

        sl.Resize(5);

        CHECK(is1.End());

        is1.Begin();

        CHECK(!is1.End());

        sl.Clear();

        CHECK(is1.End());
    }
}

TEST(Iter)
{
    int arr[] = {1,2,3};
    int arr2[] = {4,5,6};
    IntS1D sv = arr;
    IntS1D sv2 = arr2;
    RIntS1DIter it = sv.Begin();

    //CHECK(!it.End());

    sv = sv2;

    //CHECK(it.End());
    it.Begin();

    sv.Resize(1);

    CHECK(it.End());
}

TEST(2D)
{
    /*int arr[][3] = {{1,2,3},{4,5,6}};
    IntS2D s2d = arr;

    IntS1DRef s1 = s2d[0];
    IntS1DRef s2 = s2d[1];

    cout << s1 << endl
         << s2 << endl;

    s2d.Resize(1,2);

    cout << s1 << endl
         << s2 << endl;*/

    IntS2D v7(10,10,0);

    {
        int cnt = 0;
        RWIntS2DIter wi1;
        for (wi1 = v7.Begin(); !wi1.End(); ++wi1)
            for (RWIntS1DIter wi3 = (*wi1).Begin(); !wi3.End(); ++wi3)
                (*wi3) = cnt++;

        cnt--;
        RIntS2DIter ri1;
    							// and conversion of RW to R iterator
        for (ri1 = v7.RBegin(); !ri1.REnd(); --ri1)
            for (RIntS1DIter ri3 = (*ri1).RBegin(); !ri3.REnd(); --ri3)
                CHECK_EQUAL((*ri3),cnt--);
    }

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



