//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxSutMacros.h>
#include "UTLDriverSupport.h"
#include "TestProg.hxx"
#include "UnisonDriver.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <sys/time.h>

//#define USE_UT_EXTENDED_DEBUG_AIDES

#ifdef USE_UT_EXTENDED_DEBUG_AIDES
#include "support_lib/at1x/include/at1xUnitTestDebug.h"
#endif
using namespace UTL;
using namespace LTXC;

#define TEST_UTL_SERIALIZER
#define TEST_UTL_SERIALIZER_SCALAR_ITERATOR
#define TEST_UTL_SERIALIZER_SCALAR_PIN_FILTER_SERIAL
#define TEST_UTL_SERIALIZER_SCALAR_PIN_FILTER_PARALLEL
#define TEST_UTL_SERIALIZER_SCALAR_TESTERBUS_RESOURCE_FILTER
#define TEST_UTL_SERIALIZER_SCALAR_ITERATOR_SITE_SERIAL
#define TEST_UTL_SERIALIZER_SCALAR_ITERATOR_SITE_PARALLEL
#define TEST_UTL_SERIALIZER_SCALAR_NEGATIVE

Cosmos::CpuTickTime refTime;

void start_timer ()
{ 
    refTime.tag();
}
    
float stop_timer ()
{
    return Cosmos::CpuTickTime().time(refTime);
}    

enum my_enum
{
    my_enum1,
    my_enum2,
    my_enum3
};
typedef EnumM1D<my_enum> MyEnumM1D;

enum criteria_enum
{
	criterion_double,
	criterion_int,
	criterion_unsigned,
	criterion_bool,
	criterion_enum,
	criterion_double_cache,
	criterion_int_cache,
	criterion_unsigned_cache,
	criterion_bool_cache,
	criterion_enum_cache
};

class PR_FLOAT: public UTL_PROPERTY_FLOAT_PM1D
{
public:   
	PR_FLOAT (): UTL_PROPERTY_FLOAT_PM1D(0, UTL_PROPERTY_NORMAL, 1024, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrFloat;

class PR_INT: public UTL_PROPERTY_INT_PM1D
{
public:   
	PR_INT (): UTL_PROPERTY_INT_PM1D(0, UTL_PROPERTY_NORMAL, 1024, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrInt;

class PR_UNSIGNED: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:   
	PR_UNSIGNED (): UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_NORMAL, 1024, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrUnsigned;

class PR_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	PR_BOOL (): UTL_PROPERTY_BOOL_PM1D(0, UTL_PROPERTY_NORMAL, 1024, true) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrBool;

class PR_ENUM: public UTL_PROPERTY_ENUM_PM1D<my_enum>
{
public:   
	PR_ENUM (): UTL_PROPERTY_ENUM_PM1D<my_enum>(0, UTL_PROPERTY_NORMAL, 1024, my_enum1) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrEnum;

TEST(InstantiateProperties)
{
	// This needs to happen here to ensure the drivers are loaded.
	PrFloat = new PR_FLOAT();
	PrInt = new PR_INT();
	PrUnsigned = new PR_UNSIGNED();
	PrBool = new PR_BOOL();
	PrEnum = new PR_ENUM();
}

#ifdef TEST_UTL_SERIALIZER
TEST(PHXSerializerIteratorTest)
{
    // The PHX iterator is in the focus of the test.
    cout << "PHX Serializer iterator test..." << endl;

    PinML         pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML    ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble  (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);
    
    // Define RTVs for the criteria and assign them
    FloatM1D    doublertv   (pins.GetNumPins());
    IntM1D      intrtv      (pins.GetNumPins());
    UnsignedM1D unsignedrtv (pins.GetNumPins());
    BoolM1D     boolrtv     (pins.GetNumPins());
    MyEnumM1D   enumrtv     (pins.GetNumPins());
    doublertv   = 5.5;
    intrtv      = 6;
    unsignedrtv = 7;
    boolrtv     = true;
    enumrtv     = my_enum3;   

    // Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache    (ipins, doublertv);
    PrInt->SetCache      (ipins, intrtv);
    PrUnsigned->SetCache (ipins, unsignedrtv);
    PrBool->SetCache     (ipins, boolrtv);
    PrEnum->SetCache     (ipins, enumrtv);

    // Setup the serializer
    UTL_SERIALIZER serializer (ipins, criteria);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    // Check for an empty iteration loop
    UTL_SERIALIZER_PHX_ITER siter(serializer, true); 
    for (siter.Begin(); !siter.End(); ++siter) // Resolve happens at Begin
    {
        // This should never get executed:
        CHECK_EQUAL (1, 2);
    }
    
    // Reset the serializer and change the RTVs to cause pin serialization:
    serializer.Reset();
    boolrtv[SITE_1][0] = false;     // Will serialize Pin0
    intrtv[SITE_2][1]  = 8;         // Will serialize Pin1
    doublertv.SetValue (2, 6.5);    // Will group Pin2..Pin5 separately from the rest
    doublertv.SetValue (3, 6.5);
    doublertv.SetValue (4, 6.5);
    doublertv.SetValue (5, 6.5);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    // Setup the cache with non-redundant values
    FloatM1D     doublecache   (pins.GetNumPins());
    IntM1D       intcache      (pins.GetNumPins());
    UnsignedM1D  unsignedcache (pins.GetNumPins());
    BoolM1D      boolcache     (pins.GetNumPins());
    MyEnumM1D    enumcache     (pins.GetNumPins());
    doublecache   = 1;
    intcache      = 2;
    unsignedcache = 3;
    boolcache     = false;
    enumcache     = my_enum1;   
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);
    
    start_timer();
    // Test all loops: serial (Pin0, Pin1), parallel (Pin6-Pin15, Pin2-Pin5).
    // Don't update the cache.
    int loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter, ++loop)
    {
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec&   srec  = siter.GetPinSRec();
        utl_IPinML         ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
        
        switch (loop)
        {
            case 1: // Pin0, site 1
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, false);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName(SITE_1)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 2: // Pin0, site 2
            case 3: // Pin0, site 3
            case 4: // Pin0, site 4
            case 5: // Pin0, site 5
            case 6: // Pin0, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName((SITE)loop)))));
                if (loop <= 3)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 7:  // Pin1, site 1
            case 9:  // Pin1, site 3
            case 10: // Pin1, site 4
            case 11: // Pin1, site 5
            case 12: // Pin1, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName((SITE)(loop - 6))))));
                if (loop <= 9)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 8: // Pin1, site 2
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 8);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName(SITE_2)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 13: // Pin6-Pin15, first board - sites 1..3
            case 14: // Pin6-Pin15, second board - sites 4..6
            {
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 6);
                PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 13)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 13)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            }    
            case 15: // Pin2-Pin5, first board - sites 1..3
            case 16: // Pin2-Pin5, second board - sites 4..6
                CHECK_EQUAL (dnew, 6.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 2);
                PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 15)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 15)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
        }
    }
    cout << "    Resolve and iterate and test time, s: " << stop_timer() << endl;    

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    // Manually check if delays are posted by the iterator and waited here:
    UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
    
    // Test the cache for not being updated:
    FloatM1D    doublerd   (pins.GetNumPins());
    IntM1D      intrd      (pins.GetNumPins());
    UnsignedM1D unsignedrd (pins.GetNumPins());
    BoolM1D     boolrd     (pins.GetNumPins());
    MyEnumM1D   enumrd     (pins.GetNumPins());
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);
    CHECK_EQUAL (doublecache,   doublerd);
    CHECK_EQUAL (intcache,      intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache,     boolrd);
    CHECK_EQUAL (enumcache,     enumrd);
    
    start_timer();
    // Iterate just the serial loops. Don't update the cache.
    loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !siter.End(); ++siter, ++loop)
    {
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec& srec  = siter.GetPinSRec();
        utl_IPinML       ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        
        switch (loop)
        {
            case 1: // Pin0, site 1
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, false);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName(SITE_1)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 2: // Pin0, site 2
            case 3: // Pin0, site 3
            case 4: // Pin0, site 4
            case 5: // Pin0, site 5
            case 6: // Pin0, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName((SITE)loop)))));
                if (loop <= 3)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 7:  // Pin1, site 1
            case 9:  // Pin1, site 3
            case 10: // Pin1, site 4
            case 11: // Pin1, site 5
            case 12: // Pin1, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName((SITE)(loop - 6))))));
                if (loop <= 9)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 8: // Pin1, site 2
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 8);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName(SITE_2)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
        }
    }
    cout << "    Iterate serial pins and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 13);
    
    // Test the cache for not being updated:
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);
    CHECK_EQUAL (doublecache,   doublerd);
    CHECK_EQUAL (intcache,      intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache,     boolrd);
    CHECK_EQUAL (enumcache,     enumrd);

    start_timer();
    // Test the parallel loops and update the cache.
    loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS); !siter.End(); ++siter, ++loop)
    {
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec&      srec  = siter.GetPinSRec();
        utl_IPinML            ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        
        switch (loop)
        {
            case 1: // Pin6-Pin15, first board - sites 1..3
            case 2: // Pin6-Pin15, second board - sites 4..6
            {
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 6);
                PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 1)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 1)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            }    
            case 3: // Pin2-Pin5, first board - sites 1..3
            case 4: // Pin2-Pin5, second board - sites 4..6
            {
                CHECK_EQUAL (dnew, 6.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 2);
                PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 3)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 3)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            }    
        }
    }
    cout << "    Iterate parallel groups and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 5);
    
    // Test the cache for being updated from non-scalar RTVs:
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);
    CHECK_EQUAL (doublertv,   doublerd);
    CHECK_EQUAL (intrtv,      intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv,     boolrd);
    CHECK_EQUAL (enumrtv,     enumrd);
    
    // Test the cache update from scalar RTVs:
    serializer.Reset();
    doublertv   = 5.5;
    intrtv      = 6;
    boolrtv     = true;     
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);

    loop = 1;
    for (siter.Begin(); !siter.End(); ++siter, ++loop) {}
    CHECK_EQUAL (loop, 3);

    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);
    CHECK_EQUAL (doublertv,   doublerd);
    CHECK_EQUAL (intrtv,      intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv,     boolrd);
    CHECK_EQUAL (enumrtv,     enumrd);
}

