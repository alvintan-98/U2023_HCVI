#include "UnisonDatalog.h"
#include <typeinfo>

#include <unit_test/LtxSutMacros.h>
#include <UTL_BaseMid.h>
#include <UTL_UTest.h>
#include "UtlDatalogMethod.h"
#include <dev/UTLDriverManager.h>


#include <dlfcn.h>
#include <unistd.h>
#include <iostream>

using namespace UTL;
using namespace std;

static vector<int> PTRCount;
static vector<int> SOTCount;
static vector<int> EOTCount;

static const char *formats[] = {"ASCII", "STDFV4", 0};

BothDlogMethod::BothDlogMethod() : DatalogMethod(formats)
{
        RegisterAttribute(MultiSite, "MultiSite"); 
        RegisterAttribute(TestSummary, "TestSummary");
        RegisterAttribute(Scaling, "Scaling");

        RegisterEvent("StartOfTest", &BothDlogMethod::StartOfTest);
        RegisterEvent("ParametricTest", &BothDlogMethod::ParametricTest);
        RegisterEvent("EndOfTest",   &BothDlogMethod::EndOfTest);
}

BothDlogMethod::~BothDlogMethod() 
{
}

DatalogData *BothDlogMethod::ParametricTest(const DatalogBaseUserData *) 
{
        return new DlogDataPTR(GetDatalogSlot());
}

DatalogData *BothDlogMethod::StartOfTest(const DatalogBaseUserData *) 
{
        return new DlogDataSOT(GetDatalogSlot());
}

DatalogData *BothDlogMethod::EndOfTest(const DatalogBaseUserData *)
{
        return new DlogDataEOT(GetDatalogSlot());
}


DlogDataPTR::DlogDataPTR(int slot)
{
        execSlot = slot;
}

DlogDataPTR::~DlogDataPTR()
{
}

void DlogDataPTR::Format(const char *format, bool, std::ostream &output)
{
        PTRCount[execSlot]++;
}

DlogDataSOT::DlogDataSOT(int slot)
{
        execSlot = slot;
}

DlogDataSOT::~DlogDataSOT()
{
}

void DlogDataSOT::Format(const char *format, bool, std::ostream &output)
{
        SOTCount[execSlot]++;
}

DlogDataEOT::DlogDataEOT(int slot)
{
        execSlot = slot;
}

DlogDataEOT::~DlogDataEOT()
{
}

void DlogDataEOT::Format(const char *format, bool, std::ostream &output)
{
        EOTCount[execSlot]++;
}


DATALOG_METHOD_CLASS(BothDlogMethod);


