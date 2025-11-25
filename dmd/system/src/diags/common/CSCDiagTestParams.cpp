#include <iostream>
#include <sstream>
#include <algorithm>
#include <vector>
#include <string>

#include <stdlib.h>


#include "Dps16OpRegDef.h"
#include <map>
#include "CSCDpsDiagUtility.h"
#include "CSCDiagTestParams.h"


/**************************************************************
 *
 *
 */
using namespace CSC::Diag;

static TestParmNameDisc Dps16ParamsWithValue[ ] = {
#if 0
    { "ADCRATE_US"              , "The time interval between samples during adc conversion."
      " In seconds. \n\t\teg setenv ADCRATE_US 100e-6 ( 100 micro second)" },

    { "CURRENT_RANGE_TO_TEST"   , "The current ranges to test 0 = 2A, 1 = 200mA, 2 = 2ma, 3 = 200uA."
      "\n\t\teg setenv CURRENT_RANGE_TO_TEST \" 0 3 \"" },

    { "DATALOG_PRECISION"       , "The precision of the datalog output."
      "\n\t\teg setenv DATALOG_PRECISION 5" },
#endif
    { "DPS_TO_TEST"             , "The dps(s) to test first dps = 0 last dps = 15."
      "\n\t\teg setenv DPS_TO_TEST \"0:5 8\" (tests dps 0 1 2 3 4 5 and 8)"},
    { "DEBUG_INFO_ENABLE"       , "Enable print of debug info"
      "\n\t\t "},
    { "SET_DEFAULT_CAL_VAL"     , "Run setting of DPS16 Calibration Values to Default"
      "\n\t\t"},
#if 0
    { "DPS_TO_DISPLAY"          , "The dps(s) whose measurement result will be displayed."
      "\n\t\tThis is a bit field. One bit per dps. Dps 0 is the lsb."
      "\n\t\teg setenv DPS_TO_DISPLAY 0x5"},

    { "GUARDBAND"               , "Default is 100. This means the dps passes if it is below"
      "100% of the error limit.\n"
      "\t\tA guandband of 200 means 200% of error limit."
      "\n\t\teg setenv GUARDBAND 150" },

    { "GANG_MODE_ACC"           , "Accuracy of current in gang mode."
      "\n\t\tThis is in percentage of the total current"
      "\n\t\teg setenv GANG_MODE_ACC 0.1" },

    { "PER_DPS_GANG_MODE_ACC"   , "Per dps accuracy of current in gang mode."
                                "\n\t\tThis is in percentage of current per dps"
      "\n\t\teg setenv PER_DPS_GANG_MODE_ACC 0.05" },

    { "NUM_OF_SAMPLES"          , "Number of samples to take during adc conversion."
      "\n\t\teg setenv NUM_OF_SAMPLES 120" },

    { "SAMPLE_SIZE"             , "Number of measurements to take for each item during NIST cal."
      "\n\t\teg setenv SAMPLE_SIZE 120" },
#endif
    { "TEST_DETAIL_LEVEL"       , "The detail level of the test one of STANDARD QUICK or DETAILED."
      "\n\t\teg setenv SAMPLE_SIZE 120" },

#if 0
    { "VOLT_INC"                , "The voltage step during a force voltage or current measure test"
      "\n\t\teg setenv VOLT_INC 0.1" },

    { "DPS16_LOOP_TIME"                , "The amount of time to stress the dps during a max current test using CP."
      "\n\t\teg setenv DPS16_LOOP_TIME 60" },
#endif
      { 0, 0 },
};

static const TestParmNameDisc Dps16InternalParamsWithNoValue [ ] = {
    { "NO_PULSED", "" },
    { 0, 0 },
};