TEST(PHXSerializerPinFilterTest)
{
    // Test if the iterator honors the pin filter:

    cout << "PHX Serializer pin filter test..." << endl;

    PinML         pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML    ipins = UTL_GetInternalPinML(pins);
    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble  (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);
    
    // Define RTVs for the criteria and assign them
    FloatM1D    doublertv   (pins.GetNumPins());
    IntM1D      intrtv      (pins.GetNumPins());
    UnsignedM1D unsignedrtv (pins.GetNumPins());
    BoolM1D     boolrtv     (pins.GetNumPins());
    MyEnumM1D   enumrtv     (pins.GetNumPins());
    doublertv   = 5.5;
    intrtv      = 6;
    unsignedrtv = 7;
    boolrtv     = true;
    enumrtv     = my_enum3;   
    boolrtv[SITE_1][0] = false;     // Will serialize Pin0
    intrtv[SITE_2][1]  = 8;         // Will serialize Pin1
    doublertv.SetValue (2, 6.5);    // Will group Pin2..Pin5 separately from the rest
    doublertv.SetValue (3, 6.5);
    doublertv.SetValue (4, 6.5);
    doublertv.SetValue (5, 6.5);

    // Setup the serializer
    UTL_SERIALIZER serializer (ipins, criteria);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    // Setup the cache with non-redundant values
    FloatM1D    doublecache     (pins.GetNumPins());
    IntM1D      intcache        (pins.GetNumPins());
    UnsignedM1D unsignedcache   (pins.GetNumPins());
    BoolM1D     boolcache       (pins.GetNumPins());
    MyEnumM1D   enumcache       (pins.GetNumPins());
    doublecache   = 1;
    intcache      = 2;
    unsignedcache = 3;
    boolcache     = false;
    enumcache     = my_enum1;   
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);
    
    // Set up a pin filter to exclude Pin7:
    PinML       selected_pins ("All_Pins-Pin7");
    utl_IPinML  selected_ipins = UTL_GetInternalPinML(selected_pins);
    utl_IPinML::SetPinFilter(selected_ipins);
    
    // Test all loops: serial (Pin0, Pin1), parallel (Pin6-Pin15, Pin2-Pin5).
    int loop = 1;
    UTL_SERIALIZER_PHX_ITER siter(serializer); 
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter, ++loop)
    {
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec&         srec     = siter.GetPinSRec();
        utl_IPinML               ipinml     = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        switch (loop)
        {
            case 1: // Pin0, site 1
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, false);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName(SITE_1)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 2: // Pin0, site 2
            case 3: // Pin0, site 3
            case 4: // Pin0, site 4
            case 5: // Pin0, site 5
            case 6: // Pin0, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName((SITE)loop)))));
                if (loop <= 3)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 7:  // Pin1, site 1
            case 9:  // Pin1, site 3
            case 10: // Pin1, site 4
            case 11: // Pin1, site 5
            case 12: // Pin1, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName((SITE)(loop - 6))))));
                if (loop <= 9)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 8: // Pin1, site 2
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 8);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName(SITE_2)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 13: // Pin6-Pin15, first board - sites 1..3
            case 14: // Pin6-Pin15, second board - sites 4..6
            {
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 6);
                PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5+Pin7");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 13)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 13)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            }    
            case 15: // Pin2-Pin5, first board - sites 1..3
            case 16: // Pin2-Pin5, second board - sites 4..6
                CHECK_EQUAL (dnew, 6.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 2);
                PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 15)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res == loopresource);
                if (loop == 15)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
        }
    }

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;
    
    // Restore filter:
    utl_IPinML::UnsetFilter();

    // Test the cache:
    doublertv.SetValue  (7, 1);    
    intrtv.SetValue     (7, 2);    
    unsignedrtv.SetValue(7, 3);    
    boolrtv.SetValue    (7, false);    
    enumrtv.SetValue    (7, my_enum1);    

    FloatM1D    doublerd   (pins.GetNumPins(), 0);
    IntM1D      intrd      (pins.GetNumPins(), 0);
    UnsignedM1D unsignedrd (pins.GetNumPins(), 0);
    BoolM1D     boolrd     (pins.GetNumPins(), true);
    MyEnumM1D   enumrd     (pins.GetNumPins(), my_enum2);
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);

    CHECK_EQUAL (doublertv,   doublerd);
    CHECK_EQUAL (intrtv,      intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv,     boolrd);
    CHECK_EQUAL (enumrtv,     enumrd);
}

TEST(SerializerTesterBusResourceFilterTest) 
{
    cout << "Serializer tester bus resource filter test..." << endl;

    PinML       pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    double      expectValue(1.3034);
    FloatM1D    testFltM1D_value (pins.GetNumPins(), expectValue);
    utl_IPinML  ipins = UTL_GetInternalPinML(pins);

    Core::Resource pinsRsrc = (ipins.GetInternalTesterBusResourceId());
    if (pinsRsrc.getNumSlots() < 2) {
        std::cout<<" Need 2 or more instruments, TesterBus Resource Filter test skipped"<<std::endl;
        CHECK(false);  // Assure an error is flagged.
        return;
    }
    double levelValue;
    UTL_SERIALIZE_CRITERIA TestCriteria;
    TestCriteria.AddDouble(criterion_double, UTL_CRITERION_SCALAR);

    for(Core::SlotRsrcIter slotItr(pinsRsrc); !slotItr.atEnd(); ++slotItr) {
        const Core::Resource &slotRsrcs(*slotItr);

        ipins.FilterToTesterBusRsrc(slotRsrcs);

        UTL_SERIALIZER serializer (ipins, TestCriteria);
        serializer.SetDouble(criterion_double, testFltM1D_value);
        UTL_SERIALIZER_PHX_ITER iter(serializer, true);
        for (iter.Begin(); !iter.End(); ++iter) {
            levelValue = iter.GetNewDoubleValue(criterion_double);
            CHECK_EQUAL(levelValue, expectValue);
            CHECK(slotRsrcs.fullyContains(iter.GetResource()));
        }
    }
}

