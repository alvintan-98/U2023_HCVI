//******************************************************************************
//
//  Module : diagTestUtils.cxx
//  Purpose: Source file for diagTestUtils
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

//#include <IDrivers/IDrivers.h>
#include <IDrivers.h>
//#include <breakInTest.hxx>
//#include <breakOnFail.hxx>

#include <diagTestUtils.h>
//#include "diagTestUtils.mid"

//#include <symtab.hxx>
//#include <BaseObjSupport.h>


// Global variables ************************************************************

// Local file variables ********************************************************
static const int METER_BOX_GPIB_ADDR = 22;

// Macro Definition ************************************************************
#define MAX_INFO_STRING_LEN 1024


//------------------------------------------------------------------------------
// Method: 			diagTestUtils
// Description:		Default constructor
// Notes:
//------------------------------------------------------------------------------
diagTestUtils::diagTestUtils()
{
    IsTesterSimulated = false;
    // TODO: might be more needed here
}


//------------------------------------------------------------------------------
// Method: 			~diagTestUtils
// Description:		Destructor
// Notes:
//------------------------------------------------------------------------------
diagTestUtils::~diagTestUtils()
{
    IsTesterSimulated = false;
}


//------------------------------------------------------------------------------
// Method: 			GetOpVarInt
// Description:		Returns the opVarName value as an integer
// Preconditions:
// Inputs:			Operator Variable Name
// Return:			integer value if opVarName is found
// 				    0 if the opVarName is not found
// Notes:
//------------------------------------------------------------------------------
/*
int diagTestUtils::GetOpVarInt( const char* opVarName)
{
    BaseSymbol* pSymbol;  // Symbol class
    Expr* pExpression;  // Expression class
    int opVarInt=0;
    int opStrLength = 50;
    EV_String opVarNameStr(LEFT, opStrLength, opVarName);

    pSymbol = TR_FindSymbol( opVarName);
    if( (pSymbol!=NULL) && (pSymbol->GetType()==EV_TEST_OPTIONS))
    {
        pExpression = ((EVO_Option*)pSymbol)->GetContent();
        if( (pExpression!=NULL) && (pExpression->GetFundementalType()==EXPR_REAL) )
        {
            opVarInt = (int)pExpression->GetValue();
        }
        printf("Found %s OP-VAR of value %d\n", opVarNameStr.getSafeString(), opVarInt);
    }

    //TODO: Allow a single digit or a string of the form: "a-b" (channels a through b) or "a,b,d,f" (channels a, b, d and f)
    //Parse this string into an array of channels to run the test on

    return( opVarInt );
} // diagTestUtils::GetOpVarInt(char* opVarName)
*/
//------------------------------------------------------------------------------
// Method: 			GetOpVarFlt
// Description:		Returns the opVarName value as a double
// Preconditions:
// Inputs:			Operator Variable Name
// Return:			double value if opVarName is found
// 					0 if opVarName is not found
// Notes:
//------------------------------------------------------------------------------
/*
double diagTestUtils::GetOpVarFlt( const char* opVarName)
{
    BaseSymbol* pSymbol;  // Symbol class
    Expr* pExpression;  // Expression class
    double opVarDbl=0;
    int opStrLength = 50;
    EV_String opVarNameStr(LEFT, opStrLength, opVarName);

    pSymbol = TR_FindSymbol( opVarName);
    if( (pSymbol!=NULL) && (pSymbol->GetType()==EV_TEST_OPTIONS))
    {
        pExpression = ((EVO_Option*)pSymbol)->GetContent();
        if( (pExpression!=NULL) && (pExpression->GetFundementalType()==EXPR_REAL) )
        {
            opVarDbl = pExpression->GetValue();
        }
        printf("Found %s OP-VAR of value %d\n", opVarNameStr.getSafeString(), opVarDbl);
    }

    return( opVarDbl );
} // diagTestUtils::GetOpVarFlt(char* opVarName)
*/


//------------------------------------------------------------------------------
// Method: 			GetOpVarBool
// Description:		Returns the opVarName value as bool
// Preconditions:
// Inputs:			Operator Variable Name
// Return:			true = TRUE bool value
// 					false =  FALSE bool value(default)
// Notes:
//------------------------------------------------------------------------------
/*
  bool diagTestUtils::GetOpVarBool( const char* opVarName)
{
    BaseSymbol* pSymbol;  // Symbol class
    Expr* pExpression;  // Expression class
    int opVarInt=0;
    bool opVarBool = false;
    int opStrLength = 50;
    EV_String opVarNameStr(LEFT, opStrLength, opVarName);

    pSymbol = TR_FindSymbol( opVarName);
    if( (pSymbol!=NULL) && (pSymbol->GetType()==EV_TEST_OPTIONS))
    {
        pExpression = ((EVO_Option*)pSymbol)->GetContent();
        if( (pExpression!=NULL) && (pExpression->GetFundementalType()==EXPR_BOOLEAN) )
        {
            // TODO: check for bad expression
            //if (result == TR_NO_FLOAT || result == BAD_FLOAT_NUMBER)
            //{	LogError(MSG_ERROR_EVAL_ARG__d, GetErrArgNum());
            //	return 0;
            //}

            opVarBool = (bool)pExpression->GetValue();
            if( opVarBool==true )
            {
                printf("Found %s OP-VAR of true\n", opVarNameStr.getSafeString());
            }
            else
            {
                printf("Found %s OP-VAR of false\n", opVarNameStr.getSafeString());
            }
        }
    }
    return( opVarBool );
} // diagTestUtils::GetOpVarBool(char* opVarName)
*/


