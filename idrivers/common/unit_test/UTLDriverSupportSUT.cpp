//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLDriverSupportSUT.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 
// 2012-05-16 par
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <unit_test/LtxSutMacros.h>
#include "typeinfo"
#include "UTLDriverSupport.h"
#include "TestProg.hxx"
#include "UnisonDriver.h"
#include <sys/time.h>

using namespace UTL;
using namespace std;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool Setup(void)
{
    BaseSymbol *lb = (BaseSymbol*)TR_FindSymbol("Adapterboard_6_Sites");
    EV_CURTP->SetActiveLoadboard(lb);

    return true;
}

ostream &operator<< (ostream &out, vector<int> pins)
{
    out << "(";
    for (vector<int>::iterator pinsItr = pins.begin(); pinsItr != pins.end(); pinsItr++)
        out << *pinsItr << ",";
    out << ")";
    return out;
}

timeval tv;

void start_timer ()
    {gettimeofday(&tv, NULL);}
    
float stop_timer ()
{
    timeval tve;
    gettimeofday(&tve, NULL);
    return tve.tv_sec - tv.tv_sec + float(tve.tv_usec - tv.tv_usec)/1e6;
}    

TEST(UTLParallelWriteHelperTest)
{
	cout << "Parallel write helper test..." << endl;

    enum HelperCriteria
    {
	CriteriaA,
	CriteriaB,
	CriteriaC,
	numCriteria
    };
    IntM1D valuesA(16);   // the values for our criteria
    FloatM1D valuesB(16);
    IntM1D valuesC(16);
    valuesA = 5;          // Criteria A is 5 on every pin
    valuesB = 6;
    valuesC = 5;
    valuesB.Slice(8,15) = 6.1; // CriteriaB is 6 on pins 0-7 and 6.1 on pins 8-15
    valuesC[SITE_1][0] = 4; // CriteriaC is 5 on every pin except pin 0, site 1, which makes it non-homgeneous

    PinML allPins("All_Pins"); // this pinlist consists of pins 0-15
    utl_IPinML mypins = UTL_GetInternalPinML(allPins);
    UTLParallelWriteHelper grouper (mypins, numCriteria); // instantiate the class

    utl_IPinMLIter pinIter;
    utl_IRIntM1DIter valuesAIter (valuesA, pinIter);
    utl_IRFloatM1DIter valuesBIter (valuesB, pinIter);
    utl_IRIntM1DIter valuesCIter (valuesC, pinIter);

    //
    // store the criteria values in the class
    for (pinIter = mypins.Begin (); !pinIter.End(); pinIter++)
    {
	grouper.SetValue (CriteriaA, *pinIter, *valuesAIter);
	grouper.SetValue (CriteriaB, *pinIter, *valuesBIter);
	grouper.SetValue (CriteriaC, *pinIter, *valuesCIter);
    }
    //
    // setup the requirements for the criteria
    grouper.ClearAllCriteria();
    grouper.SetCriteria (CriteriaA, UTLParallelWriteHelper::EqualsValue, 5); // == 5, will be true on all pins
    grouper.SetCriteria (CriteriaB, UTLParallelWriteHelper::AllTheSame); // all the same, will split into pins 0-7 and 8-15
    grouper.SetCriteria (CriteriaC, UTLParallelWriteHelper::NotEqual, 4); // not-equal to 4. Will be true on all pins, except pin 0 site 0
    grouper.CalculatePgidList();
    //
    // in the results we expect 2 pinlists (1-7 and 8-15) and 1 non-homogeneous pin
    int resultA[2] = { 5, 5 };          // A value will be 5 on both pinlists
    double resultB[2] = { 6, 6.1 };     // B value will be 6 in the first pinlist and 6.1 on the second
    int resultC[2] = { -1, -1 };        // C value will be -1 since the criteria selected was NotEqual
    //
    // Note: I am assuming here that Pin 0 will have a pgid of 0, etc.
    // This is not guaranteed, but it seems to be true in the SUT environment
    int pinGroup1[] = { 1, 2, 3, 4, 5, 6, 7 };          // pingroup 1 will be pins 0-7
    int pinGroup2[] = { 8, 9, 10, 11, 12, 13, 14, 15 }; // pingroup 2 will be pins 8-15
    //
    // convert those int arrays into stl vectors
    vector<int> expectPins[2];
    expectPins[0] = vector<int> (pinGroup1, pinGroup1+sizeof(pinGroup1)/sizeof(int));
    expectPins[1] = vector<int> (pinGroup2, pinGroup2+sizeof(pinGroup2)/sizeof(int));
    //
    // this should generate 2 pin groups
    for (int pgidIdx = 0; pgidIdx < grouper.GetNumPgid(); pgidIdx++)
    {
	set<int> generatedPinSet;
	utl_IPinML pinList = grouper.GetIPinML(pgidIdx);
	//
	// iterate over the generated IPinML and stuff the pgids into an stl set. I'm using
	// set here to eliminate the duplicates from each site
	for (pinIter = pinList.Begin (); !pinIter.End(); pinIter++)
	    generatedPinSet.insert ((*pinIter).GetPgid());
	// convert the set into a vector so that we can compare it to the expect vectors
	vector<int> generatedPinVector (generatedPinSet.begin(), generatedPinSet.end());
	CHECK (generatedPinVector == expectPins[pgidIdx]);
	CHECK (resultA[pgidIdx] == grouper.GetIntValue(CriteriaA,pgidIdx));
	CHECK (resultB[pgidIdx] == grouper.GetDoubleValue(CriteriaB, pgidIdx));
	CHECK (resultC[pgidIdx] == grouper.GetIntValue(CriteriaC, pgidIdx));
    }
    //
    // now check the non homogeneous pins, there should only be one.
    utl_IPinML nonHomogeneousPins = grouper.GetNonHomogeneousPins ();
    vector<int> expectNonHomogeneousPins;
    expectNonHomogeneousPins.push_back(0);
    set<int> generatedNonHomogeneousPinsSet;
    //
    // stuff the generated IPinML into a set to eliminate the duplicate entries per site.
    for (pinIter = nonHomogeneousPins.Begin (); !pinIter.End(); pinIter++)
	generatedNonHomogeneousPinsSet.insert((*pinIter).GetPgid());
    // convert the set into a vector so that we can compare it to the expect vector
    vector<int> generatedNonHomogeneousPinsVector(generatedNonHomogeneousPinsSet.begin(), generatedNonHomogeneousPinsSet.end());
    CHECK (generatedNonHomogeneousPinsVector == expectNonHomogeneousPins);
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
	PR_FLOAT (): UTL_PROPERTY_FLOAT_PM1D(0, UTL_PROPERTY_NORMAL, 8192, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrFloat;

class PR_INT: public UTL_PROPERTY_INT_PM1D
{
public:   
	PR_INT (): UTL_PROPERTY_INT_PM1D(0, UTL_PROPERTY_NORMAL, 8192, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrInt;

class PR_UNSIGNED: public UTL_PROPERTY_UNSIGNED_PM1D
{
public:   
	PR_UNSIGNED (): UTL_PROPERTY_UNSIGNED_PM1D(0, UTL_PROPERTY_NORMAL, 8192, 0) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrUnsigned;

class PR_BOOL: public UTL_PROPERTY_BOOL_PM1D
{
public:   
	PR_BOOL (): UTL_PROPERTY_BOOL_PM1D(0, UTL_PROPERTY_NORMAL, 8192, true) 
    	{Driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("system");}
} *PrBool;

class PR_ENUM: public UTL_PROPERTY_ENUM_PM1D<my_enum>
{
public:   
	PR_ENUM (): UTL_PROPERTY_ENUM_PM1D<my_enum>(0, UTL_PROPERTY_NORMAL, 8192, my_enum1) 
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

TEST(NegTest)
{
    cout << "Serializer Negative tests..." << endl;

    PinML       pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML  ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;

    criteria.AddDouble   (criterion_double,   UTL_CRITERION_SCALAR, PrInt);       // only PrFloat is valid for AddDouble
    criteria.AddInt      (criterion_int,      UTL_CRITERION_SCALAR, PrUnsigned);  // only PrEnum or PrInt are valid for AddInt
    criteria.AddUnsigned (criterion_unsigned, UTL_CRITERION_SCALAR, PrBool);      // only PrUnsigned is valid for AddUnsigned
    criteria.AddBool     (criterion_bool,     UTL_CRITERION_SCALAR, PrFloat);     // only PrBool is valid for AddBool

    // setup condition to cause the error to be reported (non-constant criteria without a property & no value provided)
    criteria.AddInt      (criterion_enum,     UTL_CRITERION_SCALAR);
    UTL_SERIALIZER  serializer(ipins, criteria);
    bool result = serializer.Resolve();  // This should cause the error to be reported
    CHECK_EQUAL (result, false);
    
    UTL_SERIALIZER_SCALAR serializer_scalar(ipins, criteria);
    bool result_scalar = serializer_scalar.Resolve();
    CHECK_EQUAL (result_scalar, false);
}

TEST(SerializeAllRTVScalarTest)
{
	// This test uses scalar RTVs and no properties.
    
	cout << "Serialize all RTV scalar test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, NULL);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, NULL);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializeNonScalarSitesRTVTest)
{
	// This test uses non-scalar RTVs and no properties. The non-scalar
    // value occurs in one site which causes that pin to be added to the
    // serialize list.

	cout << "Serialize non-scalar sites RTV test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR);
    
	// Define RTVs and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv[SITE_1][1] = 6.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize, PinML("Pin1"));
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins - PinM("Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}


TEST(SerializeNonScalarPinRTVTest)
{
	// This test uses non-scalar RTVs and no properties. The non-scalar
    // value occurs in one pin which causes that pin to be executed in parallel
    // separately from the others.

	cout << "Serialize non-scalar pin RTV test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, NULL);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, NULL);
    
	// Define RTVs and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv.SetValue (1, 6.5);
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 2);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins - PinM("Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);

    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[1].first), PinML("Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_double].GetDouble(), 6.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_enum].GetInt(), my_enum3);
}


TEST(SerializeRedundantScalarTest)
{
	// This test uses scalar RTVs and redundant properties.
    // The output pin lists are all empty.
    
	cout << "Serialize redundant scalar test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 0);
}

TEST(SerializePartiallyRedundantScalarTest)
{
	// This test uses scalar RTVs and partially overlapping scalar properties.
    // The output pin list has all pins because not all criterions can be
    // checked for redundancy.
    
	cout << "Serialize partially redundant scalar test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values:
    PrUnsigned->SetCache	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializeScalarTest)
{
	// This test uses scalar RTVs and scalar non-redundant properties.

	cout << "Serialize scalar test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, MyEnumM1D(pins.GetNumPins(), my_enum2));

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializeNonScalarPropertySiteTest)
{
	// This test uses scalar RTVs and properties. One property is not scalar 
    // because of one pin&site, which causes that pin to be serialized. 
    // The other pins are redundant and are skipped.

	cout << "Serialize non-scalar property site test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for some of the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
	intrtv[SITE_1][1] = 8;
  	serializer.SetInt 		(criterion_int, 		intrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize, PinML("Pin1"));
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 0);
}

TEST(SerializePartialNonScalarRTVTest)
{
	// This test uses non-RTVs and partially overlapping properties. 
    // There are homogenous and non-homogenous RTVs and homogenous and 
    // non-homogenous properties. Two pins end up serialized as a result of 
    // that.

	cout << "Serialize partial non-scalar RTV test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for some of the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv[SITE_1][0] = 6.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   
	enumrtv[SITE_1][1] = my_enum2;

	// Set the property cache to the same values except for one:
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize, PinML("Pin0+Pin1"));
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins - PinML("Pin0+Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializeRTVMatchTest)
{
	// This test uses matching and non-matching RTVs and no properties.
    
	cout << "Serialize RTV match test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_MATCH,  NULL, 5.5);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, NULL);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, NULL);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    // Setup the serializer for a match test:
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
        
    // Mismatch test:    
    serializer.Reset();
	doublertv.SetValue (1, 6.5);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values1
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values1.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values1[0].first), pins - PinM("Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializePartialMismatchTest)
{
	// This test uses non-scalar RTVs and partially overlapping properties. 
    // One of the criteria is a mismatch which skips the mismatching pin.

	cout << "Serialize partial mismatch test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_MISMATCH, PrUnsigned, 8);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for some of the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv.SetValue (0, 6.5);
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer for a mismatch
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	  (criterion_double, 	doublertv);
  	serializer.SetInt 		  (criterion_int, 		intrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 2);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins - PinML("Pin0"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);

    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[1].first), PinML("Pin0"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_double].GetDouble(), 6.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_enum].GetInt(), my_enum3);

	// Set up the serializer for a match on Pin1:
	unsignedrtv.SetValue (1, 8);
    PrUnsigned->SetCache (ipins, unsignedrtv);
  	serializer.Reset();
  	serializer.SetDouble (criterion_double, 	doublertv);
  	serializer.SetInt 	 (criterion_int, 	intrtv);
    
    start_timer();
    result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values1
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values1.size(), 2);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values1[0].first), pins - PinML("Pin0+Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[0].second)[criterion_enum].GetInt(), my_enum3);

    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values1[1].first), PinML("Pin0"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[1].second)[criterion_double].GetDouble(), 6.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[1].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[1].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[1].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values1[1].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializePartialMismatchSiteTest)
{
	// This test uses non-scalar RTVs and partially overlapping properties. 
    // One of the criteria is a mismatch, but because the mismatch data is
    // not homogenous for the pin, it ends up on the serialize list.

	cout << "Serialize partial mismatch site test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_MISMATCH, PrUnsigned, 8);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for some of the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv.SetValue (0, 6.5);
    intrtv		= 6;
    unsignedrtv	= 7;
	unsignedrtv[SITE_1][1] = 8;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize, PinML("Pin1"));
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 2);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins - PinML("Pin0+Pin1"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);

    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[1].first), PinML("Pin0"));
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_double].GetDouble(), 6.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_unsigned].GetInt(), -1);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[1].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializerIteratorTest)
{
	// The iterator is in the focus of the test.

	cout << "Serializer iterator test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble   (criterion_double,         UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int,            UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned,       UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool,           UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum,           UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

	// Check for an empty iteration loop
    UTL_SERIALIZER_ITER siter(serializer); 
    for (siter.Begin(); !siter.End(); ++siter) // Resolve happens at Begin
    {
    	// This should never get executed:
    	CHECK_EQUAL (1, 2);
    }
    
    // Reset the serializer and change the RTVs to cause pin serializetion:
    serializer.Reset();
	boolrtv[SITE_1][0] 	= false; 	// Will serialize Pin0
	intrtv[SITE_2][1] 	= 8; 		// Will serialize Pin1
	doublertv.SetValue (2, 6.5);	// Will group Pin2..Pin5 separately from the rest
	doublertv.SetValue (3, 6.5);
	doublertv.SetValue (4, 6.5);
	doublertv.SetValue (5, 6.5);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

	// Setup the cache with non-redundant values
    FloatM1D	doublecache 	(pins.GetNumPins());
    IntM1D		intcache 		(pins.GetNumPins());
    UnsignedM1D	unsignedcache 	(pins.GetNumPins());
    BoolM1D		boolcache 		(pins.GetNumPins());
	MyEnumM1D	enumcache 		(pins.GetNumPins());
	doublecache 	= 1;
    intcache		= 2;
    unsignedcache	= 3;
    boolcache		= false;
	enumcache		= my_enum1;   
    PrFloat->SetCache 		(ipins, doublecache);
    PrInt->SetCache 		(ipins, intcache);
    PrUnsigned->SetCache 	(ipins, unsignedcache);
    PrBool->SetCache 		(ipins, boolcache);
    PrEnum->SetCache 		(ipins, enumcache);
    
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
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      utl_IPinML              ipinml   = siter.GetIPinML();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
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
            	break;
        	case 13: // Pin6-Pin15, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        	case 14: // Pin2-Pin5, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	PinML("Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        }
    }
    cout << "	Resolve and iterate and test time, s: " << stop_timer() << endl;    

	// Test the cache for not being updated:
    FloatM1D	doublerd 	(pins.GetNumPins());
    IntM1D		intrd 		(pins.GetNumPins());
    UnsignedM1D	unsignedrd 	(pins.GetNumPins());
    BoolM1D		boolrd 		(pins.GetNumPins());
	MyEnumM1D	enumrd 		(pins.GetNumPins());
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublecache, doublerd);
    CHECK_EQUAL (intcache, intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache, boolrd);
    CHECK_EQUAL (enumcache, enumrd);
    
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
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      utl_IPinML              ipinml   = siter.GetIPinML();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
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
            	break;
        }
    }
    cout << "	Iterate serial pins and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 13);
	
    // Test the cache for not being updated:
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublecache, doublerd);
    CHECK_EQUAL (intcache, intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache, boolrd);
    CHECK_EQUAL (enumcache, enumrd);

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
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      utl_IPinML              ipinml   = siter.GetIPinML();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
        switch (loop)
        {
        	case 1: // Pin6-Pin15, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        	case 2: // Pin2-Pin5, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	PinML("Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        }
    }
    cout << "	Iterate parallel groups and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 3);
    
    // Test the cache for being updated from non-scalar RTVs:
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);
    
    // Test the cache update from scalar RTVs:
    serializer.Reset();
	doublertv   = 5.5;
	intrtv	 	= 6;
	boolrtv 	= true; 	
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

    PrFloat->SetCache 		(ipins, doublecache);
    PrInt->SetCache 		(ipins, intcache);
    PrUnsigned->SetCache 	(ipins, unsignedcache);
    PrBool->SetCache 		(ipins, boolcache);
    PrEnum->SetCache 		(ipins, enumcache);

	loop = 1;
    for (siter.Begin(); !siter.End(); ++siter, ++loop) {}
    CHECK_EQUAL (loop, 2);

    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);
}


