//******************************************************************************
//
//  Module : diagDlogHelper.cxx
//  Purpose: Source file for diagDlogHelper class
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

//#include <breakInTest.hxx>
//#include <breakOnFail.hxx>

#include <diagDlogHelper.h>
#include <math.h>

// Global variables ************************************************************

// Macro Definition ************************************************************
#define MAX_INFO_STRING_LEN 1024

//------------------------------------------------------------------------------
// Method:			diagDlogHelper
// Description:
// Postconditions:	Program_Name set to a generic diag name
// Return: 			true = Always,
//                  false= Not used
//------------------------------------------------------------------------------
diagDlogHelper::diagDlogHelper()
{
    Program_Name = "generic_diag: ";
    Program_ChannelsPerSlot = 10;
    Program_AttributeColumnWidth = 12;
    Program_Precision = 8;
    Program_DiagFormat = DecimalFormat;       // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

    Program_FactoryTestMode = false;
    Program_SingleStepMode = false;
    Program_BreakInTestNum = 0;

    Parameter_GuardBandPercent = 0;
    Parameter_RangeNum = 0;
    Parameter_Point = 0;

    IsTesterSimulated=false; // TODO: determine if connected to tester ...............was !EVt_CONNECTED_TO_TESTER;
    IsSimulatedAsPass=true;
    IsSimulatedAsFailHigh=false;
    IsSimulatedAsFailLow=false;
}


//------------------------------------------------------------------------------
// Method:			diagDlogHelper
// Description:
// Inputs:			Program name, plus a colon and space to match the diagRegistry prefix (ex: "dctm_cal_vfy: " )
// Postconditions:	Program_Name set to the current diag name by the user
// Return: 			true = Always,
//                  false= Not used
//------------------------------------------------------------------------------
diagDlogHelper::diagDlogHelper(const char* name, int chansPerSlot, int attribColumnWidth, int precision/*, DiagValueFormat format*/)
{
    Program_Name += name;
    Program_ChannelsPerSlot = chansPerSlot;
    Program_AttributeColumnWidth = attribColumnWidth;
    Program_Precision = precision;
    Program_DiagFormat = DecimalFormat;       // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

    Program_FactoryTestMode = false;
    Program_SingleStepMode = false;
    Program_BreakInTestNum = 0;

    Parameter_GuardBandPercent = 0;

    IsTesterSimulated=false; // TODO: determine if connected to tester ...............was !EVt_CONNECTED_TO_TESTER;
    IsSimulatedAsPass=true;
    IsSimulatedAsFailHigh=false;
    IsSimulatedAsFailLow=false;

//    Program_DiagFormat = format;
}


//------------------------------------------------------------------------------
// Method:			~diagDlogHelper
// Description:			Destructor
// Postconditions:
// Return:
//------------------------------------------------------------------------------
diagDlogHelper::~diagDlogHelper()
{
  Program_Precision = 0;
}






//------------------------------------------------------------------------------
// Method:			BreakWhenSelected
// Description:		Handles all the Break functionality
// Inputs:			      - breakFormat is a string with variable arguments (Detail information about the break point location)
// Preconditions:	Property Variables
//					      - UserSelected_BreakInTestNum ( 0=No break, N=break at BreakInTestNum or higher)
//					      - UserSelected_SingleStepMode ( true=break at all breakNum's, false=break at BreakInTestNum )
//					      - UserSelected_TestSlotNum ( Test Slot Index number for the current test )
//					      - UserSelected_TestChanNum ( Channel Index number for the current test )
//					      - Test_Name ( Test Title of the current test )
//					      - Parameter_Name ( Parameter Name of the current test )
// Return: 			true = if break was selected,
//                  false= if break was not selected
// Note: Optool or Testtool must be set to "Break: OnTigger" for break tool to pop-up
//------------------------------------------------------------------------------
bool diagDlogHelper::BreakWhenSelected( const char* breakFormat, ... )
{
    bool rtnBool = false;

	char breakInfoStr[MAX_INFO_STRING_LEN] = "";
    char breakDescription[MAX_INFO_STRING_LEN];
    EV_String breakInfoString;
    va_list arguments;

    Test_BreakInTestNum = dlogF.getTestID() + dlogF.getStartTestID();

    va_start( arguments, breakFormat );
    vsprintf( breakDescription, breakFormat, arguments );  //method that takes breakFormat and va_list
    va_end(arguments);


    if( (Program_BreakInTestNum == Test_BreakInTestNum) || (Program_SingleStepMode == true ) )
    {
        // go into single step mode after the first break
        //Program_SingleStepMode = true;

        // BreakInTest must be set to Trigger via Optool, Testtool or OpVar
        sprintf( breakInfoStr, "Break In Test:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nBreak: %d\nDescription: %s\nSchematic: %s\nSignal: %s\n",
                 Test_Name.getSafeString(),
                 Test_SlotNum,
                 Test_ChanNum,
                 Parameter_Name.getSafeString(),
                 Parameter_RangeNum,
                 Test_BreakInTestNum,
                 breakDescription,
                 Test_Schematic.getSafeString(),
                 Parameter_DiagSignalName.getSafeString() );

        //TODO: refactor to use EV_String class for what gets printed; use breakInfoStr.concat()
        breakInfoString.concatSprintf("Break In Test:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nBreak: %d\nDescription: %s\nSchematic: %s\nSignal: %s\n",
                                      Test_Name.getSafeString(),
                                      Test_SlotNum,
                                      Test_ChanNum,
                                      Parameter_Name.getSafeString(),
                                      Parameter_RangeNum,
                                      Test_BreakInTestNum,
                                      breakDescription,
                                      Test_Schematic.getSafeString(),
                                      Parameter_DiagSignalName.getSafeString() );

    	//BreakInTest::create()->now( breakInfoStr, (char*)Test_Name.getSafeString() );
        //dlogF.printf("%s\n", breakInfoString.getSafeString()); // TODO: remove after debug
		DCV::GenericDlog::Breakpoint( breakInfoString.getSafeString() );
        rtnBool=true;
    }

    return(( bool )rtnBool );
} // diagDlogHelper::BreakWhenSelected(int breakNum, char* breakDescription) */