TEST(PHXSerializerIteratorSiteTest)
{
    // Test if the iterator honors the active sites:

    cout << "PHX Serializer iterator site subset test..." << endl;

    PinML         pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML     ipins = UTL_GetInternalPinML(pins);

    // Exclude site 5:
    Sites saved_sites = ActiveSites;
    RunTime.SetActiveSites (ActiveSites - SITE_5);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble  (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);
    
    // Define RTVs for the criteria and assign them
    FloatM1D     doublertv   (pins.GetNumPins());
    IntM1D       intrtv      (pins.GetNumPins());
    UnsignedM1D  unsignedrtv (pins.GetNumPins());
    BoolM1D      boolrtv     (pins.GetNumPins());
    MyEnumM1D    enumrtv     (pins.GetNumPins());
    doublertv    = 5.5;
    intrtv       = 6;
    unsignedrtv  = 7;
    boolrtv      = true;
    enumrtv      = my_enum3;   

    // Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache       (ipins, doublertv);
    PrInt->SetCache         (ipins, intrtv);
    PrUnsigned->SetCache    (ipins, unsignedrtv);
    PrBool->SetCache        (ipins, boolrtv);
    PrEnum->SetCache        (ipins, enumrtv);

    // Setup the serializer
    UTL_SERIALIZER serializer (ipins, criteria);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    // Check for an empty iteration loop
    UTL_SERIALIZER_PHX_ITER siter(serializer, true); 
    for (siter.Begin(); !siter.End(); ++siter) // Resolve happens at Begin
    {
        // This should never get executed:
        CHECK_EQUAL (1, 2);
    }
    
    // Reset the serializer and change the RTVs to cause pin serializetion:
    serializer.Reset();
    boolrtv[SITE_1][0] = false;     // Will serialize Pin0
    intrtv[SITE_2][1]  = 8;         // Will serialize Pin1
    doublertv.SetValue (2, 6.5);    // Will group Pin2..Pin5 separately from the rest
    doublertv.SetValue (3, 6.5);
    doublertv.SetValue (4, 6.5);
    doublertv.SetValue (5, 6.5);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);
    serializer.SetBool     (criterion_bool,     boolrtv);
    serializer.SetInt      (criterion_enum,     enumrtv);

    // Setup the cache with non-redundant values
    FloatM1D    doublecache     (pins.GetNumPins());
    IntM1D      intcache        (pins.GetNumPins());
    UnsignedM1D unsignedcache   (pins.GetNumPins());
    BoolM1D     boolcache       (pins.GetNumPins());
    MyEnumM1D   enumcache       (pins.GetNumPins());
    doublecache     = 1;
    intcache        = 2;
    unsignedcache   = 3;
    boolcache       = false;
    enumcache       = my_enum1;   
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);
    
    // Test all loops: serial (Pin0, Pin1), parallel (Pin6-Pin15, Pin2-Pin5).
    // Don't update the cache.
    int loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter, ++loop)
    {
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec&         srec     = siter.GetPinSRec();
        utl_IPinML               ipinml     = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        switch (loop)
        {
            case 1: // Pin0, site 1
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, false);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName(SITE_1)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 2: // Pin0, site 2
            case 3: // Pin0, site 3
            case 4: // Pin0, site 4
            case 5: // Pin0, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 0);
                CHECK_EQUAL (ipinml.GetPgid(), 0);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin0").GetChannelName((SITE)((loop < 5) ? loop: 6))))));
                if (loop <= 3)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 6:  // Pin1, site 1
            case 8:  // Pin1, site 3
            case 9:  // Pin1, site 4
            case 10: // Pin1, site 6
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName((SITE)((loop < 10) ? (loop - 5): 6))))));
                if (loop <= 8)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            case 7: // Pin1, site 2
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 8);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 1);
                CHECK_EQUAL (ipinml.GetPgid(), 1);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
                CHECK (res == LTXC::Core::Resource(
                    LTXC::Core::ResourceManager::Reference().getResourceId(
                    (const char*)(PinM("Pin1").GetChannelName(SITE_2)))));
                CHECK (busname.find("IMA0_Slot3") > 0);    
                break;
            case 11: // Pin6-Pin15, first board - sites 1..3
            case 12: // Pin6-Pin15, second board - sites 4..6
            {
                CHECK_EQUAL (dnew, 5.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 6);
                PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 11)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 2))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res.constructMask() == loopresource.constructMask());
                if (loop == 11)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
            }    
            case 13: // Pin2-Pin5, first board - sites 1..3
            case 14: // Pin2-Pin5, second board - sites 4..6
                CHECK_EQUAL (dnew, 6.5);
                CHECK_EQUAL (dold, 1);
                CHECK_EQUAL (inew, 6);
                CHECK_EQUAL (iold, 2);
                CHECK_EQUAL (unew, 7);
                CHECK_EQUAL (uold, 3);
                CHECK_EQUAL (bnew, true);
                CHECK_EQUAL (bold, false);
                CHECK_EQUAL (enew, my_enum3);
                CHECK_EQUAL (eold, my_enum1);
                CHECK_EQUAL (srec.GetPgid(), 2);
                PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), looppins);
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
                LTXC::Core::Resource loopresource;
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                    if (loop == 13)
                    {
                        for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                    else
                    {
                        for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 2))
                            loopresource += LTXC::Core::ResourceManager::Reference().
                                getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    }
                CHECK (res.constructMask() == loopresource.constructMask());
                if (loop == 13)    
                    CHECK (busname.find("IMA0_Slot3") > 0);    
                else
                    CHECK (busname.find("IMA0_Slot4") > 0);    
                break;
        }
    }
    CHECK_EQUAL (loop, 15);

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    // Test the cache update:
    FloatM1D     doublerd   (pins.GetNumPins());
    IntM1D       intrd      (pins.GetNumPins());
    UnsignedM1D  unsignedrd (pins.GetNumPins());
    BoolM1D      boolrd     (pins.GetNumPins());
    MyEnumM1D    enumrd     (pins.GetNumPins());
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);

    // Test the expanding to the loaded sites context:
    {
        SitesContext (LOADED_SITES_TYPE);
        int loop = 1;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter, ++loop)
        {
            LTXC::Core::Resource         loopresource;
            const LTXC::Core::Resource& res = siter.GetResource();
            switch (loop)
            {
                case 14: // Pin6-Pin15, second board - sites 4..6
                {
                    PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5");
                    for (int i = 0; i < looppins.GetNumPins(); ++i)
                       for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                           loopresource += LTXC::Core::ResourceManager::Reference().
                               getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    CHECK (res.constructMask() == loopresource.constructMask());
                    break;
                }    
                case 16: // Pin2-Pin5, second board - sites 4..6
                {
                    PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                    for (int i = 0; i < looppins.GetNumPins(); ++i)
                       for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                           loopresource += LTXC::Core::ResourceManager::Reference().
                               getResourceId((const char*)(looppins[i].GetChannelName(s)));
                    CHECK (res.constructMask() == loopresource.constructMask());
                    break;
                }    
            }
        }
    }

    // Test the restoration of the sites before the context block above:
    loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter, ++loop)
    {
        LTXC::Core::Resource loopresource;
        const LTXC::Core::Resource& res = siter.GetResource();
        switch (loop)
        {
            case 12: // Pin6-Pin15, second board - sites 4..6
            {
                PinML looppins = pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5");
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                   for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 2))
                       loopresource += LTXC::Core::ResourceManager::Reference().
                           getResourceId((const char*)(looppins[i].GetChannelName(s)));
                CHECK (res.constructMask() == loopresource.constructMask());
                break;
            }    
            case 14: // Pin2-Pin5, second board - sites 4..6
            {
                PinML looppins = PinML("Pin2+Pin3+Pin4+Pin5");
                for (int i = 0; i < looppins.GetNumPins(); ++i)
                   for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 2))
                       loopresource += LTXC::Core::ResourceManager::Reference().
                           getResourceId((const char*)(looppins[i].GetChannelName(s)));
                CHECK (res.constructMask() == loopresource.constructMask());
                break;
            }    
        }
    }
    // Restore the sites:        
    RunTime.SetActiveSites (saved_sites);
}

TEST(NegativeSerializerTest) 
{
    cout << "Negative serializer test..." << endl;
    
    PinML         pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML    ipins = UTL_GetInternalPinML(pins);
    
    // Define RTVs for the criteria and assign them
    FloatM1D    doublertv   (pins.GetNumPins());
    IntM1D      intrtv      (pins.GetNumPins());
    UnsignedM1D unsignedrtv (pins.GetNumPins());
    BoolM1D     boolrtv     (pins.GetNumPins());
    MyEnumM1D   enumrtv     (pins.GetNumPins());
    doublertv   = 5.5;
    intrtv      = 6;
    unsignedrtv = 7;
    boolrtv     = true;
    enumrtv     = my_enum3;   

    // Setup the cache with non-redundant values
    FloatM1D    doublecache   (pins.GetNumPins());
    IntM1D      intcache      (pins.GetNumPins());
    UnsignedM1D unsignedcache (pins.GetNumPins());
    BoolM1D     boolcache     (pins.GetNumPins());
    MyEnumM1D   enumcache     (pins.GetNumPins());
    doublecache   = 1;
    intcache      = 2;
    unsignedcache = 3;
    boolcache     = false;
    enumcache     = my_enum1;   
    PrFloat->SetCache         (ipins, doublecache);
    PrInt->SetCache           (ipins, intcache);
    PrUnsigned->SetCache      (ipins, unsignedcache);
    PrBool->SetCache          (ipins, boolcache);
    PrEnum->SetCache          (ipins, enumcache);

    // Negative test: test fails as there are no cache criteria created for GetOldxxx to be used

    {
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble  (criterion_double,  UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt     (criterion_int,     UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool    (criterion_bool,    UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt     (criterion_enum,    UTL_CRITERION_SCALAR, PrEnum);
    
        // Setup the serializer
        UTL_SERIALIZER serializer (ipins, criteria);
        serializer.SetDouble    (criterion_double,   doublertv);
        serializer.SetInt       (criterion_int,      intrtv);
        serializer.SetUnsigned  (criterion_unsigned, unsignedrtv);
        serializer.SetBool      (criterion_bool,     boolrtv);
        serializer.SetInt       (criterion_enum,     enumrtv);

        UTL_SERIALIZER_PHX_ITER siter(serializer); 
        siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum);
    }

#if 1  // Enable this test block after the GetOld*Value() handling is fixed for UTL_CRITERION_CONSTANT
       // - Errors should be reported for each of the GetOld*Value calls in the block below
    {
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble  (criterion_double,   UTL_CRITERION_CONSTANT, PrFloat,    doublertv[SITE_1][0]);
        criteria.AddInt     (criterion_int,      UTL_CRITERION_CONSTANT, PrInt,      intrtv[SITE_1][0]);
        criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_CONSTANT, PrUnsigned, unsignedrtv[SITE_1][0]);
        criteria.AddBool    (criterion_bool,     UTL_CRITERION_CONSTANT, PrBool,     boolrtv[SITE_1][0]);
        criteria.AddInt     (criterion_enum,     UTL_CRITERION_CONSTANT, PrEnum,     enumrtv[SITE_1][0]);
        
        // Setup the serializer
        UTL_SERIALIZER serializer (ipins, criteria);
        UTL_SERIALIZER_PHX_ITER siter(serializer); 
        siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;
  
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum);
    }
#endif
}
#endif

//
// TEST_UTL_SERIALIZER_SCALAR... Conceptually same tests as above modified to use UTL_SERIALIZER_SCALAR
//

