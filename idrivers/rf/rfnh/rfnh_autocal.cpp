//------------------------------------------------------------------------------------------
// rfnh_autocal.cpp
//------------------------------------------------------------------------------------------
// 2015-03-13 bjoss - derived from rf32_autocal.cpp
//------------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------
// INCLUDES
//------------------------------------------------------------------------------------------

// Dio96
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <asm/types.h>
#include <sys/ioctl.h>
#include <linux/hiddev.h>

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "calfixture/RF32CalFixture.h"

// rfnh
#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_data.h"

// sti
#include "MeterMan/MeterMan.cpp"
#include "InitTester.h"

// lc-comp/core/testerbus
//

using namespace UTL;

static bool eeeo = false; // true to have // EnterExitecho to cout
static bool eewf = false;  // true to have // EnterExitwrite a file in /tmp directory

//------------------------------------------------------------------------------------------
// DEFINITIONS
//------------------------------------------------------------------------------------------
#define MAX_NUM_LB_RELAYS 24
static bool DEBUG_MESSAGES = false;

//------------------------------------------------------------------------------------------
// LOCAL DATA
//------------------------------------------------------------------------------------------
static StiMeterMan*           MyMeterMan;
static bool                   meterManHasBeenInitialized = false;
static FloatM1D               RFNHAutoCalLoadBoardFrequencies;
static RFAutoCalConnectModeS  RFNHAutoCalLoadBoardMode;
static PinML                  RFNHAutoCalLoadBoardSecondPin;

// generic RF driver property manager object pointer
extern UTL_PROPERTY_MANAGER *RFNHPM; 

// resource manager object pointer
extern UTL_RESOURCE_MANAGER *RFNHRM; 

//------------------------------------------------------------------------------------------
// RFNH Specific Utility Functions
//------------------------------------------------------------------------------------------
//	RFNH Brick 1 Map:
//		RFNH1 = AutoCal Port 1
//		RFNH2 = AutoCal Port 3
//		RFNH3 = AutoCal Port 5
//		RFNH4 = AutoCal Port 7
// 
//	RFNH Brick 2 Map:
//		RFNH5 = AutoCal Port 9
//		RFNH6 = AutoCal Port 11
//		RFNH7 = AutoCal Port 13
//		RFNH8 = AutoCal Port 15
// 
int MapRfnhPortToRf32CalFixturePort(int rfnhPort)
{
	int loadbordPort=0;

	switch (rfnhPort)
	{
		case 0:
			loadbordPort = 0;
			break;
		case 1:
			loadbordPort = 1;
			break;
		case 2:
			loadbordPort = 3;
			break;
		case 3:
			loadbordPort = 5;
			break;
		case 4:
			loadbordPort = 7;
			break;
		case 5:
			loadbordPort = 9;
			break;
		case 6:
			loadbordPort = 11;
			break;
		case 7:
			loadbordPort = 13;
			break;
		case 8:
			loadbordPort = 15;
			break;
		default:
			UTL_ReportError
			(
				UTL_ERR_INVALID_PARAMETER,
				"Unable to Map RFNH Port to Rf32 CalFixture Port: Invalid RFNH Port specified",
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__
			);
			break;
	}
	if (DEBUG_MESSAGES) printf("Mapping NH port %d to loadboard port %d\n", rfnhPort, loadbordPort);
	return loadbordPort;
}

int GetRf32PowerSensorForRfnhPort(int rfnhPort)
{
	//Odd Ports map to PowerSensor 1
	if (rfnhPort%2 > 0)
	{
		if (DEBUG_MESSAGES) printf("Mapping NH port %d to Power Sensor 1\n", rfnhPort);
		return 1;
	}
	//Even Ports map to PowerSensor 2
	else
	{
		if (DEBUG_MESSAGES) printf("Mapping NH port %d to Power Sensor 2\n", rfnhPort);
		return 2;
	}
}

//------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_CONNECT_MODE
//------------------------------------------------------------------------------------------
// stores the autocal loadboard type
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE>
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_CONNECT_MODE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_ENUM_PM1D<RF_AUTOCAL_CONNECT_MODE> (property_id, description, RFNH_MAX_PORTS, RF_AUTOCAL_DISCONNECTED)
		{
		  AddConstraint(RF_AUTOCAL_DISCONNECTED);
		  AddConstraint(RF_AUTOCAL_THRU);
		  AddConstraint(RF_AUTOCAL_THRU_10DB);
		  AddConstraint(RF_AUTOCAL_POWER_SENSOR);
		  AddConstraint(RF_AUTOCAL_EXTERNAL_SOURCE);
		  AddConstraint(RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR);
		  AddConstraint(RF_AUTOCAL_CLOCK_TO_POWER_SENSOR);
		}
};
static UTL_RFNH_PR_AUTOCAL_CONNECT_MODE* RFNHAutoCalConnectMode = NULL;
static int                               lastConnectMode        = int(RF_AUTOCAL_DISCONNECTED);

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_RELAY_COUNT
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_RELAY_COUNT : public UTL_PROPERTY_UNSIGNED_S1D
{
	public:
		// constructor
		UTL_RFNH_PR_AUTOCAL_RELAY_COUNT
		(
			UTL_RF_PR property_id,
			UTL_PROPERTY_DESCRIPTION description
		) :
		UTL_PROPERTY_UNSIGNED_S1D(property_id, description)
		{
		}

		// read
		void Read (UnsignedS1D& value)
		{
			// EnterExitexx("UTL_RFNH_PR_AUTOCAL_RELAY_COUNT::Read()", &eeeo, &eewf);

			if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
			{
				// exx.Report("Cal fixture is not open");
				UTL_ReportError
				(
					UTL_ERR_INVALID_PARAMETER,
					"Get Relay Count:  Cal fixture is not open",
					NO_SITES,
					UTL_VOID,
					__FILE__,
					__LINE__
				);
				return;
			}

			for(int idx = 0; idx < MAX_NUM_LB_RELAYS; idx++)
			{
				if (using_sim)
				{
					value[idx] = 1;
				}
				else
				{
					value[idx] = CalFixtureClass::GetCalFixture()->GetRelayTransitionCount(idx);
				}
			}
		}
};
static UTL_RFNH_PR_AUTOCAL_RELAY_COUNT* RFNHAutoCalRelayCount = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_SERIAL
//------------------------------------------------------------------------------------------
// stores the autocal loadboard serial number
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_SERIAL : public UTL_PROPERTY_STRING_S
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_SERIAL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_STRING_S (property_id, description, 0)
		{
		}

		// read
		void Read (StringS& serial)
		{
			const char* serialNum;

			// EnterExitexx("UTL_RFNH_PR_AUTOCAL_SERIAL::Read()", &eeeo, &eewf);

			if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
			{
				// exx.Report("Cal fixture is not open");
				UTL_ReportError
				(
					UTL_ERR_INVALID_PARAMETER,
					"Get Autocal Serial:  Cal fixture is not open",
					NO_SITES,
					UTL_VOID,
					__FILE__,
					__LINE__
				);
				return;
			}

			if (using_sim)
			{
				serial = StringS("1234");
				return;
			}
			serialNum = CalFixtureClass::GetCalFixture()->GetSerialNumber();
			serial = StringS(serialNum);
		}
};
static UTL_RFNH_PR_AUTOCAL_SERIAL* RFNHAutoCalSerial = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_TYPE
//------------------------------------------------------------------------------------------
// stores the autocal loadboard type
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_TYPE : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_TYPE>
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_TYPE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_ENUM_S<RF_AUTOCAL_TYPE> (property_id, description, RF_AUTOCAL_NONE)
		{
			AddConstraint(RF_AUTOCAL_32);
			AddConstraint(RF_AUTOCAL_NONE);
		}

		void Read (RFAutoCalTypeS& value)
		{

			value = RF_AUTOCAL_NONE;

			if (using_sim)
			{
				// exx.Report("simulation - returning rf32");
				value = RF_AUTOCAL_32;
				return;
			}

			CalFixtureClass::CalFixtureType theType;
			theType = CalFixtureClass::ReadEepromFixtureType();

			if (CalFixtureClass::calFixture32 == theType)
			{
				// exx.Report("Found rf32 cal fixture using eeprom");
				value = RF_AUTOCAL_32;
				return;
			}

			value = RF_AUTOCAL_NONE;

		} // Read

};
static UTL_RFNH_PR_AUTOCAL_TYPE* RFNHAutoCalType = NULL;