TEST(SerializeRedundantConstantTest)
{
	// This test uses constant RTVs and redundant properties.
    // The output pin lists are all empty.
    
	cout << "Serialize redundant constant RTV test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_CONSTANT, PrFloat, 5.5);
    criteria.AddInt 	(criterion_int, 	UTL_CRITERION_CONSTANT, PrInt, 6);
    criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_CONSTANT, PrUnsigned, 7);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_CONSTANT, PrBool, true);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_CONSTANT, PrEnum, my_enum3);
    
	// Set the properties
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer. Don't pass RTVs - those should come from the match
    // references.
  	UTL_SERIALIZER serializer (ipins, criteria);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 0);
}

TEST(SerializeConstantTest)
{
	// This test uses constant RTVs and scalar non-redundant properties.

	cout << "Serialize constant RTV test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_CONSTANT, PrFloat, 5.5);
    criteria.AddInt 	(criterion_int, 	UTL_CRITERION_CONSTANT, PrInt, 6);
    criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_CONSTANT, PrUnsigned, 7);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_CONSTANT, PrBool, true);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_CONSTANT, PrEnum, my_enum3);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, MyEnumM1D(pins.GetNumPins(), my_enum2));

    // Setup the serializer. Don't pass RTVs - those should come from the match
    // references.
  	UTL_SERIALIZER serializer (ipins, criteria);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializerConstantIteratorTest1)
{
	// The iterator and constant RTVs are in the focus of the test. Constant double
    // criterion is tested in Test2.

	cout << "Serializer constant RTV iterator test 1..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble   (criterion_double,         UTL_CRITERION_SCALAR,   PrFloat);
    criteria.AddInt      (criterion_int,            UTL_CRITERION_CONSTANT, PrInt, 6);
    criteria.AddUnsigned (criterion_unsigned,       UTL_CRITERION_CONSTANT, PrUnsigned, 7);
    criteria.AddBool     (criterion_bool,           UTL_CRITERION_CONSTANT, PrBool, true);
    criteria.AddInt      (criterion_enum,           UTL_CRITERION_CONSTANT, PrEnum, my_enum3);
    criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR,   PrFloat);
    criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR,   PrInt, 6);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR,   PrUnsigned, 7);
    criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_SCALAR,   PrBool, true);
    criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_SCALAR,   PrEnum, my_enum3);
    
	// Define RTVs for the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 4.5;
    intrtv		= 5;
    unsignedrtv	= 6;
    boolrtv		= false;
	enumrtv		= my_enum2;   

	// Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer. Cause all pins to be serialized.    
  	UTL_SERIALIZER serializer (ipins, criteria);
	doublertv = 5.5;
	doublertv[SITE_1] = 6.5;
  	serializer.SetDouble (criterion_double, doublertv);

    start_timer();
	int loop = 1;
    UTL_SERIALIZER_ITER siter(serializer); 
    for (siter.Begin(); !siter.End(); ++siter, ++loop)
    {
      double   dnew = siter.GetNewDoubleValue (criterion_double);
      double   dold = siter.GetOldDoubleValue (criterion_double_cache);
      int      inew = siter.GetNewIntValue (criterion_int);
      int      iold = siter.GetOldIntValue (criterion_int_cache);
      unsigned unew = (unsigned)siter.GetNewIntValue(criterion_unsigned);
      unsigned uold = (unsigned)siter.GetOldIntValue(criterion_unsigned_cache);
      bool     bnew = (bool)siter.GetNewIntValue(criterion_bool);
      bool     bold = (bool)siter.GetOldIntValue(criterion_bool_cache);
      int      enew = siter.GetNewIntValue (criterion_enum);
      int      eold = siter.GetOldIntValue (criterion_enum_cache);
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      utl_IPinML              ipinml   = siter.GetIPinML();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
        if ((loop % 6) == 1) // Site 1
        {
    		CHECK_EQUAL (dnew, 6.5);
    		CHECK_EQUAL (dold, 4.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 5);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 6);
    		CHECK_EQUAL (bnew, true);
    		CHECK_EQUAL (bold, false);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum2);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }    
        else
        {
    		CHECK_EQUAL (dnew, 5.5);
    		CHECK_EQUAL (dold, 4.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 5);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 6);
    		CHECK_EQUAL (bnew, true);
    		CHECK_EQUAL (bold, false);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum2);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }
    }
    cout << "	Resolve and iterate and test time, s: " << stop_timer() << endl;    

	// Test the cache for being updated:
    FloatM1D	doublerd 	(pins.GetNumPins());
    IntM1D		intrd 		(pins.GetNumPins());
    UnsignedM1D	unsignedrd 	(pins.GetNumPins());
    BoolM1D		boolrd 		(pins.GetNumPins());
	MyEnumM1D	enumrd 		(pins.GetNumPins());
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (6, intrd);
    CHECK_EQUAL (7, unsignedrd);
    CHECK_EQUAL (true, boolrd);
    CHECK_EQUAL (my_enum3, enumrd);
}

