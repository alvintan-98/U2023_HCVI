/*!
 * \addtogroup eh3300Driver eh3300
 * \ingroup curiEquipModules
 *
 * \section curieh3300Driver eh3300 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The eh3300 module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="EH3300" Library="eh3300">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2002, Credence Systems Corporation, International Applications
// 
// EH3300.cpp : Defines the initialization routines for the DLL.
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else // (!defined(CMOS_PHIF_EXPORTS) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>

#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;
curi::Logger *createLogger(curi::plugins::equipment_controller &ctrl)
{
    static Logger *logger(NULL);
    if (!logger)
    {
        std::string equipment_name("");
        bool logging_enable(false);
        ctrl.getB("CURI Logging", logging_enable);
        ctrl.getS("Validated Equipment Name", equipment_name);
        logger = new Logger(logging_enable, equipment_name);
    }
	return logger;
}

#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

class theHandler : public kph_helper {

public:
	theHandler( curi::plugins::equipment_controller& ctrl
                  , const std::string& name
                  , const std::string& rev) : kph_helper(ctrl, name, rev, false)
                                            , m_logger(createLogger(ctrl)) {
}

	~theHandler() {
		if (m_logger != NULL)
			delete m_logger;
	}
	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

private:
	Logger *m_logger;
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "EH3300", "4.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif // (!defined(CMOS_PHIF_EXPORTS))

#define ONSITE_STR_LEN 17	// String length of onsite response string
#define	MAX_HITACHI_SITES	64	// Max number of sites supported by this Hatachi driver
#define	MAX_HITACHI_CATEGORIES	15	// Max number of sites supported by this Hatachi driver


/******************************************************************************\
*
*	FUNCTION:	kph_initialize
*
*	PURPOSE:	Called once at dll load time.
*               As there is no way to read back the number of sites, set to max 4
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_return kph_initialize(void)
{
	Tokens tokens;

    ph_set_numSites(MAX_HITACHI_SITES);

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
    return true;
}


/******************************************************************************\
*
*	FUNCTION:	kph_start
*
*	PURPOSE:	Called each time the start button is pressed.
*	
*	INPUTS:		None
*
*	RETURNS:	Status, 1 = Good, 0 = Bad
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_start(void)
{
	Tokens tokens;
    ph_set_subStrateType(SUBSTRATETYPE_TRAY);

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    char buf[64];

    // get temperature info
    if (phQuery("L", buf, sizeof(buf)) < 0) {
		tokens.push_back("no response to L query");
		tokens.push_back("OUT:0");
		m_logger->log(tokens);
		return 0; // Bad temp?
    }		

	tokens.push_back("OUT:TRUE");
	m_logger->log(tokens);
    return true;
}



/******************************************************************************\
*
*	FUNCTION:	kph_DevReady
*
*	PURPOSE:	wait for device to be ready for testing
*	
*	INPUTS:		numDuts:
*               activeDuts;
*
*	RETURNS:	Device status code
*
*	REMARKS:
*
*	EXAMPLE:	
*
\******************************************************************************/