//------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER
//------------------------------------------------------------------------------
// stores the serial number of the Vaunix external source you want to communicate with
// If you don't set this (or set it to 0000) the system will use the first it finds.
//------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER : public UTL_PROPERTY_INT_S
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_INT_S (property_id, description, 0)
		{
		}
};
static UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER* RFNHExternalSourceSerialNumber = NULL;

//------------------------------------------------------------------------------------------
// EXEC PROPERTIES
//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_CONNECT
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_CONNECT
		(
			UTL_RF_PR property_id,
			UTL_PROPERTY_DESCRIPTION description
		) :
		UTL_PROPERTY_STRUCT_PINML(property_id, description)
		{
		}

		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

// validate
bool UTL_RFNH_PR_AUTOCAL_CONNECT::Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // EnterExitexx("UTL_RFNH_PR_AUTOCAL_CONNECT::Validate()", &eeeo, &eewf);

    // get reference to struct
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

    if (using_sim)
    {
        return true;
    }

    if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
    {
        // exx.Report("Cal fixture is not open");
        UTL_ReportError
        (
            UTL_ERR_INVALID_PARAMETER,
            "Autocal Connect Verify:  Cal fixture is not open",
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__
        );
        return false;
    }

    if ((st.ConnectMode == RF_AUTOCAL_THRU) || (st.ConnectMode == RF_AUTOCAL_THRU_10DB))
    {
        utl_IPinMLIter piter, piterPair;
        utl_IPinML pairedPin = UTL_GetInternalPinML (st.PairedPins);
        
        for( piter = pins.Begin(), piterPair = pairedPin.Begin(); (!piter.End()) && (!piterPair.End()); piter++, piterPair++ )
        {

            int port       = MapRfnhPortToRf32CalFixturePort((*piter).GetBoardChannel());
            int pairedPort = MapRfnhPortToRf32CalFixturePort((*piterPair).GetBoardChannel());
            if
            (
                !CalFixtureClass::GetCalFixture()->IsValid
                (
                    st.ConnectMode,
                    port,
                    pairedPort
                )
            )
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Unsupported Port Pair",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
            }
        } // for piter
    } // if thru or thru 10db
    
    if ((st.ConnectMode == RF_AUTOCAL_POWER_SENSOR) )
    {
        utl_IPinMLIter piter, piterPair;
        bool PowerSensorUsed[2] = {false, false};
        int port1;
        
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int port = (*piter).GetBoardChannel();
            int pwrSensor = GetRf32PowerSensorForRfnhPort(port);
            if(PowerSensorUsed[pwrSensor-1] == true)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,"Ports cannot be done in parallel",
                                NO_SITES,"Port 1", IntS(port1), "Port 2", IntS(port), __FILE__, __LINE__);
                return false;
            }
            else PowerSensorUsed[pwrSensor-1] = true;
            port1 = port;
            
        } // for piter
    } // if power meter
    return true;

} // Validate

// validate (hardware type)
bool UTL_RFNH_PR_AUTOCAL_CONNECT::Validate( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
  // EnterExitexx("UTL_RFNH_PR_AUTOCAL_CONNECT::Validate(hw_type, pin_index, value)", &eeeo, &eewf);
  // get reference to struct
  const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

  return true;
}