static const TestParmNameDisc Dps16paramsWithNoValue[ ] = {
    { "CAL_RESISTOR_OFF"            , "Do not use the internal cal resistors during gang mode test." },
    { "DATAANALYSIS"                , "" },
    { "DEBUG"                       , "" },
    { "DISPLAYVERBOSE"              , "Turn on verbose display." },
    { "DISPLAY_POWER_OFF_TIME"      , "Display the amount of time the power is off during pulsed measurements." },
    { "DISPLAY_MEASURE_RESULT"      , "Display all the measurement results after any measurement is done." },
    { "DPS_LOAD_SHARE_DISPLAY"      , "Display load sharing result during gang mode test." },
    { "DPS_FULL_LOAD_DISPLAY_OFF"   , "Do not display the full load during gang mode test." },
    { "LOOP"                        , "Enable looping on a test" },
    { "LOOP_ON_FAIL"                , "Enable looping on a test if the measurement fails" },
    { "LOOP_ON_PASS"                , "Enable looping on a test if the measurement passes" },
    { "PAUSE"                       , "Pause after measurements." },
    { "PAUSE_ON_FAIL"               , "Pause after measurements if the measurement fails." },
    { "PAUSE_ON_PASS"               , "Pause after measurements if the measurement passes." },
    { "PRINT_STAT"                  , "Print out statistics when measurements are taken." },
    { "SFW_AVERAGE"                 , "Average the result of adc conversion by software." },
    { 0, 0 },
};


/**************************************************************
 *
 *
 */
CSCDiagTestParams::CSCDiagTestParams (  CTaskBase* dcInterface )
{
    for ( int i = dps16::numOfCurrentRanges - 1; i >= 0  ; --i ) {
	m_currentRangeToTest.push_back ( i );
    }

    init ( dcInterface, "DPS16_DIAGS",
	   Dps16ParamsWithValue, Dps16paramsWithNoValue, Dps16InternalParamsWithNoValue );
}

CSCDiagTestParams::CSCDiagTestParams ( CTaskBase*              dcInterface,
				       const std::string&      paramsPrefix,
				       const TestParmNameDisc* paramsWithValue,
				       const TestParmNameDisc* paramsWithNoValue,
				       const TestParmNameDisc* internalParamsWithNoValue)
{
    init ( dcInterface, paramsPrefix, paramsWithValue,
	   paramsWithNoValue, internalParamsWithNoValue );

}

void
CSCDiagTestParams::init (  CTaskBase*              dcInterface,
			   const std::string&      paramsPrefix,
			   const TestParmNameDisc* paramsWithValue,
			   const TestParmNameDisc* paramsWithNoValue,
			   const TestParmNameDisc* internalParamsWithNoValue)
{
    m_dcInterface = dcInterface;

    setTestParmNameDisc ( paramsWithValue, paramsWithNoValue,
			  internalParamsWithNoValue );

    m_parameterGetter = DiagParameterGetter::getNewDiagParameterGetter ( m_dcInterface );

    getTestParameters ( paramsPrefix );

}

/**************************************************************
 *
 *
 */
void
CSCDiagTestParams::setTestParmNameDisc ( const TestParmNameDisc* paramsWithValue,
					 const TestParmNameDisc* paramsWithNoValue,
					 const TestParmNameDisc* internalParamsWithNoValue)
{
    m_paramsWithValue = paramsWithValue;

    m_paramsWithNoValue = paramsWithNoValue;

    m_internalParamsWithNoValue = internalParamsWithNoValue;
}