kph_DevEvent kph_DevReady (int numDuts, int *activeDuts)
{
	Tokens tokens;
	static char buf[1024];
    int g_rspByte = 0x0;
 
	// wait for a response byte of 0x43 to indicate die is in position

	if ((g_rspByte = ph_serial_poll()) < 0) {
		tokens.push_back("Serial poll failed");
		tokens.push_back("OUT:DEV_COMM_ERROR");
		m_logger->log(tokens);
		return DEV_COMM_ERROR; // gpib error
	}

	g_rspByte = (g_rspByte & SRQ_MASK);
	switch (g_rspByte) {
	case 0x47:
	case 0x48:
	case 0x49:
		// get operation conditions here.
		//	b
		//	Name of condition (14 char)
		//	operation socket info DUT 1 to 4 (4x)
		//	operation socket info DUT 5 to 8 (4x)
		//	operation socket info DUT 9 to 12 (4x)
		//				. . .
		//	operation socket info DUT 57 to 60 (4x)
		//	operation socket info DUT 61 to 64 (4x)
		if (phQuery("b", buf, sizeof(buf)) < 0) {
			tokens.push_back("b query failed");
			tokens.push_back("OUT:DEV_COMM_ERROR");
			m_logger->log(tokens);
			return DEV_COMM_ERROR;
		}		

		// get temperature info
		if (phQuery("f", buf, sizeof(buf)) < 0) {
			tokens.push_back("f query failed");
			tokens.push_back("OUT:DEV_COMM_ERROR");
			m_logger->log(tokens);
			return DEV_COMM_ERROR;
		}		
		break;
	case 0x4B:
		// Get Lot Information
		//	L
		//	Product Name (32digit)
		//	Lot No. (32 digit)
		//	Lot Start (6 digit)
		//	Lot Start/End (1 digit)
		if (phQuery("L", buf, sizeof(buf)) < 0) {
			tokens.push_back("L query failed");
			tokens.push_back("OUT:DEV_COMM_ERROR");
			m_logger->log(tokens);
			return DEV_COMM_ERROR;
		}
		tokens.push_back("OUT:DEV_START_OF_LOT");
		m_logger->log(tokens);
        return DEV_START_OF_LOT;
		break;
	case 0x4C:	
		// Get Lot Information
		//	L
		//	Product Name (32digit)
		//	Lot No. (32 digit)
		//	Lot Start (6 digit)
		//	Lot Start/End (1 digit)
		if (phQuery("L", buf, sizeof(buf)) < 0) {
			tokens.push_back("L query failed");
			tokens.push_back("OUT:DEV_COMM_ERROR");
			m_logger->log(tokens);
			return DEV_COMM_ERROR;
		}
		tokens.push_back("OUT:DEV_END_OF_LOT");
		m_logger->log(tokens);
        return DEV_END_OF_LOT;
		break;
	default:
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
        return DEV_NOT_READY;
	}

//
// If we get this far, then should be ready to test.
//
// Check if devices in socket.
//
    if (phQuery("O", buf, sizeof(buf)) < 0) {
		tokens.push_back("O query failed");
		tokens.push_back("OUT:DEV_COMM_ERROR");
		m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }

    if (buf[0] != 'O') {
		tokens.push_back(std::string("invalid response:") + buf + " to O query");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
        return DEV_NOT_READY;
    } else if (strlen(buf) != ONSITE_STR_LEN) {
		tokens.push_back(std::string("invalid response:") + buf + " to O query");
		tokens.push_back("OUT:DEV_NOT_READY");
		m_logger->log(tokens);
        return DEV_NOT_READY;
	}

//
// Get the sites to test.
//
 
	// Response: "OXXXXXXXXXXXXXXXX"
	// Each hex char 'X' is 4 sites 
	//		X = 0x4x (0100xxxx)
	//		1 = ON, 0 = OFF
	//		MSB = Max site, LSB = site 0
	unsigned char onsite;

	// Set up variables
	std::vector<uint32_t> l_allSites;
	int i;	// index into onsite string.
	int j;	// index for DUT ON bit.
	int k = 0;	// Current DUT index.
	for (i=1; i <= ONSITE_STR_LEN; i++)
	{
		onsite = buf[i];
		for (j = 0; j < 4; j++, k++)
			if (onsite & (0x01<<j)) {
			// for each bit set in onsite, set activeDuts[current dut].
				activeDuts[k] = 1;
                                l_allSites.push_back(k);
			}
	}
        getBarcodeHelper().process2DID(l_allSites);
	tokens.push_back("OUT:DEV_READY");
	m_logger->log(tokens);
	return DEV_READY;   // indicate device not yet ready to test
} // end DLDevReady

/******************************************************************************\
*
*	FUNCTION:	kph_SendBinInfo
*
*	PURPOSE:	Bin device:  C0102030405060708091011...6061626364CR LF
* 							  ^         ^         ^          ^
*                             Cat DUT1  Cat DUT6  Cat DUT11  Cat DUT63
*
*				Notes:
*					1. one cat byte per dut (site).
*					2. each byte defined as 0x4c
*						where 'c' = category number (1 to 15)
*	
*	INPUTS:		pResult
*             result struct passed from target
*
*	RETURNS:	K_OKAY or knet error
*
*	REMARKS:	This func is only called after all active sites have returned test results.
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{  
	Tokens tokens;
    static char binOut[2048];
    int k;

    sprintf(binOut, "C");
	for (k = 0; k < MAX_HITACHI_SITES; k++)
	{
		// Determine which sites are active.
		if (activeDuts[k] == 1) {
			// Check for valid category number
			if ((hardBin[k] > 0) && (hardBin[k] <= MAX_HITACHI_CATEGORIES)) {
				binOut[k+1] = (char)(0x40 + hardBin[k]);
			} else
				binOut[k+1] = (char)(0x40);
				// invalid category number.
			//	return K_DEV_COMM_ERR;
		} else {
			// NOTE: ES300 doc does not specify what to send for duts not online.
			//		Sending 0x40 (cat. 0)
			binOut[k+1] = (char)(0x40);
		}
	}
/// ***** DEBUG ****
//	binOut[32] = (char)(0x41);

	binOut[MAX_HITACHI_SITES + 1] = 0;

	// Send the Category Data command.
	//	If command is invalid, handler will return SRQ(0x5F), otherwise nothing.
	if (phWrite(binOut) < 0) {
		tokens.push_back(std::string("writing binout string:") + binOut);
		tokens.push_back("OUT:K_DEV_COMM_ERR");
		m_logger->log(tokens);
		return K_DEV_COMM_ERR;
	}
	if (phWrite("Q") < 0) {
		tokens.push_back("write of Q failed");
		tokens.push_back("OUT:K_DEV_COMM_ERR");
		m_logger->log(tokens);
		return K_DEV_COMM_ERR;
	}
	tokens.push_back("OUT:K_OKAY");
	m_logger->log(tokens);
    return K_OKAY;
} // SendBinInfo