//------------------------------------------------------------------------------
// Method:			DataLogTestTitle
// Description:		Handles data logging of the Test Title
// Preconditions:	Test_Name (must be in the diagRegistry.hxx file)
// Return: 			true = Always,
//                  false= Not used
// Postconditions:	Display type is set to SlotChanDisplay
// 					Target, Slot and Channel are set to Present
// 					Attribue Column Width is set to 40.
// Note: TestID and TestIDIncrement are obtained from diagRegistry.hxx file.
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogTestTitle(int increment)
{
    bool rtnBool = true;
    EV_String programName;
    EV_String instrumentTestName = Program_Name + Test_Name;

    char attribColTitleBottomLine[20] ="";  // keep the same width as SetAtributeColumnWidth
    dlogF.displayTestTitle( instrumentTestName ); // match title in diagRegistry.hxx, overrides setTestID and setTestIDIncrement.
    //dlogF.setTestID( 1000 );	    	// Not needed since displayTestTitle determines the test ID
    dlogF.setChansPerSlot(Program_ChannelsPerSlot);
    if(Program_ChannelsPerSlot < 10)
        dlogF.setTestIDIncrement(increment);    // Use 10000 unless instrument has >= 10 channels
    else
        dlogF.setTestIDIncrement(increment * 10);   // Use 100000 if instrument has >= 10 channels
    dlogF.setAttributeColumnTitle( "Param", attribColTitleBottomLine );
    dlogF.setAttributeColumnWidth( Program_AttributeColumnWidth );
    dlogF.setPrecision(Program_Precision);

    return( rtnBool );
} // diagDlogHelper::DataLogTestTitle() */


//------------------------------------------------------------------------------
// Method: 			SetIsTesterSimulated
// Description:		Sets SetIsTesterSimulated variable to isSim bool value
// Argumnets:       isSim is true when the tester is being simulated
// Return:			na
// Postconditions:	SetIsTesterSimulated = true
// Notes:
//------------------------------------------------------------------------------
void diagDlogHelper::SetIsTesterSimulated( bool isSim)
{
    IsTesterSimulated = isSim;
}


//------------------------------------------------------------------------------
// Method: 			SimulatedDataIsNotAvailable
// Description:		Sets Parameter_IsSimulatedDataAvailable variable to false
// Return:			none
// Postconditions:	Parameter_IsSimulatedDataAvailable = false
// Notes:           This resets Parameter_IsSimulatedDataAvailable to false
//                  after a datalog where it was activated
//------------------------------------------------------------------------------
void diagDlogHelper::SimulatedDataIsNotAvailable()
{
    Parameter_IsSimulatedDataAvailable = false;
}


//------------------------------------------------------------------------------
// Method: 			SetSimulationAsPass
// Description:		Sets IsSimulatedAsPass variable to true
// Return:			true
// Postconditions:	IsSimulatedAsPass = true
// Notes:
//------------------------------------------------------------------------------
void diagDlogHelper::SetSimulationAsPass()
{
    IsSimulatedAsPass = true;
}


//------------------------------------------------------------------------------
// Method: 			DefineTest
// Description:		Handles information that defines the test and signal
//                  replacement
// Inputs:			name is Test Title Name
// 					schematic is Schematic Part Number, Page Number and Location
//                  slotNum is the current slot number
// 					chanNum is the current channel number
//                  signalSearchString is the signal name to be replaced
//                  signalReplaceString is the signal replacement name
//                    ( note: in DefineParameter, the range number will be appended to the signalReplaceString)
// Return:			true
// Postconditions:	Test_Name = name
// 					Test_Schematic = schematic
// 					Test_BreakInTestNum = 0 ( ready to be incremented)
//                  Test_SignalSearchString = signalSearchString
//                  Test_SignalReplaceString = signalReplaceString
// Notes: Test_Name is used by IsUserSelectedTest()
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineTest(const char* name, const char* schematic, int slotNum, int chanNum, const char* signalSearchString, const char* signalReplaceString)
{
    Test_Name = name;
    Test_Schematic = schematic;
    Test_BreakInTestNum = 0;
    Test_SlotNum = slotNum;
    Test_ChanNum = chanNum;
    Test_SignalSearchString = signalSearchString;
    Test_SignalReplaceString = signalReplaceString;


    return( true );
} // diagDlogHelper::DefineTest(char* name, char* schematic) */


//------------------------------------------------------------------------------
// Method: 			DefineParameter - double
// Description:		Handles information that defines a Float test parameter
// Preconditions:	FactoryTestMode
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
// 					target is the expected parameter value
// 					units is a string( 4 char max)
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( above, below, between )
// 					min is minumum parameter value
// 					max is maximum parameter value
// 					description is a string describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Flt_Target = target
// 					Parameter_Units = units
// 					Parameter_Flt_Min = min
// 					Parameter_Flt_Max = max
// 					Parameter_CompareEnum = compareEnum
// 					Parameter_GuardBandPercent
// Return:			true for valid compareEnum values
// 					false for invalid compareEnum values
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... )
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngLabel=",Rng";
    EV_String chanNumStr="";
    int strIndex=-1;
    char description[MAX_INFO_STRING_LEN];
    va_list arguments;


    // handle the description format with variable arguments
    va_start( arguments, descriptionFormat );
    vsprintf( description, descriptionFormat, arguments );
    va_end(arguments);

    Parameter_Name = name;
    Parameter_RangeNum =  range;
    Parameter_Flt_Target = target;
    Parameter_Units =  units;
    Parameter_Flt_Min = min;
    Parameter_Flt_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;

    // handle the signal name substitution
    chanNumStr.concatSprintf("%i",range);
    Parameter_SignalReplaceString
        = Test_SignalReplaceString
        + chanNumStr.getSafeString();

    strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    while( ( strIndex >= 0) && (strIndex < (int)Parameter_DiagSignalName.length()) )
    {
        // Found the substring to replace, now replace it with replace string
        Parameter_DiagSignalName.replace( strIndex, Parameter_SignalReplaceString, Test_SignalReplaceString.length() );
        // Find the next index if one exists
        strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    }

    if( range != 0 )      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngLabel += rngNumStr;
        Parameter_Name += rngNumStr;
        Parameter_Description += rngLabel;
    }

    switch( compareEnum )
    {
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, double target, char* units, EnumParameterCompare compareEnum, double min, double max, char* description, char* signal) */


