// ****************************** Unison ***************************************
// PerfTest.cpp
// Unit test code for structured variables performance
// ****************************** Unison ***************************************

#include <TestProg.hxx>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>
#include <utl_PinML.h>

#include <cxxabi.h>
#include <signal.h>


// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 

using namespace std;

template<class T>
string getTypeName()
{
    int status;
    char * realname = abi::__cxa_demangle( typeid(T).name(), 0, 0, &status );
    string ret;
    if ( status == 0 )
    {
        ret = realname;
        free (realname);
    }
    return ret;
}

template <class T>
string FormatName(string func)
{
    return func + "  " + getTypeName<T>() + " ";
}

template <class T>
void PrintResult(const char * name, size_t count, double elapsed,double = 0.0)
{
    printf("%-20s  %-20s  %10.5fS  %15.5fns each  %zi runs\n",name,getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
    flush(cout);
}

template<class T, int N>
struct TempIter {};

template <class T, int N>
void Execute(TempIter<T,N>, size_t)
{
}

// ***************************************************************************** 
// Tests follow
// ***************************************************************************** 

#define NUMTESTS 4
const int RUNS = 100000;


// GENERIC TESTS FOR ALL SVs

// Test constructors
template <class T>
void Execute(TempIter<T,1>, size_t count)
{
    return;
    double elapsed,elapsed_gt;
    clock_t start,stop;
    vector<T*> arr(count);
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        arr[i] = new T();
    }
    stop = clock();
    d_e = ev_GetTime();
    for(size_t i = 0; i < count; ++i)
    {
        delete arr[i];
    }
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("VMemConstruct",count,elapsed,elapsed_gt);
    //printf("%-20s  %-20s  %fS    %10.5fns each - %i runs\n","VMemConstruct",getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
}

// Test destructors 
template <class T>
void Execute(TempIter<T,2>, size_t count)
{
    return;
    double elapsed,elapsed_gt;
    clock_t start,stop;
    vector<T*> arr(count);
    for(size_t i = 0; i < count; ++i)
    {
        arr[i] = new T();
    }
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        delete arr[i];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("VMemDestruct",count,elapsed,elapsed_gt);
    //printf("%-20s  %-20s  %fS    %10.5fns each - %i runs\n","VMemDestruct",getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);

}

// Test create/destroy 
template <class T>
void Execute(TempIter<T,3>, size_t count)
{
    {
        // Pre-call
        T x;
    }
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        T x;
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("StackConDes",count,elapsed,elapsed_gt);
    //printf("%-20s  %-20s  %fS    %10.5fns each - %i runs\n","StackConDes",getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
}

// Test create/destroy 
template <class T>
void Execute(TempIter<T,4>, size_t count)
{
    double elapsed,elapsed_gt;
    clock_t start,stop;
    T * ptr;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        ptr = new T();
        delete ptr;
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("VMemConDes",count,elapsed,elapsed_gt);
    //printf("%-20s  %-20s  %fS    %10.5fns each - %i runs\n","VMemConDes",getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
}

// TYPE SPECIFIC TESTS

// Test operator[SITE]
template <class T>
void Execute(TempIter<T,-1>, size_t count)
{
    T x;
    const T y;
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        x[SITE_1];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RSIndex1D",count,elapsed,elapsed_gt);

    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        y[SITE_1];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RSIndex1D-const",count,elapsed,elapsed_gt);
    //printf("%-20s  %-20s  %fS    %15.5fns each - %i runs\n","RIndex1D",getTypeName<T>().c_str(),elapsed, 1e9 * (elapsed/count),count);
}