// write
void UTL_RFNH_PR_AUTOCAL_CONNECT::Write( const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    char tempStr[1024];
    // EnterExitexx("UTL_RFNH_PR_AUTOCAL_CONNECT::Write()", &eeeo, &eewf);
    
    if (getenv("RFNH_DEBUG_AUTOCAL"))
        DEBUG_MESSAGES = true;
    
    // get reference to struct
    const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

    if (using_sim)
    {
        return;
    }

    if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
    {
        // exx.Report("Cal fixture is not open");
        UTL_ReportError
        (
            UTL_ERR_INVALID_PARAMETER,
            "Autocal Connect:  Cal fixture is not open",
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__
        );
        return;
    }

    switch (st.Task)
    {
		case  UTL_RF_AUTOCAL_CONNECT_TASK:
		{
			// EnterExitexx("case  UTL_RF_AUTOCAL_CONNECT_TASK", &eeeo, &eewf);
			if (DEBUG_MESSAGES) printf("UTL_RF_AUTOCAL_CONNECT_TASK\n");  
			bool doPairedPin = false;

			// loop pins
			utl_IPinMLIter piter, rpiter;
			utl_IPinML iR_Pin;
			if (st.PairedPins != UTL_VOID)
			{
				iR_Pin = UTL_GetInternalPinML(st.PairedPins);
			}

			utl_IREnumSIter connModeiter (st.ConnectMode, piter);
			if (st.PairedPins != UTL_VOID)
			{
				doPairedPin = true;
				rpiter = iR_Pin.Begin();
			}

			CalFixtureClass::GetCalFixture()->StartConnections();
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				// get pin info
				SITE site = (*piter).GetSite();
				int instance = (*piter).GetInstance();
				UINT channel = (*piter).GetBoardChannel(); 
				UINT rchannel = 0; 

				if (doPairedPin)
				{
					rchannel = (*rpiter).GetBoardChannel(); 
				}

				// We need to figure out the Port from the PinML that was passed in.

				if(DEBUG_MESSAGES) 
				{
					printf("mode %s (%u), channel %u, rchannel %u\n",
						   Dio96IntClass::Find(CalFixtureClass::rf32ConnectionModeToString, int(st.ConnectMode)),
						   int(st.ConnectMode), unsigned(channel), unsigned(rchannel)); 
				   // exx.Report(tempStr);
				}

				if (RF_AUTOCAL_CLOCK_TO_POWER_SENSOR == st.ConnectMode)
				{
					CalFixtureClass::GetCalFixture()->Connect(RF_AUTOCAL_POWER_SENSOR, channel <= 4? 2:4 , 0); //Nighthawk clock is on RF32 port 2 for Brick 1 and RF32 Port 4 for Brick 2
				}
				else
				{
					CalFixtureClass::GetCalFixture()->Connect
					(
						st.ConnectMode,
						unsigned(MapRfnhPortToRf32CalFixturePort(channel)),
						unsigned(MapRfnhPortToRf32CalFixturePort(rchannel))
					);
				}

				RFNHAutoCalConnectMode->SetCache (instance, *connModeiter);
				lastConnectMode = int(st.ConnectMode);

				if (doPairedPin)
				{
					++rpiter;
				}
			}
			CalFixtureClass::GetCalFixture()->EndConnections();
		} //case UTL_RF_AUTOCAL_CONNECT_TASK
		break;

		case  UTL_RF_AUTOCAL_POWER_TASK:
		{
			// EnterExitexx("case  UTL_RF_AUTOCAL_POWER_TASK:", &eeeo, &eewf);

			// loop pins
			utl_IPinMLIter piter;

			utl_IREnumSIter connModeiter (st.ConnectMode, piter);

			CalFixtureClass::GetCalFixture()->StartConnections();
			for (piter = pins.Begin(); !piter.End(); piter++)
			{
				// get pin info
				SITE site = (*piter).GetSite();
				int instance = (*piter).GetInstance();
				UINT channel = (*piter).GetBoardChannel(); 

				// We need to figure out the Port from the PinML that was passed in.

				if(DEBUG_MESSAGES) 
				{
				  printf("mode is %d, channel %u\n",int(st.ConnectMode),unsigned(channel)  );
				  // exx.Report(tempStr);
				}

				CalFixtureClass::GetCalFixture()->Connect
				(
					st.ConnectMode,
					unsigned(MapRfnhPortToRf32CalFixturePort(channel))
				);

				RFNHAutoCalConnectMode->SetCache (instance, *connModeiter);
			}
			CalFixtureClass::GetCalFixture()->EndConnections();

		}  // case UTL_RF_AUTOCAL_POWER_TASK:
		break;
    } // switch
}

class UTL_RFNH_PR_AUTOCAL_FILEINFO : public UTL_PROPERTY_BOOL_S
{
  public:

    // constructor
    UTL_RFNH_PR_AUTOCAL_FILEINFO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_BOOL_S(property_id, description, true)
    {
    }
    //the UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA write function is called and the data is stored in this property to be read back.
    //no read it needed its cache only
};
static UTL_RFNH_PR_AUTOCAL_FILEINFO* RFNHAutoCalPrintFileInfo = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_FACTORS_READ
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_FACTORS_READ : public UTL_PROPERTY_FLOAT_PM2D
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_FACTORS_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_FLOAT_PM2D(property_id, description)
		{
		}

		// read
		void Read (const utl_IPinML& pins, FloatM2D& value)
    {
        char tempStr [256];
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_FACTORS_READ::Read()", &eeeo, &eewf);

        if (getenv("RFNH_DEBUG_AUTOCAL"))
          DEBUG_MESSAGES = true;        
        
        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal Corrections:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return;
        }

        int numCharFactors = 0;
        utl_IPinMLIter piter;
        utl_IRFloatM1DIter i_frequency (RFNHAutoCalLoadBoardFrequencies, piter);

        if
        (
            (RFNHAutoCalLoadBoardMode == RF_AUTOCAL_THRU) ||
            (RFNHAutoCalLoadBoardMode == RF_AUTOCAL_THRU_10DB)
        )
        {
            // EnterExitexx("thru or thru 10db", &eeeo, &eewf);

            utl_IPinMLIter piterPair;
            utl_IPinML pairedPin = UTL_GetInternalPinML (RFNHAutoCalLoadBoardSecondPin);
            for
            (
                piter = pins.Begin(), piterPair = pairedPin.Begin();
                (!piter.End()) && (!piterPair.End());
                piter++, piterPair++
            )
            {

                int port1 = (*piter).GetBoardChannel();
                int port2 = (*piterPair).GetBoardChannel();

                SITE site = (*piter).GetSite();
                int index = (*piter).GetPinIndex();

                if(DEBUG_MESSAGES) printf( "port1 %d port2 %d index %d\n", port1, port2, index);
                // // if(DEBUG_MESSAGES)  exx.Report(tempStr);

                if (using_sim)
                {
                    unsigned short factor = 0;
                    value[site][index][factor++] = 0; // s11 real
                    value[site][index][factor++] = 0; // s11 imag
                    value[site][index][factor++] = 1; // s21 real
                    value[site][index][factor++] = 0; // s21 imag
                    value[site][index][factor++] = 1; // s12 real
                    value[site][index][factor++] = 0; // s12 imag
                    value[site][index][factor++] = 0; // s22 real
                    value[site][index][factor++] = 0; // s22 imag

                    continue;
                }

                // convert to from RFNH port number to rf32 port number
                port1 = MapRfnhPortToRf32CalFixturePort(port1);
                port2 = MapRfnhPortToRf32CalFixturePort(port2);

                // get calfactors for port
                CSpFarr cal = CalFixtureClass::GetCalFixture()->GetCharacterization
                (
                    int(RFNHAutoCalLoadBoardMode),
                   &numCharFactors,
                    port1,
                    port2
                );
                if(DEBUG_MESSAGES) printf("got em numCharFactors = %d\n", numCharFactors);
                // if(DEBUG_MESSAGES)  exx.Report(tempStr);

                // define read index
                unsigned short sp[] = { 11, 21, 12, 22 };
                if (numCharFactors != 4)
                {
                    sp[0] = 1;
                }

                // get calfactors
                unsigned short factor = 0;
                for (unsigned short i = 0 ; i < numCharFactors ; i++)
                {
                    if (!cal.size())
                    {
                        // exx.Report("No values - substituting zeroes");
                        value[site][index][factor++] = 0;
                        value[site][index][factor++] = 0;
                    }
                    else
                    {
						value[site][index][factor++] =
							cal.GetValue(*i_frequency).Get(sp[i]).Re();
						value[site][index][factor++] =
							cal.GetValue(*i_frequency).Get(sp[i]).Im();
                    }
                }
            } // for all pins
        }
        else // single port
        {
            // loop pins
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                // get pin info

                // convert from RFNH port number Rf32 Calfixture port
                int port = (*piter).GetBoardChannel();

				if (RF_AUTOCAL_CLOCK_TO_POWER_SENSOR == RFNHAutoCalLoadBoardMode)
				{
					port = port <= 4? 2 : 4;	//NH Clock for Brick_1 maps to RF32 Autocal port 2, Clock for Brick_2 maps to Autocal port 4
					RFNHAutoCalLoadBoardMode = RF_AUTOCAL_POWER_SENSOR;
				}
				else
				{
					port = MapRfnhPortToRf32CalFixturePort(port);
				}

				SITE site = (*piter).GetSite();
                int index = (*piter).GetPinIndex();

                if (using_sim)
                {
                    unsigned short numFactors = 4; // all four S parameters

                    switch(RFNHAutoCalLoadBoardMode)
                    {
                    case RF_AUTOCAL_OPEN:
                    case RF_AUTOCAL_SHORT:
                    case RF_AUTOCAL_50OHM:
                    case RF_AUTOCAL_75OHM:
                        numFactors = 1; // just S11
                        break;
                    default:
                        numFactors = 4; // all four S parameters
                        break;
                    };

                    unsigned short factor = 0;

                    value[site][index][factor++] = 0; // s11 real
                    value[site][index][factor++] = 0; // s11 imag

                    if (numFactors == 4)
                    {
                        value[site][index][factor++] = 1; // s21 real
                        value[site][index][factor++] = 0; // s21 imag
                        value[site][index][factor++] = 1; // s12 real
                        value[site][index][factor++] = 0; // s12 imag
                        value[site][index][factor++] = 0; // s22 real
                        value[site][index][factor++] = 0; // s22 imag
                    }

                    if (RFNHAutoCalLoadBoardMode == RF_AUTOCAL_NOISE_SOURCE)
                    {
                        value[site][index][factor++] = 15; // ENR

                        value[site][index][factor++] = 0; // s11 real hot
                        value[site][index][factor++] = 0; // s11 imag hot
                        value[site][index][factor++] = 0; // s11 real cold
                        value[site][index][factor++] = 0; // s11 imag cold
                        value[site][index][factor++] = 0; // unused sxx real
                        value[site][index][factor++] = 0; // unused sxx imag
                        value[site][index][factor++] = 0; // unused sxx real
                        value[site][index][factor++] = 0; // unused sxx imag
                    }

                    continue;

                } // (using_sim)

                // get calfactors for port
                CSpFarr cal = CalFixtureClass::GetCalFixture()->GetCharacterization
                (
                    int(RFNHAutoCalLoadBoardMode),
                   &numCharFactors,
                    port
                );
                if(DEBUG_MESSAGES) printf("got em numCharFactors = %d\n", numCharFactors);
                // if(DEBUG_MESSAGES)  exx.Report(tempStr);

                // define read index
                unsigned short sp[] = { 11, 21, 12, 22 };
                if (numCharFactors != 4)
                {
                    sp[0] = 1;
                }

                // get calfactors
                unsigned short factor = 0;
                for (unsigned short i = 0 ; i < numCharFactors ; i++)
                {
                    if (!cal.size())
                    {
                        // exx.Report("No values - substituting zeroes");
                        value[site][index][factor++] = 0;
                        value[site][index][factor++] = 0;
                    }
                    else
                    {
						value[site][index][factor++] =
							cal.GetValue(*i_frequency).Get(sp[i]).Re();
						value[site][index][factor++] =
							cal.GetValue(*i_frequency).Get(sp[i]).Im();
                    }
                }

                // get additional calfactors for noise
                if (RFNHAutoCalLoadBoardMode == RF_AUTOCAL_NOISE_SOURCE)
                {
                    // exx.Report("It's noise so more grabs to come");

                    // ENR
                    value[site][index][factor++] = CalFixtureClass::GetCalFixture()->
                        GetENR().GetENR(*i_frequency);

                    // exx.Report("ENR grab good");

                    // gamma on/off
                    int numNoiseZCharFactors = 0;
                    CSpFarr cal = CalFixtureClass::GetCalFixture()->
                        GetNoiseDiodeS11(&numNoiseZCharFactors);

                    // exx.Report("noise diode s11 grab good");

                    for (unsigned short jx = 0 ; jx < numNoiseZCharFactors ; jx++)
                    {
                        if (!cal.size())
                        {
                            // exx.Report("No values - substituting zeroes");
                            value[site][index][factor++] = 0;
                            value[site][index][factor++] = 0;
                        }
                        else
                        {
                            double re = cal.GetValue(*i_frequency).Get(sp[jx]).Re();
                            double im = cal.GetValue(*i_frequency).Get(sp[jx]).Im();
                            if(DEBUG_MESSAGES) 
                              printf("noise %s at %6.0f MHz = re %f, im %f\n", jx == 0 ? "S11" : jx == 1 ? "S12" : jx == 2 ? "S21" : "S22", (double)(*i_frequency)/1e6, re, im  );
                            value[site][index][factor++] = re;
                            value[site][index][factor++] = im;
                        }
                    }
                } // mode is noise
            } // for all pins
        } // single port
    } // Read
};
static UTL_RFNH_PR_AUTOCAL_FACTORS_READ* RFNHAutoCalFactorsRead = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_FACTORS_READ_DATA
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_FACTORS_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		// constructor
		UTL_RFNH_PR_AUTOCAL_FACTORS_READ_DATA
		(
			UTL_RF_PR property_id,
			UTL_PROPERTY_DESCRIPTION description
		) :
			UTL_PROPERTY_STRUCT_PINML(property_id, description)
		{
		}

		// validate
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
		{
		  // get reference to struct
		  const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

				// check mode with pins
				if ((st.ConnectMode == RF_AUTOCAL_THRU || st.ConnectMode == RF_AUTOCAL_THRU_10DB) && st.PairedPins == UTL_VOID)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection mode for single port", UTL_VOID, NO_SITES, "Mode", st.ConnectMode, __FILE__, __LINE__);
					return false;
				}

		  // otherwise return valid
		  return true;
		}

		// validate (hardware type)
		bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
		{
		  // get reference to struct
		  const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

				// check mode with pins
				if ((st.ConnectMode == RF_AUTOCAL_THRU || st.ConnectMode == RF_AUTOCAL_THRU_10DB) && st.PairedPins == UTL_VOID)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection mode for single port", UTL_VOID, NO_SITES, "Mode", st.ConnectMode, __FILE__, __LINE__);
					return false;
				}

		  // otherwise return valid
		  return true;
		}

		// write
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
		{
			// get reference to struct
			const UTL_RF_AUTOCAL_STRUCT& st =(const UTL_RF_AUTOCAL_STRUCT&) value;

			// save 2nd port and frequency
			RFNHAutoCalLoadBoardSecondPin = st.PairedPins;
			RFNHAutoCalLoadBoardMode = st.ConnectMode;
			RFNHAutoCalLoadBoardFrequencies = st.Frequency;
		}
};

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_OPEN
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_OPEN : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_OPEN(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>(property_id, description, RF_AUTOCAL_OK)
		{
		}

		// read
		void Read (RFAutoCalStatusS& value);
};