//------------------------------------------------------------------------------
// Method: 			DefineParameter - double
// Description:		Handles information that defines a Float test parameter
// Preconditions:	FactoryTestMode
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
//                  point is a number representing an occurrence of the parameter name
// 					target is the expected parameter value
// 					units is a string( 4 char max)
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( above, below, between )
// 					min is minumum parameter value
// 					max is maximum parameter value
// 					description is a string describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Flt_Target = target
// 					Parameter_Units = units
// 					Parameter_Flt_Min = min
// 					Parameter_Flt_Max = max
// 					Parameter_CompareEnum = compareEnum
// 					Parameter_GuardBandPercent
//                  Parameter_Point = point
// Return:			true for valid compareEnum values
// 					false for invalid compareEnum values
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, int point, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... )
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngDescript="Rng";
    EV_String pntNumStr="";
    EV_String pntDescript="Pnt";
    EV_String chanNumStr="";
    int strIndex=-1;
    char description[MAX_INFO_STRING_LEN];
    va_list arguments;


    // handle the description format with variable arguments
    va_start( arguments, descriptionFormat );
    vsprintf( description, descriptionFormat, arguments );
    va_end(arguments);

    Parameter_Name = name;
    Parameter_RangeNum =  range;
    Parameter_Flt_Target = target;
    Parameter_Units =  units;
    Parameter_Flt_Min = min;
    Parameter_Flt_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;
    Parameter_Point = point;

    // handle the signal name substitution
    chanNumStr.concatSprintf("%i",range);
    Parameter_SignalReplaceString
        = Test_SignalReplaceString
        + chanNumStr.getSafeString();

    strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    while( ( strIndex >= 0) && (strIndex < (int)Parameter_DiagSignalName.length()) )
    {
        // Found the substring to replace, now replace it with replace string
        Parameter_DiagSignalName.replace( strIndex, Parameter_SignalReplaceString, Test_SignalReplaceString.length() );
        // Find the next index if one exists
        strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    }

    if( range != 0 )      // Don't concatenate string if range is 0
    {
        if( Parameter_Point>0 )
        {
            rngNumStr.concatSprintf("%i",Parameter_RangeNum);
            rngDescript += rngNumStr+",";
            pntNumStr.concatSprintf("%i",Parameter_Point);
            pntDescript += pntNumStr+",";
        }
        else
        {
            rngNumStr.concatSprintf("%i",Parameter_RangeNum);
            rngDescript += rngNumStr;
            pntNumStr = "";
            pntDescript = "";
        }
        Parameter_Name        +=  rngNumStr + pntNumStr;
        Parameter_Description =  pntDescript + rngDescript + Parameter_Description;
    }

    switch( compareEnum )
    {
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, int point, double target, char* units, EnumParameterCompare compareEnum, double min, double max, char* description, char* signal) */

bool diagDlogHelper::DefineParameter( const char* name, int range, const char* paramSufix, const char* descriptPrefixSuffix, bool selectDescriptSuffix, double target, EnumParameterCompare compareEnum, double min, double max, const char* units, const char* signal, const char* descriptionFormat, ... )
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngDescriptStr="Rng";
    EV_String paramSufixStr=paramSufix;
    EV_String descriptPrefixSuffixStr=descriptPrefixSuffix;
    EV_String chanNumStr="";
    int strIndex=-1;
    char description[MAX_INFO_STRING_LEN];
    va_list arguments;


    // handle the description format with variable arguments
    va_start( arguments, descriptionFormat );
    vsprintf( description, descriptionFormat, arguments );
    va_end(arguments);

    Parameter_Name = name;
    Parameter_RangeNum =  range;
    Parameter_Flt_Target = target;
    Parameter_Units =  units;
    Parameter_Flt_Min = min;
    Parameter_Flt_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;
    Parameter_Point = 0;

    // handle the signal name substitution
    chanNumStr.concatSprintf("%i",range);
    Parameter_SignalReplaceString
        = Test_SignalReplaceString + chanNumStr.getSafeString();

    strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    while( ( strIndex >= 0) && (strIndex < (int)Parameter_DiagSignalName.length()) )
    {
        // Found the substring to replace, now replace it with replace string
        Parameter_DiagSignalName.replace( strIndex, Parameter_SignalReplaceString, Test_SignalReplaceString.length() );
        // Find the next index if one exists
        strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    }

    if( range != 0 )      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngDescriptStr += rngNumStr+",";
    }
    else
    {
        rngNumStr = "";
        rngDescriptStr = "";
    }
    Parameter_Name        +=  rngNumStr + paramSufixStr;
    if( selectDescriptSuffix==true)
    {
        Parameter_Description =  Parameter_Description + descriptPrefixSuffixStr + rngDescriptStr ;
    }
    else
    {
        Parameter_Description =  descriptPrefixSuffixStr + rngDescriptStr + Parameter_Description;
    }

    switch( compareEnum )
    {
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
}



//------------------------------------------------------------------------------
// Method: 			DefineParameter - double (Obsolete overload)
// Description:		Handles information that defines a Float test parameter
// Preconditions:	FactoryTestMode
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
// 					target is the expected parameter value
// 					units is a string( 4 char max)
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( above, below, between )
// 					min is minumum parameter value
// 					max is maximum parameter value
// 					description is a string describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Flt_Target = target
// 					Parameter_Units = units
// 					Parameter_Flt_Min = min
// 					Parameter_Flt_Max = max
// 					Parameter_CompareEnum = compareEnum
// 					Parameter_GuardBandPercent
// Return:			true for valid compareEnum values
// 					false for invalid compareEnum values
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
// Depricate: Use for legacy only
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, double target, const char* units, EnumParameterCompare compareEnum, double min, double max, const char* description, const char* signal)
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngLabel=",Rng";

    Parameter_Name = name;
    Parameter_RangeNum =  range;
    Parameter_Flt_Target = target;
    Parameter_Units =  units;
    Parameter_Flt_Min = min;
    Parameter_Flt_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;

    if(range != 0)      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngLabel += rngNumStr;
        Parameter_Name += rngNumStr;
        Parameter_Description += rngLabel;
    }

    switch( compareEnum )
    {
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, double target, double min, double max, char* units, EnumParameterCompare compareEnum, char* signal, char* description) */