TEST(SerializerConstantIteratorTest2)
{
	// The iterator and constant RTVs are in the focus of the test. Constant int
    // criterion is tested in Test1.

	cout << "Serializer constant RTV iterator test 2..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble   (criterion_double,         UTL_CRITERION_CONSTANT, PrFloat, 5.5);
    criteria.AddInt      (criterion_int,            UTL_CRITERION_SCALAR,   PrInt);
    criteria.AddUnsigned (criterion_unsigned,       UTL_CRITERION_CONSTANT, PrUnsigned, 7);
    criteria.AddBool     (criterion_bool,           UTL_CRITERION_CONSTANT, PrBool, true);
    criteria.AddInt      (criterion_enum,           UTL_CRITERION_CONSTANT, PrEnum, my_enum3);
    criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_CONSTANT, PrFloat, 5.5);
    criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR,   PrInt);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_CONSTANT, PrUnsigned, 7);
    criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_CONSTANT, PrBool, true);
    criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_CONSTANT, PrEnum, my_enum3);
    
	// Define RTVs for the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 4.5;
    intrtv		= 5;
    unsignedrtv	= 6;
    boolrtv		= false;
	enumrtv		= my_enum2;   

	// Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer. Cause all pins to be serialized.    
  	UTL_SERIALIZER serializer (ipins, criteria);
	intrtv = 6;
	intrtv[SITE_1] = 8;
  	serializer.SetInt (criterion_int, intrtv);

    start_timer();
	int loop = 1;
    UTL_SERIALIZER_ITER siter(serializer); 
    for (siter.Begin(); !siter.End(); ++siter, ++loop)
    {
      double   dnew = siter.GetNewDoubleValue (criterion_double);
      double   dold = siter.GetOldDoubleValue (criterion_double_cache);
      int      inew = siter.GetNewIntValue (criterion_int);
      int      iold = siter.GetOldIntValue (criterion_int_cache);
      unsigned unew = (unsigned)siter.GetNewIntValue(criterion_unsigned);
      unsigned uold = (unsigned)siter.GetOldIntValue(criterion_unsigned_cache);
      bool     bnew = (bool)siter.GetNewIntValue(criterion_bool);
      bool     bold = (bool)siter.GetOldIntValue(criterion_bool_cache);
      int      enew = siter.GetNewIntValue (criterion_enum);
      int      eold = siter.GetOldIntValue (criterion_enum_cache);
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      utl_IPinML              ipinml   = siter.GetIPinML();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
        if ((loop % 6) == 1) // Site 1
        {
    		CHECK_EQUAL (dnew, 5.5);
    		CHECK_EQUAL (dold, 4.5);
    		CHECK_EQUAL (inew, 8);
    		CHECK_EQUAL (iold, 5);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 6);
    		CHECK_EQUAL (bnew, true);
    		CHECK_EQUAL (bold, false);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum2);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }    
        else
        {
    		CHECK_EQUAL (dnew, 5.5);
    		CHECK_EQUAL (dold, 4.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 5);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 6);
    		CHECK_EQUAL (bnew, true);
    		CHECK_EQUAL (bold, false);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum2);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }
    }
    cout << "	Resolve and iterate and test time, s: " << stop_timer() << endl;    

	// Test the cache for being updated:
    FloatM1D	doublerd 	(pins.GetNumPins());
    IntM1D		intrd 		(pins.GetNumPins());
    UnsignedM1D	unsignedrd 	(pins.GetNumPins());
    BoolM1D		boolrd 		(pins.GetNumPins());
	MyEnumM1D	enumrd 		(pins.GetNumPins());
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (5.5, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (7, unsignedrd);
    CHECK_EQUAL (true, boolrd);
    CHECK_EQUAL (my_enum3, enumrd);
}