#if 0
bool CSCDiagTestParams::setCmdLineMode ( bool inCmdModemode )
{
    m_inCmdLineMode = inCmdModemode;
}
#endif

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::getTestParam ( const std::string& paramName,
				       std::string& paramValue,
				       std::string defaultValue ) const
{
    bool found = false;

    paramValue =  defaultValue;

    if ( found = isParamSet ( paramName ) ) {
	ParamMap::const_iterator itor = m_testParams.find ( paramName );
        paramValue = itor->second;
    }

    return found;
}

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::getTestParam ( const std::string& paramName,
				       bool&              paramValue,
				       bool defaultValue ) const
{
    bool found = false;

    paramValue =  defaultValue;

    if ( found = isParamSet ( paramName ) ) {
	paramValue = true;
    }

    return found;
}

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::getTestParam ( const std::string& paramName,
				       double& paramValue,
				       double defaultValue) const
{
    bool found = false;

    paramValue =  defaultValue;

    if ( found = isParamSet ( paramName ) ) {
	ParamMap::const_iterator itor = m_testParams.find ( paramName );
	const char* param = itor->second.c_str ( );
        paramValue = atof( param );
    }

    return found;
}

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::getTestParam ( const std::string& paramName,
				       int&               paramValue,
				       int                defaultValue ) const
{
    bool found = false;

    paramValue =  defaultValue;

    if ( found = isParamSet ( paramName ) ) {
	ParamMap::const_iterator itor = m_testParams.find ( paramName );
	const char* param = itor->second.c_str ( );
        paramValue = atoi( param );
    }

    return found;
}

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::getTestParam ( const std::string& paramName,
				       unsigned int&      paramValue,
				       unsigned int       defaultValue ) const
{
    bool found = false;

    paramValue =  defaultValue;

    if ( found = isParamSet ( paramName ) ) {
	ParamMap::const_iterator itor = m_testParams.find ( paramName );
	if ( itor->second.size ( ) ) {
	    paramValue = strtoul ( itor->second.c_str( ), 0 , 0 );
	}
	// 	std::istringstream iStream ( itor->second );
	// 	iStream >> paramValue;
    }

    return found;
}

/**************************************************************
 *
 *
 */
bool CSCDiagTestParams::isParamSet ( const std::string& paramName ) const
{
    return ( m_testParams.find ( paramName ) != m_testParams.end () );
}


/**************************************************************
 *
 *
 */
bool
CSCDiagTestParams::enumerateUserChoiceToTest ( const std::string& strUserChoice,
							   std::vector<int>& usrChoicesToTest,
							   int upperLimit )
{
    std::vector<int> channels;

    DpsDiagStringUtil::expandUsersChoice ( strUserChoice, channels );

    usrChoicesToTest.clear ( );

    if ( channels.size ( ) != 0 ) {

	//	std::sort ( channels.begin ( ), channels.end ( ) );

	for ( size_t i = 0; i < channels.size ( ); ++i ) {
	    int aChoice = channels[ i ];
	    if ( aChoice >= 0 && aChoice <= upperLimit ) {
		usrChoicesToTest.push_back ( aChoice );
	    }
	}
    }

    return usrChoicesToTest.size ( ) != 0;
}


/**************************************************************
 *
 *
 */
void
CSCDiagTestParams::checkCurrntRangeToTest ( )
{
    if ( isParamSet ( "DEBUG" ) ) {
	getCurrntRangeToTestFromUser ( );
    } else if ( isParamSet ( "CURRENT_RANGE_TO_TEST" ) ) {
	getCurrentRangeToTestFromEnv ( );
    }
}

/**************************************************************
 *
 *
 */
void CSCDiagTestParams::getCurrntRangeToTestFromUser ( )
{
    getItemsToTestFromUser ( "Enter the current ranges to cal/test ( eg. 0 , 2 : 3  ) .... ",
			     "The current ranges to cal/test are :- ",
			     dps16::numOfCurrentRanges - 1,
			     m_currentRangeToTest );
}

/**************************************************************
 *
 *
 */
void
CSCDiagTestParams::getItemsToTestFromUser ( const std::string& prompt,
						 const std::string& msg,
						 int upperLimit,
						 std::vector<int>& userChoice )
{
    bool done = false;
    while ( !done ) {
	std::string userInput;

	DpsDiagStringUtil::getUserInput ( prompt , userInput );

	done = enumerateUserChoiceToTest ( userInput, userChoice, upperLimit );
    }

    std::cout << msg << std::endl;
    for ( size_t i = 0 ; i < userChoice.size ( ) ; ++i ) {
	std::cout << " " << userChoice[ i ] ;
    }

    std::cout << std::endl << std::endl;
}