//------------------------------------------------------------------------------
// Method: 			DefineParameter - integer (Obsolete overload)
// Description:		Handles information that defines an integer test parameter
// Preconditions:	FactoryTestMode
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
// 					target is the expected parameter value
// 					units is a string( 4 char max)
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( above, below, between, equals )
// 					min is minumum parameter value
// 					max is maximum parameter value
// 					description is a string and variable arguments describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Int_Target = target
// 					Parameter_Units = units
// 					Parameter_Int_Min = min
// 					Parameter_Int_Max = max
// 					Parameter_CompareEnum = compareEnum
// Return:			true for valid compareEnum values
// 					false for invalid compareEnum values
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
// Depricate: Use for legacy only
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, int target, const char* units, EnumParameterCompare compareEnum, int min, int max, const char* description, const char* signal)
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngLabel=",Rng";

    Parameter_Name = name;
    Parameter_RangeNum = range;
    Parameter_Int_Target = target;
    Parameter_Units =  units;
    Parameter_Int_Min = min;
    Parameter_Int_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;

    if(range != 0)      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngLabel += rngNumStr;
        Parameter_Name += rngNumStr;
        Parameter_Description += rngLabel;
    }

    switch( compareEnum )
    {
        case equals:
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, int target, char* units, EnumParameterCompare compareEnum, int min, int max, char* description, char* signal) */


//------------------------------------------------------------------------------
// Method: 			DefineParameter - integer
// Description:		Handles information that defines an integer test parameter
// Preconditions:	FactoryTestMode
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
// 					target is the expected parameter value
// 					units is a string( 4 char max)
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( above, below, between, equals )
// 					min is minumum parameter value
// 					max is maximum parameter value
// 					descriptionFormat a string and variable arguments describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Int_Target = target
// 					Parameter_Units = units
// 					Parameter_Int_Min = min
// 					Parameter_Int_Max = max
// 					Parameter_CompareEnum = compareEnum
// Return:			true for valid compareEnum values
// 					false for invalid compareEnum values
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, int target, EnumParameterCompare compareEnum, int min, int max, const char* units, const char* signal, const char* descriptionFormat, ... )
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngLabel=",Rng";
    EV_String chanNumStr="";
    int strIndex=-1;
    char description[MAX_INFO_STRING_LEN];
    va_list arguments;

    va_start( arguments, descriptionFormat );
    vsprintf( description, descriptionFormat, arguments );
    va_end(arguments);

    Parameter_Name = name;
    Parameter_RangeNum = range;
    Parameter_Int_Target = target;
    Parameter_Units =  units;
    Parameter_Int_Min = min;
    Parameter_Int_Max = max;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;

    // handle the signal name substitution
    chanNumStr.concatSprintf("%i",range);
    Parameter_SignalReplaceString = Test_SignalReplaceString + chanNumStr.getSafeString();

    strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    while( ( strIndex >= 0) && (strIndex < (int)Parameter_DiagSignalName.length()) )
    {
        // Found the substring to replace, now replace it with replace string
        Parameter_DiagSignalName.replace( strIndex, Parameter_SignalReplaceString, Test_SignalReplaceString.length() );
        // Find the next index if one exists
        strIndex=Parameter_DiagSignalName.locate(Test_SignalSearchString,(unsigned int)0,1);
    }

    if(range != 0)      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngLabel = rngLabel + rngNumStr;
        Parameter_Name = Parameter_Name + rngNumStr;
        Parameter_Description = Parameter_Description + rngLabel;
    }

    switch( compareEnum )
    {
        case equals:
        case above:
        case below:
        case between:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, int target, int min, int max, char* units, EnumParameterCompare compareEnum, char* signal, char* description) */

//------------------------------------------------------------------------------
// Method: 			DefineParameter - bool (Obsolete overload)
// Description:		Handles information that defines a bool test parameter
// Preconditions:
// Inputs:			name is test parameter name
// 					range is a number representing the instrument range
// 					target is the expected parameter value ( true or false )
// 					compareEnum is the type of limits comparison to perform for data logging
// 						( passfail )
// 					description is a string describing the parameter
// 					signal is a diagnostics signal name on the test schematic
// Postconditions:	Parameter_Name = name
// 					Parameter_RangeNum = range
// 					Parameter_Target = target
// 					Parameter_Description = description
// 					Parameter_DiagSignalName = signal
// 					Parameter_CompareEnum = compareEnum
// Return:			true if compareEnum is passfail
// 					false if compareEnum is not passfail
// Notes: Some of this information is used by BreakWhenSelected() and DataLogParameterAndBreakOnFail()
// Depricate: Use for legacy only
//------------------------------------------------------------------------------
bool diagDlogHelper::DefineParameter( const char* name, int range, bool target, EnumParameterCompare compareEnum, const char* description, const char* signal)
{
    bool rtnBool = false;
    EV_String rngNumStr="";
    EV_String rngLabel=",Rng";

    Parameter_Name = name;
    Parameter_RangeNum = range;
    Parameter_Boolean_Target = target;
    Parameter_Description = description;
    Parameter_DiagSignalName = signal;
    Parameter_CompareEnum  = compareEnum;

    if(range != 0)      // Don't concatenate string if range is 0
    {
        rngNumStr.concatSprintf("%i",Parameter_RangeNum);
        rngLabel += rngNumStr;
        Parameter_Name += rngNumStr;
        Parameter_Description += rngLabel;
    }

    switch( compareEnum )
    {
        case passfail:
            rtnBool=true;
            break;
        default:
            rtnBool=false;
            break;
    }
    return( rtnBool );
} // diagDlogHelper::DefineParameter(char* name, int range, EnumParameterCompare compareEnum, char* description, char* signal) */


