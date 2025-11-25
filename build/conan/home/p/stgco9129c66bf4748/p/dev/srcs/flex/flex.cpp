/*!
 * \addtogroup flexDriver flex
 * \ingroup curiEquipModules
 *
 * \section curiflexDriver flex Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * The flex module does not react to any CURI settings, except \ref curiAllEquipSettings.
 * It does not update any CURI settings.
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Delta Flex" Library="flex">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10" Termination=""/>
        </CommunicationsList>
    </Equipment>
  
    <Equipment EquipmentName="DeltaEdge GPIB" Library="flex">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1" Termination=""/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  FLEX flex.cpp :
//  Supports Kalos Device Interface Library
//
//

#ifdef KALOS_KPH_MODE

#include <kph.h>

#else
// For debug sessions.
// #define __USING_EPEE__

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
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev, false) 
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
	theHandler *handler = new theHandler(ctrl, "Delta Flex", "4.0");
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

#ifdef __USING_EPEE__
#define MAX_FLEX_SITES 1
#else
#define MAX_FLEX_SITES 8
#endif
#define MAX_FLEX_HARD_BINS MAX_HARD_BINS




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

    ph_set_numSites(MAX_FLEX_SITES);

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

    clearGPIB_buffer(); // Clear anything that comes after.

    ph_set_subStrateType(SUBSTRATETYPE_TRAY);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    phWrite("srqmask 15"); // Up to 8 sites to test.
#ifdef __USING_EPEE__
    phWrite("start"); // Tell the handler to start.
#else
    phWrite("sta!"); // Tell the handler to start.
#endif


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

	buf[0] = '\0';
 
#ifdef __USING_EPEE__ // Uses serial poll!!!
    int spoll = ph_serial_poll();
    if (spoll & SRQ_VALID) tsites = spoll & 0x0F; // Spoll method only allows 4 sites
#else
    ph_directRSP(); // Clear a serial poll if it is there.
    if (phQuery("tpr?", buf, 512) < 0) {
        tokens.push_back("tpr? query failed");
        tokens.push_back("OUT:DEV_COMM_ERROR");
        m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }

    sscanf(buf, "%d", &tsites);
#endif

    if (tsites == 0) {
        tokens.push_back("No sites ready");
        tokens.push_back("OUT:DEV_NOT_READY");
        m_logger->log(tokens);   
        return DEV_NOT_READY;
    }
    std::vector<uint32_t> l_allSites;
    for (i = 0, mask = 0x01; i < numDuts; i++, mask <<= 1) {
        if ((i < MAX_FLEX_SITES) && (tsites & mask)) {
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
    static char binOut[2048], binning[32];
    int i, addSpace;

    binOut[0] = '\0'; // Terminate the string for strcat later.

    addSpace = 0;
    for (i = 0; i < nDuts; i++) {
        if (activeDuts[i] > 0) {
            if (addSpace) strcat(binOut, " ");
            else addSpace = 1;
            if ((hardBin[i] < 0) || (hardBin[i] > MAX_FLEX_HARD_BINS)) {
                sprintf(binning, "%c bin retest", ('a'+i));
            }
            else {
                sprintf(binning, "%c bin %d", ('a'+i), hardBin[i]);
            }
            strcat(binOut, binning);
        }
    }

    if (phWrite(binOut) < 0) {
        tokens.push_back("BinOut write failed");
        tokens.push_back("OUT:DEV_COMM_ERROR");
        m_logger->log(tokens);
        return DEV_COMM_ERROR;
    }
    
    tokens.push_back("OUT:K_OKAY");
    m_logger->log(tokens);
    return K_OKAY;
} // kph_SendBinInfo
