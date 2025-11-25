// ****************************** Unison ***************************************
// ObjectTest1.cpp
// Unit test code for Object before enVision is loaded
// ****************************** Unison ***************************************

#include <Unison.h>             // global definitions
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

using namespace std;


// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)
    {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

// ***************************************************************************** 
#define NUM_LOOPS	1000000
// *****************************************************************************

using namespace std;

Object g1 = "OneToOne";
Object g2 = "InvalidObject";
Object g3 = g1;
Object g4 = g2;
Object g5 = Object::Find("OneToOne");
Object g6 = Object::Find("InvalidObject");
Object gblank;

TEST(InternalStructTest)
{
    size_t it = (size_t)OBJ_NO_TYPE;
    for(; it < (size_t)OBJ_MAX_TYPE; ++it)
    {
        const ObjectNEVTypeName & data = utl_GetObjectTypeStruct((OBJECT_TYPE)it);
        CHECK_EQUAL((OBJECT_TYPE)it, utl_ObjectTable[it].my_object);
        if (it > 0)
        {
            CHECK_EQUAL((OBJECT_TYPE)it, data.my_object);
            CHECK_EQUAL((OBJECT_TYPE)it, utl_GetObjectTypeStruct(data.my_name).my_object);
            if (data.my_envision[0] != EV_NOTHING)
                CHECK_EQUAL((OBJECT_TYPE)it, utl_GetObjectTypeStruct(data.my_envision[0]).my_object);
            if (data.my_envision[1] != EV_END_TYPES)
                CHECK_EQUAL((OBJECT_TYPE)it, utl_GetObjectTypeStruct(data.my_envision[1]).my_object);
        }
    }
}

TEST(ObjectBaseTestWithoutShmem)
{
    Object o1 = Object::Find("OneToOne");
    Object o2 = Object::Find("InvalidObject");
    Object o3,o4;
    Object o5("OneToOne",OBJ_ADAPTERBOARD);
    Object o6("OneToOne",OBJ_LEVELS);
   
    CHECK(o1 != o2);
    CHECK(o1 != UTL_VOID);
    CHECK(o1.Valid() == false);
    CHECK(o2.Valid() == false);

    // Before init this try should always throw
    // Because a 'get' will always throw when accessed before init done
    {
        Object ot1("InvalidObject");
        CHECK(!ot1.Valid());
    }

    {
        o3 = "OneToOne";
        o4 = "InvalidObject";
        Object ot1("OneToOne");
        ot1 = o4;
    }

    CHECK(!g1.Valid());

    CHECK(g5.Valid() == false);
    CHECK(g6.Valid() == false);
    CHECK(gblank.Valid() == false);
}

void ObjectPerfTests()
{
    int ii = 0;
    double start = 0, stop = 0;

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        utl_ObjectAccessor::instance().FindIndex("wft");
    stop = ev_GetTime();
    fprintf(stdout, "FindIndex(name)             : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        utl_ObjectAccessor::instance().GetIndex("wft");
    stop = ev_GetTime();
    fprintf(stdout, "GetIndex(name)              : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        utl_ObjectAccessor::instance().FindSymbol("wft");
    stop = ev_GetTime();
    fprintf(stdout, "FindSymbol(name)            : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        utl_ObjectAccessor::instance().FindSymbol("wft",OBJ_WAVEFORMTABLE);
    stop = ev_GetTime();
    fprintf(stdout, "FindSymbol(n,t)             : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        utl_ObjectAccessor::instance().FindSymbol("wft",OBJ_FUNCTION_CALL);
    stop = ev_GetTime();
    fprintf(stdout, "FindSymbol(n,FunCall)       : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        FindObject("wft");
    stop = ev_GetTime();
    fprintf(stdout, "FindObject(name)            : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        GetObject("wft");
    stop = ev_GetTime();
    fprintf(stdout, "GetObject(name)             : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object::Find("wft");
    stop = ev_GetTime();
    fprintf(stdout, "Object::Find(name)          : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object::Find("wft",OBJ_WAVEFORMTABLE);
    stop = ev_GetTime();
    fprintf(stdout, "Object::Find(name,goodtype) : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object::Find("wft",OBJ_FUNCTION_CALL);
    stop = ev_GetTime();
    fprintf(stdout, "Object::Find(name,FunCall)  : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object::Find("wft",OBJ_LEVELS);
    stop = ev_GetTime();
    fprintf(stdout, "Object::Find(name,badtype)  : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object("wft");
    stop = ev_GetTime();
    fprintf(stdout, "Object(name)                : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object("wft",OBJ_WAVEFORMTABLE);
    stop = ev_GetTime();
    fprintf(stdout, "Object(name,type)           : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        Object("wft",OBJ_FUNCTION_CALL);
    stop = ev_GetTime();
    fprintf(stdout, "Object(name,FunCall)        : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    Object o1 = "OneToOne";
    Object o2;

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o1 = "OneToOne";
    stop = ev_GetTime();
    fprintf(stdout, "o1 = name                   : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o1 = FindObject("OneToOne");
    stop = ev_GetTime();
    fprintf(stdout, "o1 = FindObject(name)       : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o1 = GetObject("OneToOne");
    stop = ev_GetTime();
    fprintf(stdout, "o1 = GetObject(name)        : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o2 = o1;
    stop = ev_GetTime();
    fprintf(stdout, "o2 = o1 (get)               : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    o1 = Object::Find("OneToOne");

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o2 = o1;
    stop = ev_GetTime();
    fprintf(stdout, "o2 = o1 (find)              : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);

    start = ev_GetTime();
    for (ii = 0; ii < NUM_LOOPS; ii++)
        o1.Valid();
    stop = ev_GetTime();
    fprintf(stdout, "o1.Valid() (find)           : Took %fS (%fnS each)\n", stop - start, ((stop - start) / NUM_LOOPS) * 1e9);
}

void ObjectPerf()
{
    ObjectPerfTests();
    cout << "\n";
}

TEST(ObjectBaseProfiler) { ObjectPerf(); }


// this is so we don't get link errors
int tr_main(int, char**)
{
  printf("\nUnitTest is inside tr_main -- we should not be here!!!\n");
  return 0;
}

int ltx_main(int, char **)
{
    int result = UnitTest::RunAllTests();
    utl_ObjectAccessor::instance().DebugDump( cout );
    return result;
}