//------------------------------------------------------------------------------
// Method:			DataLogParameterAndBreakOnFail - double dBCarrierValue = 20log( RatioValue=MeasValue/CarrierRefValue)
// Description:		Handles the data logging of the Float Test Parameter RatioVal that is Define in dBc.
//                  The RatioVal is calculated using the carrierRefValue ( The sign of the dBc Target doesn't matter.  The RatioVal will aways be less than one)..
//                  The RatioVal limits are calculated from the dBc limits ( The sign of the dBc Target dictates which of the limits will be used).
//                  The dBCarrierValue is datalogged in FactoryTestMode using DataLogReadingAndBreakOnFail().
//                  The RatioValue is datalogged using DataLogParameterAndBreakOnFail() with limits that correspond to the dBc limits in the DefineParamenter call.
//                  The RatioValue is calculated in ppmCarrier
// Preconditions:	DefineTest()
// 					DataLogTestTitle()
// 					DefineParameter() - limits in dBc
//                  IsTesterSimulated
//                  Parameter_GuardBandPercent
// Inputs:			dBCarrierValue is a double parameter value to be tested as defined.
//                  carrierRefValue = fundamental reference level that ratio is based on
//                  dBcLimitAdjust = number of dBc to loosen the spec based on the addition of multiple error sources ( ex: for Noise+Null of two sources = 3dBc.  Null alone = 6dBc ).
// 					diagFomat is format of datalogged value (defaults to DecimalFormat. Options: DecimalFormat, HexFormat, FloatFormat or EngNotFormat )
//                  precision ( defaults to 8)
// Return: 			true = passes the limits,
//                  false = fail the limits
//
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogParameterAndBreakOnFail( double dBCarrierValue, double carrierRefValue, double  dBcLimitAdjust, DiagValueFormat diagFormat, int precision)
{
    bool rtnBool = true;
    double ratioValue = 0.0;
    double ratioMultiplier = 0.0;
    double ratioLimit = 0.0;
    double adjustedLimitMax = 0.0;
    double adjustedLimitMin = 0.0;
    bool dlogBool=false;
    EV_String ratioDescription ="Ratio,";

    // test arguments
    if( carrierRefValue==0.0 ) return( false );

    // calculate RatioValue
    // Ratio will always be calculate to be positive and less than 1.0 so that infinity doesn't have to be one of the limits.
    ratioValue = pow( 10.0, -fabs(dBCarrierValue/20.0 ) ) * 1.0e6;

    // calculate RatioLimits
    if( Parameter_Flt_Target>0.0 )
    {
        // positive dBc ( Ratio>1.0)
        ratioLimit = pow( 10.0, -fabs(Parameter_Flt_Min/20.0) ) * 1.0e6;
    }
    else
    {
        // negative dBc (Ratio<=1.0)
        ratioLimit = pow( 10.0, -fabs(Parameter_Flt_Max/20.0) ) * 1.0e6;
    }

    // calculate adjusted dBCarrierLimits
    if( Parameter_Flt_Target>0.0 )
    {
        adjustedLimitMin = Parameter_Flt_Min - fabs(dBcLimitAdjust);
        adjustedLimitMax = Parameter_Flt_Max;
    }
    else
    {
        adjustedLimitMin = Parameter_Flt_Min;
        adjustedLimitMax = Parameter_Flt_Max + fabs(dBcLimitAdjust);
    }
    ratioMultiplier = pow( 10.0, fabs(dBcLimitAdjust)/20.0 );
    ratioLimit *= ratioMultiplier;


    // Datalog dBCarrierValue
    dlogBool = DataLogReadingAndBreakOnFail( dBCarrierValue, diagFormat, Parameter_Name, Parameter_RangeNum, Parameter_Flt_Target,Parameter_Units,
                                             adjustedLimitMin, adjustedLimitMax, Parameter_Description, Parameter_DiagSignalName, precision );
    rtnBool &= dlogBool;

    // Datalog RatioValue
    DefineParameter( (Parameter_Name+"R").getSafeString(), 0, 0.0, between, -ratioLimit, +ratioLimit, "ppmC",
                     Parameter_DiagSignalName, (ratioDescription+Parameter_Description).getSafeString()  );
    dlogBool = DataLogParameterAndBreakOnFail( ratioValue, diagFormat, precision);
    rtnBool &= dlogBool;

    return( rtnBool );
}