void UTL_RFNH_PR_AUTOCAL_OPEN::Read(RFAutoCalStatusS& value)
{
	static bool errorHasBeenReported = false;
	char tempStr[256];
	// EnterExitexx("UTL_RFNH_PR_AUTOCAL_OPEN::Read()", &eeeo, &eewf);
    
    if (getenv("RFNH_DEBUG_AUTOCAL"))
        DEBUG_MESSAGES = true;    
    
	if ( !CalFixtureClass::GetCalFixture(CalFixtureClass::calFixture32)->CalFixtureIsOpen() )
	{
		CalFixtureClass::OpenCalFixture();

		CalFixtureClass::m_printFileInfo = RFNHAutoCalPrintFileInfo->GetCache();
		value = RF_AUTOCAL_OK;

		if ( using_sim )
		{
			value = RF_AUTOCAL_OK;
			return;
		}

		if ( CalFixtureClass::m_startupErrorStruct.m_startupError )
		{
			value = RF_AUTOCAL_COULD_NOT_OPEN;
			if ( !errorHasBeenReported )
			{
				errorHasBeenReported = true;
	  
				sprintf(tempStr, "\n \n Calibration fixture startup failure:  ");
	  
				switch ( CalFixtureClass::m_startupErrorStruct.m_startupProblemEnum )
				{
					case CalFixtureClass::unableFixtureEeprom:
						strcat(tempStr, "No calibration fixture found");
						break;
					case CalFixtureClass::unablePidOverUsb:
						strcat(tempStr, "Unable to communicate via USB");
						break;
					case CalFixtureClass::noVaunix:
						strcat(tempStr, "No fixture synthesizer found");
						break;
					case CalFixtureClass::vaunixInit:
						strcat(tempStr, "Fixture synthesizer init failed");
						break;
					case CalFixtureClass::vaunixExternal:
						strcat(tempStr, "Unable to set fixture synthesizer reference");
						break;
					case CalFixtureClass::vaunixOnOff:
						strcat(tempStr, "Unable to turn off fixture synthesizer");
						break;
					case CalFixtureClass::unableUsbFileSystem:
						strcat(tempStr, "Unable to establish USB file system");
						break;
					case CalFixtureClass::unableLbInfoRead:
						strcat(tempStr, "Unable to open LB_INFO.txt");
						break;
					case CalFixtureClass::unableCharacterizationFiles:
						strcat(tempStr, "Unable to read characterization files");
						break;
					default:
						strcat(tempStr, "unknown failure");
						break;
				};
				// if(DEBUG_MESSAGES)  exx.Report(tempStr);
				fprintf(stderr, tempStr);
				fflush( stderr );
				
				printf("%s\n", tempStr);
			}
		}

		// we initialize meterman so we can communicate with the power meter

		if ( meterManHasBeenInitialized )
		{
			 // exx.Report("MeterMan already initialized -- skipping init \n \n ");
			return;
		}

		// MeterMan hasn't yet been initialized.  Do so.

		if ( MyMeterMan = (StiMeterMan*)GetIDriverPointer(BOX_METERMAN) )
		{
			if ( MyMeterMan->BoxInit(RF_NRPZ11_METER) == STISTATUS_OK )
			{
				meterManHasBeenInitialized = true;
				if ( DEBUG_MESSAGES )
				{
					sprintf(tempStr, "MeterMan BoxInit successful");
					printf("%s\n", tempStr);
				}
			} else
			{ 
				if ( DEBUG_MESSAGES )
				{
					sprintf(tempStr, "MeterMan BoxInit FAILED");
					printf("%s\n", tempStr);
				}
				value = RF_AUTOCAL_COULD_NOT_OPEN;
			}
			// if(DEBUG_MESSAGES)  exx.Report(tempStr);
		} else
		{
			if ( DEBUG_MESSAGES )
			{
				sprintf(tempStr, "could not access MeterMan pointer");
				printf("%s\n", tempStr);
			}
			value = RF_AUTOCAL_COULD_NOT_OPEN;
			// if(DEBUG_MESSAGES)  exx.Report(tempStr);
		}
	} // if autocal open
	else printf("RF.OpenAutoCal called when loadboard already open.\n");
} // Read