TEST(SerializeRedundantScalarTestNoRedundancy)
{
    // This test uses scalar RTVs and redundant properties with disabled redundancy check.

    cout << "Serialize redundant scalar test with no redundancy check..." << endl;

    PinML pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble  (criterion_double,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt     (criterion_int,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool    (criterion_bool,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt     (criterion_enum,     UTL_CRITERION_SCALAR, PrEnum);

    // Define RTVs and assign them scalars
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

    // Set the property cache to the same values:
    PrFloat->SetCache    (ipins, doublertv);
    PrInt->SetCache      (ipins, intrtv);
    PrUnsigned->SetCache (ipins, unsignedrtv);
    PrBool->SetCache     (ipins, boolrtv);
    PrEnum->SetCache     (ipins, enumrtv);

    // Setup the serializer
    UTL_SERIALIZER serializer (ipins, criteria);
    serializer.SetRedundancyCheck(false);
    serializer.SetDouble   (criterion_double,   doublertv);
    serializer.SetInt      (criterion_int,      intrtv);
    serializer.SetUnsigned (criterion_unsigned, unsignedrtv);

    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);

    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values = serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);

    serializer.Reset();
    serializer.SetBool (criterion_bool, boolrtv);
    serializer.SetInt  (criterion_enum, enumrtv);

    start_timer();
    result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;
    CHECK_EQUAL (result, true);

    scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);

    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values1 = serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values1.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values1[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values1[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values1[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values1[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values1[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&) pgid_and_values1[0].second)[criterion_enum].GetInt(), my_enum3);

    serializer.SetRedundancyCheck(true);

    // Following test is added under SPR160921, where multiple HWType uage PinsList confused the SERIALIZER.
    cout << "	Testing UTL_SERIALIZER with mixed hardware type pingroup ..." << endl;
    {
        PinML mixed_pins ("Pin0+Pin1+Pin2+Pin3+Pin4+GXPin0+GXPin1+GXPin2+GXPin3+GXPin4"); // this pinlist consists of pins from two different HWTypes (DPIN: Pin0..Pin4 and GX1: GXPin0..GXPin4)
        utl_IPinML ipins = UTL_GetInternalPinML(mixed_pins);
        UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
        if (drvMgr) {
            int HWTypeGX1    = drvMgr->GetHardwareType("GX1");

            // Create criteria similar to MeasureIAverageCriteria in gx1_ppmu.cpp with CONSTANT and SCALAR
            UTL_SERIALIZE_CRITERIA criteria(false);
            criteria.AddInt    (   criterion_int, UTL_CRITERION_CONSTANT,   PrInt, 5);
            criteria.AddDouble (criterion_double,   UTL_CRITERION_SCALAR, PrFloat   );

            FloatM1D doublertv (pins.GetNumPins(), 1.1); // Default value for all pins
            IntM1D   intrtv    (pins.GetNumPins(), -11);

            // Change value for single GX1 pin (Index=7, GXPin2)
            doublertv.SetValue(2, 1.2); // Exception value for single DPIN pin (will not affect the GX1 SERIALIZER)
            doublertv.SetValue(7, 1.3); // Exception value for single GX1 pin  (will     affect the GX1 SERIALIZER)

            // Set the HWAttr before SetCache to only fill cache for given HWType
            ipins.SetFilter (utl_HWAttr(HWTypeGX1));

            // Set the property cache to the same values:
            PrFloat->SetCache (ipins, doublertv);
            PrInt->SetCache   (ipins, intrtv);

            // Setup the serializer
            UTL_SERIALIZER serializer (ipins, criteria);
            UTL_SERIALIZER_ITER siter(serializer, true);
            int loop = 0;
            for (siter.Begin(); !siter.End(); ++siter, ++loop) {
                double dnew = siter.GetNewDoubleValue (criterion_double);
                switch (loop) {
                case 0:  // 1st group for all GX1 pins, except GXPin2
                    CHECK_EQUAL (1.1, dnew);
                    CHECK_EQUAL (PinML("GXPin0+GXPin1+GXPin3+GXPin4"), UTL_GetPinMLFromPgid(siter.GetIPinML().GetPgid()));
                    break;
                case 1:  // 2nd group for GX1Pin2 only
                    CHECK_EQUAL (1.3, dnew);
                    CHECK_EQUAL (PinML("GXPin2"), UTL_GetPinMLFromPgid(siter.GetIPinML().GetPgid()));
                    break;
                }
            }
            CHECK_EQUAL (2, loop);
        }
    }
}


TEST(SerializeForcedNonRedundancy)
{
	// This test uses scalar RTVs and redundant properties with disabled redundancy
    // at criteria level.
    
	cout << "Serialize forced non-redundant scalar test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria(false);  // <- Criteria not redundant
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 	UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
	serializer.SetRedundancyCheck(true);   // <- Redundancy optimization enabled 
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned,unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
	    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, true);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializeDisguisedScalarTest)
{
	// This test uses scalar RTVs one of which is not marked as scalar.
    // The properties are scalar and not redundant.

	cout << "Serialize disguised scalar test..." << endl;

    PinML 		pins ("Pin0+Pin1"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 	UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs and assign them scalars
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values except for one:
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, MyEnumM1D(pins.GetNumPins(), my_enum2));

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
    doublertv.SetValue(0, 5.5);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 1);
    CHECK_EQUAL (UTL_GetPinMLFromPgid(pgid_and_values[0].first), pins);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_double].GetDouble(), 5.5);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_int].GetInt(), 6);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_unsigned].GetInt(), 7);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_bool].GetInt(), true);
    CHECK_EQUAL (((CriterionValueVector&)
    	pgid_and_values[0].second)[criterion_enum].GetInt(), my_enum3);
}