//------------------------------------------------------------------------------
// Method:			DataLogParameterAndBreakOnFail - double
// Description:		Handles the data logging of the Float Test Parameter
// Preconditions:	DefineTest()
// 					DataLogTestTitle()
// 					DefineParameter() - double overloaded version
//                  IsTesterSimulated
//                  Parameter_GuardBandPercent
// Inputs:			value is a double parameter value to be tested as defined (defaults to 8)
// 					diagFomat is format of datalogged value (defaults to DecimalFormat)
// 						( DecimalFormat, HexFormat, FloatFormat or EngNotFormat )
// Return: 			true = passes the limits,
//                  false = fail the limits
//                  DlogParameterCount
//                  DlogFailCount
// Note: When IsTesterSimulated is true the value is set to the parameter target value.
//
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogParameterAndBreakOnFail( double value, DiagValueFormat diagFormat, int precision, DCV::DLOG_SCALE_ENUM scale)
{
    bool rtnBool = false;
    double minBound = 0;
    double maxBound = 0;
    char breakInfoStr[MAX_INFO_STRING_LEN] = "";
    EV_String paramDescription = "\t"+Parameter_Description;

    if( ( IsTesterSimulated==true ) && (Parameter_IsSimulatedDataAvailable==false) )
    {
        if( IsSimulatedAsPass==true )
            Parameter_Flt_Value = Parameter_Flt_Target;
        else
        {
            if( IsSimulatedAsFailHigh==true )
                Parameter_Flt_Value = Parameter_Flt_Max + 1.0;
            else
                Parameter_Flt_Value = Parameter_Flt_Min - 1.0;
        }
    }
    else
    {
        Parameter_Flt_Value = value;
    }

    // Data Log using enVision
    dlogF.setTargetPresent();
    dlogF.setDisplayType( SlotChanDisplay);

    dlogF.setPrecision(precision);
    dlogF.setTarget( Parameter_Flt_Target );
//    dlogF.setErrorPresent();
    dlogF.setUnit( (char*)Parameter_Units.getSafeString() );

    dlogF.setScale(scale);
    dlogF.set(diagFormat);

    switch( Parameter_CompareEnum )
    {
        case between:
            // Deal with Guard Banding
            if( Parameter_GuardBandPercent != 0 )
            {
                // Current Parameter Guard Band comes next
                minBound = Parameter_Flt_Min + (Parameter_Flt_Max-Parameter_Flt_Min)*(0.5*Parameter_GuardBandPercent/100);
                maxBound = Parameter_Flt_Max - (Parameter_Flt_Max-Parameter_Flt_Min)*(0.5*Parameter_GuardBandPercent/100);
                paramDescription+="(GB)";
            }
            else
            {
                // Else no GuardBand
                minBound = Parameter_Flt_Min;
                maxBound = Parameter_Flt_Max;
            }
            dlogF.setBounds( minBound, maxBound );
            rtnBool = dlogF.between(DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                    Parameter_Name.getSafeString(),
                                    Parameter_Flt_Value,
                                    //Parameter_Flt_Target,
                                    paramDescription.getSafeString());
            break;
        case above:
            minBound = Parameter_Flt_Min;
            maxBound = Parameter_Flt_Max;
            dlogF.setBounds( minBound, maxBound );
            rtnBool = dlogF.above( DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                   Parameter_Name.getSafeString(),
                                   Parameter_Flt_Value,
                                   //Parameter_Flt_Target,
                                   paramDescription.getSafeString() );
            break;
        case below:
            minBound = Parameter_Flt_Min;
            maxBound = Parameter_Flt_Max;
            dlogF.setBounds( minBound, maxBound );
            rtnBool = dlogF.below( DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                   Parameter_Name.getSafeString(),
                                   Parameter_Flt_Value,
                                   //Parameter_Flt_Target,
                                   paramDescription.getSafeString() );
            break;
        default:
            rtnBool = false;
            break;
    }
    DlogParameterCount++;

    // Handle Break on Fail requests
    if( rtnBool == false )
    {
        DlogFailCount++;
        // BreakOnFail must be set to Fail via Optool or OpVar
        sprintf( breakInfoStr, "Break On Fail:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nDescription: %s\nVal=%f Target=%f Min=%f Max=%f\nSchematic: %s\nSignal: %s\n",
                 Test_Name.getSafeString(),
                 Test_SlotNum,
                 Test_ChanNum,
                 Parameter_Name.getSafeString(),
                 Parameter_RangeNum,
                 paramDescription.getSafeString(),
                 (double)Parameter_Flt_Value,
                 (double)Parameter_Flt_Target,
                 minBound,
                 maxBound,
                 Test_Schematic.getSafeString(),
                 Parameter_DiagSignalName.getSafeString() );
    	//BreakOnFail::create()->now( breakInfoStr, (char*)Test_Name.getSafeString() );
        //dlogF.printf("%s\n", breakInfoStr); // TODO: remove after debug
        DCV::GenericDlog::Breakpoint( breakInfoStr );
    }

    if(Parameter_IsSimulatedDataAvailable==true)
        SimulatedDataIsNotAvailable();      // resets flag for simulated data

    return( rtnBool );
} // diagDlogHelper::DataLogParameterAndBreakOnFail() */


//------------------------------------------------------------------------------
// Method: 			DataLogParameterAndBreakOnFail - integer
// Description:		Handles the data logging of the Integer Test Parameter
// Preconditions:	DefineTest()
// 					DataLogTestTitle()
// 					DefineParameter() - integer overloaded version
//                  IsTesterSimulated
//                  Parameter_GuardBandPercent
// Inputs:			DiagValueFormat - DecimalFormat, HexFormat, FloatFormat or EngNotFormat
// Return:			true= pass the limits
// 					false= fail the limits
//                  DlogParameterCount
//                  DlogFailCount
// Note: When IsTesterSimulated is true the value is set to the parameter target value.
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogParameterAndBreakOnFail( int value, DiagValueFormat diagFormat)
{
    bool rtnBool = false;
    int minBound = 0;
    int maxBound = 0;
    char breakInfoStr[MAX_INFO_STRING_LEN] = "";
    EV_String paramDescription = "\t"+Parameter_Description;

    if( ( IsTesterSimulated==true ) && (Parameter_IsSimulatedDataAvailable==false) )
    {
        if( IsSimulatedAsPass==true )
            Parameter_Int_Value = Parameter_Int_Target;
        else
        {
            if( IsSimulatedAsFailHigh==true )
                Parameter_Int_Value = Parameter_Int_Max + 10;
            else
                Parameter_Int_Value = Parameter_Int_Min - 10;
        }
    }
    else
    {
        Parameter_Int_Value = value;
    }

    // Data Log using enVision
    dlogI.setTargetPresent();
    dlogI.setDisplayType( SlotChanDisplay);

    dlogI.setTarget( Parameter_Int_Target );
//    dlogI.setErrorPresent();
    dlogI.setUnit( (char*)Parameter_Units.getSafeString() );
    dlogI.set( diagFormat );

    switch( Parameter_CompareEnum )
    {
        case between:
            // Deal with Guard Banding
            if( Parameter_GuardBandPercent != 0 )
            {
                // Current Parameter Guard Band comes next
                minBound = Parameter_Int_Min + (int)((Parameter_Int_Max-Parameter_Int_Min)*(0.5*Parameter_GuardBandPercent/100));
                maxBound = Parameter_Int_Max - (int)((Parameter_Int_Max-Parameter_Int_Min)*(0.5*Parameter_GuardBandPercent/100));
                paramDescription+="(GB)";
            }
            else
            {
                // Else no GuardBand
                minBound = Parameter_Int_Min;
                maxBound = Parameter_Int_Max;
            }
            dlogI.setBounds( minBound, maxBound );
            rtnBool = dlogI.between(DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                    Parameter_Name.getSafeString(),
                                    Parameter_Int_Value,
                                    //Parameter_Int_Target,
                                    paramDescription.getSafeString());
            break;
        case above:
            minBound = Parameter_Int_Min;
            maxBound = Parameter_Int_Max;
            dlogI.setBounds( minBound, maxBound );
            rtnBool = dlogI.above( DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                   Parameter_Name.getSafeString(),
                                   Parameter_Int_Value,
                                   //Parameter_Int_Target,
                                   paramDescription.getSafeString() );
            break;
        case below:
            minBound = Parameter_Int_Min;
            maxBound = Parameter_Int_Max;
            dlogI.setBounds( minBound, maxBound );
            rtnBool = dlogI.below( DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                   Parameter_Name.getSafeString(),
                                   Parameter_Int_Value,
                                   //Parameter_Int_Target,
                                   paramDescription.getSafeString() );
            break;
        case equals:
            minBound = Parameter_Int_Min;
            maxBound = Parameter_Int_Max;
            dlogI.setBounds( minBound, maxBound );
            rtnBool = dlogI.equal( DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                   Parameter_Name.getSafeString(),
                                   Parameter_Int_Value,
                                   paramDescription.getSafeString() );
            break;
        default:
            rtnBool = false;
            break;
    }
    DlogParameterCount++;

    // Handle Break on Fail requests
    if( rtnBool == false )
    {
        DlogFailCount++;
        // BreakOnFail must be set to Fail via Optool or OpVar
        sprintf( breakInfoStr, "Break On Fail:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nDescription: %s\nVal=%d Min=%d Max=%d\nSchematic: %s\nSignal: %s\n",
                 Test_Name.getSafeString(),
                 Test_SlotNum,
                 Test_ChanNum,
                 Parameter_Name.getSafeString(),
                 Parameter_RangeNum,
                 paramDescription.getSafeString(),
                 Parameter_Int_Value,
                 minBound,
                 maxBound,
                 Test_Schematic.getSafeString(),
                 Parameter_DiagSignalName.getSafeString() );
    	//BreakOnFail::create()->now( breakInfoStr, (char*)Test_Name.getSafeString() );
        //dlogF.printf("%s\n", breakInfoStr); // TODO: remove after debug
        DCV::GenericDlog::Breakpoint( breakInfoStr );

    }

    if(Parameter_IsSimulatedDataAvailable==true)
        SimulatedDataIsNotAvailable();      // resets flag for simulated data

    return(rtnBool );
} // diagDlogHelper::DataLogIntParameterAndBreakOnFail( DiagValueFormat diagFormat) */