//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_NOISE
//------------------------------------------------------------------------------------------
// turns autocal noise source on and off
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_NOISE : public UTL_PROPERTY_ENUM_S<RF_NOISE_SOURCE>
{
  public:

    // constructor
    UTL_RFNH_PR_AUTOCAL_NOISE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_ENUM_S<RF_NOISE_SOURCE> (property_id, description, RF_NOISE_OFF)
    {
      AddConstraint(RF_NOISE_OFF);
      AddConstraint(RF_NOISE_ON);
    }

    // write
    void Write(const RFNoiseSourceS& noise)
    {
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_NOISE::Write()", &eeeo, &eewf);

        if (using_sim)
        {
            return;
        }

        if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal Noise Source:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return;
        }

        CalFixtureClass::GetCalFixture()->SetNoisePower(noise == RF_NOISE_ON);
    }
};
static UTL_RFNH_PR_AUTOCAL_NOISE* RFNHAutoCalNoise = NULL;

//------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF
//------------------------------------------------------------------------------
// turns autocal external source on and off
//------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF : public UTL_PROPERTY_ENUM_S<RF_EXTERNAL_SOURCE>
{
  public:
    // constructor
    UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_ENUM_S<RF_EXTERNAL_SOURCE> (property_id, description, RF_EXTERNAL_SOURCE_OFF)
    {
      AddConstraint(RF_EXTERNAL_SOURCE_OFF);
      AddConstraint(RF_EXTERNAL_SOURCE_ON);
    }

    // write
    void Write(const RFExternalSourceS& mode)
    {
        char tempStr[256];
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF::Write()", &eeeo, &eewf);
    
        if (getenv("RFNH_DEBUG_AUTOCAL"))
          DEBUG_MESSAGES = true;
              
        IntS serialNum = RFNHExternalSourceSerialNumber->GetCache();

        if(DEBUG_MESSAGES) 
        {
            printf("OnOff = %s, serial = %d\n", mode == RF_EXTERNAL_SOURCE_ON ? "ON" : "OFF", int(serialNum) );
            // exx.Report(tempStr);
        }

        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal External Source On/Off:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return;
        }

        if (using_sim)
        {
            // exx.Report("simulation");
            return;
        }

        CalFixtureClass::GetCalFixture()->ExternalSourceOn
        (
            mode == RF_EXTERNAL_SOURCE_ON,
            (int)serialNum
        );
    }
};
static UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF* RFNHAutoCalExternalSourceOnOff = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_POWER_READ
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_POWER_READ : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_RFNH_PR_AUTOCAL_POWER_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_FLOAT_PM1D(property_id, description, RFNH_MAX_PORTS, 0.0)
    {
    }
    // the UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA write function is called and the data
    // is stored in this property to be read back.
    // no read is needed -- it's cache only
};
static UTL_RFNH_PR_AUTOCAL_POWER_READ* RFNHAutoCalPowerRead = NULL;

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
    UTL_PROPERTY_STRUCT_PINML(property_id, description)
    {
    }

    // validate
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA::Validate()", &eeeo, &eewf);

        // get reference to struct
        const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal Power Sensor Validate1:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return false;
        }
        
        utl_IPinMLIter piter, piterPair;
        bool PowerSensorUsed[2] = {false, false};
        int port1;
        
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            int port = (*piter).GetBoardChannel();
            int pwrSensor = GetRf32PowerSensorForRfnhPort(port);
            if(PowerSensorUsed[pwrSensor-1] == true)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER," Autocal Power Sensor Validate1: Ports cannot be done in parallel",
                                NO_SITES,"Port 1", IntS(port1), "Port 2", IntS(port), __FILE__, __LINE__);
                return false;
            }
            else PowerSensorUsed[pwrSensor-1] = true;
            port1 = port;
            
        } // for piter
     

        // otherwise return valid
        return true;
    }

    // validate (hardware type)
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA::Validate(hw)", &eeeo, &eewf);

        // get reference to struct
        const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal Power Sensor Validate2:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return false;
        }

        // otherwise return valid
        return true;
    }

    // write
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
    {
        char tempStr[512];
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA::Write()", &eeeo, &eewf);

        if (getenv("RFNH_DEBUG_AUTOCAL"))
          DEBUG_MESSAGES = true;        
        
        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal Power Sensor:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return;
        }

        // get reference to struct
        const UTL_RF_AUTOCAL_STRUCT& st =(const UTL_RF_AUTOCAL_STRUCT&) value;

        // loop pins
        utl_IPinMLIter i_pin;

		for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            // get pin info
            SITE site = (*i_pin).GetSite();
            int instance = (*i_pin).GetInstance();
            UINT port = (*i_pin).GetBoardChannel(); 
            utl_IRFloatM1DIter  freqfiter(st.Frequency, i_pin); 
            utl_IRFloatM1DIter  levelfiter (st.Level, i_pin);
           
            if (using_sim)
            {
                RFNHAutoCalPowerRead->SetCache (instance, -65.0);
                continue;
            }

            if (MyMeterMan = (StiMeterMan*)GetIDriverPointer(BOX_METERMAN))
            {

				MyMeterMan->InitiateMeasureDbm ( RF_NRPZ11_METER, GetRf32PowerSensorForRfnhPort(port) == 1 ?
                        (const char *)CalFixtureClass::powerSensor1SerialNum :(const char *)CalFixtureClass::powerSensor2SerialNum,
                        *freqfiter, *levelfiter);
                if(DEBUG_MESSAGES) 
                {
                      printf("power sensor %s read %u from port %f\n",
                            GetRf32PowerSensorForRfnhPort(port) == 1 ?
                            (const char *)CalFixtureClass::powerSensor1SerialNum :
                            (const char *)CalFixtureClass::powerSensor2SerialNum,
                            unsigned(port), *freqfiter);
                      // exx.Report(tempStr);
                }
            } // if myMeterMan
        } // for all pins piniter

        // ---------------------------------
        // we now read back the measurements
        // ---------------------------------

        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            // get pin info
            SITE site = (*i_pin).GetSite();
            int instance = (*i_pin).GetInstance();
            UINT port = (*i_pin).GetBoardChannel();
            utl_IRFloatM1DIter  freqfiter(st.Frequency, i_pin); 

            double rfMeterMeasuredValue = 0.0;
            if (MyMeterMan = (StiMeterMan *)GetIDriverPointer(BOX_METERMAN))
            {
				rfMeterMeasuredValue = MyMeterMan->ReadMeasureDbm(RF_NRPZ11_METER,
																  GetRf32PowerSensorForRfnhPort(port) == 1 ? (const char *)CalFixtureClass::powerSensor1SerialNum :
																											 (const char *)CalFixtureClass::powerSensor2SerialNum);
				if (DEBUG_MESSAGES)
				{
					printf("power sensor %s read %f from port %u\n", GetRf32PowerSensorForRfnhPort(port) == 1 ?
						   (const char *)CalFixtureClass::powerSensor1SerialNum : (const char *)CalFixtureClass::powerSensor2SerialNum,
						   rfMeterMeasuredValue, unsigned(port));
					// exx.Report(tempStr);
				}
            } // if myMeterMan

            // Here we check what the last connection mode was and from that
            // we infer that if it was a connection from a port to the power sensor,
            // or the external source to the power sensor, and we'll apply the correction.
            // Otherwise we won't apply any correction.

            double tempGain = 0;
            int connectionType = lastConnectMode;
            if(DEBUG_MESSAGES) 
            {
              printf("last connect mode is %s (%u)\n",  
                       Dio96IntClass::Find(CalFixtureClass::rf32ConnectionModeToString,  connectionType), connectionType);
              // exx.Report(tempStr);
             }

            if ((connectionType == RF_AUTOCAL_POWER_SENSOR) ||
                (connectionType == RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR))
            {
                if(DEBUG_MESSAGES) sprintf( tempStr, "Applying correction for %s",
                    (connectionType == RF_AUTOCAL_POWER_SENSOR) ? "port to power sensor" :  "external source to power sensor" );
                // EnterExitexx(tempStr, &eeeo, &eewf);

                int numCharFactors = 4;

                CSpFarr cal = CalFixtureClass::GetCalFixture()->GetCharacterization(
                    connectionType,
                   &numCharFactors,
                    unsigned(MapRfnhPortToRf32CalFixturePort(port)));

                // get calfactors

                double tempFreq = *freqfiter;
                double re = 1;
                double im = 0;

                if (cal.size())
                {
                    // get S21 from port to power sensor

					re = cal.GetValue(tempFreq).Get((unsigned short)21).Re();
                    im = cal.GetValue(tempFreq).Get((unsigned short)21).Im();
                }

                HwgComplex cpx(re, im);
				tempGain = cpx.MagDb();

                if(DEBUG_MESSAGES) 
                {
                  printf("S21 %s port %u to power sensor at %f MHz = (%5.2f, %5.2f) = %5.2f dB\n",
                          (connectionType == RF_AUTOCAL_POWER_SENSOR) ? "from" : "from external source for",
                           unsigned(port),  double(tempFreq/1e6), re,  im, tempGain );
                  // exx.Report(tempStr);
                }

            } // need to apply a correction
            else
            {
                // exx.Report("not applying a correction factor");
            }

            // calculate the port power based on the sensor reading
            // remember:  the power at the port is greater than the power measured at the sensor
            //            so subtract the gain of the path from the port to sensor.

            double portPower = rfMeterMeasuredValue - tempGain;
            if (getenv("DEBUG_AUTOCAL_CAL"))
              printf( "\n measured power %5.2f dBm, path gain %5.2f dB, calculated port power %5.2f dBm \n", 
                     rfMeterMeasuredValue, tempGain, portPower );
            
            
            
            if(DEBUG_MESSAGES) 
            {
              printf ("measured power %5.2f dBm, path gain %5.2f dB, calculated port power %5.2f dBm\n", 
                     rfMeterMeasuredValue, tempGain, portPower );
              // exx.Report(tempStr);
            }

            RFNHAutoCalPowerRead->SetCache (instance, portPower);

				} // 2nd piter

    } // Write

}; // UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA

//------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER
//------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER : public UTL_PROPERTY_STRUCT
{
	public:
		// constructor
		UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_STRUCT(property_id, description)
		{
		}

		// validate
		bool Validate (const UTL_GENERIC_STRUCT& value) const
		{
			// get reference to struct
			const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

			// otherwise return valid
			return true;
		}

		// validate (hardware type)
		bool Validate (int hw_type, const UTL_GENERIC_STRUCT& value) const
		{
			// get reference to struct
			const UTL_RF_AUTOCAL_STRUCT& st = (const UTL_RF_AUTOCAL_STRUCT&) value;

			// otherwise return valid
			return true;
		}

		// write
		void Write (const UTL_GENERIC_STRUCT& value)
    {
        char tempStr[256];
        // EnterExitexx("UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER::Write()", &eeeo, &eewf);

        if (getenv("RFNH_DEBUG_AUTOCAL"))
          DEBUG_MESSAGES = true;        
        
        if ((!using_sim) && !CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            // exx.Report("Cal fixture is not open");
            UTL_ReportError
            (
                UTL_ERR_INVALID_PARAMETER,
                "Autocal External Source Freq/Power:  Cal fixture is not open",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__
            );
            return;
        }

        // get reference to struct
        const UTL_RF_AUTOCAL_STRUCT& st =(const UTL_RF_AUTOCAL_STRUCT&) value;

        FloatM temp  = st.Frequency[0];
        double freq  = double(temp[SITE_1]);
        temp         = st.Level[0];
        double level = double(temp[SITE_1]);

        IntS serialNum = RFNHExternalSourceSerialNumber->GetCache();

        if(DEBUG_MESSAGES) 
        {
          printf( "freq %f MHz level %f dBm serialnum %d\n", freq/1e6, level, int(serialNum)  );
          // exx.Report(tempStr);
        }

        if (using_sim)
        {
            return;
        }

        if( CalFixtureClass::GetCalFixture()->
            ExternalSourceSetFreqAndPower(freq, level, (int)serialNum) == false)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Autocal External Source ExternalSourceSetFreqAndPower error",
                NO_SITES,  UTL_VOID,  __FILE__,   __LINE__   );          
        } 
    }

};

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_CLOSE
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_CLOSE : public UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_CLOSE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_ENUM_S<RF_AUTOCAL_STATUS>(property_id, description, RF_AUTOCAL_OK)
		{
		}

		// read
		void Read (RFAutoCalStatusS& value)
    {
        value = RF_AUTOCAL_OK;

        if (using_sim)
        {
            return;
        }

        if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            return;
        }
        CalFixtureClass::GetCalFixture()->WriteFiles(RFNHAutoCalPrintFileInfo->GetCache());
        CalFixtureClass::CloseCalFixture();
    }
};

