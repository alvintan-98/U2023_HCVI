//------------------------------------------------------------------------------------------
// rf32_calsupport.cpp
//------------------------------------------------------------------------------------------
// 2012-05-21 kjin
//------------------------------------------------------------------------------------------




//------------------------------------------------------------------------------------------
// INCLUDES
//------------------------------------------------------------------------------------------

// rf32
#include "rf32_driver.h"

#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

using namespace UTL;

//------------------------------------------------------------------------------------------
// DEFINITIONS
//------------------------------------------------------------------------------------------
static bool DEBUG_MESSAGES = false;

//------------------------------------------------------------------------------------------
// LOCAL DATA
//------------------------------------------------------------------------------------------
template <typename T> string ConvertToString (const T& val)
{
  // profiler
  IDRIVER_TRACE();
 
  string       str;
  stringstream strStream;
  strStream << (T)val;
  str = strStream.str();

  return str;
}

//------------------------------------------------------------------------------
// UTL_RF32_PR_MODIFY_CAL_FILE()
//------------------------------------------------------------------------------
class UTL_RF32_PR_MODIFY_CAL_FILE : public UTL_PROPERTY_STRUCT
{
public:


    // constructor
    UTL_RF32_PR_MODIFY_CAL_FILE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT(property_id, description)
    {
    }

    // validate
    bool Validate (const UTL_GENERIC_STRUCT& value) const
    {
        // get reference to struct
        const UTL_RF_MODIFY_CAL_FILE_STRUCT& st = (const UTL_RF_MODIFY_CAL_FILE_STRUCT&) value;

	// validation
	if ( st.Port1 > RF_PORT_LAST )
	{
	    // error opening file; 
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
	}

	if ( st.Port2 != UTL_VOID )
	{
	    if ( st.Port2 > RF_PORT_LAST )
	    {
		// error opening file; 
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port 2 parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	    }
	}

        // otherwise return valid
        return true;
    }


    // validate (hardware type)
    bool Validate (int hw_type, const UTL_GENERIC_STRUCT& value) const
    {
        // get reference to struct
        const UTL_RF_MODIFY_CAL_FILE_STRUCT& st = (const UTL_RF_MODIFY_CAL_FILE_STRUCT&) value;

	// validation
	if ( st.Port1 > RF_PORT_LAST )
	{
	    // error opening file; 
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
	    return false;
	}

	if ( st.Port2 != UTL_VOID )
	{
	    if ( st.Port2 > RF_PORT_LAST )
	    {
		// error opening file; 
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AddCalFrequency - invalid port 2 parameter specified", NO_SITES, UTL_VOID, __FILE__, __LINE__);
		return false;
	    }
	}

        // otherwise return valid
        return true;
    }




    // write
    void Write (const UTL_GENERIC_STRUCT& value)
    {
        if (getenv("RF32_DEBUG_AUTOCAL"))
          DEBUG_MESSAGES = true;        
        
        // get reference to struct
        const UTL_RF_MODIFY_CAL_FILE_STRUCT& st =(const UTL_RF_MODIFY_CAL_FILE_STRUCT&) value;

	const char * filename = (const char *)(st.FileName);

	ofstream csvFile( filename, ios::app | ios::out );

	if ( csvFile.is_open() )
	{
	    // successfully open to append
	    string focusCalFreqStr;
	    string modeStr[4]    = {"RF_SETUP_SOURCE ", "RF_SETUP_MEASURE", "RF_SETUP_NOISE  ", "RF_SETUP_VECTOR "};
	    string commaStr      = ",";
	    string port1Str = "";
	    string port2Str = "";

	    // port 1 param to string
	    port1Str = ( RF_PORT_ALL == RFPortS((int)st.Port1) ) ? "ALL" : ConvertToString((int)(st.Port1));
	
	    // port 2 (optional) param to string
	    if (st.Port2 != UTL_VOID)
	    {
		port2Str = ( RF_PORT_ALL == RFPortS((int)st.Port2) ) ? "ALL" : ConvertToString((int)(st.Port2));
	    }

	    csvFile.precision(15);
	    if (st.Level != UTL_VOID)
	    {
		csvFile << setw(20) << modeStr[(int)(st.CalSetUpMode)] << setw( 2) << commaStr 
			<< setw( 5) << port1Str << setw( 2) << commaStr 
			<< setw( 5) << port2Str << setw( 2) << commaStr 
			<< setw(30) << scientific << (double)(st.Frequency) << setw( 2) << commaStr 
			<< setw(30) << scientific << (double)(st.Level) 
			<< endl;
	    }
	    else
	    {
		csvFile << setw(20) << modeStr[(int)(st.CalSetUpMode)] << setw( 2) << commaStr 
			<< setw( 5) << port1Str << setw( 2) << commaStr 
			<< setw( 5) << port2Str << setw( 2) << commaStr 
			<< setw(30) << scientific << (double)(st.Frequency)
			<< endl;
	    }

	    csvFile.close();
	}
	else
	{
	    // error opening file; 
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to open specified cal file", NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
	}

    }

};




//------------------------------------------------------------------------------------------
// RF32_DRIVER
//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// RF32_DRIVER::RegisterAutoCalProperties()
//------------------------------------------------------------------------------------------
void RF32_DRIVER::RegisterCalSupportProperties(int /* maxChannels */ )
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("RegisterCalSupportProperties()");

  RegisterProperty (new UTL_RF32_PR_MODIFY_CAL_FILE    (UTL_RF_PR_MODIFY_CAL_FILE,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ)));

} // RegisterCalSupportProperties




