TEST(SerializerScalarRTVPerSiteIteratorTest)
{
	// The iterator is in the focus of the test. The RTVs are scalar, but the
    // properties are not which cases a pin/site serialization.

	cout << "Serializer scalar RTV pin/site iterator test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble   (criterion_double,         UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int,            UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned,       UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool,           UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum,           UTL_CRITERION_SCALAR, PrEnum);
    criteria.AddDouble   (criterion_double_cache,   UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt      (criterion_int_cache,      UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned (criterion_unsigned_cache, UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool     (criterion_bool_cache,     UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt      (criterion_enum_cache,     UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
    boolrtv[SITE_1] = false;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
    doublertv = 6.5;
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

    start_timer();
	int loop = 1;
    UTL_SERIALIZER_ITER siter(serializer); 
    for (siter.Begin(); !siter.End(); ++siter, ++loop)
    {
      double   dnew = siter.GetNewDoubleValue (criterion_double);
      double   dold = siter.GetOldDoubleValue (criterion_double_cache);
      int      inew = siter.GetNewIntValue (criterion_int);
      int      iold = siter.GetOldIntValue (criterion_int_cache);
      unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
      unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
      bool     bold = siter.GetOldBoolValue(criterion_bool);
      int      enew = siter.GetNewIntValue (criterion_enum);
      int      eold = siter.GetOldIntValue (criterion_enum_cache);
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
        if ((loop % 6) == 1)
        {
    		CHECK_EQUAL (dnew, 6.5);
    		CHECK_EQUAL (dold, 5.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 6);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 7);
    		CHECK_EQUAL (bold, false);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum3);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
		}
        else
        {
    		CHECK_EQUAL (dnew, 6.5);
    		CHECK_EQUAL (dold, 5.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 6);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 7);
    		CHECK_EQUAL (bold, true);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum3);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }
    }
    cout << "	Iterate serial pins and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 97);
	
    // Test the cache:
    FloatM1D	doublerd 	(pins.GetNumPins());
    IntM1D		intrd 		(pins.GetNumPins());
    UnsignedM1D	unsignedrd 	(pins.GetNumPins());
    BoolM1D		boolrd 		(pins.GetNumPins());
	MyEnumM1D	enumrd 		(pins.GetNumPins());

    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);

    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);

  	serializer.Reset();
    boolrtv	= true;
    doublertv[SITE_1] = 5.5;
    PrBool->SetCache 		(ipins, boolrtv);
    PrFloat->SetCache 		(ipins, doublertv);
    boolrtv	= false;
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool,    boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

    start_timer();
	loop = 1;
    for (siter.Begin(); !siter.End(); ++siter, ++loop)
    {
      double   dold = siter.GetOldDoubleValue (criterion_double);
      int      inew = siter.GetNewIntValue (criterion_int);
      int      iold = siter.GetOldIntValue (criterion_int_cache);
      unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
      unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned_cache);
      bool     bnew = siter.GetNewBoolValue(criterion_bool);
      bool     bold = siter.GetOldBoolValue(criterion_bool_cache);
      int      enew = siter.GetNewIntValue (criterion_enum);
      int      eold = siter.GetOldIntValue (criterion_enum_cache);
      const utl_PinSRec&        srec   = siter.GetPinSRec();
      UTL_SERIALIZER_ITER::MODE mode   = siter.GetCurrentMode();
        
        if ((loop % 6) == 1)
        {
    		CHECK_EQUAL (dold, 5.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 6);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 7);
    		CHECK_EQUAL (bnew, false);
    		CHECK_EQUAL (bold, true);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum3);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
		}
        else
        {
    		CHECK_EQUAL (dold, 6.5);
    		CHECK_EQUAL (inew, 6);
    		CHECK_EQUAL (iold, 6);
    		CHECK_EQUAL (unew, 7);
    		CHECK_EQUAL (uold, 7);
    		CHECK_EQUAL (bnew, false);
    		CHECK_EQUAL (bold, true);
    		CHECK_EQUAL (enew, my_enum3);
    		CHECK_EQUAL (eold, my_enum3);
    		CHECK_EQUAL (srec.GetPgid(), (loop - 1)/6);
            CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::SERIAL_GROUP);
        }
    }
    cout << "	Iterate serial pins and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 97);
	
    // Test the cache:
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);

    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);
}