//------------------------------------------------------------------------------------------
// UTL_RFNH_PR_AUTOCAL_ZERO_POWER_METERS
//------------------------------------------------------------------------------------------
class UTL_RFNH_PR_AUTOCAL_ZERO_POWER_METERS : public UTL_PROPERTY_INT
{
	public:

		// constructor
		UTL_RFNH_PR_AUTOCAL_ZERO_POWER_METERS(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
		UTL_PROPERTY_INT(property_id, description)
		{
		}

		// write
		void Write(const int& value)
    {
        if (using_sim)
        {return;}

        if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot zero power meters:  Cal fixture is not open", NO_SITES, UTL_VOID,  __FILE__, __LINE__);
        }

        if (MyMeterMan = (StiMeterMan *)GetIDriverPointer(BOX_METERMAN))
        {
            // in order to zero out the power meters we need to ensure that the meters are not connected to anything.            
            int myresource = RFNHRM->GetFirstResource(RFNHRM->GetResourceType("RFNH")); 
            vector<int> resources;
            resources.push_back(-1);
            resources.push_back(myresource);
            PinM mypin1 = UTL_AllocateDynamicPin("RFNH_1_DYNAMIC", resources);

            myresource += 2;
            resources.clear();
            resources.push_back(-1);
            resources.push_back(myresource);
            PinM mypin3 = UTL_AllocateDynamicPin("RFNH_3_DYNAMIC", resources);

            RFNHPM->WriteProperty(UTL_RF_PR_AUTOCAL_CONNECT, mypin1, UTL_RF_AUTOCAL_STRUCT(UTL_RF_AUTOCAL_CONNECT_TASK, mypin3,	RF_AUTOCAL_THRU, UTL_VOID, UTL_VOID, UTL_VOID)); 

          //  STISTATUS  ZeroPowerMeter(UINT box, const char* sn);  
          // now lets zero out the meters
          MyMeterMan->ZeroPowerMeter ( RF_NRPZ11_METER, (const char *)CalFixtureClass::powerSensor1SerialNum);   
          MyMeterMan->ZeroPowerMeter ( RF_NRPZ11_METER, (const char *)CalFixtureClass::powerSensor2SerialNum);   
                  
        }
        else UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cannot zero power meters:  MeterMan pointer not available",NO_SITES, UTL_VOID,  __FILE__, __LINE__  );
        
    }
};

//------------------------------------------------------------------------------------------
// RFNH_DRIVER
//------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------
// RFNH_DRIVER::RegisterAutoCalProperties()
//------------------------------------------------------------------------------------------
void RFNH_DRIVER::RegisterAutoCalProperties(int /* maxChannels */ )
{
  // register atomic properties
  RegisterProperty(RFNHAutoCalConnectMode         = new UTL_RFNH_PR_AUTOCAL_CONNECT_MODE( UTL_RF_PR_AUTOCAL_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)) );
  RegisterProperty(RFNHAutoCalFactorsRead         = new UTL_RFNH_PR_AUTOCAL_FACTORS_READ( UTL_RF_PR_AUTOCAL_FACTORS_READ, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY)));
  RegisterProperty(RFNHAutoCalNoise               = new UTL_RFNH_PR_AUTOCAL_NOISE       ( UTL_RF_PR_AUTOCAL_NOISE,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ) ) );
  RegisterProperty(RFNHAutoCalExternalSourceOnOff = new UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF ( UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_ON_OFF,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ) ));
  RegisterProperty(RFNHAutoCalType                = new UTL_RFNH_PR_AUTOCAL_TYPE        ( UTL_RF_PR_AUTOCAL_TYPE,         (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)) );
  RegisterProperty(RFNHAutoCalSerial              = new UTL_RFNH_PR_AUTOCAL_SERIAL      ( UTL_RF_PR_AUTOCAL_SERIAL,       (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(RFNHAutoCalPowerRead           = new UTL_RFNH_PR_AUTOCAL_POWER_READ  ( UTL_RF_PR_AUTOCAL_POWER_READ,   (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY) ) );
  RegisterProperty(RFNHAutoCalPrintFileInfo       = new UTL_RFNH_PR_AUTOCAL_FILEINFO    ( UTL_RF_PR_AUTOCAL_FILEINFO,     (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_OPEN        ( UTL_RF_PR_AUTOCAL_OPEN,         (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY)));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_CLOSE       ( UTL_RF_PR_AUTOCAL_CLOSE,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY)));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_CONNECT     ( UTL_RF_PR_AUTOCAL_CONNECT,      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ)) );
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_FACTORS_READ_DATA(UTL_RF_PR_AUTOCAL_FACTORS_READ_DATA,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_POWER_READ_DATA(UTL_RF_PR_AUTOCAL_POWER_READ_DATA,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ) ));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_FREQ_POWER,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ)));
  RegisterProperty(                                 new UTL_RFNH_PR_AUTOCAL_ZERO_POWER_METERS(UTL_RF_PR_AUTOCAL_ZERO_POWER_METERS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE)));
  
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG)
    {RegisterProperty(RFNHExternalSourceSerialNumber = new UTL_RFNH_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER(UTL_RF_PR_AUTOCAL_EXTERNAL_SOURCE_SERIAL_NUMBER,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE) ) );
  }

} // RegisterAutoCalProperties




