#ifdef TEST_UTL_SERIALIZER_SCALAR_ITERATOR
TEST(ScalarPHXSerializerIteratorTest)
{
    // The PHX iterator is the focus of this test.
#ifdef USE_UT_EXTENDED_DEBUG_AIDES
    setenv("VERBOSE", "4", true);
#endif
    cout << "Scalar PHX Serializer iterator test..." << endl;

    PinML      pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const numPins(pins.GetNumPins());
    int const fullSerializeCount(numPins * ActiveSites.GetNumSites());
    int const parallelCount(2); // Slot3, Slot 4 (Broadcast to all slots/segments used by pins, not a minimal subset of slots/segments)
    int loop;

    // Define RTVs for the criteria
    FloatM1D    doublertv   (numPins);
    IntM1D      intrtv      (numPins);
    UnsignedM1D unsignedrtv (numPins);
    BoolM1D     boolrtv     (numPins);
    MyEnumM1D   enumrtv     (numPins);

    FloatM1D    doublecache   (numPins);
    IntM1D      intcache      (numPins);
    UnsignedM1D unsignedcache (numPins);
    BoolM1D     boolcache     (numPins);
    MyEnumM1D   enumcache     (numPins);

    // Define buffers for checking cache updated or not
    FloatM1D    doublerd   (numPins);
    IntM1D      intrd      (numPins);
    UnsignedM1D unsignedrd (numPins);
    BoolM1D     boolrd     (numPins);
    MyEnumM1D   enumrd     (numPins);

    { // Context for Empty Iteration loop tests and Parallel Group (broadcast) tests
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt      (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool     (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt      (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
        criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);

        // Assign RTVs for the criteria and cache
        doublertv   = doublecache   = 5.5;
        intrtv      = intcache      = 6;
        unsignedrtv = unsignedcache = 7;
        boolrtv     = boolcache     = true;
        enumrtv     = enumcache     = my_enum3;

        // Set the property cache to the same values to make all RTVs redundant
        PrFloat->SetCache    (ipins, doublertv);
        PrInt->SetCache      (ipins, intrtv);
        PrUnsigned->SetCache (ipins, unsignedrtv);
        PrBool->SetCache     (ipins, boolrtv);
        PrEnum->SetCache     (ipins, enumrtv);

        // Setup the serializer :
        //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);
        serializer.SetDouble   (criterion_double,   doublertv[SITE_1][0]);
        serializer.SetInt      (criterion_int,      intrtv[SITE_1][0]);
        serializer.SetUnsigned (criterion_unsigned, unsignedrtv[SITE_1][0]);
        serializer.SetBool     (criterion_bool,     boolrtv[SITE_1][0]);
        serializer.SetInt      (criterion_enum,     enumrtv[SITE_1][0]);

        UTL_SERIALIZER_PHX_ITER siter(serializer, true);

        // Check for an empty iteration loop
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            // This should never get executed:
            CHECK_EQUAL (1, 2);
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (empty, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (0, loop);

        serializer.Reset();
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, true); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            // This should never get executed:
            CHECK_EQUAL (1, 2);
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (empty, cache update enabled) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (0, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        // Reset the serializer and change the cache to be different than the RTVs to cause serialization:
        serializer.Reset();

        // Setup the cache with non-redundant values for all pins
        //  Note: Behavior of GetOld*Value is to return value of the first instance (groups first pin, first site)
        SITE testsite = SITE_1;  // test failures will be reported if this is not SITE_1
        doublecache[testsite]   = -2.5;
        intcache[testsite]      = -4;
        unsignedcache[testsite] = 4;
        PrFloat->SetCache    (ipins, doublecache);
        PrInt->SetCache      (ipins, intcache);
        PrUnsigned->SetCache (ipins, unsignedcache);

        start_timer();
        // Test All loops: only parallel groups should result for both boards
        // Don't update the cache. New values should match the RTV; Old values should match the cache.
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int_cache);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum_cache);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[testsite][0],     dnew);
            CHECK_EQUAL (doublecache[testsite][0],   dold);
            CHECK_EQUAL (intrtv[testsite][0],        inew);
            CHECK_EQUAL (intcache[testsite][0],      iold);
            CHECK_EQUAL (unsignedrtv[testsite][0],   unew);
            CHECK_EQUAL (unsignedcache[testsite][0], uold);
            CHECK_EQUAL (boolrtv[testsite][0],       bnew);
            CHECK_EQUAL (boolcache[testsite][0],     bold);
            CHECK_EQUAL (enumrtv[testsite][0],       enew);
            CHECK_EQUAL (enumcache[testsite][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);    
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }    
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (parallel group, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        serializer.Reset();

        start_timer();
        // Test Parallel loops: only parallel groups should result for both boards
        // Don't update the cache. New values should match the RTV; Old values should match the cache.
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int_cache);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum_cache);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[testsite][0],     dnew);
            CHECK_EQUAL (doublecache[testsite][0],   dold);
            CHECK_EQUAL (intrtv[testsite][0],        inew);
            CHECK_EQUAL (intcache[testsite][0],      iold);
            CHECK_EQUAL (unsignedrtv[testsite][0],   unew);
            CHECK_EQUAL (unsignedcache[testsite][0], uold);
            CHECK_EQUAL (boolrtv[testsite][0],       bnew);
            CHECK_EQUAL (boolcache[testsite][0],     bold);
            CHECK_EQUAL (enumrtv[testsite][0],       enew);
            CHECK_EQUAL (enumcache[testsite][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate (parallel group, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        // Reset the serializer and change the bool and enum cache to be different than the RTVs to cause serialization:
        serializer.Reset();

        boolcache[testsite] = false;
        enumcache[testsite] = my_enum2;
        PrBool->SetCache    (ipins, boolcache);
        PrEnum->SetCache    (ipins, enumcache);

        start_timer();
        // Test Parallel loops: only parallel groups should result for both boards
        // Update the cache. New values should match the RTV; Old values should match the cache.
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, true); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int_cache);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum_cache);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[testsite][0],     dnew);
            CHECK_EQUAL (doublecache[testsite][0],   dold);
            CHECK_EQUAL (intrtv[testsite][0],        inew);
            CHECK_EQUAL (intcache[testsite][0],      iold);
            CHECK_EQUAL (unsignedrtv[testsite][0],   unew);
            CHECK_EQUAL (unsignedcache[testsite][0], uold);
            CHECK_EQUAL (boolrtv[testsite][0],       bnew);
            CHECK_EQUAL (boolcache[testsite][0],     bold);
            CHECK_EQUAL (enumrtv[testsite][0],       enew);
            CHECK_EQUAL (enumcache[testsite][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate (parallel group, cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
 
        CHECK_EQUAL (doublertv,   doublerd);
        CHECK_EQUAL (intrtv,      intrd);
        CHECK_EQUAL (unsignedrtv, unsignedrd);
        CHECK_EQUAL (boolrtv,     boolrd);
        CHECK_EQUAL (enumrtv,     enumrd);
    }

    // Now focus on full pin/site serialization oriented testing
    { // Context for Serial Group (full per pin per site serialization) tests
        // Assign non-homogeneous values to the cache
        doublecache   = 5.5;
        intcache      = 6;
        unsignedcache = 7;
        boolcache     = true;
        enumcache     = my_enum3;

        //  Note: Behavior of GetOld*Value is to return value of the first instance (groups first pin, first site)
        SITE testsite = SITE_1;  // test failures will be reported if this is not SITE_1
        doublecache[testsite]   = -1.5;
        intcache[testsite]      = -1;
        unsignedcache[testsite] = 1;
        boolcache[testsite]     = false;
        enumcache[testsite]     = my_enum1;
        testsite = SITE_4;
        doublecache[testsite]   = -4.25;
        intcache[testsite]      = -4;
        unsignedcache[testsite] = 4;
        boolcache[testsite]     = false;
        enumcache[testsite]     = my_enum2;

        PrFloat->SetCache    (ipins, doublecache);
        PrInt->SetCache      (ipins, intcache);
        PrUnsigned->SetCache (ipins, unsignedcache);
        PrBool->SetCache     (ipins, boolcache);
        PrEnum->SetCache     (ipins, enumcache);

        // Assign RTVs for criterion to cause full serialization
        // rtv all site are set to SITE_1 value except for doublertv
        doublertv   = -5.5;
        intrtv = -1; unsignedrtv = 1; boolrtv = false, enumrtv = my_enum1;  // should be = first site cache value
        // Set the criteria to enable redundant checking
        UTL_SERIALIZE_CRITERIA criteria(true);  // false will also result in full serialization loop
        criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt      (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool     (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt      (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
        criteria.AddDouble   (criterion_double_cache, UTL_CRITERION_SCALAR, PrFloat);

        // Setup the serializer :
        //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

        serializer.SetDouble(criterion_double, doublertv[SITE_1][0]);

        UTL_SERIALIZER_PHX_ITER siter(serializer, true);

        // Test all loops: only Serial Group mode should result (full serialization of all pins & sites should occur)
        // Don't Update the cache.
        // Except for PrFloat (aka double), New values should match [first active site][first unfiltered pin index]; Old values should match the cache.
        // For PrFloat, New value should match doublertv; Old values should match the doublecache [-1.5, 5.5, 5.5, -4.25, 5.5, 5.5].
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
            // TODO : Determine which remaining items to check based on debug output that was generated
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate scalar criteria All (full serialization, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (fullSerializeCount, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        // Reset the serializer to prepare for resolving once again
        // - result should be same as above for old and new
        serializer.Reset();

        // Test only Serial Group mode: full serialization of all pins & sites should occur
        // Don't Update the cache. New values should match [first active site][first unfiltered pin index]; Old values should match the cache.
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
            // TODO : Determine which remaining items to check based on debug output that was generated
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate (full serialization, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (fullSerializeCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        // Reset the serializer to prepare for resolving once again
        serializer.Reset();

        // Test All Group mode: full serialization of all pins & sites should occur
        // Update the cache. New values should match [first active site][first unfiltered pin index]; Old values should match the cache.
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, true); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
            // TODO : Determine which remaining items to check based on debug output that was generated
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (full serialization, cache update enabled) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (fullSerializeCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        // Only double criteria has rtv, the rest do not call set, no rtv, so cache not updated
        CHECK_EQUAL (doublertv,     doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);
    }

    // Test the constant criteria behaviors:

    { // Context for Empty Iteration loop tests and Parallel Group (broadcast) tests
        // Assign RTVs for the criteria and cache
        doublertv   = doublecache   = 5.5;
        intrtv      = intcache      = 6;
        unsignedrtv = unsignedcache = 7;
        boolrtv     = boolcache     = true;
        enumrtv     = enumcache     = my_enum3;

        PrFloat->SetCache    (ipins, doublertv);
        PrInt->SetCache      (ipins, intrtv);
        PrUnsigned->SetCache (ipins, unsignedrtv);
        PrBool->SetCache     (ipins, boolrtv);
        PrEnum->SetCache     (ipins, enumrtv);

        // Set the criteria to the same values to cause redundant condition
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble   (criterion_double,   UTL_CRITERION_CONSTANT, PrFloat,    doublertv[SITE_1][0]);
        criteria.AddInt      (criterion_int,      UTL_CRITERION_CONSTANT, PrInt,      intrtv[SITE_1][0]);
        criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_CONSTANT, PrUnsigned, unsignedrtv[SITE_1][0]);
        criteria.AddBool     (criterion_bool,     UTL_CRITERION_CONSTANT, PrBool,     boolrtv[SITE_1][0]);
        criteria.AddInt      (criterion_enum,     UTL_CRITERION_CONSTANT, PrEnum,     enumrtv[SITE_1][0]);
        criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);

        // Setup the serializer :
        //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

        UTL_SERIALIZER_PHX_ITER siter(serializer, true);

        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            // This should never get executed:
            CHECK_EQUAL (1, 2);
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate constant criteria All (empty, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (0, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        serializer.Reset();
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, true); !siter.End(); ++siter) // Resolve happens at Begin
        {
            ++loop;
            // This should never get executed:
            CHECK_EQUAL (1, 2);
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate constant criteria All (empty, cache update enabled) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (0, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        // Reset the serializer and change the cache to be different than the constant criteria to cause serialization:
        serializer.Reset();

        // Setup the cache with non-redundant values for all pins
        //  Note: Behavior of GetOld*Value is to return value of the first instance (groups first pin, first site)
        doublecache   = 2.75;
        intcache      = -11;
        unsignedcache = 100;
        boolcache     = false;
        enumcache     = my_enum2;

        // Update the property cache
        PrFloat->SetCache    (ipins, doublecache);
        PrInt->SetCache      (ipins, intcache);
        PrUnsigned->SetCache (ipins, unsignedcache);
        PrBool->SetCache     (ipins, boolcache);
        PrEnum->SetCache     (ipins, enumcache);

        // Test All loops: only parallel groups should result for both boards
        // Update the cache. New values should match the constant criteria; Old values should match the cache.
        start_timer();
        loop = 0;

        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, true); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int_cache);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum_cache);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[SITE_1][0],     dnew);
            CHECK_EQUAL (doublecache[SITE_1][0],   dold);
            CHECK_EQUAL (intrtv[SITE_1][0],        inew);
            CHECK_EQUAL (intcache[SITE_1][0],      iold);
            CHECK_EQUAL (unsignedrtv[SITE_1][0],   unew);
            CHECK_EQUAL (unsignedcache[SITE_1][0], uold);
            CHECK_EQUAL (boolrtv[SITE_1][0],       bnew);
            CHECK_EQUAL (boolcache[SITE_1][0],     bold);
            CHECK_EQUAL (enumrtv[SITE_1][0],       enew);
            CHECK_EQUAL (enumcache[SITE_1][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All constant criteria (parallel group, cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublertv,   doublerd);
        CHECK_EQUAL (intrtv,      intrd);
        CHECK_EQUAL (unsignedrtv, unsignedrd);
        CHECK_EQUAL (boolrtv,     boolrd);
        CHECK_EQUAL (enumrtv,     enumrd);
    }

    { // Context for Parallel Iteration loop tests where the criteria do not have associated properties
        // Assign values for the cache and criteria
        doublecache   = 5.5;
        intcache      = 6;
        unsignedcache = 7;
        boolcache     = true;
        enumcache     = my_enum3;

        // Initialize the property cache
        PrFloat->SetCache    (ipins, doublecache);
        PrInt->SetCache      (ipins, intcache);
        PrUnsigned->SetCache (ipins, unsignedcache);
        PrBool->SetCache     (ipins, boolcache);
        PrEnum->SetCache     (ipins, enumcache);

        // Setup constant criteria values that will be non-redundant with the cache values
        doublertv   = 2.75;
        intrtv      = -12;
        unsignedrtv = 3;
        boolrtv     = false;
        enumrtv     = my_enum2;

        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble   (criterion_double,   UTL_CRITERION_CONSTANT, NULL, doublertv[SITE_1][0]);
        criteria.AddInt      (criterion_int,      UTL_CRITERION_CONSTANT, NULL, intrtv[SITE_1][0]);
        criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_CONSTANT, NULL, unsignedrtv[SITE_1][0]);
        criteria.AddBool     (criterion_bool,     UTL_CRITERION_CONSTANT, NULL, boolrtv[SITE_1][0]);
        criteria.AddInt      (criterion_enum,     UTL_CRITERION_CONSTANT, NULL, enumrtv[SITE_1][0]);

        // Setup the serializer :
        //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

        UTL_SERIALIZER_PHX_ITER siter(serializer, true);

        // Test All loops: only parallel groups should result for both boards
        // Don't update the cache (there are no properties associated with the criteria).
        // New values should match the constant criteria; Trying to GetOld*Values will cause a crash since there are no properties!
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            int      inew = siter.GetNewIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(New):(" << dnew << ")"
                 << "  I(New):(" << inew << ")"
                 << "  U(New):(" << unew << ")"
                 << "  B(New):(" << bnew << ")"
                 << "  E(New):(" << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[SITE_1][0],     dnew);
            CHECK_EQUAL (intrtv[SITE_1][0],        inew);
            CHECK_EQUAL (unsignedrtv[SITE_1][0],   unew);
            CHECK_EQUAL (boolrtv[SITE_1][0],       bnew);
            CHECK_EQUAL (enumrtv[SITE_1][0],       enew);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All constant criteria (parallel group, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        serializer.Reset();

        // Test All loops: only parallel groups should result for both boards
        // Update the cache should be a no-op (there are no properties associated with the criteria).
        // New values should match the constant criteria; Trying to GetOld*Values will cause a crash since there are no properties!
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, true); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            int      inew = siter.GetNewIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(New):(" << dnew << ")"
                 << "  I(New):(" << inew << ")"
                 << "  U(New):(" << unew << ")"
                 << "  B(New):(" << bnew << ")"
                 << "  E(New):(" << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[SITE_1][0],     dnew);
            CHECK_EQUAL (intrtv[SITE_1][0],        inew);
            CHECK_EQUAL (unsignedrtv[SITE_1][0],   unew);
            CHECK_EQUAL (boolrtv[SITE_1][0],       bnew);
            CHECK_EQUAL (enumrtv[SITE_1][0],       enew);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All constant criteria (parallel group, cache update enabled) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);
    }

#if 1
    // Once support for constant criteria with no associated property and no RTV is fixed
    // (crashes in CheckRedundantFromScalarCache and CheckScalarCacheNoRedundancy)
    // Then finish developing/bringing-up/debugging this test
    { // Context for Parallel Iteration loop tests where some of the criteria do have associated properties
        // Assign values for the cache and criteria
        doublecache   = 5.5;
        intcache      = 6;
        unsignedcache = 7;
        boolcache     = true;
        enumcache     = my_enum3;

        // Initialize the property cache
        PrFloat->SetCache    (ipins, doublecache);
        PrInt->SetCache      (ipins, intcache);
        PrUnsigned->SetCache (ipins, unsignedcache);
        PrBool->SetCache     (ipins, boolcache);
        PrEnum->SetCache     (ipins, enumcache);

        // Setup criteria values that will be non-redundant with the cache values
        doublertv   = 2.75;
        intrtv      = -12;
        unsignedrtv = 3;
        boolrtv     = false;
        enumrtv     = my_enum2;

        unsigned const urtvOverride(5);

        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR,   PrFloat, doublertv[SITE_1][0]);
        criteria.AddInt      (criterion_int,      UTL_CRITERION_CONSTANT, PrInt,   intrtv[SITE_1][0]);
        criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR,   NULL,    unsignedrtv[SITE_1][0]);
        criteria.AddBool     (criterion_bool,     UTL_CRITERION_CONSTANT, NULL,    boolrtv[SITE_1][0]);
        criteria.AddInt      (criterion_enum,     UTL_CRITERION_CONSTANT, PrEnum,  enumrtv[SITE_1][0]);
        criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
        //criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);

        // Setup the serializer :
        //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

        serializer.SetDouble   (criterion_double,   doublertv[SITE_1][0]);
        serializer.SetUnsigned (criterion_unsigned, urtvOverride);

        UTL_SERIALIZER_PHX_ITER siter(serializer, true);

        // Test All loops: only parallel groups should result for both boards
        // Don't update the cache. New values should match the rtv's used by the criteria;
        //  Old values of criteria with properties should match the cache.
        //  Don't try to access old values of criteria without properties (avoids crash).
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(New):(" << unew << ")"
                 << "  B(New):(" << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[SITE_1][0],     dnew);
            CHECK_EQUAL (doublecache[SITE_1][0],   dold);
            CHECK_EQUAL (intrtv[SITE_1][0],        inew);
            CHECK_EQUAL (intcache[SITE_1][0],      iold);
            CHECK_EQUAL (urtvOverride,             unew);  // The Set() value overrides the value from the Add()
            CHECK_EQUAL (boolrtv[SITE_1][0],       bnew);
            CHECK_EQUAL (enumrtv[SITE_1][0],       enew);
            CHECK_EQUAL (enumcache[SITE_1][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All scalar & constant criteria (parallel group, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for not being updated:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublecache,   doublerd);
        CHECK_EQUAL (intcache,      intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumcache,     enumrd);

        serializer.Reset();

        serializer.SetDouble   (criterion_double,   doublertv[SITE_1][0]);
        serializer.SetUnsigned (criterion_unsigned, urtvOverride);

        // Test All loops: only parallel groups should result for both boards
        // Update the cache. New values should match the rtv's used by the criteria;
        //  Old values of criteria with properties should match the cache.
        //  Don't try to access old values of criteria without properties (avoids crash).
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, true); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(New):(" << unew << ")"
                 << "  B(New):(" << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            CHECK_EQUAL (ipins.GetPgid(), ipinml.GetPgid());
            CHECK_EQUAL (pins, UTL_GetPinMLFromPgid(ipinml.GetPgid()));
            CHECK_EQUAL (doublertv[SITE_1][0],     dnew);
            CHECK_EQUAL (doublecache[SITE_1][0],   dold);
            CHECK_EQUAL (intrtv[SITE_1][0],        inew);
            CHECK_EQUAL (intcache[SITE_1][0],      iold);
            CHECK_EQUAL (urtvOverride,             unew);  // The Set() value overrides the value from the Add()
            CHECK_EQUAL (boolrtv[SITE_1][0],       bnew);
            CHECK_EQUAL (enumrtv[SITE_1][0],       enew);
            CHECK_EQUAL (enumcache[SITE_1][0],     eold);

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All scalar & constant criteria (parallel group, cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (parallelCount, loop);

        start_timer();
        // Manually check if delays are posted by the iterator and waited here:
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(0);
        cout << "    Amount of delay posted by the iteration, s: " << stop_timer() << endl;

        // Test the cache for being updated only for criteria that had associated properties:
        PrFloat->Get    (ipins, doublerd);
        PrInt->Get      (ipins, intrd);
        PrUnsigned->Get (ipins, unsignedrd);
        PrBool->Get     (ipins, boolrd);
        PrEnum->Get     (ipins, enumrd);
        CHECK_EQUAL (doublertv,     doublerd);
        CHECK_EQUAL (intrtv,        intrd);
        CHECK_EQUAL (unsignedcache, unsignedrd);
        CHECK_EQUAL (boolcache,     boolrd);
        CHECK_EQUAL (enumrtv,       enumrd);
    }
#endif
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_PIN_FILTER_SERIAL
TEST(ScalarPHXSerializerSerialPinFilterTest)
{
    // Test if the iterator honors the pin filter:
    cout << "Scalar PHX Serializer serial pin filter test..." << endl;

    PinML      pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const  numPins(pins.GetNumPins());
    int const fullSerializeCount(numPins * ActiveSites.GetNumSites());

    UTL_SERIALIZE_CRITERIA criteria(false);  // false should cause full serialization per pin/site to occur
    criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);

    // Define RTVs for the criteria and assign them
    FloatM1D    doublertv   (numPins);
    IntM1D      intrtv      (numPins);
    UnsignedM1D unsignedrtv (numPins);
    BoolM1D     boolrtv     (numPins);
    MyEnumM1D   enumrtv     (numPins);
    doublertv   = 5.5;
    intrtv      = 6;
    unsignedrtv = 7;
    boolrtv     = true;
    enumrtv     = my_enum3;

    // Setup the serializer
    //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
    UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

    UTL_SERIALIZER_PHX_ITER siter(serializer);

    // Setup the cache with non-redundant values
    FloatM1D    doublecache   (numPins, 1);
    IntM1D      intcache      (numPins, 2);
    UnsignedM1D unsignedcache (numPins, 3);
    BoolM1D     boolcache     (numPins, false);
    MyEnumM1D   enumcache     (numPins, my_enum1);
    doublecache[SITE_1][0]   = doublertv[SITE_1][0];
    intcache[SITE_1][0]      = intrtv[SITE_1][0];
    unsignedcache[SITE_1][0] = unsignedrtv[SITE_1][0];
    boolcache[SITE_1][0]     = boolrtv[SITE_1][0];
    enumcache[SITE_1][0]     = enumrtv[SITE_1][0];
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);

    // Set up a pin filter to exclude Pin7:
    PinM        excluded_pin ("Pin7");
    PinML       selected_pins (pins - excluded_pin);
    utl_IPinML  selected_ipins = UTL_GetInternalPinML(selected_pins);
    utl_IPinML::SetPinFilter(selected_ipins);
    int const numFilteredPins(selected_pins.GetNumPins());
    int const excludedPinIdx(pins.Find(excluded_pin));
    int const  filteredSerialCount(numFilteredPins * ActiveSites.GetNumSites());

    LTXC::Core::Resource excludedRsrc;
    for ( SITE s = SITE_1; s <= SITE_6; s = (SITE)(s + 1) ) {
        excludedRsrc +=
                LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[excludedPinIdx].GetChannelName(s)));
    }

    // Test all loops: only serial groups should result. each group should not contain pin7 resources.
    // The new value should match ([first active site][first unfiltered pin index]) and the old value should match the cache.
    // Update the cache. The result should be the old value for all pins except pin7 which should be its original cache values.
    start_timer();
    int loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter)
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue  (criterion_double);
        double   dold = siter.GetOldDoubleValue  (criterion_double);
        int      inew = siter.GetNewIntValue     (criterion_int);
        int      iold = siter.GetOldIntValue     (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue    (criterion_bool);
        bool     bold = siter.GetOldBoolValue    (criterion_bool);
        int      enew = siter.GetNewIntValue     (criterion_enum);
        int      eold = siter.GetOldIntValue     (criterion_enum);
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        const utl_PinSRec&          srec    = siter.GetPinSRec();
        utl_IPinML                  ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
        // Check that the serialized result does not include the excluded pin
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));

        // TODO : Determine which remaining items to check based on debug output that was generated