//------------------------------------------------------------------------------
// Method: 			DataLogParameterAndBreakOnFail - bool
// Description:		Handles the data logging of the Boolean Test Parameter
// Preconditions:	DefineTest()
// 					DataLogTestTitle()
// 					DefineParameter() - bool overloaded version
//                  IsTesterSimulated
// Inputs:			passfail is bool to be tested against Parameter_Boolean_Target
// Return:			true for passfail==Parameter_Boolean_Target
// 					false for passfail!=Parameter_Boolean_Target
//                  DlogParameterCount
//                  DlogFailCount
// Notes:
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogParameterAndBreakOnFail(bool value)
{
    bool rtnBool = false;
    char breakInfoStr[MAX_INFO_STRING_LEN] = "";

    if( IsTesterSimulated==true)
    {
        Parameter_Boolean_Value = Parameter_Boolean_Target;
    }
    else
    {
        Parameter_Boolean_Value = value;
    }

    if( Parameter_Boolean_Value==true )
    {
        Parameter_Description += ", Value=true";
    }
    else
    {
        Parameter_Description += ", Value=false";
    }

    if( Parameter_Boolean_Target==true )
    {
        Parameter_Description += ", target=true";
    }
    else
    {
        Parameter_Description += ", target=false";
    }

    // Data Log using enVision
    //dlogI.setTargetPresent();
    dlogI.setDisplayType( SlotChanDisplay);

    rtnBool = Parameter_Boolean_Value==Parameter_Boolean_Target;
    if( rtnBool)
    {
        dlogI.pass( DCV::SlotChannel{Test_SlotNum,Test_ChanNum}, Parameter_Description.getSafeString());
        DlogParameterCount++;
    }
    else
    {
        dlogI.fail( DCV::SlotChannel{Test_SlotNum,Test_ChanNum}, Parameter_Description.getSafeString());
        DlogParameterCount++;
        DlogFailCount++;
        // Handle Break on Fail requests
        // BreakOnFail must be set to Fail via Optool or OpVar

        sprintf( breakInfoStr, "Break On Fail:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nDescription %s\nGo-No-Go: Failed\nSchematic: %s\nSignal: %s\n",
                 Test_Name.getSafeString(),
                 Test_SlotNum,
                 Test_ChanNum,
                 Parameter_Name.getSafeString(),
                 Parameter_RangeNum,
                 Parameter_Description.getSafeString(),
                 Test_Schematic.getSafeString(),
                 Parameter_DiagSignalName.getSafeString() );
		//BreakOnFail::create()->now( breakInfoStr, (char*)Test_Name.getSafeString() );
        //dlogF.printf("%s\n", breakInfoStr); // TODO: remove after debug
        DCV::GenericDlog::Breakpoint( breakInfoStr );

    }

    return( rtnBool);
} // diagDlogHelper::DataLogParamenterAndBreak() */


