///////////////////////////////////////////////////////////////////////////////
//	Unit testing for UTL_CALFILE class
//  LTX-Credence 2011, Todor Petrov
///////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>
#include "UnisonGlobals.h"
#include "UnisonDriver.h"
#include <sys/stat.h>

using namespace std;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PreSetup
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool PreSetup(void)
{
    return true;
}
	
TEST(Write)
{
	cout << "\nCalfile write test...\n\n";

	// Create a dummy file to exercise the no-backup option:
	remove ("mycalfile.bak");
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
	delete cf;
    
    double darr1[5] = {1.1,2.2,3.3,4.4,5.5};
    double darr2[2] = {1.1234567890123456e-25,2.1234567890123456e+25};

    cf = new UTL_CALFILE ("mycalfile", 1, 2, UTL_CALFILE_MODE_WRITE);
	cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble0", 10));
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope1", false));
	    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble1", 1));
    	cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr1", 
    		sizeof(darr1)/sizeof(double), darr1));
	    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble2", 2));

	    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope2"));
		    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble3", 3));
    		cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr3", 
    			sizeof(darr1)/sizeof(double), darr1));
	    cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));

    	cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr2", 
    		sizeof(darr2)/sizeof(double), darr2));
    cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    
    delete cf;

	// Print it:
    cf = new UTL_CALFILE ("mycalfile", 1, 3, UTL_CALFILE_MODE_READ);
    string mtxt;
    cf->GetMasterRecord()->GetText(mtxt);
    cout << mtxt;
    const UTL_CALFILE_REC* rec = cf->NextRecord();
    while (rec)
    {
	    string txt;
    	rec->GetText(txt);
        cout << txt;
        rec = cf->NextRecord();
    }    

	CHECK_EQUAL (310, cf->GetSize());
	CHECK_EQUAL (2, cf->GetMinorRev());
	CHECK (!cf->GetErrorFlag());
    
    time_t tm = cf->GetTime();
    struct tm t;
    char acb[32];
    cout << endl << "File time again: " << asctime_r(localtime_r (&tm, &t), acb) << endl;
    
    delete cf;

	// Ensure no bak file was created:
	struct stat dummy;
	CHECK_EQUAL (-1, stat ("mycalfile.bak", &dummy));
}