//------------------------------------------------------------------------------
// Method: 			GetOpVarStr
// Description:		Returns the opVarName value as null terminated const string
// Preconditions:
// Inputs:			Operator Variable Name
// Return:			char* value
// Notes:
//------------------------------------------------------------------------------
/*
const char* diagTestUtils::GetOpVarStr( const char* opVarName)
{
    BaseSymbol* pSymbol;  // Symbol class
    Expr* pExpression;  // Expression class
    const char* opVarStr=NULL;
    int opStrLength = 50;
    EV_String opVarNameStr(LEFT, opStrLength, opVarName);

    pSymbol = TR_FindSymbol( opVarName);
    if( (pSymbol!=NULL) && (pSymbol->GetType()==EV_TEST_OPTIONS))
    {
        pExpression = ((EVO_Option*)pSymbol)->GetContent();
        if( (pExpression!=NULL) && (pExpression->GetFundementalType()==EXPR_STRING) )
        {
            // TODO: check for bad expression
            opVarStr = pExpression->GetString();
        }
        if( (opVarStr!=NULL) && (strlen( opVarStr )<MAX_INFO_STRING_LEN ) )
        {
            printf("Found %s OP-VAR of value %s\n", opVarNameStr.getSafeString(), opVarStr);
        }
    }

    return( opVarStr );
} // diagTestUtils::GetOpVarStr(char* opVarName)
*/

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedTest
// Description:		Determines if the test is a user selected test and Reset has
// 					has not been pressed
// Preconditions:	UserSeleted_TestName
// 					UserSelected_EnableALlTests
// 					UserSelected_<TestName>_Enabled
// Inputs:
// Return:			true= test is selected and reset not pressed
// 					false= test not selected or Reset has been pressed
// Notes: This method also handles providing the developer with a list of tests in the dataview,
//        handles recognizing that the max dlog parameters and failures has been reached.
//------------------------------------------------------------------------------
/*bool diagTestUtils::IsUserSelectedTest()
{
    bool rtnBool = false;
    EV_String testname = "TemplateTest";

    //printf( "IsUserSelectedTest: UserSelected_TestName=%s, Test_Name=%s\n", UserSelected_TestName.getSafeString(), Test_Name.getSafeString()); //debug
    //printf(" UserSelected_TestName.compare(Test_Name)=%d\n", UserSelected_TestName.compare(Test_Name) ); //debug

    // Enable the test for any of the following conditions
    if( UserSelected_TestName.compare(Test_Name) == 0 )
    {
        //printf("compare passed\n");
        rtnBool=true;
    }
    else if( UserSelected_Enable_AllTests==true )
    {
        //printf("all passed\n");
        rtnBool=true;
    }
    else if(
           ( (UserSelected_Enable_AllTests==false) &&
             ( (Test_Name.compare( "TesterConfigurationChecks")==0) )||
             ( (Test_Name.compare( "BoardIdentificationChecks")==0) )||
             ( (Test_Name.compare( "BoardSafetyChecks")==0) )||
             ( (UserSelected_Enable_DC_CommonMode==true) && (Test_Name.compare( "DC_CommonMode")==0) )||
             ( (UserSelected_Enable_DC_Source==true) && (Test_Name.compare( "DC_Source")==0) )||
             ( (UserSelected_Enable_DC_Meter==true) && (Test_Name.compare( "DC_Meter")==0) ))
           //TODO: add to this to recognize additional test enables
           )
    {
        //printf("selected passed\n");
        rtnBool=true;
    }

    // Disable the test if the operator pressed reset
//    if( tr_sp->reset_flag != EVs_RUN_MODE )
//    {
//        rtnBool=false;
//    }

    // Short circuit the test and Datalog the Test_Name so a list of all the tests is created for the developer,
    // when run with one slot and one channel selected.
    if( DumpTestNameListToDataView == true )
    {
        dlogF.printf("%s\n",Test_Name.getSafeString());
        rtnBool=false;
    }

    // Disable the test if the MaxParameter or MaxFail counts are reached
    if( (UserSelected_MaxNumberDlogParameters>0) &&
        (DlogParameterCount>UserSelected_MaxNumberDlogParameters) )
    {
        rtnBool=false;
    }
    if( (UserSelected_MaxNumberDlogFailures>0) &&
        (DlogFailCount > UserSelected_MaxNumberDlogFailures) )
    {
        rtnBool=false;
    }

    return( rtnBool );
} // diagTestUtils::IsUserSelectedTest() */


