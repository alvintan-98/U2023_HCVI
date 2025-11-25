// ****************************** Unison ***************************************
// TimeBifs.cpp
// Unit test code for timeersion bifs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>


// ***************************************************************************** 

// NOTE If the token names change then 
// faprocbif_ut in /vobs/bifs/faproc_if/FaprocIF.cpp
// must also change to match the token names for unit testing.

TEST(Set)
{
    StringS token1 = "UnitTest token1";
    StringS value1 = "def";
    BoolS result = FAPROC.Set(token1, value1);
    if (result == true) {  // only true if can get to faproc
	StringS ret_val1;
	FAPROC.Get(token1, ret_val1);
	CHECK_EQUAL(value1, ret_val1);
    }

    StringS token2 = "UnitTest tk2";
    IntS value2 = 56;
    result = FAPROC.Set(token2, value2);
    if (result == true) {  // only true if can get to faproc
	IntS ret_val2;
	FAPROC.Get(token2, ret_val2);
	CHECK_EQUAL(value2, ret_val2);
    }

    StringM token3;
    StringM value3;
    
    char temp1[50] = "";
    char temp2[50] = "";
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	sprintf(temp1, "UnitTest token%c", '2'+(*si1));
	sprintf(temp2, "value%c", '2'+(*si1));
	token3[*si1] = temp1;
	value3[*si1] = temp2;
    }

    FAPROC.Set(token3, value3);  


    /****  
	   for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
	   std::cout << *si1 << " " << token3[*si1] << " " << value3[*si1] << std::endl;
	   }
    ****/
    StringM ret_val3;
    BoolM result3 = FAPROC.Get(token3, ret_val3);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	if (result3[*si1] == true) {
	    CHECK_EQUAL(value3[*si1], ret_val3[*si1]);
	}
    }

    StringM token7;
    IntM value7;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	sprintf(temp1, "UnitTest tk%c", '4'+(*si1));
	token7[*si1] = temp1;
	value7[*si1] = 4+(*si1);
    }

    FAPROC.Set(token7, value7);  
    /***   
	   for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); si1++) {
	   std::cout << *si1 << " " << token7[*si1] << " " << value7[*si1] << std::endl;
	   }
    ***/
    IntM ret_val7;
    BoolM result7 = FAPROC.Get(token7, ret_val7);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	if (result7[*si1] == true) {
	    CHECK_EQUAL(value7[*si1], ret_val7[*si1]);
	}
    }
}


TEST(Invoke)
{
    StringS token1 = "UT Timer Result";
    IntS value1 = 0;
    StringS command1 = "Start Timer";
    FAPROC.Set(token1, value1);
    BoolS result = FAPROC.Invoke(command1);
    if (result == true) {  // only true if can get to faproc
	IntS ret_val;
	StringS command2 = "Stop Timer";
	BoolS result = FAPROC.Invoke(command2, token1);
	FAPROC.Get(token1, ret_val);
	// std::cout << "Invoke " << ret_val << " : " << value1 << std::endl;
	CHECK(ret_val > value1);
    }

    // Test multisite functions	   (~~~ must checking with faproc ~~~)
    StringM token1m;
    IntM    value1m(0);
    IntM    ret_valm;
    StringM command1m("Start Timer");
    StringM command2m("Stop Timer");
    char temp1[30] = "";

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
   	sprintf(temp1, "UT Timer Result %c", '0'+(*si1));
	// std::cout << "temp1: " << temp1 << std::endl;
   	token1m[*si1] = temp1;
    }
    FAPROC.Set(token1m, value1m);
    BoolM resultm = FAPROC.Invoke(command1m);
    ret_valm = 0;
    FAPROC.Invoke(command2m, token1m);
    FAPROC.Get(token1m, ret_valm);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
	if (resultm[*si1] == true) {  // only true if can get to faproc
	    // std::cout << "Invoke multisite: " << ret_valm[*si1] << std::endl;
	    CHECK(ret_valm[*si1] > 0);
	}
    }
}

TEST(SendCommand)
{
    StringS cmd = "CMD_01";
    StringS param1 = "sparam";
    IntS param2 = 13;
    BoolS param3 = false;
    BoolS result = FAPROC.SendCommand(cmd, param1, param2, param3);
    // only 1-way communication
    // returns true if can get to faproc.
    // nothing to check just here as an example of how touse the call.
 
 }


//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
}


SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);