// Test operator[int]
template <class T>
void Execute(TempIter<T,-2>, size_t count)
{
    T x(10,10);
    const T y(10,10);
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count/10; ++i)
    {
        for(int j = 0; j < 10; ++j)
            x[j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex1D",count,elapsed,elapsed_gt);

    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count/10; ++i)
    {
        for(int j = 0; j < 10; ++j)
            y[j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex1D-const",count,elapsed,elapsed_gt);
}
void Execute(TempIter<StringS1D,-2>, size_t) {}
void Execute(TempIter<StringS2D,-2>, size_t) {}
void Execute(TempIter<StringS3D,-2>, size_t) {}

template <class T>
void Execute(TempIter<T,-3>, size_t count)
{
    T x(10,512);
    const T y(10,512);
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count/10; ++i)
    {
        for(int j = 0; j < 10; ++j)
            x[j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex1D-512",count,elapsed,elapsed_gt);

    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count/10; ++i)
    {
        for(int j = 0; j < 10; ++j)
            y[j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex1D-512-const",count,elapsed,elapsed_gt);
}
void Execute(TempIter<StringS1D,-3>, size_t) {}
void Execute(TempIter<StringS2D,-3>, size_t) {}
void Execute(TempIter<StringS3D,-3>, size_t) {}

// Test operator[int][int]
template <class T>
void Execute(TempIter<T,-4>, size_t count)
{
    T x(10,10);
    const T y(10,10);
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count / (10 * 10 * 2); ++i)
    {
        for(int j = 0; j < 10; ++j)
            for(int k = 0; k < 10; ++k)
                auto v = x[j][k] + x[k][j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex2D",count,elapsed,elapsed_gt);

    d_s = ev_GetTime();
    start = clock();
    for(size_t i = 0; i < count / (10 * 10 * 2); ++i)
    {
        for(int j = 0; j < 10; ++j)
            for(int k = 0; k < 10; ++k)
                auto v = y[j][k] + y[k][j];
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RIIndex2D-const",count,elapsed,elapsed_gt);
}

// Test iterator
template <class T>
void Execute(TempIter<T,-5>, size_t count)
{
    double elapsed,elapsed_gt;
    clock_t start,stop;
    double d_s,d_e;
    d_s = ev_GetTime();
    IntS1D s1(50,42);
    start = clock();
    for(size_t i = 0; i < count; ++i)
    {
        RWIntS1DIter x(s1.Begin());
        int val = *x;
        while (!x.End())
        {
            val = *x;
            ++x;
        }
        x.RBegin();
        while (!x.REnd())
        {
            val = *x;
            --x;
        }
        x.Begin();
        while (!x.End())
        {
            val = *x;
            ++x;
        }
        x.RBegin();
        while (!x.REnd())
        {
            val = *x;
            --x;
        }
    }
    stop = clock();
    d_e = ev_GetTime();
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    elapsed_gt = (d_e - d_s);
    PrintResult<T>("RWIntS1DIter",count,elapsed,elapsed_gt);
}

// ***************************************************************************** 
// End Tests
// ***************************************************************************** 

template<int N>
void ExecuteS()
{
    Execute(TempIter<FloatS,N> (),      RUNS);
    Execute(TempIter<IntS,N> (),        RUNS);
    Execute(TempIter<StringS,N> (),     RUNS);
    Execute(TempIter<BoolS,N> (),       RUNS);
    Execute(TempIter<UnsignedS,N> (),   RUNS);
}
template<int N>
void ExecuteSL()
{
    Execute(TempIter<FloatSL,N> (),     RUNS);
    Execute(TempIter<IntSL,N> (),       RUNS);
    Execute(TempIter<StringSL,N> (),    RUNS);
    //Execute(TempIter<BoolSL,N> (),      RUNS);
    Execute(TempIter<UnsignedSL,N> (),  RUNS);
}
template<int N>
void ExecuteS1D()
{
    Execute(TempIter<FloatS1D,N> (),    RUNS);
    Execute(TempIter<IntS1D,N> (),      RUNS);
    Execute(TempIter<StringS1D,N> (),   RUNS);
    Execute(TempIter<BoolS1D,N> (),     RUNS);
    Execute(TempIter<UnsignedS1D,N> (), RUNS);
}
template<int N>
void ExecuteS2D()
{
    Execute(TempIter<FloatS2D,N> (),    RUNS);
    Execute(TempIter<IntS2D,N> (),      RUNS);
    Execute(TempIter<StringS2D,N> (),   RUNS);
    Execute(TempIter<BoolS2D,N> (),     RUNS);
    Execute(TempIter<UnsignedS2D,N> (), RUNS);
}
template<int N>
void ExecuteS3D()
{
    // Execute(TempIter<FloatS3D,N> (),    RUNS);
    // Execute(TempIter<IntS3D,N> (),      RUNS);
    // Execute(TempIter<StringS3D,N> (),   RUNS);
    // Execute(TempIter<BoolS3D,N> (),     RUNS);
    // Execute(TempIter<UnsignedS3D,N> (), RUNS);
}
template<int N>
void ExecuteM()
{
    Execute(TempIter<FloatM,N> (),      RUNS);
    Execute(TempIter<IntM,N> (),        RUNS);
    Execute(TempIter<StringM,N> (),     RUNS);
    Execute(TempIter<BoolM,N> (),       RUNS);
    Execute(TempIter<UnsignedM,N> (),   RUNS);
}
template<int N>
void ExecuteML()
{
    Execute(TempIter<FloatML,N> (),     RUNS);
    Execute(TempIter<IntML,N> (),       RUNS);
    Execute(TempIter<StringML,N> (),    RUNS);
    //Execute(TempIter<BoolML,N> (),      RUNS);
    Execute(TempIter<UnsignedML,N> (),  RUNS);
}
template<int N>
void ExecuteM1D()
{
    Execute(TempIter<FloatM1D,N> (),    RUNS);
    Execute(TempIter<IntM1D,N> (),      RUNS);
    Execute(TempIter<StringM1D,N> (),   RUNS);
    Execute(TempIter<BoolM1D,N> (),     RUNS);
    Execute(TempIter<UnsignedM1D,N> (), RUNS);
}
template<int N>
void ExecuteM2D()
{
    Execute(TempIter<FloatM2D,N> (),    RUNS);
    Execute(TempIter<IntM2D,N> (),      RUNS);
    Execute(TempIter<StringM2D,N> (),   RUNS);
    Execute(TempIter<BoolM2D,N> (),     RUNS);
    Execute(TempIter<UnsignedM2D,N> (), RUNS);
}
template<int N>
void ExecuteM3D()
{
    // Execute(TempIter<FloatM3D,N> (),    RUNS);
    // Execute(TempIter<IntM3D,N> (),      RUNS);
    // Execute(TempIter<StringM3D,N> (),   RUNS);
    // Execute(TempIter<BoolM3D,N> (),     RUNS);
    // Execute(TempIter<UnsignedM3D,N> (), RUNS);
}

template <int N>
void ExecuteAllSD()
{
    ExecuteS1D<N>();
    cout << endl;
    ExecuteS2D<N>();
    cout << endl;
    ExecuteS3D<N>();
    cout << endl;
}

template <int N>
void ExecuteAllS()
{
    return;
    ExecuteS<N>();
    cout << endl;
    ExecuteSL<N>();
    cout << endl;
    ExecuteS1D<N>();
    cout << endl;
    ExecuteS2D<N>();
    cout << endl;
    ExecuteS3D<N>();
    cout << endl;
}

template <int N>
void ExecuteAllMD()
{
    ExecuteM1D<N>();
    cout << endl;
    ExecuteM2D<N>();
    cout << endl;
    ExecuteM3D<N>();
    cout << endl;
}

template <int N>
void ExecuteAllM()
{
    ExecuteM<N>();
    cout << endl;
    ExecuteML<N>();
    cout << endl;
    ExecuteM1D<N>();
    cout << endl;
    ExecuteM2D<N>();
    cout << endl;
    ExecuteM3D<N>();
    cout << endl;
}
template <int N>
void ExecuteAll()
{
    ExecuteAllS<N>();
    ExecuteAllM<N>();
    cout << endl;
}

template <int N>
void ExecuteFloat()
{
    Execute(TempIter<FloatS,N>(),RUNS);
    Execute(TempIter<FloatSL,N>(),RUNS);
    Execute(TempIter<FloatS1D,N>(),RUNS);
    Execute(TempIter<FloatS2D,N>(),RUNS);
    cout << endl;

    Execute(TempIter<FloatM,N>(),RUNS);
    Execute(TempIter<FloatML,N>(),RUNS);
    Execute(TempIter<FloatM1D,N>(),RUNS);
    Execute(TempIter<FloatM2D,N>(),RUNS);
    cout << endl;
}

template <int N>
void ExecuteInt()
{
    Execute(TempIter<IntS,N>(),RUNS);
    Execute(TempIter<IntSL,N>(),RUNS);
    Execute(TempIter<IntS1D,N>(),RUNS);
    Execute(TempIter<IntS2D,N>(),RUNS);
    cout << endl;

    Execute(TempIter<IntM,N>(),RUNS);
    Execute(TempIter<IntML,N>(),RUNS);
    Execute(TempIter<IntM1D,N>(),RUNS);
    Execute(TempIter<IntM2D,N>(),RUNS);
    cout << endl;
}
// ***************************************************************************** 

void TestAllM()
{
    ExecuteAllM<-1>();
}

void TestAllSD()
{
    ExecuteAllSD<-2>();
    cout << endl;
    ExecuteS2D<-3>();
    cout << endl;
    ExecuteS2D<-4>();
}

template <int N>
void TestAllSVs()
{
    TestAllSVs<N-1>();

    ExecuteAll<N>();
    cout << endl;
}

template<>
void TestAllSVs<0>()
{
}

TEST(TestConstructionPerf)
{
    //ExecuteFloat<3>();
    //ExecuteInt<3>();
    //TestAllSVs<NUMTESTS>();
    //TestAllSD();
    //ExecuteS1D<-5>();
    //ExecuteAllM<3>();
    //Execute(TempIter<IntS,-5>(),RUNS / 2);
    //TestAllM();
}


TEST(ArrayElements)
{
	Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
	CHECK(lb != NULL);
	if (lb != NULL)
		EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
	else
		throw 1;
    
    clock_t start = clock();

	FloatM grandTotal;
	for (int i = 0; i < RUNS; ++i)
	{
		FloatM total(0);
		FloatM1D array(10, 1);

		for (int j = 0; j < 10; ++j)
		{
			FloatM element = array[j];
			total += element;
		}
		grandTotal += total;
	}
    clock_t stop = clock();

	std::cout << "Grand total is " << grandTotal[SITE_1] << std::endl;

    double elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
	PrintResult<PinML>("ArrayElements", RUNS, elapsed);
}


TEST(DataIters)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_3_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    else
        throw 1;

    PinML pg1 = "All_Pins";
    const utl_IPinML ipg1 = UTL_GetInternalPinML(pg1);
    int npins = ipg1.GetNumPins();

    IntS is1 = 1;
    IntM im1(0);
    IntS1D is1d(npins, 0);
    IntM1D im1d(npins, 0);

    utl_IPinMLIter pi1;
    utl_IRIntS1DIter irs1d(is1d, pi1);
    utl_IRWIntSIter irws1(is1, pi1);
    utl_IRIntSIter irs1(is1, pi1);
    utl_IRIntMIter irm1(im1, pi1);
    utl_IRWIntMIter irwm1(im1, pi1);
    utl_IRWIntS1DIter irws1d(is1d, pi1);
    utl_IRWIntM1DIter irwm1d(im1d, pi1);
    utl_IRIntM1DIter irm1d(im1d, pi1);
    pi1 = ipg1.Begin();

    double elapsed;
    size_t count = 0;
    clock_t start,stop;
    start = clock();

    for(int i = 0; i < RUNS; ++i)
    {
#if 1
        for (pi1 = ipg1.Begin(); !pi1.End(); pi1++,count++)
        {
            *irws1 = 47;
            *irwm1 = 53;
            *irws1d = 57;
            *irwm1d = 61;
            CHECK_EQUAL(47,*irs1);
            CHECK_EQUAL(53,*irm1);
            CHECK_EQUAL(57,*irs1d);
            CHECK_EQUAL(61,*irm1d);
        }
    }
    stop = clock();
    //count = 48000000;
    //count = RUNS;
#else
        for(int it = 0; it < npins; ++it)
        {
            CHECK_EQUAL(is1d[it],0);
        }
    }
    stop = clock();
    count = npins * RUNS;
#endif
    elapsed = (double)(stop - start) / CLOCKS_PER_SEC;
    PrintResult<PinML>("DataIter",count,elapsed);
}

TEST(S1DM1DTest)
{
    Loadboard *lb = (Loadboard *) TR_FindSymbol("Adapterboard_5_Sites", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL)
    	EV_CURTP -> SetActiveLoadboard((BaseSymbol *)lb);
    else
        throw 1;
    
    FloatM1D m1(10,1.0);
    FloatS1D s1(5,1.5);
    FloatS1D s4(10,2.0);

    FloatS1D s2 = s1;

    FloatS1D s3 = m1[SITE_1];

    s2 = s3;
    s3.SetUnits("V");

    cout << "EXPECTED SIZE MISMATCH ERROR:" << endl;
    m1[SITE_2] = s1;

    m1[SITE_3] = s4;

}

// ***************************************************************************** 

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    utl_Sites::SetLoadedSites(arr1, 4);

    return true;
}

//SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
LOAD_OBJECTS_RUN_ALL("AdapterBoards.uno");