//------------------------------------------------------------------------------
// Method: 			DataLogReadingAndBreakOnFail - explicit version
// Description:		Handles the data logging of the Float Test Reading
// Preconditions:   DefineTest()
//                  DataLogTestTitle()
//                  UserSelected_FactoryTestMode
//                  IsTesterSimulated
// Inputs:			value:       value of the reading
//                  name:        name of the reading
//                  target:      target value of the reading
//                  units:       name of the units
//                  min:         minimum value limit
//                  max:         maximum value limit
//                  description: conditions of the reading
//                  signal:      name of the signal on the Test_Schematic
// Return: 			true = passes the limits
//                  false = fail the limits only when UserSelected_FactoryTestMode is true
//                  DlogParameterCount
//                  DlogFailCount
// Note:  This is intended for data logging readings that taken in the process of
//        determining a parameter value to datalog
// Note:  This is different from DataLogParameterAndBreakOnFail() in that it doesn't
//        use the DefineParameter() arguments.
// Note:  The range number is not added to the name in the data log.
// Note:  Readings are only data logged in Factory Test Mode
// Note:  Returns true if UserSelected_FactoryTestMode is false
// Note:  GuardBanding doesn't apply since this only runs in Factory Test Mode
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogReadingAndBreakOnFail(double value, DiagValueFormat diagFormat, const char* name, int range, double target, const char* units, double min, double max, const char* description, const char* signal, int precision )
{
    bool rtnBool = true;
//    double minBound = 0;
//    double maxBound = 0;
    char breakInfoStr[MAX_INFO_STRING_LEN] = "";

//cout << "PRECISION="<< precision << endl;
    // Data Log Readings only in Factory Test Mode
    if( Program_FactoryTestMode == true )
    {
        // Data Log using enVision
        dlogF.setPrecision(precision);
        EV_String paramDescription = "\t";
        paramDescription.concatSprintf("%s", description);
        if( IsTesterSimulated==true )
        {
            value = target;
        }

        dlogF.setTargetPresent();
        dlogF.setDisplayType( SlotChanDisplay);

        dlogF.setPrecision(precision);
        dlogF.setTarget( target );
//        dlogF.setErrorPresent();
        dlogF.setUnit( units );
        dlogF.set(diagFormat );  // DecimalFormat, Hexformat, FloatFormat or EnNotFormat

        dlogF.setBounds( min, max );
        rtnBool = dlogF.between(DCV::SlotChannel{Test_SlotNum,Test_ChanNum},
                                name,
                                value,
                                //target,
                                paramDescription.getSafeString() );
        DlogParameterCount++;

        // Handle Break on Fail requests
        if( rtnBool == false )
        {
            DlogFailCount++;
            // BreakOnFail must be set to Fail via Optool or OpVar
            sprintf( breakInfoStr, "Break On Fail:\nTestTitle: %s\nSlot: %d\nChannel: %d\nParameter: %s  Range: %d\nDescripion: %s\nVal=%f Target=%f Min=%f Max=%f\nSchematic: %s\nSignal: %s\n",
                     Test_Name.getSafeString(),
                     Test_SlotNum,
                     Test_ChanNum,
                     name,
                     range,
                     description,
                     (double)value,
                     (double)target,
                     min,
                     max,
                     Test_Schematic.getSafeString(),
                     signal );
            //BreakOnFail::create()->now( breakInfoStr, (char*)Test_Name.getSafeString() );
            //dlogF.printf("%s\n", breakInfoStr); // TODO: remove after debug
            DCV::GenericDlog::Breakpoint( breakInfoStr );
        }

	}
    else // Customer Mode
    {
        // Do not Readings Data Log in Customer Mode
        // Increment the test ID so the test IDs will be the same in Factory Mode
        dlogF.incrementTestID();
    }

    return( rtnBool );
} // diagDlogHelper::DataLogReadingAndBreakOnFail(double value, DiagValueFormat diagFormat, char* name, int range, double target, char* units, double min, double max, char* description, char* signal ) */


//------------------------------------------------------------------------------
// Method: 			DataLogReadingAndBreakOnFail - defaults version
// Description:		Handles the data logging of the Float Test Reading
// Preconditions:   DefineTest()
//                  DataLogTestTitle()
// Inputs:			value:       value of the reading
//                  name:        name of the reading
//                  target:      target value of the reading
//                  tol:         +/- deviation from target limit
//                  description: conditions of the reading
// Defaults:        units:  "V"
//                  min:    target-tol
//                  max:    target+tol
//                  signal: "na"
// Return: 			true = passes the limits,
//                  false = fail the limits
//                  DlogParameterCount
//                  DlogFailCount
// Note:  This is intended for data logging readings that taken in the process of
//        determining a parameter value to datalog
// Note:  This is different from DataLogParameterAndBreakOnFail() in that it doesn't
//        use the DefineParameter() arguments.
// Note:  Parameter_GuardBandPercent is not used.
// Note:  The range number is not added to the name in the data log.
// Note:  description is prefixed with the Parameter_Name and Reading Name in the data log.
//------------------------------------------------------------------------------
bool diagDlogHelper::DataLogReadingAndBreakOnFail(double value, const char* name, double target, double tol, const char* description, int precision )
{
    bool rtnBool = false;
    char prefixedDescription[1024] = "";
//    Parameter_Name;
    sprintf( prefixedDescription, "%s %s %s", Parameter_Name.getSafeString(), name,description);

    if( target<0.0 )
        tol *= -1.0;
    rtnBool = DataLogReadingAndBreakOnFail( value, DecimalFormat, name, /*rng*/0, target, "V", target-tol, target+tol, prefixedDescription, "na", precision );

   return( rtnBool );
} // diagDlogHelper::DataLogReadingAndBreakOnFail(double value, char* name, double target, double tol, char* description ) */


//------------------------------------------------------------------------------
// Method: 			DataLogTestEnd
// Description:		Datalogs the result of the test for the current slot and channel
// Preconditions:	DefineTest()
//                  DataLogTestTitle()
//                  DataLogParameterAndBreakOnFail()
// Inputs:          testBool is the status of the test for the
// Return:          None
// Notes:           This version time stamps the end of the test and the result for this slot and channel
//------------------------------------------------------------------------------
// Modelled after diagViewPort.cxx display format similar to diagCriterion.displayTestSummary()
void diagDlogHelper::DataLogTestEnd( bool testBool )
{
   char tb[32];
   const char*     timeStr = timeStamp(tb);
   const char*     noTime  = "MM/DD/YY  HH:MM:SS";
   EV_String fullProgramName = "";
   fullProgramName = Program_Name + Test_Name;

   // Protect against bad Time String
   if (timeStr == NULL)
   {
      timeStr = noTime;
   }

   dlogF.printf( "\nTest: %-49s %s %s\n", fullProgramName.getSafeString(), timeStr, testBool == true ? "Passed" : "Failed" );
}

// Return the Current time in diagViewPort.cxx display format similar to diagCriterion.displayTestSummary()
char* diagDlogHelper::timeStamp(char* time_buf)
{
   time_t t = time(0);
   char*  p = ctime_r(&t, time_buf);
   char*  q = strchr(p, 0);

   // Trim trailing whitespace
   while (q > p && *q <= ' ')  q--;
   if (q) *++q = 0;

   return p;
}

