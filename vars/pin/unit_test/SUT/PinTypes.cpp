// ****************************** Unison ***************************************
// PinVarsHUTLib.cpp
// HUT Unit test UTSO code for Pin structured variables
// ****************************** Unison ***************************************


#include <Unison.h>
#include <VarSupport.h>
#include <dev/PinSupport.h>
#include <set>
#include <unit_test/LtxSutMacros.h>

class Timer
{
public:
    Timer(const char * txt, size_t runs = 1) : Header(txt),Start(clock()),Runs(runs) { }
    ~Timer()
    {
        clock_t End = clock();
    
        double elapsed = (double)(End - Start) / CLOCKS_PER_SEC;
        std::cout << Header << std::endl << "-----------------" << std::endl;
        std::cout << "Elapsed: " << elapsed << std::endl;
        std::cout << "Per run: " << std::fixed << ((elapsed / Runs) * 1e9) << "ns" << std::endl << std::endl;
    }
private:
    const char * Header;
    clock_t Start;
    size_t Runs;
};

using namespace std;

PintypeTypeS1D Concat(const PintypeTypeS1D & lh, const PintypeTypeS1D & rh)
{
    size_t lh_size = lh.GetSize();
    size_t rh_size = rh.GetSize();
    typedef set<UTL::PINTYPE_TYPE> typeSetType;
    typeSetType typeSet;
    for(size_t it = 0; it < lh_size; ++it)
        typeSet.insert(lh[it]);
    for(size_t it = 0; it < rh_size; ++it)
        typeSet.insert(rh[it]);
    PintypeTypeS1D retval(typeSet.size());
    typeSetType::const_iterator it = typeSet.begin(),end = typeSet.end();
    for(size_t pos = 0; it != end; ++it,++pos)
        retval[pos] = *it;

    return retval;
}

PinM GetNewNullPin()
{
    // Create the null pin to be used when nothing should happen in the hardware.
    std::vector<int> NullPinsV(3, -1);
    return UTL_AllocateDynamicPin("CPMU_NULL_PIN", NullPinsV);
}