//        switch (loop)
//        {
//        }
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (full serialization, cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (filteredSerialCount, loop);

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    // Restore filter:
    utl_IPinML::UnsetFilter();

    // Test the cache:
    doublertv.SetValue   (7, 1);
    intrtv.SetValue      (7, 2);
    unsignedrtv.SetValue (7, 3);
    boolrtv.SetValue     (7, false);
    enumrtv.SetValue     (7, my_enum1);

    FloatM1D    doublerd   (numPins, 0);
    IntM1D      intrd      (numPins, 0);
    UnsignedM1D unsignedrd (numPins, 0);
    BoolM1D     boolrd     (numPins, true);
    MyEnumM1D   enumrd     (numPins, my_enum2);
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);

    CHECK_EQUAL (doublertv,   doublerd);
    CHECK_EQUAL (intrtv,      intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv,     boolrd);
    CHECK_EQUAL (enumrtv,     enumrd);
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_PIN_FILTER_PARALLEL
TEST(ScalarPHXSerializerParallelPinFilterTest)
{
    // Test if the iterator honors the pin filter:
#ifdef USE_UT_EXTENDED_DEBUG_AIDES
    setenv("VERBOSE", "4", true);
#endif
    cout << "Scalar PHX Serializer parallel pin filter test..." << endl;

    PinML      pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const  numPins(pins.GetNumPins());
    int const  parallelCount(2);          // Slot3 + Slot 4

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble 	 (criterion_double_cache, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	   (criterion_int_cache, 	    UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	   (criterion_bool_cache, 	  UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	   (criterion_enum_cache, 	  UTL_CRITERION_SCALAR, PrEnum);
    
    // Define RTVs for the criteria and assign them
    FloatM1D    doublertv   (numPins);
    IntM1D      intrtv      (numPins);
    UnsignedM1D unsignedrtv (numPins);
    BoolM1D     boolrtv     (numPins);
    MyEnumM1D   enumrtv     (numPins);
    doublertv   = 5.5;
    intrtv      = 6;
    unsignedrtv = 7;
    boolrtv     = true;
    enumrtv     = my_enum3;   

    // Setup the serializer
    //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
    UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);
    serializer.SetDouble   (criterion_double,   doublertv[SITE_1][0]);
    serializer.SetInt      (criterion_int,      intrtv[SITE_2][1]);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv[SITE_1][0]);
    serializer.SetBool     (criterion_bool,     boolrtv[SITE_1][0]);
    serializer.SetInt      (criterion_enum,     enumrtv[SITE_1][0]);

    UTL_SERIALIZER_PHX_ITER siter(serializer);

    // Setup the cache with non-redundant values
    FloatM1D    doublecache   (numPins);
    IntM1D      intcache      (numPins);
    UnsignedM1D unsignedcache (numPins);
    BoolM1D     boolcache     (numPins);
    MyEnumM1D   enumcache     (numPins);
    doublecache   = 1;
    intcache      = 2;
    unsignedcache = 3;
    boolcache     = false;
    enumcache     = my_enum1;   
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);
    
    // Set up a pin filter to exclude Pin7:
    PinM        excluded_pin ("Pin7");
    PinML       selected_pins (pins - excluded_pin);
    utl_IPinML  selected_ipins = UTL_GetInternalPinML(selected_pins);
    utl_IPinML::SetPinFilter(selected_ipins);
    int const numFilteredPins(selected_pins.GetNumPins());
    int const excludedPinIdx(pins.Find(excluded_pin));
    
    LTXC::Core::Resource excludedRsrc;
    for ( SITE s = SITE_1; s <= SITE_6; s = (SITE)(s + 1) ) {
        excludedRsrc +=
                LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[excludedPinIdx].GetChannelName(s)));
    }

    // Test all loops: only parallel groups should result. each group should not contain pin7 resources.
    // The new value should match the RTV and the old value should match the cache from the first pin/site of the group.
    // Update the cache. The result should be the RTV's for all pins except pin7 which should be its original cache values.
    start_timer();
    int loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter)
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double_cache);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum_cache);
        const utl_PinSRec& srec = siter.GetPinSRec();
        utl_IPinML ipinml       = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
        // Check that the serialized result does not include the excluded pin
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));

        // TODO : Determine which remaining items to check based on debug output that was generated