TEST(AllowTempPinGroup)
{
    // This test uses non-scalar RTVs and no properties. The non-scalar
    // value occurs in one pin which causes that pin to be executed in parallel
    // separately from the others. Since the temp pin groups are disables we wned up
    // with 16 iterations.

	cout << "Serialize non-scalar pin RTV no temp pin groups test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_int, 		UTL_CRITERION_SCALAR, NULL);
    criteria.AddUnsigned(criterion_unsigned,	UTL_CRITERION_SCALAR, NULL);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, NULL);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, NULL);
    
	// Define RTVs and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
	doublertv.SetValue (1, 6.5);
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria, false);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 		intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);
    
    start_timer();
    bool result = serializer.Resolve();
    cout << "	Resolve time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (result, true);

    bool scalar_flag = serializer.IsAllScalar();
    CHECK_EQUAL (scalar_flag, false);

    PinML pins_to_serialize = serializer.GetPinsToSerialize();
    CHECK_EQUAL (pins_to_serialize.GetNumPins(), 0);
    
    const std::vector<UTL_PGID_AND_VALUES_PAIR>& pgid_and_values
    	= serializer.GetPgidAndValuesPairs();
    CHECK_EQUAL (pgid_and_values.size(), 16);
}

/*
TEST(PHXSerializerIteratorTest)
{
	// The PHX iterator is in the focus of the test.

	cout << "PHX Serializer iterator test..." << endl;

    PinML 		pins ("All_Pins"); // this pinlist consists of Pin0..Pin15
    utl_IPinML 	ipins = UTL_GetInternalPinML(pins);

    UTL_SERIALIZE_CRITERIA criteria;
    criteria.AddDouble 	(criterion_double, 	UTL_CRITERION_SCALAR, PrFloat);
    criteria.AddInt 	(criterion_int, 	UTL_CRITERION_SCALAR, PrInt);
    criteria.AddUnsigned(criterion_unsigned,UTL_CRITERION_SCALAR, PrUnsigned);
    criteria.AddBool 	(criterion_bool, 	UTL_CRITERION_SCALAR, PrBool);
    criteria.AddInt 	(criterion_enum, 	UTL_CRITERION_SCALAR, PrEnum);
    
	// Define RTVs for the criteria and assign them
    FloatM1D	doublertv 	(pins.GetNumPins());
    IntM1D		intrtv 		(pins.GetNumPins());
    UnsignedM1D	unsignedrtv (pins.GetNumPins());
    BoolM1D		boolrtv 	(pins.GetNumPins());
	MyEnumM1D	enumrtv 	(pins.GetNumPins());
	doublertv 	= 5.5;
    intrtv		= 6;
    unsignedrtv	= 7;
    boolrtv		= true;
	enumrtv		= my_enum3;   

	// Set the property cache to the same values to make all RTVs redundant
    PrFloat->SetCache 		(ipins, doublertv);
    PrInt->SetCache 		(ipins, intrtv);
    PrUnsigned->SetCache 	(ipins, unsignedrtv);
    PrBool->SetCache 		(ipins, boolrtv);
    PrEnum->SetCache 		(ipins, enumrtv);

    // Setup the serializer
  	UTL_SERIALIZER serializer (ipins, criteria);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

	// Check for an empty iteration loop
    UTL_SERIALIZER_PHX_ITER siter(serializer, true); 
    for (siter.Begin(); !siter.End(); ++siter) // Resolve happens at Begin
    {
    	// This should never get executed:
    	CHECK_EQUAL (1, 2);
    }
    
    // Reset the serializer and change the RTVs to cause pin serializetion:
    serializer.Reset();
	boolrtv[SITE_1][0] 	= false; 	// Will serialize Pin0
	intrtv[SITE_2][1] 	= 8; 		// Will serialize Pin1
	doublertv.SetValue (2, 6.5);	// Will group Pin2..Pin5 separately from the rest
	doublertv.SetValue (3, 6.5);
	doublertv.SetValue (4, 6.5);
	doublertv.SetValue (5, 6.5);
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

	// Setup the cache with non-redundant values
    FloatM1D	doublecache 	(pins.GetNumPins());
    IntM1D		intcache 		(pins.GetNumPins());
    UnsignedM1D	unsignedcache 	(pins.GetNumPins());
    BoolM1D		boolcache 		(pins.GetNumPins());
	MyEnumM1D	enumcache 		(pins.GetNumPins());
	doublecache 	= 1;
    intcache		= 2;
    unsignedcache	= 3;
    boolcache		= false;
	enumcache		= my_enum1;   
    PrFloat->SetCache 		(ipins, doublecache);
    PrInt->SetCache 		(ipins, intcache);
    PrUnsigned->SetCache 	(ipins, unsignedcache);
    PrBool->SetCache 		(ipins, boolcache);
    PrEnum->SetCache 		(ipins, enumcache);
    
    start_timer();
	// Test all loops: serial (Pin0, Pin1), parallel (Pin6-Pin15, Pin2-Pin5).
    // Don't update the cache.
	int loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !siter.End(); ++siter, ++loop)
    {
    	double   dnew = siter.GetNewDoubleValue (criterion_double);
    	double   dold = siter.GetOldDoubleValue (criterion_double);
    	int	     inew = siter.GetNewIntValue (criterion_int);
    	int      iold = siter.GetOldIntValue (criterion_int);
    	unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
    	unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
    	bool 	 bnew = siter.GetNewBoolValue(criterion_bool);
    	bool 	 bold = siter.GetOldBoolValue(criterion_bool);
    	int	     enew = siter.GetNewIntValue (criterion_enum);
    	int      eold = siter.GetOldIntValue (criterion_enum);
        const utl_PinSRec& 	  		srec 	= siter.GetPinSRec();
    	utl_IPinML 			  		ipinml 	= siter.GetIPinML();
        const LTXC::Core::Resource& res    	= siter.GetResource();
        UTL_SERIALIZER_ITER::MODE mode 	= siter.GetCurrentMode();
        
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
            	break;
        	case 13: // Pin6-Pin15, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        	case 14: // Pin2-Pin5, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	PinML("Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        }
    }
    cout << "	Resolve and iterate and test time, s: " << stop_timer() << endl;    

	// Test the cache for not being updated:
    FloatM1D	doublerd 	(pins.GetNumPins());
    IntM1D		intrd 		(pins.GetNumPins());
    UnsignedM1D	unsignedrd 	(pins.GetNumPins());
    BoolM1D		boolrd 		(pins.GetNumPins());
	MyEnumM1D	enumrd 		(pins.GetNumPins());
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublecache, doublerd);
    CHECK_EQUAL (intcache, intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache, boolrd);
    CHECK_EQUAL (enumcache, enumrd);
    
    start_timer();
	// Iterate just the serial loops. Don't update the cache.
	loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !siter.End(); ++siter, ++loop)
    {
    	double   dnew = siter.GetNewDoubleValue (criterion_double);
    	double   dold = siter.GetOldDoubleValue (criterion_double);
    	int	     inew = siter.GetNewIntValue (criterion_int);
    	int      iold = siter.GetOldIntValue (criterion_int);
    	unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
    	unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
    	bool 	 bnew = siter.GetNewBoolValue(criterion_bool);
    	bool 	 bold = siter.GetOldBoolValue(criterion_bool);
    	int	     enew = siter.GetNewIntValue (criterion_enum);
    	int      eold = siter.GetOldIntValue (criterion_enum);
        const utl_PinSRec& 	srec 		= siter.GetPinSRec();
    	utl_IPinML 			ipinml 		= siter.GetIPinML();
        UTL_SERIALIZER_ITER::MODE mode 	= siter.GetCurrentMode();
        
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
            	break;
        }
    }
    cout << "	Iterate serial pins and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 13);
	
    // Test the cache for not being updated:
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublecache, doublerd);
    CHECK_EQUAL (intcache, intrd);
    CHECK_EQUAL (unsignedcache, unsignedrd);
    CHECK_EQUAL (boolcache, boolrd);
    CHECK_EQUAL (enumcache, enumrd);

    start_timer();
	// Test the parallel loops and update the cache.
	loop = 1;
    for (siter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS); !siter.End(); ++siter, ++loop)
    {
    	double   dnew = siter.GetNewDoubleValue (criterion_double);
    	double   dold = siter.GetOldDoubleValue (criterion_double);
    	int	     inew = siter.GetNewIntValue (criterion_int);
    	int      iold = siter.GetOldIntValue (criterion_int);
    	unsigned unew = siter.GetNewUnsignedValue(criterion_unsigned);
    	unsigned uold = siter.GetOldUnsignedValue(criterion_unsigned);
    	bool 	 bnew = siter.GetNewBoolValue(criterion_bool);
    	bool 	 bold = siter.GetOldBoolValue(criterion_bool);
    	int	     enew = siter.GetNewIntValue (criterion_enum);
    	int      eold = siter.GetOldIntValue (criterion_enum);
        const utl_PinSRec& 	srec 		= siter.GetPinSRec();
    	utl_IPinML 			ipinml 		= siter.GetIPinML();
        UTL_SERIALIZER_ITER::MODE mode 	= siter.GetCurrentMode();
        
        switch (loop)
        {
        	case 1: // Pin6-Pin15, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	pins - PinML("Pin0+Pin1+Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        	case 2: // Pin2-Pin5, all sites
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
    			CHECK_EQUAL (UTL_GetPinMLFromPgid(ipinml.GetPgid()), 
                	PinML("Pin2+Pin3+Pin4+Pin5"));
                CHECK_EQUAL (mode, UTL_SERIALIZER_ITER::PARALLEL_GROUPS);
            	break;
        }
    }
    cout << "	Iterate parallel groups and test time, s: " << stop_timer() << endl;    
    CHECK_EQUAL (loop, 3);
    
    // Test the cache for being updated from non-scalar RTVs:
    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);
    
    // Test the cache update from scalar RTVs:
    serializer.Reset();
	doublertv   = 5.5;
	intrtv	 	= 6;
	boolrtv 	= true; 	
  	serializer.SetDouble 	(criterion_double, 	doublertv);
  	serializer.SetInt 		(criterion_int, 	intrtv);
  	serializer.SetUnsigned 	(criterion_unsigned, unsignedrtv);
  	serializer.SetBool 		(criterion_bool, 	boolrtv);
  	serializer.SetInt 		(criterion_enum, 	enumrtv);

    PrFloat->SetCache 		(ipins, doublecache);
    PrInt->SetCache 		(ipins, intcache);
    PrUnsigned->SetCache 	(ipins, unsignedcache);
    PrBool->SetCache 		(ipins, boolcache);
    PrEnum->SetCache 		(ipins, enumcache);

	loop = 1;
    for (siter.Begin(); !siter.End(); ++siter, ++loop) {}
    CHECK_EQUAL (loop, 2);

    PrFloat->Get 	(ipins, doublerd);
    PrInt->Get 		(ipins, intrd);
    PrUnsigned->Get	(ipins, unsignedrd);
    PrBool->Get 	(ipins, boolrd);
    PrEnum->Get 	(ipins, enumrd);
    CHECK_EQUAL (doublertv, doublerd);
    CHECK_EQUAL (intrtv, intrd);
    CHECK_EQUAL (unsignedrtv, unsignedrd);
    CHECK_EQUAL (boolrtv, boolrd);
    CHECK_EQUAL (enumrtv, enumrd);
}
*/

LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoards.uno", Setup);
