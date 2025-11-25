/*!
 * \addtogroup aetriumDriver aetrium
 * \ingroup curiEquipModules
 *
 * \section curiaetriumDriver aetrium Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The aetrium module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Aetrium TR Series" Library="aetrium">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
    </Equipment>
    
    <Equipment EquipmentName="AETRIUM TR1400T GPIB" Library="aetrium">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
    </Equipment>
    
    <Equipment EquipmentName="AETRIUM TR5800 GPIB" Library="aetrium">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2005, Credence Systems Corporation, International Applications
// 
//  AETRIUM aetrium.cpp :
//  Supports Kalos Device Interface Library
//
// AETRIUM.cpp : Defines the initialization routines for the DLL.
//


#ifdef KALOS_KPH_MODE

#define _ENABLE_DIRECT_GPIB_SUPPORT_
#include <kph.h>

#else

#include <kph2curi_helper.h>
#include "curi_logging.h"
#include <cmos_curi_barcode.h>

#define kph_initialize  theHandler::kph_init
#define kph_start       theHandler::kph_go
#define kph_DevReady    theHandler::kph_isReady
#define kph_SendBinInfo theHandler::kph_binOut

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

class theHandler : public kph_helper {
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false) , m_logger(createLogger(ctrl)){
}

	~theHandler() {
		if (m_logger != NULL) delete m_logger;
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
	theHandler *handler = new theHandler(ctrl, "Aetrium", "4.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif // (!defined(CMOS_PHIF_EXPORTS))

#define SRQ_READY			0x41
#define SRQ_OUTPUT_FULL     0x42
#define SRQ_INPUT_EMPTY     0x44
#define SRQ_NOT_BUSY		0x45
#define SRQ_BUSY			0x51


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
//ph_GIPB_dev()
	Tokens tokens;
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
#ifdef KALOS_KPH_MODE
        ph_gpibConfig(IbcUnAddr, 1);
#endif
		// gpibfunc.lib gpib-32_k2.obj 
		//,..\..\controller\kph\kalos_support\lib,..\..\..\bldtools\national_instruments\gpib\2.2.3\win32\microsoft_c
//		ibeos(ph_GPIB_dev(), 0x1c0A);

    // As the tester is the master, and the Handler is the slave, the tester
    // must initiate the communications.

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    // Clear the GPIB buffer.

    clearGPIB_buffer();

    // Send the start Command.

    // char reply[32];
    // reply[0] = '\0'; // Just to be sure.
    
    ph_set_subStrateType(SUBSTRATETYPE_TRAY);

    ph_set_numSites(1);

//    if (phQuery("CD", reply, 256) < 0) return 1;

//    if (_STRNICMP_("AETRIUM TR-3000", reply) == 0) ph_set_numSites(2);
#if 0
	Sleep(1000);

    if (phQuery("CD", reply, 256) < 0) return 1;

	Sleep(1000);

    if (phQuery("CD", reply, 256) < 0) return 1;
#endif

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

	tokens.push_back("OUT:1");
	m_logger->log(tokens);

    return 1;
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
    int spoll = 0x0;
	DEV_EVENT ret = DEV_NOT_READY;
    
#if 0
    char reply[32];
    reply[0] = '\0'; // Just to be sure.

	if (phWrite("SRQ") < 0) return DEV_COMM_ERROR;

	char rsp;
	bool keepGoing = true;
	while (keepGoing) {
		rsp = ph_directRSP();
		if ((rsp & SRQ_READY) != SRQ_READY) keepGoing = false;
	}

    if ((spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;

	if (phRead(reply, 256) < 0) return DEV_COMM_ERROR;
//	spoll 

#else
    if ((spoll = ph_serial_poll()) < 0) {
		tokens.push_back("Serial poll failed");
		tokens.push_back("OUT:DEV_COMM_ERROR");
		m_logger->log(tokens);
		return DEV_COMM_ERROR;
	}
#endif
//    if ((spoll & SRQ_READY) == SRQ_READY) { // Valid serial poll, query for sites.
    if ((spoll & SRQ_VALID) == SRQ_VALID) { // Valid serial poll, query for sites.
        
#if 0
        if (phQuery("CE", reply, 256) < 0) 
			return DEV_COMM_ERROR;

        ret = DEV_READY;
 		// response syntax: n[,n] where n = 0,1 or 2
		for (int ndx = 0; ndx < (int) strlen(reply); ndx++){
			switch (reply[ndx]) {
			case '0': // Not Ready
		        ret = DEV_NOT_READY;
				break;
			case '1': // site 1 ready
				activeDuts[0] = 1;
				break;
			case '2': // site 2 ready
				activeDuts[1] = 1;
				break;
			default:
				break;
			}
		}
#else
    	ret = DEV_READY;
	    activeDuts[0] = 1;
        std::vector<uint32_t> l_allSites;
        l_allSites.push_back(0);
        getBarcodeHelper().process2DID(l_allSites); 
#endif
    }
	tokens.push_back("OUT:DEV_READY");
	m_logger->log(tokens);
	return ret;
} // end DLDevReady


/******************************************************************************\
*
*	FUNCTION:	kph_SendBinInfo
*
*	PURPOSE:	
*	
*	INPUTS:		
*
*	RETURNS:	
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/

kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	Tokens tokens;
    static char binBuffer[256];

    binBuffer[0] = '\0'; // Just to be sure.
    //
    // Send the Hard bins.
    //

    char buf[32];

	// bin site 1
	strcat(binBuffer, "BA");
    if ((activeDuts[0]) && (hardBin[0] > -1)) {
		sprintf(binBuffer, "BA1,0,%d ", hardBin[0]);
	}

	// bin site 2 (TR3000 only)
	if (nDuts > 1) // TR3000 has 2 sites
		if ((activeDuts[1]) && (hardBin[1] > -1)) {
			if (activeDuts[0]) // if site 1 is active, need to add ';'
				strcat(binBuffer, ";");
			sprintf(buf, "2,0,%d", hardBin[1]);
			strcat(binBuffer, buf);
	}

    // Strip the last space from the string as it is not sure how the handler will
    // react to this space.

    int len = strlen(binBuffer);
    char *p = &(binBuffer[len]);
    p--;

    if (*p == ' ') *p = '\0';

    phWrite(binBuffer);
	tokens.push_back("OUT:K_OKAY");
	m_logger->log(tokens);
   	return K_OKAY;
} // SendBinInfo