//------------------------------------------------------------------------------
// Method: 			IsUserSelectedSlot
// Description:		Parses the UserSelected_SlotNums property and determines if
// 					the specified slotNum is found.
// Preconditions:   UserSelected_SlotNums
// Inputs:			slotNum to determine if it is selected
// Return:			true if slotNum is in UserSelected_SlotNums or UserSelected_SlotNums=0
// 					false if not
// Notes:			UserSelected_SlotNums must =0 for all slots to be selected.
// 					Current parsing only recognizes a single slot.
//------------------------------------------------------------------------------
/*bool diagTestUtils::IsUserSelectedSlot( int slotNum)
{
#define SLOTARRAYMAX 10
    bool rtnBool = false;
    const int ALLSLOTS = 0;
    const int NOSLOTS = 999;
    int userSelectedSlots[SLOTARRAYMAX];
    for( int arrayIndex=0; arrayIndex<SLOTARRAYMAX; arrayIndex++)
    {
        userSelectedSlots[arrayIndex]=NOSLOTS;
    }

    // Parse UserSelected_SlotNums (from main test class) into usersSlots array
    userSelectedSlots[0] = UserSelected_SlotNums; // TODO: get working to parse a string atoi( UserSelected_SlotNums.getSafeString() );
    //TODO: improve parse to handle multiple slots and ignore errors in input string

    // Return true if slotNum is in UserSelected_Slots or if the a selected slot is 0.
    for( int arrayIndex=0; arrayIndex<SLOTARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedSlot: userSelectedSlots[%d]=%d, slotNum=%d\n", arrayIndex, userSelectedSlots[arrayIndex], slotNum); //debug
        if( (userSelectedSlots[arrayIndex]==ALLSLOTS) ||
            (userSelectedSlots[arrayIndex]==slotNum)   )
        {
            rtnBool=true;
            break;
        }
    }
    return(rtnBool);
} // diagTestUtils::IsUserSelectedSlot( int slotNum) */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedChannel
// Description:		Parses the UserSelected_ChannelNums property and determines if
// 					the specified chanNum is found
// Preconditions:   UserSelected_ChannelNums
// Inputs:			chanNum to check for
// Return:			true if chanNum is in UserSelected_ChannelNums or UserSelected_ChannelNums=0
// 					false if not
// Notes:			UserSelected_ChannelNums must =0 for all channels to be selected.
// 					Current parsing only recognizes a single channel.
//------------------------------------------------------------------------------
/*bool diagTestUtils::IsUserSelectedChannel( int chanNum)
{
#define CHANARRAYMAX 10
    bool rtnBool = false;
    const int ALLCHANS = 0;
    const int NOCHANS = 999;
    int userSelectedChans[CHANARRAYMAX];
    for( int arrayIndex=0; arrayIndex<CHANARRAYMAX; arrayIndex++)
    {
        userSelectedChans[arrayIndex]=NOCHANS;
    }

    // Parse UserSelected_ChannelNums (from main test class) into userSelectedChans array
    userSelectedChans[0] = UserSelected_ChannelNums; // TODO: get working parsing a string into the array atoi( UserSelected_ChannelNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if chanNum is in UserSelected_Slots
    for( int arrayIndex=0; arrayIndex<CHANARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedChannel: userSelectedChans[%d]=%d, chanNum=%d\n", arrayIndex, userSelectedChans[arrayIndex], chanNum); //debug
        if( (userSelectedChans[arrayIndex]==ALLCHANS) ||
            (userSelectedChans[arrayIndex]==chanNum)   )
        {
            rtnBool=true;
            break;
        }
    }
    return(rtnBool);

} // diagTestUtils::IsUserSelectedChannel( int chanNum) */



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedRange
// Description:		Parses the UserSelected_RangeNums property and determines if
// 					the specified rngNum is found
// Preconditions:   UserSelected_RangeNums
// Inputs:			rngNum to check for
// Return:			true if rngNum is in UserSelected_RangeNums or UserSelected_RangeNums=0
// 					false if not
// Notes:			UserSelected_RangeNums must =0 for all Ranges to be selected.
// 					Current parsing only recognizes a single Range.
//------------------------------------------------------------------------------
/*bool diagTestUtils::IsUserSelectedRange( int rngNum )
{
#define RNGARRAYMAX 10
    bool rtnBool = false;
    const int ALLRNGS = 0;
    const int NORNGS = 999;
    int userSelectedRngs[RNGARRAYMAX];
    for( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        userSelectedRngs[arrayIndex]=NORNGS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedRngs[0] = UserSelected_RangeNums; // TODO: get working parsing a string into the array atoi( UserSelected_RangeNums.getSafeString() );
    //TODO: improve parse to handle multiple slots

    // Determine if rngNum is in UserSelected_RangeNums (from main test class)
    for( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        //printf( "IsUserSelectedRang: userSelectedRngs[%d]=%d, rngNum=%d\n", arrayIndex, userSelectedRngs[arrayIndex], rngNum); //debug
        if( (userSelectedRngs[arrayIndex]==ALLRNGS) ||
            (userSelectedRngs[arrayIndex]==rngNum)   )
        {
            rtnBool=true;
            break;
        }
    }
    return(rtnBool);
} // diagTestUtils::IsUserSelectedRange( int rngNum ) */

