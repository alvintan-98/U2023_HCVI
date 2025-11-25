/*!
 * \addtogroup delta_castleDriver delta_castle
 * \ingroup curiEquipModules
 *
 * \section curidelta_castleDriver delta_castle Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The delta_castle module does not react to any CURI settings, except \ref curiAllEquipSettings
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Delta Castle" Library="delta_castle">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10" Termination="\n"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2000-2006, Credence Systems Corporation
// 
//  delta_castle.cpp :
//  Supports Kalos & CURI Device Interface Library
//
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else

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

#define BUF_SIZE    32768

class theHandler : public kph_helper {
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false),
    m_logger(createLogger(ctrl)) {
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
	theHandler *handler = new theHandler(ctrl, "Delta Castle", "5.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


#endif

#if (!defined(SRQ_VALID))
#define SRQ_VALID   0x40
#endif
#define SRQ_SITE1   0x01
#define SRQ_SITE2   0x02
#define SRQ_SITE3   0x04
#define SRQ_SITE4   0x08
#define SRQ_SITE_MASK  0x0F



                                                                                                        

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
#ifndef KALOS_KPH_MODE
	ctrl().communicationsSetting("Poll On Query", "FALSE");
#endif

	char buffer[256];
	if (phQuery("NUMTESTSITES?", buffer, 256) < 0) {
        tokens.push_back("NUMTESTSITES query failed");
        m_logger->log(tokens);    
        return false;
    }

	int nSites = 1;
	if (sscanf(buffer, "%d", &nSites) != 1) nSites = 1;

	ph_set_numSites(nSites);

    char tempNumberSites[25] = {0};
    sprintf(tempNumberSites, "%d", nSites);
    tokens.push_back(std::string("Number of Sites:") + tempNumberSites);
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

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }
    //clearGPIB_buffer(); // Clear anything that comes after.

	// phWrite("start_test");
	// phWrite("sts!"); // Tell the handler to start.      //mod

	ph_set_subStrateType(SUBSTRATETYPE_TRAY);

	// set the Robot ID if available.
	std::string l_reply("");
	std::string l_cmd("");
	if (ctrl().getS("RobotIDCommand", l_cmd)) {
	    ctrl().curiQuery(l_cmd, l_reply);
	    ctrl().setS("RobotID", l_reply);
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
    char buf[512];
    unsigned int tsites = 0;
    static int i, mask;
    char buf1[512];
    unsigned int tsites1 = 0;

	buf[0] = '\0';
    buf1[0] = '\0';

    if (phQuery("sqb?", buf1, 512) < 0) {
        tokens.push_back("sqb? query failed");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);    
        return DEV_NOT_READY;
    }

    if (1 != sscanf(buf1, "%d", &tsites1)) {
        tokens.push_back("Invalid response to sqb? query");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY;
    }

    // if (tsites1 != 129) return DEV_NOT_READY;

    if (!(tsites1 & 0x80)) {
        tokens.push_back("Ready-bit not set");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY; // Ready bit
    }
    if ((tsites1 & 0x10)) {
        tokens.push_back("Jam");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY; // Jam
    }
    if ((tsites1 & 0x20)) { // GPIB Error
        tokens.push_back("GPIB Error");
        tokens.push_back("OUT:DEV_NOT_READY");
        clearGPIB_buffer();
        phWrite("ERRORCLEAR");
        clearGPIB_buffer();
        m_logger->log(tokens);
        return DEV_NOT_READY; 
    }
 
    if (129 != tsites1) {
        tokens.push_back("No device ready");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY; // No devices ready
    }
    //ph_directRSP(); // Clear a serial poll if it is there.
    buf[0] = '\0';
    if (phQuery("tpr?", buf, 512) < 0)    
    {
        tokens.push_back("Serial-poll failed");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY;
    }


    if (1 != sscanf(buf, "%d", &tsites)) {
        tokens.push_back("Invalid site format");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);    
        return DEV_NOT_READY;
    }
    if ((128 == tsites) || (129 == tsites)) {
	// See if there is more data on the bus...
        buf[0] = '\0';
	phRead(buf, 512);
        if (strlen(buf) > 0) {
           if (1 == sscanf(buf, "%d", &tsites1)) tsites = tsites1;
        }
    }

    if (tsites == 0) {
        tokens.push_back("No sites ready");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);
        return DEV_NOT_READY;
    }
    std::vector<uint32_t> l_allSites;
    for (i = 0, mask = 0x01; i < numDuts; i++, mask <<= 1) {
        if (tsites & mask) {
            activeDuts[i] = 1;
            l_allSites.push_back(i);
        }
    }
    getBarcodeHelper().process2DID(l_allSites);
    tokens.push_back("OUT:DEV_READY");
    m_logger->log(tokens);
    return DEV_READY;
} // end kph_DevReady


/******************************************************************************\
*
*	FUNCTION:	DLSendBinInfo
*
*	PURPOSE:	Bin device:
*	
*	INPUTS:		nDuts:
*               activeDuts:
*               isPass:
*               hardBin:
*               softBin:
*
*	RETURNS:	K_OKAY or knet error
*
*	REMARKS:	
*
*	EXAMPLE:	
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
    Tokens tokens;

	// std::string binOut("testresults ");
	std::string binOut("trs ");
	char binStr[128];
    int i;

	for (i = 0; i < nDuts; i++) {
		if (i > 0) {
			binOut += std::string(",");
		}
        if (activeDuts[i] > 0) {
			if ((hardBin[i] < 1) || hardBin[i] > 99) {
				binOut += std::string("7"); // Send to retest bin
			}
			else {
				sprintf(binStr, "%d", hardBin[i]);
				binOut += std::string(binStr);
			}
        }
    }

    if (phWrite((char *)binOut.c_str()) < 0) {
        tokens.push_back("BinOut write failed");
        tokens.push_back("OUT:DEV_COMM_ERROR");
        m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }

    tokens.push_back("OUT:K_OKAY");
    m_logger->log(tokens);
    return K_OKAY;

} // kph_SendBinInfo