/**************************************************************
 *
 *
 */
void CSCDiagTestParams::getCurrentRangeToTestFromEnv ( )
{
    std::string userChoice;
    getTestParam( "CURRENT_RANGE_TO_TEST", userChoice );

    enumerateUserChoiceToTest ( userChoice, m_currentRangeToTest,
				dps16::numOfCurrentRanges - 1);

    if ( m_currentRangeToTest.size ( ) == 0 ) {
	getCurrntRangeToTestFromUser ( );
    }
}

/**************************************************************
 *
 *
 */
void CSCDiagTestParams::getTestParameters ( const std::string& parmFromFilePrefix )
{
    const char* pNull = 0;

    char* param;
    std::string parmFromFile;

    for ( int i = 0 ; 0 != m_paramsWithValue &&
	      pNull != m_paramsWithValue[ i ].name ; ++i ) {
	const char* paramName = m_paramsWithValue[ i ].name;

	std::string xmlParamName = paramName;
	if ( m_parameterGetter->getParameter( xmlParamName, parmFromFile ) ) {
	    m_testParams[ paramName ] = parmFromFile;
	}

	if ( (param = getenv( paramName ) ) != 0 )  {
	    m_testParams[ paramName ] = param;
	}

    }

    for ( int i = 0 ; 0 != m_paramsWithNoValue &&
	      pNull != m_paramsWithNoValue[ i ].name ; ++i ) {
	const char* paramName = m_paramsWithNoValue[ i ].name;

	std::string xmlParamName = parmFromFilePrefix + paramName;
	if ( m_parameterGetter->getParameter( xmlParamName, parmFromFile )
	     || ( (param = getenv( paramName) ) != 0 ) ) {
	    m_testParams[ paramName ] = "1";
	}

    }

    for ( int i = 0 ; 0 != m_internalParamsWithNoValue &&
	      pNull != m_internalParamsWithNoValue[ i ].name ; ++i ) {
	const char* paramName = m_internalParamsWithNoValue[ i ].name;

	std::string xmlParamName = parmFromFilePrefix + paramName;
	if ( m_parameterGetter->getParameter( xmlParamName, parmFromFile )
	     || ( (param = getenv( paramName) ) != 0 ) ) {
	    m_testParams[ paramName ] = "1";
	}
    }

}


/**************************************************************
 *
 *
 */
DiagParameterGetter*
DiagParameterGetter::getNewDiagParameterGetter ( CTaskBase* dcInterface )
{
#if 0
    if ( 0 == dcInterface ) return new EnvDiagParameterGetter ( );
    else return new DcSpeDiagParameterGetter ( dcInterface );
#else
    return new DcSpeDiagParameterGetter ( 0 );
#endif
}


/**************************************************************
 *
 *
 */
DcSpeDiagParameterGetter::DcSpeDiagParameterGetter ( CTaskBase* dcInterface )
{
    m_dcInterface = dcInterface;
}

/**************************************************************
 *
 *
 */
bool
DcSpeDiagParameterGetter::getParameter(const std::string& parameterName,
				       std::string&       paramValue)
{
#if 0
    paramValue.clear ( );
    return  m_dcInterface->GetStringParameter( parameterName.c_str( ) ,
					       paramValue);

#else
    bool found = false;

    const char * value;
    if( found = DiagSupportLib::GetCharParameter( parameterName.c_str(), value) )
    {
        paramValue = value;
    }

    return found;
#endif
}

/**************************************************************
 *
 *
 */