//        switch (loop)
//        {
//        }
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (parallel groups, cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (parallelCount, loop);
    
    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    // Restore filter:
    utl_IPinML::UnsetFilter();

    // Test the cache:
    doublertv.SetValue   (7, 1);    
    intrtv.SetValue      (7, 2);    
    unsignedrtv.SetValue (7, 3);    
    boolrtv.SetValue     (7, false);    
    enumrtv.SetValue     (7, my_enum1);    

    FloatM1D    doublerd   (numPins, 0);
    IntM1D      intrd      (numPins, 0);
    UnsignedM1D unsignedrd (numPins, 0);
    BoolM1D     boolrd     (numPins, true);
    MyEnumM1D   enumrd     (numPins, my_enum2);
    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);

    CHECK_EQUAL (doublertv,   doublerd);
    CHECK_EQUAL (intrtv,      intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv,     boolrd);
    CHECK_EQUAL (enumrtv,     enumrd);
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_TESTERBUS_RESOURCE_FILTER
TEST(ScalarSerializerTesterBusResourceFilterTest) 
{
    cout << "Scalar Serializer TesterBus Resource Filter test..." << endl;

    PinML        pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    double const expectValue(1.3034);
    double       test_value (expectValue);
    utl_IPinML   ipins = UTL_GetInternalPinML(pins);

    Core::Resource pinsRsrc = (ipins.GetInternalTesterBusResourceId());
    if (pinsRsrc.getNumSlots() < 2) {
        std::cout<<" Need 2 or more instruments, TesterBus Resource Filter test skipped"<<std::endl;
        CHECK(false);  // Assure an error is flagged.
        return;
    }
    double levelValue;
    UTL_SERIALIZE_CRITERIA TestCriteria;
    TestCriteria.AddDouble(criterion_double, UTL_CRITERION_SCALAR);

    for(Core::SlotRsrcIter slotItr(pinsRsrc); !slotItr.atEnd(); ++slotItr) {
        const Core::Resource &slotRsrcs(*slotItr);

        ipins.FilterToTesterBusRsrc(slotRsrcs);

        UTL_SERIALIZER_SCALAR serializer (ipins, TestCriteria);
        serializer.SetDouble(criterion_double, test_value);
        UTL_SERIALIZER_PHX_ITER iter(serializer, true);
        for (iter.Begin(); !iter.End(); ++iter) {
            levelValue = iter.GetNewDoubleValue(criterion_double);
            CHECK_EQUAL(levelValue, expectValue);
            CHECK(slotRsrcs.fullyContains(iter.GetResource()));
        }
    }
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_ITERATOR_SITE_SERIAL
TEST(ScalarPHXSerializerIteratorSiteSerialTest)
{
    // Test if the iterator honors the active sites:

    cout << "Scalar PHX Serializer iterator serial site subset test..." << endl;
    int loop;

    PinML      pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const numPins(pins.GetNumPins());
    int const fullSerializeCount(numPins * ActiveSites.GetNumSites());

    // Setup the cache with non-redundant values
    FloatM1D    doublecache   (numPins, 5.5);
    IntM1D      intcache      (numPins, 6);
    UnsignedM1D unsignedcache (numPins, 7);
    BoolM1D     boolcache     (numPins, true);
    MyEnumM1D   enumcache     (numPins, my_enum3);
    doublecache[SITE_1]   = 1;
    intcache[SITE_1]      = 2;
    unsignedcache[SITE_1] = 3;
    boolcache[SITE_1]     = false;
    enumcache[SITE_1]     = my_enum1;
    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);

    // Exclude a site:
    SITE excludedSite = SITE_5;
    Sites saved_sites = ActiveSites;

    LTXC::Core::Resource excludedRsrc;
    for (int i = 0; i < numPins; ++i) {
        excludedRsrc +=
            LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(excludedSite)));
    }

    RunTime.SetActiveSites (ActiveSites - excludedSite);
    int const excludedSiteSerializeCount(numPins * ActiveSites.GetNumSites());

    UTL_SERIALIZE_CRITERIA criteria(false);  // false will enable full serialization to occur
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    
    // Setup the serializer
    //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
    UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);

    UTL_SERIALIZER_PHX_ITER siter(serializer, true);

    // Test all loops: serial group for each pin&site excluding the site that was excluded should result
    // Don't update the cache.
    start_timer();
    loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter) // Resolve happens at Begin
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue  (criterion_double);
        double   dold = siter.GetOldDoubleValue  (criterion_double);
        int      inew = siter.GetNewIntValue     (criterion_int);
        int      iold = siter.GetOldIntValue     (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue    (criterion_bool);
        bool     bold = siter.GetOldBoolValue    (criterion_bool);
        int      enew = siter.GetNewIntValue     (criterion_enum);
        int      eold = siter.GetOldIntValue     (criterion_enum);
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        const utl_PinSRec&          srec    = siter.GetPinSRec();
        utl_IPinML                  ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
        // Check that the serialized pin is not from the excluded site
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));
        // TODO : Determine which remaining items to check based on debug output that was generated
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All limited sites (full serialization, no cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (excludedSiteSerializeCount, loop);

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    {
        // Reset the serializer
        //serializer.Reset();

        // Test expanding the sites to the loaded sites context:
        SitesContext (LOADED_SITES_TYPE);
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                    << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                            (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                            << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                    << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                    << "  I(Old, New):(" << iold << " , " << inew << ")"
                    << "  U(Old, New):(" << uold << " , " << unew << ")"
                    << "  B(Old, New):(" << bold << " , " << bnew << ")"
                    << "  E(Old, New):(" << eold << " , " << enew << ")"
                    << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
            // TODO : Determine which remaining items to check based on debug output that was generated
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (full serialization, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (fullSerializeCount, loop);
    }

    // Reset the serializer
    //serializer.Reset();

    // Test the restoration of the sites to before the context block above (site once again excluded):
    start_timer();
    loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter)
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue  (criterion_double);
        double   dold = siter.GetOldDoubleValue  (criterion_double);
        int      inew = siter.GetNewIntValue     (criterion_int);
        int      iold = siter.GetOldIntValue     (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue    (criterion_bool);
        bool     bold = siter.GetOldBoolValue    (criterion_bool);
        int      enew = siter.GetNewIntValue     (criterion_enum);
        int      eold = siter.GetOldIntValue     (criterion_enum);
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        const utl_PinSRec&          srec    = siter.GetPinSRec();
        utl_IPinML                  ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::SERIAL_GROUP, mode);
        // Check that the serialized pin is not from the excluded site
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));
        // TODO : Determine which remaining items to check based on debug output that was generated
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All again limited sites (full serialization, cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (excludedSiteSerializeCount, loop);

    // Restore the sites:        
    RunTime.SetActiveSites (saved_sites);

    // Check cache matches expected values
    // TODO : Check with Todor that the observed behavior is correct
    FloatM1D    doubleExpected   (numPins, doublecache[SITE_1][0]);
    IntM1D      intExpected      (numPins, intcache[SITE_1][0]);
    UnsignedM1D unsignedExpected (numPins, unsignedcache[SITE_1][0]);
    BoolM1D     boolExpected     (numPins, boolcache[SITE_1][0]);
    MyEnumM1D   enumExpected     (numPins, enumcache[SITE_1][0]);
    doubleExpected[excludedSite]   = doublecache[excludedSite];
    intExpected[excludedSite]      = intcache[excludedSite];
    unsignedExpected[excludedSite] = unsignedcache[excludedSite];
    boolExpected[excludedSite]     = boolcache[excludedSite];
    enumExpected[excludedSite]     = enumcache[excludedSite];

    FloatM1D    doublerd   (numPins);
    IntM1D      intrd      (numPins);
    UnsignedM1D unsignedrd (numPins);
    BoolM1D     boolrd     (numPins);
    MyEnumM1D   enumrd     (numPins);

    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);

    CHECK_EQUAL (doubleExpected,   doublerd);
    CHECK_EQUAL (intExpected,      intrd);
    CHECK_EQUAL (unsignedExpected, unsignedrd);
    CHECK_EQUAL (boolExpected,     boolrd);
    CHECK_EQUAL (enumExpected,     enumrd);
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_ITERATOR_SITE_PARALLEL
TEST(ScalarPHXSerializerIteratorSiteParallelTest)
{
    // Test if the iterator honors the active sites:

    cout << "Scalar PHX Serializer iterator parallel site subset test..." << endl;
    int loop;

    PinML      pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    int const numPins(pins.GetNumPins());
    int const excludedSiteParallelCount(1);  // Slot3
    int const fullParallelCount(2);          // Slot3 + Slot 4

    // Setup the cache values
    FloatM1D    doublecache   (numPins, 5.5);
    IntM1D      intcache      (numPins, 6);
    UnsignedM1D unsignedcache (numPins, 7);
    BoolM1D     boolcache     (numPins, true);
    MyEnumM1D   enumcache     (numPins, my_enum3);

    PrFloat->SetCache    (ipins, doublecache);
    PrInt->SetCache      (ipins, intcache);
    PrUnsigned->SetCache (ipins, unsignedcache);
    PrBool->SetCache     (ipins, boolcache);
    PrEnum->SetCache     (ipins, enumcache);

    // Exclude sites 4-6 (from Slot4):
    Sites saved_sites = ActiveSites;
    LTXC::Core::Resource excludedRsrc;
    for ( SITE excludedSite = SITE_4; excludedSite <= SITE_6; excludedSite = (SITE)(excludedSite + 1) ) {
        for (int i = 0; i < numPins; ++i) {
            excludedRsrc +=
                    LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(excludedSite)));
        }
        RunTime.SetActiveSites (ActiveSites - excludedSite);
    }

    UTL_SERIALIZE_CRITERIA criteria(true);  // true should result in broadcast behavior
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble 	 (criterion_double_cache, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	   (criterion_int_cache, 	    UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	   (criterion_bool_cache, 	  UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	   (criterion_enum_cache, 	  UTL_CRITERION_SCALAR, PrEnum);

    doublecache[SITE_1]   = 1;
    intcache[SITE_1]      = 2;
    unsignedcache[SITE_1] = 3;
    boolcache[SITE_1]     = false;
    enumcache[SITE_1]     = my_enum1;

    // Setup the serializer
    //   Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
    UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);
    serializer.SetDouble   (criterion_double,   doublecache[SITE_1][0]);
    serializer.SetInt      (criterion_int,      intcache[SITE_1][0]);
    serializer.SetUnsigned (criterion_unsigned, unsignedcache[SITE_1][0]);
    serializer.SetBool     (criterion_bool,     boolcache[SITE_1][0]);
    serializer.SetInt      (criterion_enum,     enumcache[SITE_1][0]);

    UTL_SERIALIZER_PHX_ITER siter(serializer, true);

    // Test all loops: parallel group for all pin&site excluding the sites that were excluded should result
    // Don't update the cache.
    start_timer();
    loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter) // Resolve happens at Begin
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue  (criterion_double);
        double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
        int      inew = siter.GetNewIntValue     (criterion_int);
        int      iold = siter.GetOldIntValue     (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue    (criterion_bool);
        bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
        int      enew = siter.GetNewIntValue     (criterion_enum);
        int      eold = siter.GetOldIntValue     (criterion_enum_cache);
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        const utl_PinSRec&          srec    = siter.GetPinSRec();
        utl_IPinML                  ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
        // Check that the serialized result does not include the excluded sites
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));

        // TODO : Determine which remaining items to check based on debug output that was generated

        LTXC::Core::Resource loopresource;
        switch (loop)
        {
        case 1: // All_Pins, Sites 1-3
            CHECK (busname.find("IMA0_Slot3") > 0);
            for (int i = 0; i < numPins; ++i) {
                for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                    loopresource +=
                        LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
            }
            CHECK (loopresource == res);
            break;
        }
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All limited sites (parallel group, no cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (excludedSiteParallelCount, loop);

    std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
    std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

    {
        // Reset the serializer
        //serializer.Reset();

        // Test expanding the sites to the loaded sites context:
        SitesContext (LOADED_SITES_TYPE);
        start_timer();
        loop = 0;
        for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter)
        {
            ++loop;
            double   dnew = siter.GetNewDoubleValue  (criterion_double);
            double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
            int      inew = siter.GetNewIntValue     (criterion_int);
            int      iold = siter.GetOldIntValue     (criterion_int_cache);
            unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
            unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
            bool     bnew = siter.GetNewBoolValue    (criterion_bool);
            bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
            int      enew = siter.GetNewIntValue     (criterion_enum);
            int      eold = siter.GetOldIntValue     (criterion_enum_cache);
            UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = siter.GetResource();
            LTXC::Core::Register&       reg     = siter.GetRegister();
            std::string                 busname = reg.getRegisterBusName();
#if 0
            cout << " Loop: " << loop << "; Mode: "
                 << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                     (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                 << "; Bus: " << busname << endl;
            cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                 << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
            cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
                 << "  I(Old, New):(" << iold << " , " << inew << ")"
                 << "  U(Old, New):(" << uold << " , " << unew << ")"
                 << "  B(Old, New):(" << bold << " , " << bnew << ")"
                 << "  E(Old, New):(" << eold << " , " << enew << ")"
                 << endl;
#endif
            CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
            // TODO : Determine which remaining items to check based on debug output that was generated

            LTXC::Core::Resource loopresource;
            switch (loop)
            {
            case 1: // All_Pins, Sites 1-3
                CHECK (busname.find("IMA0_Slot3") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_1; s <= SITE_3; s = (SITE)(s + 1))
                        loopresource +=
                                LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            case 2:  // All_Pins, Sites 4-6
                CHECK (busname.find("IMA0_Slot4") > 0);
                for (int i = 0; i < numPins; ++i) {
                    for (SITE s = SITE_4; s <= SITE_6; s = (SITE)(s + 1))
                        loopresource +=
                                LTXC::Core::ResourceManager::Reference().getResourceId((const char*)(pins[i].GetChannelName(s)));
                }
                CHECK (loopresource == res);
                break;
            }
        }
        cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All (parallel groups, no cache update) test time, s: " << stop_timer() << endl;
        CHECK_EQUAL (fullParallelCount, loop);
    }

    // Reset the serializer
    //serializer.Reset();

    // Test the restoration of the sites to before the context block above (site once again excluded):
    start_timer();
    loop = 0;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS); !siter.End(); ++siter)
    {
        ++loop;
        double   dnew = siter.GetNewDoubleValue  (criterion_double);
        double   dold = siter.GetOldDoubleValue  (criterion_double_cache);
        int      inew = siter.GetNewIntValue     (criterion_int);
        int      iold = siter.GetOldIntValue     (criterion_int_cache);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
        bool     bnew = siter.GetNewBoolValue    (criterion_bool);
        bool     bold = siter.GetOldBoolValue    (criterion_bool_cache);
        int      enew = siter.GetNewIntValue     (criterion_enum);
        int      eold = siter.GetOldIntValue     (criterion_enum_cache);
        UTL_SERIALIZER_ITER::MODE   mode    = siter.GetCurrentMode();
        const utl_PinSRec&          srec    = siter.GetPinSRec();
        utl_IPinML                  ipinml  = siter.GetIPinML();
        const LTXC::Core::Resource& res     = siter.GetResource();
        LTXC::Core::Register&       reg     = siter.GetRegister();
        std::string                 busname = reg.getRegisterBusName();
#if 0
        cout << " Loop: " << loop << "; Mode: "
             << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                 (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
             << "; Bus: " << busname << endl;
        cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
             << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << endl;
        cout << "\tD(Old, New):(" << dold << " , " << dnew << ")"
             << "  I(Old, New):(" << iold << " , " << inew << ")"
             << "  U(Old, New):(" << uold << " , " << unew << ")"
             << "  B(Old, New):(" << bold << " , " << bnew << ")"
             << "  E(Old, New):(" << eold << " , " << enew << ")"
             << endl;
#endif
        CHECK_EQUAL (UTL_SERIALIZER_ITER::PARALLEL_GROUPS, mode);
        // Check that the serialized result does not include the excluded sites
        CHECK_EQUAL(false, res.hasIntersect(excludedRsrc));
        // TODO : Determine which remaining items to check based on debug output that was generated
    }
    cout << "  @Line "<< __LINE__ << " :    Resolve and iterate All again limited sites (parallel group, cache update) test time, s: " << stop_timer() << endl;
    CHECK_EQUAL (excludedSiteParallelCount, loop);

    // Restore the sites:
    RunTime.SetActiveSites (saved_sites);

    // Check cache matches expected values
    // TODO : Check with Todor that the observed behavior is correct
    FloatM1D    doubleExpected   (numPins, doublecache[SITE_1][0]);
    IntM1D      intExpected      (numPins, intcache[SITE_1][0]);
    UnsignedM1D unsignedExpected (numPins, unsignedcache[SITE_1][0]);
    BoolM1D     boolExpected     (numPins, boolcache[SITE_1][0]);
    MyEnumM1D   enumExpected     (numPins, enumcache[SITE_1][0]);

    for ( SITE excludedSite = SITE_4; excludedSite <= SITE_6; excludedSite = (SITE)(excludedSite + 1) ) {
        doubleExpected[excludedSite]   = doublecache[excludedSite];
        intExpected[excludedSite]      = intcache[excludedSite];
        unsignedExpected[excludedSite] = unsignedcache[excludedSite];
        boolExpected[excludedSite]     = boolcache[excludedSite];
        enumExpected[excludedSite]     = enumcache[excludedSite];
    }

    FloatM1D    doublerd   (numPins);
    IntM1D      intrd      (numPins);
    UnsignedM1D unsignedrd (numPins);
    BoolM1D     boolrd     (numPins);
    MyEnumM1D   enumrd     (numPins);

    PrFloat->Get    (ipins, doublerd);
    PrInt->Get      (ipins, intrd);
    PrUnsigned->Get (ipins, unsignedrd);
    PrBool->Get     (ipins, boolrd);
    PrEnum->Get     (ipins, enumrd);

    CHECK_EQUAL (doubleExpected,   doublerd);
    CHECK_EQUAL (intExpected,      intrd);
    CHECK_EQUAL (unsignedExpected, unsignedrd);
    CHECK_EQUAL (boolExpected,     boolrd);
    CHECK_EQUAL (enumExpected,     enumrd);
}
#endif