TEST(PinTypeTest)
{
    PinType TypeOne("TypeOne");
    PinType TypeTwo("TypeTwo");
    PinType TypeThree("TypeThree");
    PinType TypeFour("TypeFour");

    PinML g1 = "GroupOne";
    PintypeTypeS1D T1 = g1.GetBasicTypes();
    PinML g2 = "GroupTwo";
    PintypeTypeS1D T2 = g2.GetBasicTypes();
    PinML g3 = "GroupThree";
    PintypeTypeS1D T3 = g3.GetBasicTypes();
    PinML g4 = "GroupFour";
    PintypeTypeS1D T4 = g4.GetBasicTypes();
    PinML g5 = "GroupOneTwo";
    PintypeTypeS1D T5 = g5.GetBasicTypes();
    PinML g6 = "GroupThreeFour";
    PintypeTypeS1D T6 = g6.GetBasicTypes();
    PinML g7 = "GroupAll";
    PintypeTypeS1D T7 = g7.GetBasicTypes();

    PinM m1 = "PinOne";
    CHECK_EQUAL("TypeOne",m1.GetPinType());
    PinM m2 = "PinTwo";
    CHECK_EQUAL("TypeTwo",m2.GetPinType());
    PinM m3 = "PinThree";
    CHECK_EQUAL("TypeThree",m3.GetPinType());
    PinM m4;
    CHECK_EQUAL(UTL_VOID,m4.GetPinType());

    CHECK_EQUAL(T5,Concat(T1,T2));
    CHECK_EQUAL(T6,Concat(T3,T4));
    CHECK_EQUAL(T7,Concat(Concat(T1,T2),Concat(T3,T4)));

    CHECK(g5.VerifyBasicTypes(T5));
    CHECK(g5.VerifyBasicTypes(Concat(T1,T2)));
    CHECK(!g5.VerifyBasicTypes(T1));
    CHECK(!g5.VerifyBasicTypes(T2));

    CHECK(g6.VerifyBasicTypes(T6));
    CHECK(g6.VerifyBasicTypes(Concat(T3,T4)));
    CHECK(!g6.VerifyBasicTypes(T3));
    CHECK(!g6.VerifyBasicTypes(T4));

    CHECK(g7.VerifyBasicTypes(T7));
    CHECK(g7.VerifyBasicTypes(Concat(Concat(T1,T2),Concat(T3,T4))));
    CHECK(!g7.VerifyBasicTypes(Concat(T1,T2)));
    CHECK(!g7.VerifyBasicTypes(Concat(T3,T4)));
    CHECK(!g7.VerifyBasicTypes(Concat(T1,T4)));
    CHECK(!g7.VerifyBasicTypes(Concat(T1,T3)));
    CHECK(!g7.VerifyBasicTypes(Concat(T2,T3)));
    CHECK(!g7.VerifyBasicTypes(T1));
    CHECK(!g7.VerifyBasicTypes(T2));
    CHECK(!g7.VerifyBasicTypes(T3));
    CHECK(!g7.VerifyBasicTypes(T4));

    CHECK(g1.VerifyBasicTypes(T5));
    CHECK(g1.VerifyBasicTypes(Concat(T1,T2)));

    CHECK(g2.VerifyBasicTypes(T6) == false);
    CHECK(g2.VerifyBasicTypes(Concat(T3,T4)) == false);

    CHECK(g3.VerifyBasicTypes(T7));
    CHECK(g3.VerifyBasicTypes(Concat(Concat(T1,T2),Concat(T3,T4))));


    CHECK(g1.VerifyBasicTypes(PintypeTypeS(TypeTwo.GetBasicType())) == false);
    CHECK(g1.VerifyBasicTypes(PintypeTypeS(TypeFour.GetBasicType())));
    CHECK(g1.VerifyBasicTypes(T4) == true);
    CHECK(g1.VerifyBasicTypes(T2) == false);
    CHECK(g1.VerifyBasicTypes(T3) == false);
    CHECK(g1.VerifyBasicTypes(T5));
    CHECK(g1.VerifyBasicTypes(T6));
    CHECK(g1.VerifyBasicTypes(T7));


    CHECK(g1.VerifyBasicTypes(PintypeTypeS(TypeOne.GetBasicType())));
    CHECK(g2.VerifyBasicTypes(PintypeTypeS(TypeTwo.GetBasicType())));
    CHECK(g3.VerifyBasicTypes(PintypeTypeS(TypeThree.GetBasicType())));
    CHECK(g4.VerifyBasicTypes(PintypeTypeS(TypeFour.GetBasicType())));
    CHECK(g4.VerifyBasicTypes(PintypeTypeS(TypeOne.GetBasicType())));
    CHECK_EQUAL(TypeOne.GetBasicType(),TypeFour.GetBasicType());

    CHECK(g1.VerifyBasicTypes(PintypeTypeS(TypeTwo.GetBasicType())) == false);
    CHECK(g2.VerifyBasicTypes(PintypeTypeS(TypeThree.GetBasicType())) == false);
    CHECK(g3.VerifyBasicTypes(PintypeTypeS(TypeFour.GetBasicType())) == false);
    CHECK(g4.VerifyBasicTypes(PintypeTypeS(TypeTwo.GetBasicType())) == false);

    CHECK(!g7.VerifyBasicTypes(PintypeTypeS(TypeOne.GetBasicType())));
    CHECK(!g7.VerifyBasicTypes(PintypeTypeS(TypeThree.GetBasicType())));
    CHECK(!g7.VerifyBasicTypes(PintypeTypeS(TypeFour.GetBasicType())));
    CHECK(!g7.VerifyBasicTypes(PintypeTypeS(TypeTwo.GetBasicType())));

    // Null type:
    {
        PinM nullPin("NullPin");
        PinML nullPinGroup(nullPin);
        PinML nullAndOthers1 = nullPinGroup + g1;
        PinML nullAndOthers2 = nullPinGroup + g1 + g3;
        PintypeTypeS1D types1 = nullPinGroup.GetBasicTypes();
        PintypeTypeS1D types2 = nullAndOthers1.GetBasicTypes();
        PintypeTypeS1D types3 = nullAndOthers2.GetBasicTypes();
        CHECK(types1[0] == PINTYPE_NULL_PIN);
        CHECK(types2.GetSize() == 2);
        CHECK(types3.GetSize() == 3);
        CHECK(nullPinGroup.VerifyBasicTypes(PintypeTypeS(PINTYPE_NULL_PIN)));
        CHECK(nullPinGroup.VerifyBasicTypes(types1));
        CHECK(nullAndOthers1.VerifyBasicTypes(types2));
        CHECK(nullAndOthers2.VerifyBasicTypes(types3));
        CHECK(!nullAndOthers1.VerifyBasicTypes(PintypeTypeS(PINTYPE_NULL_PIN)));
        CHECK(!nullAndOthers2.VerifyBasicTypes(PintypeTypeS(PINTYPE_NULL_PIN)));

        {
            PinML g1;
            g1.GetBasicTypes();
            g1 += "PinOne";
            g1 += "PinTwo";
            g1 += GetNewNullPin();

            PINTYPE_TYPE ctypes[] = { TypeOne.GetBasicType(), TypeTwo.GetBasicType(), PINTYPE_NULL_PIN };
            PintypeTypeS1D types = ctypes;
            CHECK(g1.VerifyBasicTypes(types));
            CHECK_EQUAL(3, g1.GetBasicTypes().GetSize());
        }

    }
    #ifdef PROFILE
    {
        const size_t count = 1<<16;
        PinML all("All1k");
        PintypeTypeS1D types = all.GetBasicTypes();
        std::cout << "count: " << count << std::endl;
        {
            Timer tm("AllPins1",count);
            for(size_t it = 0; it < count; ++it)
            {
                all.GetBasicTypes();
            }
        }
        {
            Timer tm("AllPins2",count);
            for(size_t it = 0; it < count; ++it)
            {
                CHECK(all.VerifyBasicTypes(types));
            }
        }
        {
            Timer tm("AllPins3",count);
            for(size_t it = 0; it < count; ++it)
            {
                CHECK(all.VerifyBasicTypes(all.GetBasicTypes()));
            }
        }
    }
    #endif
}

bool LocalSetup()
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("PinTypes.uno", LocalSetup);
