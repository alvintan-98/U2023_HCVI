// ****************************** Unison ***************************************
// UODXrefTest.cpp
// Unit test code for GenericUODPatXref objects for backward tracaebility from 
// segment lookup tester address to source address.
// ****************************** Unison ***************************************

#include <EVO_ExtIntf.hxx>

#include <unit_test/LtxSutMacros.h>
#include <BaseObjSupport.h>


//============================================================================
//.
//============================================================================
TEST(TestExtIntf)
{
    EVO_ExtIntf *intf = new(BASE_SHMINFO) EVO_ExtIntf("ART_EXTINTF01");

   // Test EIM part of object
    CHECK_EQUAL(intf->GetIntfType(), ExtIntf_NONE);
    CHECK_EQUAL(intf->GetIntfTypeString(), "ExtIntf_NONE");
    char *option1 = NULL;
    char *value1 = NULL;
    intf->InsertName("TestEIM1");
    intf->InsertName("TestEIM2");
    CHECK_EQUAL(intf->GetIntfType(), ExtIntf_EIM);
    CHECK_EQUAL(intf->GetIntfTypeString(), "ExtIntf_EIM");
    Chrptr1dArray *name_list = intf->GetNameList();
    CHECK_EQUAL( name_list->LargestDefined()+1, 2);
    CHECK_EQUAL((char*)(*name_list)[0].GetString(), "TestEIM1");
    CHECK_EQUAL((char*)(*name_list)[1].GetString(), "TestEIM2");
    intf->DeleteName("TestEIM1");
    name_list = intf->GetNameList();
    CHECK_EQUAL( name_list->LargestDefined()+1, 1);
    CHECK_EQUAL((char*)(*name_list)[0].GetString(), "TestEIM2");
	
    CHECK_EQUAL(intf->GetRobot(), "");
    CHECK_EQUAL(intf->NumOptions(), 0);
    CHECK_EQUAL(intf->GetOption(0, option1, value1), false);
    CHECK_EQUAL(intf->InsertRobot("Robot1"), false);
    CHECK_EQUAL(intf->InsertOption("option01", "value01"), false);

    intf->ClearExtIntf();
    CHECK_EQUAL(intf->GetRobot(), "");
    CHECK_EQUAL(intf->GetOption(0, option1, value1), false);
    CHECK_EQUAL(intf->InsertOption("option01", "value01"), false);
    CHECK_EQUAL(intf->NumOptions(), 0);
    CHECK(intf->GetNameList() == NULL);	
    CHECK_EQUAL(intf->GetIntfType(), ExtIntf_NONE);
    CHECK_EQUAL(intf->GetIntfTypeString(), "ExtIntf_NONE");

    // Test Robot part of the object
    intf->InsertRobot("Robot01");
    CHECK_EQUAL(intf->GetIntfType(), ExtIntf_CURI);
    CHECK_EQUAL(intf->GetIntfTypeString(), "ExtIntf_CURI");
    intf->InsertOption("Option01", "Value01");
    intf->InsertOption("Option02", "Value02");
    intf->InsertOption("Option03", "Value03");
    intf->InsertOption("Option04", "Value04");
    CHECK_EQUAL(intf->GetRobot(),"Robot01");
    CHECK_EQUAL(intf->NumOptions(), 4);
    CHECK_EQUAL(intf->GetOption(0, option1, value1), true);
    CHECK_EQUAL(option1, "Option01");
    CHECK_EQUAL(value1, "Value01");	
    CHECK_EQUAL(intf->GetOption(1, option1, value1), true);
    CHECK_EQUAL(option1, "Option02");
    CHECK_EQUAL(value1, "Value02");	
    CHECK_EQUAL(intf->GetOption(2, option1, value1), true);
    CHECK_EQUAL(option1, "Option03");
    CHECK_EQUAL(value1, "Value03");	
    CHECK_EQUAL(intf->GetOption(3, option1, value1), true);
    CHECK_EQUAL(option1, "Option04");
    CHECK_EQUAL(value1, "Value04");	

    intf->DeleteOption(2);
    CHECK_EQUAL(intf->NumOptions(), 3);
    CHECK_EQUAL(intf->GetOption(2, option1, value1), true);
    CHECK_EQUAL(option1, "Option04");
    CHECK_EQUAL(value1, "Value04");	

    CHECK_EQUAL(intf->InsertName("EIM01"), false);
    CHECK(intf->GetNameList() == NULL);
	
    intf->DeleteRobot();
    CHECK(intf->GetNameList() == NULL);
    CHECK_EQUAL(intf->GetRobot(), "");
    CHECK_EQUAL(intf->NumOptions(), 0);
    CHECK_EQUAL(intf->GetOption(0, option1, value1), false);
    CHECK_EQUAL(intf->InsertOption("option01", "value01"), false);
    CHECK(intf->GetNameList() == NULL);	
    CHECK_EQUAL(intf->GetIntfType(), ExtIntf_NONE);
    CHECK_EQUAL(intf->GetIntfTypeString(), "ExtIntf_NONE");
}


SIMPLE_RUN_ALL();