#ifdef TEST_UTL_SERIALIZER_SCALAR_NEGATIVE
TEST(NegativeScalarSerializerTest) 
{
    cout << "Negative Scalar Serializer test..." << endl;

    PinML         pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML    ipins = UTL_GetInternalPinML(pins);

    // Define RTVs for the criteria and assign them
    FloatM1D     doublertv   (pins.GetNumPins());
    IntM1D       intrtv      (pins.GetNumPins());
    UnsignedM1D  unsignedrtv (pins.GetNumPins());
    BoolM1D      boolrtv     (pins.GetNumPins());
    MyEnumM1D    enumrtv     (pins.GetNumPins());
    doublertv    = 5.5;
    intrtv       = 6;
    unsignedrtv  = 7;
    boolrtv      = true;
    enumrtv      = my_enum3;   

    // Setup the cache with non-redundant values
    FloatM1D     doublecache   (pins.GetNumPins());
    IntM1D       intcache      (pins.GetNumPins());
    UnsignedM1D  unsignedcache (pins.GetNumPins());
    BoolM1D      boolcache     (pins.GetNumPins());
    MyEnumM1D    enumcache     (pins.GetNumPins());
    doublecache    = 1;
    intcache       = 2;
    unsignedcache  = 3;
    boolcache      = false;
    enumcache      = my_enum1;   
    PrFloat->SetCache     (ipins, doublecache);
    PrInt->SetCache       (ipins, intcache);
    PrUnsigned->SetCache  (ipins, unsignedcache);
    PrBool->SetCache      (ipins, boolcache);
    PrEnum->SetCache      (ipins, enumcache);

    // Negative test SCALAR and CONSTANT criterion: test fails as there are no cache criteria created for GetOldxxx to be used

    {
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
        criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
        criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
        criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
        criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);
        
        // Setup the serializer
        //  Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);
        serializer.SetDouble  (criterion_double,   doublertv[SITE_1][0]);
        serializer.SetInt     (criterion_int,      intrtv[SITE_1][0]);
        serializer.SetUnsigned(criterion_unsigned, unsignedrtv[SITE_1][0]);
        serializer.SetBool    (criterion_bool,     boolrtv[SITE_1][0]);
        serializer.SetInt     (criterion_enum,     enumrtv[SITE_1][0]);

        UTL_SERIALIZER_PHX_ITER siter(serializer); 
        siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false);
  
        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum);
    }

