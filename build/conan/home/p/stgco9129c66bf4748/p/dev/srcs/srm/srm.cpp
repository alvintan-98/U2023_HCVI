/*!
 * \addtogroup srmDriver srm
 * \ingroup curiEquipModules
 *
 * \section curisrmDriver srm Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">sqb_protocol Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Default sites supported.</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Handler ID</td><td>string</td><td>Handler ID</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="SRM" Library="srm">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
    </Equipment>
    
    <Equipment EquipmentName="SRM S248 GPIB" Library="srm">
		<!--EIM: serial_poll + "bSORTA..." 
			curi-srm:serial_poll + "bSORTA..." 
			comments: probably curi-srq_SORT may works also " -->	
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="1"/>
        </CommunicationsList>
    </Equipment>
 * \endcode
 *
 */

// platform must be first curi include for VS compilation
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

//////////////////////////////////////////////////////////////////////////

#include <cmos_PrecisionTimer.h>
#include "curi_logging.h"
#include <cmos_curi_barcode.h>

using namespace curi;

#include <stdarg.h>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/stat.h>

#ifndef CURI_PLATFORM_USE_WINDOWS_H
#include <unistd.h>
#endif

using namespace std;

//////////////////////////////////////////////////////////////////////////

#define SRQ_VALID  0x40
#define SRQ_SITE_MASK 0x0F
#define SRQ_VALID_START  0x41 //FULLSITES?


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
	bool m_usePollForSitesReady;
	Logger *m_logger;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    ~theHandler() {
		if (m_logger != NULL)
			delete m_logger;
    }

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "SRM Handler", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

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
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl, 0, createLogger(cCtrl)),
    m_usePollForSitesReady(false),
    m_logger(createLogger(cCtrl))
{
    driverID(name);
    driverRevision(rev);
}

//////////////////////////////////////////////////////////////////////////
//
// User Initialization function.
//
// Here we query the configuation file to see how many sites the equipment
// supports. If the configuration file does not set teh "Sites Supported"
// setting, the default to single site mode.
//

bool theHandler::InitEquipment(void)
{
    Tokens tokens;
    CURI_LONG l_nSites = 1;

    setErrorBins(9999,8);//swBin hwBin

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 4;
    ctrl().sitesSupported(l_nSites);

	// We can use two methods for querying for sites ready, the first is using
	// the serial poll (only if sites supported is 4 or lower), the second is to
	// use the FULLSITES? command.

	m_usePollForSitesReady = false;
	if (l_nSites < 5) {
		m_usePollForSitesReady = true; // Default other way.
		ctrl().getB("Serial Poll Sets Sites Ready", m_usePollForSitesReady);
	}

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
//

bool theHandler::StartAutoTest(void)
{
    Tokens tokens;
    CURI_LONG l_nSites = 1;

    static bool l_UseRemoteSet = false;
    if(ctrl().getB("Use Remote Start", l_UseRemoteSet)){
        if(l_UseRemoteSet){
            std::string errStr("Use Remote Start is not supported by this driver.\n");
            errStr += "Disable the setting by making it a comment or set it to false.";
            ctrl().sendCuriMessage("ERROR",errStr);
       }
    }

    ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);

    if( ctrl().getL("num_loaded_sites" , l_nSites )){//from fa_module
        ctrl().sitesSupported(l_nSites);
    }

    if (!ctrl().clearAllComms()){
        tokens.push_back("OUT:FALSE");
        m_logger->log(tokens);
        return false;
    }

	bool l_as = false;
    bool ok = ctrl().getB("AutoStart", l_as);
	if (ok && l_as){
        ok = ctrl().curiWrite("STA!");
    }

	std::string l_reply("");
	if (ok) ok = ctrl().curiQuery("*IDN?", l_reply);
	
	if (ok) ctrl().setS("Handler ID", l_reply); // No check on ok for this one.
	
    // set the Robot ID if available.
    l_reply = "";
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
        tokens.push_back("OUT:" + l_reply + ":" + l_cmd);
        m_logger->log(tokens);
    }

        tokens.push_back("OUT:" + (ok)?"TRUE":"FALSE");
        m_logger->log(tokens);
	return ok;
}

//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	Tokens tokens;
	CURI_LONG l_spoll = 0;
    bool l_haveSite = false;

	if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
	    return false;
	}

	if ((l_spoll & SRQ_VALID) != SRQ_VALID){
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
        std::vector<uint32_t> l_allSites;

	if ( (ctrl().sitesSupported() < 5) && m_usePollForSitesReady ) {
    	uint32_t  l_sitesReady = 0;
    	l_sitesReady = l_spoll & SRQ_SITE_MASK;
    	if (!l_sitesReady) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
	}
    	int32_t idx;
    	uint32_t mask;
    	for (idx = 0, mask = 0x01; idx < ctrl().sitesSupported(); idx++, mask <<= 1) {
    		if (l_spoll & mask) {
    			l_haveSite = true;
    			activeDuts[idx] = 1;
                        l_allSites.push_back(idx);
    		}
    	}
	} else {    //(ctrl().sitesSupported() > 4)
    	if ((l_spoll & SRQ_VALID_START) != SRQ_VALID_START) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
    	string reply("");
        if (!ctrl().curiQuery("FULLSITES?", reply)) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
    	if (_STRNICMP_("FULLSITES ", reply.c_str()) != 0) {
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }
	    int idx = 0;
	    int nSites = ctrl().sitesSupported();
	    unsigned int mask       = 0x01;
	    unsigned int nSiteMask  = 0x00;
        stringstream ss;
        ss << hex << reply.substr(strlen("FULLSITES "));
        ss >> nSiteMask;
		for (idx = 0, mask = 0x01; idx < nSites; idx++, mask <<= 1) {
			if (nSiteMask & mask) {
				activeDuts[idx] = 1;
				l_haveSite = true;
                                l_allSites.push_back(idx);
			}
		}
    }

    if (l_haveSite){
        evt = START_DEVICE;
        getBarcodeHelper().process2DID(l_allSites);
    }

        tokens.push_back("OUT:" + (l_haveSite)?"TRUE":"FALSE");
        m_logger->log(tokens);
	return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    Tokens tokens;
    std::string binOut("");

    binInfoArray::const_iterator binIter;

	if ( (ctrl().sitesSupported() < 5) && m_usePollForSitesReady ) {

        for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
            binOut = "bSORT";
            binOut += ('A' + (char) binIter->second.siteNumber); // Sites are 0 based.
            binOut += ('0' + (char) binIter->second.hardBin);
            binOut += ".";
            if (!ctrl().curiWrite(binOut)) { // Stop on comms error.
                tokens.push_back("OUT:FALSE");
                m_logger->log(tokens);
                return false;
            }
        }

	} else {    //(ctrl().sitesSupported() > 4)

        int32_t    lBinHW;
        int32_t    lSite;
        binOut = "BINON:88888888";
        for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
            lSite   = binIter->second.siteNumber +1;
            lBinHW  = binIter->second.hardBin;
            if (lBinHW == 0 || lBinHW > 8) lBinHW = 8;
            binOut[binOut.size()-lSite] = ('0' + (char)lBinHW );
        }
        if (!ctrl().curiWrite(binOut)) { // Stop on comms error.
            tokens.push_back("OUT:FALSE");
            m_logger->log(tokens);
            return false;
        }

    }

    tokens.push_back("OUT:TRUE");
    m_logger->log(tokens);
    return true;
}