TEST(UnisonDatalog)
{
        CHECK(UTL_MidData::InstallTableIntoSharedMemory());

        UTL_DatalogMethod *creator = (UTL_DatalogMethod *)TR_FindSymbol("BothDlogMethod", EV_MID_DATALOG_METHOD);
        CHECK(creator != 0);
        vector<DatalogMethod *> methods;
        int num_slots = 2 *                     /* 2 formats */
                        2 *                     /* immediate / buffered */ 
                        2 *                     /* enabled / disabled */
                        2;                      /* fail_only / all */
    int num_slots_per_run = num_slots/2;
        methods.resize(num_slots_per_run, NULL);
        vector<int> AllZeros;
        AllZeros.resize(num_slots_per_run, 0);
        PTRCount.resize(num_slots_per_run, 0);
        SOTCount.resize(num_slots_per_run, 0);
        EOTCount.resize(num_slots_per_run, 0);

    for( int numberOfRuns = 0 ; 2 > numberOfRuns; ++numberOfRuns)
    {
        int offset =  num_slots_per_run * numberOfRuns;

        UTLDatalogMethod::UninstallMethods();
        int slot;
        for (slot = 0; slot < num_slots_per_run; slot++) {
            CHECK(UTLDatalogMethod::DatalogMethodInstalled(slot) == false);
            methods[slot] = creator->CreateInstance();
            CHECK(methods[slot] != NULL);
            UTLDatalogMethod::InstallDatalogMethod(slot, formats[slot+offset & 0x1], *(methods[slot]), ((slot+offset) & 0x2) ? false : true, true);
            CHECK(UTLDatalogMethod::DatalogMethodInstalled(slot) == true);
            CHECK(methods[slot]->SetAttribute("DoesNotExist", true) == false);
            CHECK(methods[slot]->SetAttribute("MultiSite", true) == true);
        }
        int ii = 0;
        int NumLoops = 50;
        for (ii = 0; ii < NumLoops; ii++) {
    
                for (slot = 0; slot < num_slots_per_run; slot++)
                        UTLDatalogMethod::EnableDatalogMethod(slot, ((slot+offset) & 0x4) ? false : true, ((slot+offset) & 0x8) ? false : true);
                UTLDatalogMethod::DoStartOfTest();
                UTLDatalogMethod::DoCollection("ParametricTest", NULL, false);
                UTLDatalogMethod::DoCollection("ParametricTest", NULL, true);
                UTLDatalogMethod::DoCollection("ParametricTest", NULL, false);
                UTLDatalogMethod::DoEndOfTest();
                for (slot = 0; slot < num_slots_per_run; slot++) {
                        int exsot = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1);
                        int exptr = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 3 : 1) * (ii + 1);
                        int exeot = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1);
                        CHECK(SOTCount[slot] == exsot);
                        CHECK(PTRCount[slot] == exptr);
                        CHECK(EOTCount[slot] == exeot);
                }
        }
        SOTCount = AllZeros;
        PTRCount = AllZeros;
        EOTCount = AllZeros;
                                                // verify all passing does not record in fail only mode
        for (ii = 0; ii < NumLoops; ii++) {
    
                for (slot = 0; slot < num_slots_per_run; slot++)
                        UTLDatalogMethod::EnableDatalogMethod(slot, ((slot+offset) & 0x4) ? false : true, ((slot+offset) & 0x8) ? false : true);
                UTLDatalogMethod::DoStartOfTest();
                for (int zz = 0; zz < 100; zz++)
                    UTLDatalogMethod::DoCollection("ParametricTest", NULL, false);
                UTLDatalogMethod::DoEndOfTest();
                for (slot = 0; slot < num_slots_per_run; slot++) {
                        int exsot = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 0) * (ii + 1);
                        int exptr = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 100 : 0) * (ii + 1);
                        int exeot = ((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 0) * (ii + 1);
                        std::cout << "Slot/offset:"  << slot << "/" << offset << "  " << SOTCount[slot]  << " == " << exsot << std::endl;
                        CHECK(SOTCount[slot] == exsot);
                        CHECK(PTRCount[slot] == exptr);
                        CHECK(EOTCount[slot] == exeot);
                }
        }
    
        // Verify ILQA data is separate from PROD data
        SOTCount = AllZeros;
        PTRCount = AllZeros;
        EOTCount = AllZeros;
        UTLDatalogMethod::UninstallMethods();
        for (slot = 0; slot < num_slots_per_run; slot++) 
        {
            CHECK(UTLDatalogMethod::DatalogMethodInstalled(slot) == false);
            delete methods[slot];
            methods[slot] = creator->CreateInstance();
            CHECK(methods[slot] != NULL);
            UTLDatalogMethod::InstallDatalogMethod(slot, formats[(slot+offset) & 0x1], *(methods[slot]), true, true, ((slot+offset) & 0x2) ? true : false);
            CHECK(UTLDatalogMethod::DatalogMethodInstalled(slot) == true);
            CHECK(methods[slot]->SetAttribute("DoesNotExist", true) == false);
            CHECK(methods[slot]->SetAttribute("MultiSite", true) == true);
        }
        for (ii = 0; ii < NumLoops; ii++) 
        {
            for (slot = 0; slot < num_slots_per_run; slot++) 
                UTLDatalogMethod::EnableDatalogMethod(slot, ((slot+offset) & 0x4) ? false : true, ((slot+offset) & 0x8) ? false : true);

            bool enableQA = (ii < NumLoops / 2);
            if (enableQA)
                IsILQARunning = true;

            UTLDatalogMethod::DoStartOfTest();
            UTLDatalogMethod::DoCollection("ParametricTest", NULL, false);
            UTLDatalogMethod::DoCollection("ParametricTest", NULL, true);
            UTLDatalogMethod::DoCollection("ParametricTest", NULL, false);
            UTLDatalogMethod::DoEndOfTest();
                
            for (slot = 0; slot < num_slots_per_run; slot++) 
            {
                if (enableQA) 
                {
                    int exsot = (slot+offset & 0x2) ? (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1)) : 0;
                    int exptr = (slot+offset & 0x2) ? (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 3 : 1) * (ii + 1)) : 0;
                    int exeot = (slot+offset & 0x2) ? (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1)) : 0;
                    CHECK_EQUAL(SOTCount[slot], exsot);
                    CHECK_EQUAL(PTRCount[slot], exptr);
                    CHECK_EQUAL(EOTCount[slot], exeot);
                }
                else 
                {
                    int exsot = (slot+offset & 0x2) ?  (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 1 : 1) * (NumLoops / 2)) : (((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1 - (NumLoops / 2)));
                    int exptr = (slot+offset & 0x2) ?  (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 3 : 1) * (NumLoops / 2)) : (((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 3 : 1) * (ii + 1 - (NumLoops / 2)));
                    int exeot = (slot+offset & 0x2) ?  (((slot+offset) & 0x4) ? 0 : (((slot+offset) & 0x8) ? 1 : 1) * (NumLoops / 2)) : (((slot+offset) & 0x4) ? 0 :  (((slot+offset) & 0x8) ? 1 : 1) * (ii + 1 - (NumLoops / 2)));
                    CHECK_EQUAL(SOTCount[slot], exsot);
                    CHECK_EQUAL(PTRCount[slot], exptr);
                    CHECK_EQUAL(EOTCount[slot], exeot);
                }
            }
            IsILQARunning = false;
        }

        SOTCount = AllZeros;
        PTRCount = AllZeros;
        EOTCount = AllZeros;     
        UTLDatalogMethod::UninstallMethods();
        for (slot = 0; slot < num_slots_per_run; slot++) 
        {
            CHECK(UTLDatalogMethod::DatalogMethodInstalled(slot) == false);
            delete methods[slot];
        }
    }
}

bool PreSetup(void)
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

// SIMPLE_RUN_ALL_WITH_PRE_SETUP(PreSetup)
SIMPLE_RUN_ALL()