#if 1  // Enable this test block after the GetOld*Value() handling is fixed for UTL_CRITERION_CONSTANT
       // - Errors should be reported for each of the GetOld*Value calls in the block below
    {
        UTL_SERIALIZE_CRITERIA criteria;
        criteria.AddDouble  (criterion_double,   UTL_CRITERION_CONSTANT, PrFloat,    doublertv[SITE_1][0]);
        criteria.AddInt     (criterion_int,      UTL_CRITERION_CONSTANT, PrInt,      intrtv[SITE_1][0]);
        criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_CONSTANT, PrUnsigned, unsignedrtv[SITE_1][0]);
        criteria.AddBool    (criterion_bool,     UTL_CRITERION_CONSTANT, PrBool,     boolrtv[SITE_1][0]);
        criteria.AddInt     (criterion_enum,     UTL_CRITERION_CONSTANT, PrEnum,     enumrtv[SITE_1][0]);
        
        // Setup the serializer
        //  Disallow temp pins groups since HDVI and UTL_SERIALIZE_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer (ipins, criteria, false);
        UTL_SERIALIZER_PHX_ITER siter(serializer); 
        siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false);
  
        std::cout << "  @Line " << __LINE__ << " serializer"<< serializer << std::endl;
        std::cout << "  @Line " << __LINE__ << " criteria" << std::endl << criteria << std::endl;

        double   dnew = siter.GetNewDoubleValue (criterion_double);
        double   dold = siter.GetOldDoubleValue (criterion_double);
        int      inew = siter.GetNewIntValue (criterion_int);
        int      iold = siter.GetOldIntValue (criterion_int);
        unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
        unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
        bool     bnew = siter.GetNewBoolValue(criterion_bool);
        bool     bold = siter.GetOldBoolValue(criterion_bool);
        int      enew = siter.GetNewIntValue (criterion_enum);
        int      eold = siter.GetOldIntValue (criterion_enum);
    }
#endif
}
#endif