bool
EnvDiagParameterGetter::getParameter(const std::string& parameterName,
				     std::string&       paramValue)
{
    bool paramSetInEnv = false;

    paramValue.clear ();

    std::string paramName = parameterName;

    while ( paramValue.size ( ) == 0 && paramName.size ( ) != 0 ) {
	char* p = getenv ( paramName.c_str ( ) );
	if ( p != 0 ) {
	    paramSetInEnv = true;
	    paramValue = p;
	} else {
	    size_t index = 0;
	    index = paramName.find ( "/", 0 );
	    if ( index  != std::basic_string<char>::npos ) {
		std::string subString ( paramName.begin( ) + index + 1, paramName.end ( ));
		paramName = subString;
	    } else {
		paramName = "";
	    }

	}
    }

    return paramSetInEnv;

}

/**************************************************************
 *
 *
 */
CSCDps16DiagTestParams::CSCDps16DiagTestParams ( CTaskBase*  dcInterface )
    : CSCDiagTestParams (dcInterface, "DPS16_DIAGS",
			 Dps16ParamsWithValue, Dps16paramsWithNoValue, Dps16InternalParamsWithNoValue )
{
    for ( int i = 0 ; i < dps16::numPhysicalDPS; ++i ) {
	m_dpsToTest.push_back ( i );
    }

    for ( int i = dps16::numOfCurrentRanges - 1; i >= 0  ; --i ) {
	m_currentRangeToTest.push_back ( i );
    }
}

/**************************************************************
 *
 *
 */
void
CSCDps16DiagTestParams::getDpsToTestFormUser ( )
{
    getItemsToTestFromUser ( "Enter the dps to cal/test ( eg. 0 : 7 , 9 , 13-15 ) .... ",
			     "The dps to cal/test are :- ",
			     dps16::numPhysicalDPS - 1,
			     m_dpsToTest );
}

/**************************************************************
 *
 *
 */
void
CSCDps16DiagTestParams::getDpsToTestFromEnv ( )
{
    std::string userChoice;
    getTestParam( "DPS_TO_TEST", userChoice );

    enumerateUserChoiceToTest ( userChoice, m_dpsToTest,
				dps16::numPhysicalDPS - 1 );

    if ( m_dpsToTest.size ( ) == 0 ) {
	getDpsToTestFormUser ( );
    }
}

/**************************************************************
 *
 *
 */
void
CSCDps16DiagTestParams::getDpsToTestFromDc ( )
{
    if ( 0 != m_dcInterface &&
	 m_dcInterface->GetNumberOfSelectedChannels ( ) != 0 ) {

	m_dpsToTest.clear ( );
	int aDpToTest = m_dcInterface->GetFirstSelectedChannelID ( );

	while ( aDpToTest != -1 ) {
	    m_dpsToTest.push_back ( aDpToTest );
	    aDpToTest = m_dcInterface->GetNextSelectedChannelID ( aDpToTest );
	}

    }
}

/**************************************************************
 *
 *
 */
void
CSCDps16DiagTestParams::checkDpsToTest ( )
{

    if ( isParamSet ( "DEBUG" ) ) {
	getDpsToTestFormUser ( );
    } else if ( isParamSet ( "DPS_TO_TEST" ) ) {
	getDpsToTestFromEnv ( );
    }

    if ( 0 != m_dcInterface ) {
	getDpsToTestFromDc ( );
    }

    for ( size_t index = 0 ; index < m_dpsToTest.size ( ) ;  ) {
	if ( m_dpsToTest[ index ] < 0 ||
	     m_dpsToTest[ index ] >= dpsCountPerBoard ) {
	    m_dpsToTest.erase ( m_dpsToTest.begin ( ) + index );
	} else {
	    ++index;
	}
    }
}

/**************************************************************
 *
 *
 */
CSCDpin96DiagTestParams::CSCDpin96DiagTestParams ( CTaskBase*              dcInterface,
						   const std::string&      paramsPrefix,
						   const TestParmNameDisc* paramsWithValue,
						   const TestParmNameDisc* paramsWithNoValue,
						   const TestParmNameDisc* internalParamsWithNoValue)
    : CSCDiagTestParams (dcInterface, paramsPrefix,
			 paramsWithValue, paramsWithNoValue, internalParamsWithNoValue)
{

}