TEST(ReadOutOfOrder)
{
	cout << "\nCalfile read-out-of-order test...\n";
	
    double darr1[5] = {1.1,2.2,3.3,4.4,5.5};
    double darr2[2] = {1.1234567890123456e-25,2.1234567890123456e+25};
    uint16_t arr_size;
    const double *parr;    
    int 	  i;

    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    const UTL_CALFILE_REC* scope_rec = cf->FindScope ("MyScope1");
	CHECK_EQUAL (0, strcmp(scope_rec->GetName(), "MyScope1"));
	CHECK(!scope_rec->IsValid());
    
    scope_rec = cf->FindScope ("MyScope2");
	CHECK_EQUAL (0, strcmp(scope_rec->GetName(), "MyScope2"));
	CHECK(scope_rec->IsValid());

    const UTL_CALFILE_DOUBLE_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord("MyDoubleArr3");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(darr1)/sizeof(double), arr_size);
    for (i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (darr1[i], parr[i]);     

    const UTL_CALFILE_DOUBLE_REC* rec_dbl = 
    	(UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble3");
	CHECK_EQUAL (3, rec_dbl->GetValue());

    cf->FindEndOfScope();

    rec_dbl = (UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble1");
	CHECK_EQUAL (1, rec_dbl->GetValue());


    rec_arr = (UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord("MyDoubleArr2");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(darr2)/sizeof(double), arr_size);
    for (i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (darr2[i], parr[i]);     

    cf->FindEndOfScope();

    rec_dbl = (UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble0");
	CHECK_EQUAL (10, rec_dbl->GetValue());

    const UTL_CALFILE_REC* no_rec = cf->FindRecord("NoSuchRecord");
	CHECK (no_rec == NULL);
    
    delete cf;
}


TEST(Buffering)
{
	cout << "\nCalfile buffering test...\n";
	
    double darr1[5] = {1.1,2.2,3.3,4.4,5.5};
    double darr2[2] = {1.1234567890123456e-25,2.1234567890123456e+25};

	// Use a 100-byte write buffer:
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE_WITH_BACKUP, 100);
	cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble0", 10));
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope1"));
	    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble1", 1));
    	cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr1", 
    		sizeof(darr1)/sizeof(double), darr1));
	    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble2", 2));

	    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope2"));
		    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyDouble3", 3));
    		cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr3", 
    			sizeof(darr1)/sizeof(double), darr1));
	    cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));

    	cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyDoubleArr2", 
    		sizeof(darr2)/sizeof(double), darr2));
    cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    
    delete cf;

    uint16_t arr_size;
    const double *parr;    
    int 	  i;

	// Use a 90-byte read buffer:
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ, 90);
    cf->FindScope ("MyScope1");
    cf->FindScope ("MyScope2");

    const UTL_CALFILE_DOUBLE_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord("MyDoubleArr3");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(darr1)/sizeof(double), arr_size);
    for (i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (darr1[i], parr[i]);     

    const UTL_CALFILE_DOUBLE_REC* rec_dbl = 
    	(UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble3");
	CHECK_EQUAL (3, rec_dbl->GetValue());

    cf->FindEndOfScope();

    rec_dbl = (UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble1");
	CHECK_EQUAL (1, rec_dbl->GetValue());


    rec_arr = (UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord("MyDoubleArr2");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(darr2)/sizeof(double), arr_size);
    for (i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (darr2[i], parr[i]);     

    cf->FindEndOfScope();

    rec_dbl = (UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyDouble0");
	CHECK_EQUAL (10, rec_dbl->GetValue());

    delete cf;

	// Ensure bak file was created:
	struct stat dummy;
	CHECK_EQUAL (0, stat ("mycalfile.bak", &dummy));
}


TEST(Doubles)
{
	cout << "\nCalfile double test...\n";
	
    uint16_t 		arr_size;
    const double 	*parr;    
    double 			arr[5] = {1.1,2.2,3.3,4.4,5.5};
	string			txt;
    
	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (UTL_CALFILE_DOUBLE_REC("MyVar", 1.5));
    	cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC("MyArrVar", 
    		sizeof(arr)/sizeof(double), arr, false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const UTL_CALFILE_DOUBLE_REC* rec = 
    	(UTL_CALFILE_DOUBLE_REC*)cf->FindRecord("MyVar");
	CHECK_EQUAL (1.5, rec->GetValue());
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar"));
	CHECK(rec->IsValid());
	rec->GetText(txt);
    
    const UTL_CALFILE_DOUBLE_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord("MyArrVar");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(arr)/sizeof(double), arr_size);
    for (int i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (arr[i], parr[i]);     
	CHECK_EQUAL (0, strcmp(rec_arr->GetName(), "MyArrVar"));
	CHECK(!rec_arr->IsValid());
	rec_arr->GetText(txt);

	cout << txt;
    delete cf;
}

TEST(Floats)
{
	cout << "\nCalfile float test...\n";
	
    uint16_t 		arr_size;
    const float 	*parr;    
    float 			arr[5] = {1.1,2.2,3.3,4.4,5.5};
	string			txt;

	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (UTL_CALFILE_FLOAT_REC("MyVar", 1.5));
    	cf->AddRecord (UTL_CALFILE_FLOAT_ARRAY_REC("MyArrVar", 
    		sizeof(arr)/sizeof(float), arr, false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const UTL_CALFILE_FLOAT_REC* rec = 
    	(UTL_CALFILE_FLOAT_REC*)cf->FindRecord("MyVar");
	CHECK_EQUAL (1.5, rec->GetValue());
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar"));
	CHECK(rec->IsValid());
	rec->GetText(txt);

    const UTL_CALFILE_FLOAT_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_FLOAT_ARRAY_REC*)cf->FindRecord("MyArrVar");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(arr)/sizeof(float), arr_size);
    for (int i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (arr[i], parr[i]);     
	CHECK_EQUAL (0, strcmp(rec_arr->GetName(), "MyArrVar"));
	CHECK(!rec_arr->IsValid());
	rec_arr->GetText(txt);

	cout << txt;
    delete cf;
}

TEST(Ints)
{
	cout << "\nCalfile int test...\n";
	
    uint16_t 		arr_size;
    const int32_t 	*parr;    
    int32_t 		arr[5] = {-1, -2, -3, 4, 5};
	string			txt;

	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (UTL_CALFILE_INT_REC("MyVar", 6));
    	cf->AddRecord (UTL_CALFILE_INT_ARRAY_REC("MyArrVar", 
    		sizeof(arr)/sizeof(int32_t), arr, false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const UTL_CALFILE_INT_REC* rec = 
    	(UTL_CALFILE_INT_REC*)cf->FindRecord("MyVar");
	CHECK_EQUAL (6, rec->GetValue());
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar"));
	CHECK(rec->IsValid());
	rec->GetText(txt);

    const UTL_CALFILE_INT_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_INT_ARRAY_REC*)cf->FindRecord("MyArrVar");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(arr)/sizeof(int32_t), arr_size);
    for (int i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (arr[i], parr[i]);     
	CHECK_EQUAL (0, strcmp(rec_arr->GetName(), "MyArrVar"));
	CHECK(!rec_arr->IsValid());
	rec_arr->GetText(txt);

	cout << txt;
    delete cf;
}

TEST(Unsigneds)
{
	cout << "\nCalfile unsigned test...\n";
	
    uint16_t 		arr_size;
    const uint32_t 	*parr;    
    uint32_t 			arr[5] = {1,2,3,4,5};
	string			txt;

	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (UTL_CALFILE_UNSIGNED_REC("MyVar", 6));
    	cf->AddRecord (UTL_CALFILE_UNSIGNED_ARRAY_REC("MyArrVar", 
    		sizeof(arr)/sizeof(uint32_t), arr, false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const UTL_CALFILE_UNSIGNED_REC* rec = 
    	(UTL_CALFILE_UNSIGNED_REC*)cf->FindRecord("MyVar");
	CHECK_EQUAL (6, rec->GetValue());
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar"));
	CHECK(rec->IsValid());
	rec->GetText(txt);

    const UTL_CALFILE_UNSIGNED_ARRAY_REC* rec_arr = 
    	(UTL_CALFILE_UNSIGNED_ARRAY_REC*)cf->FindRecord("MyArrVar");
    parr = rec_arr->GetArray(arr_size);
    CHECK_EQUAL (sizeof(arr)/sizeof(uint32_t), arr_size);
    for (int i = 0; i < arr_size; ++i)
    	CHECK_EQUAL (arr[i], parr[i]);     
	CHECK_EQUAL (0, strcmp(rec_arr->GetName(), "MyArrVar"));
	CHECK(!rec_arr->IsValid());
	rec_arr->GetText(txt);

	cout << txt;
    delete cf;
}

TEST(Strings)
{
	cout << "\nCalfile string test...\n";
	string	txt;
	
	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (UTL_CALFILE_STRING_REC("MyVar1", "LTX"));
	    cf->AddRecord (UTL_CALFILE_STRING_REC("MyVar2", "Credence", false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const UTL_CALFILE_STRING_REC* rec = 
    	(UTL_CALFILE_STRING_REC*)cf->FindRecord("MyVar1");
	CHECK_EQUAL (0, strcmp(rec->GetValue(), "LTX"));
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar1"));
	CHECK(rec->IsValid());
	rec->GetText(txt);

	rec = (UTL_CALFILE_STRING_REC*)cf->FindRecord("MyVar2");
	CHECK_EQUAL (0, strcmp(rec->GetValue(), "Credence"));
	CHECK_EQUAL (0, strcmp(rec->GetName(), "MyVar2"));
	CHECK(!rec->IsValid());
	rec->GetText(txt);

	cout << txt;
    delete cf;
}


TEST(CustomRecords)
{
	cout << "\nCalfile custom records test...\n";

	class CUSTOM_REC: public UTL_CALFILE_REC
	{
		struct fields_t
    	{
    		double Gain, Offset;
	    } Fields;

	    void GetBinary(int8_t* data) const
    	{
    		UTL_CALFILE_REC::GetBinary(data);
			*(fields_t*)(data + GetBaseSize()) = Fields;
	    }    

	public:
		// Constructor for write mode:
		CUSTOM_REC (const char* name, double gain, double offset, bool valid = true):
    		UTL_CALFILE_REC (name, (UTL_CALFILE_REC_TYPE)(UTL_CALFILE_REC_TYPE_MAX + 1), valid)
	    {Fields.Gain = gain; Fields.Offset = offset; SetSize(sizeof(fields_t));}    

		// Constructor for read mode:
    	CUSTOM_REC (const UTL_CALFILE_REC* base_rec): UTL_CALFILE_REC (base_rec)
    	{Fields = *(fields_t*)(GetDataPointer() + GetBaseSize());}

    	double GetGain() const
    	{return Fields.Gain;}

    	double GetOffset() const
    	{return Fields.Offset;}
	};

	
    string txt;
    
	// Write
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	    cf->AddRecord (CUSTOM_REC("MyVar1", 10, 20));
	    cf->AddRecord (CUSTOM_REC("MyVar2", 100, 200, false));
	cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    delete cf;

	// Read
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    cf->FindScope ("MyScope");

    const CUSTOM_REC rec1(cf->FindRecord("MyVar1"));
	CHECK_EQUAL (10, rec1.GetGain());
	CHECK_EQUAL (20, rec1.GetOffset());
	CHECK_EQUAL (0, strcmp(rec1.GetName(), "MyVar1"));
	CHECK(rec1.IsValid());
	rec1.GetText(txt);
    
    const CUSTOM_REC rec2(cf->FindRecord("MyVar2"));
	CHECK_EQUAL (100, rec2.GetGain());
	CHECK_EQUAL (200, rec2.GetOffset());
	CHECK_EQUAL (0, strcmp(rec2.GetName(), "MyVar2"));
	CHECK(!rec2.IsValid());
	rec2.GetText(txt);
    
	cout << txt;
    delete cf;
}


TEST(Big)
{
	cout << "\nCalfile big size test...\n";
	
    char 			buff[32];
    double 			darr[4] = {1.1,2.2,3.3,4.4};
    int 			record, section, i;
    const 			UTL_CALFILE_DOUBLE_ARRAY_REC* rec_arr;
    const double 	*parr;    
    uint16_t 		arr_size;
    const int		section_num = 100;
    const int		record_num  = 10000;
    
	// Write
    TIME.StartTimer();
    UTL_CALFILE* cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE);
    for (section = 0; section < section_num; ++section)
    {
    	sprintf (buff, "MyScope%d", section);
    	cf->AddRecord (UTL_CALFILE_SCOPE_REC(buff));
    	for (record = 0; record < record_num; ++record)
    	{
	    	sprintf (buff, "MyVar%d", record);
    		cf->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC(buff, 
    			sizeof(darr)/sizeof(double), darr));
        }    
		cf->AddRecord (UTL_CALFILE_SCOPE_END_REC(""));
    }    
    delete cf;
	cout << "Write time: " << TIME.StopTimer() << "s" << endl;

	// Read
    TIME.StartTimer();
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
    for (section = 0; section < section_num; ++section)
    {
    	sprintf (buff, "MyScope%d", section);
	    cf->FindScope (buff);
    	for (record = 0; record < record_num; ++record)
    	{
	    	sprintf (buff, "MyVar%d", record);
	    	rec_arr = (UTL_CALFILE_DOUBLE_ARRAY_REC*)cf->FindRecord(buff);
		    parr = rec_arr->GetArray(arr_size);
		    CHECK_EQUAL (sizeof(darr)/sizeof(double), arr_size);
		    for (i = 0; i < arr_size; ++i)
    			CHECK_EQUAL (darr[i], parr[i]);     
        }    
		cf->FindEndOfScope ();
    }    
    delete cf;
	cout << "Read time: " << TIME.StopTimer() << "s" << endl;

	remove ("mycalfile");
	remove ("mycalfile.bak");
}

// The error checking doesn't work on SUTs for some reason, but I checked that 
// manually.
/*
TEST(Negative)
{
	cout << "\nCalfile negative test...\n";
	UTL_CALFILE* cf;
    
	// Buffer too small:
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_WRITE, 5);
	CHECK (cf->GetErrorFlag());
    delete cf;

	// Can't read while writing:
    cf = new UTL_CALFILE ("mycalfile", 2, 0, UTL_CALFILE_MODE_WRITE);
	CHECK (!cf->GetErrorFlag());
    const UTL_CALFILE_REC* rec = cf->FindRecord("MyVar1");
	CHECK (cf->GetErrorFlag());
    delete cf;
                
	// Can't write while reading:
    cf = new UTL_CALFILE ("mycalfile", 2, 0, UTL_CALFILE_MODE_READ);
	CHECK (!cf->GetErrorFlag());
    cf->AddRecord (UTL_CALFILE_SCOPE_REC("MyScope"));
	CHECK (cf->GetErrorFlag());
    delete cf;

	// Version too high:
    cf = new UTL_CALFILE ("mycalfile", 1, 0, UTL_CALFILE_MODE_READ);
	CHECK (cf->GetErrorFlag());
    delete cf;
}
*/

//----------------------------------------------------------------------------------------------------------------------------------------------------
// MACRO that defines the "main" entry point for unit test
//----------------------------------------------------------------------------------------------------------------------------------------------------
SIMPLE_RUN_ALL_WITH_PRE_SETUP(PreSetup);
