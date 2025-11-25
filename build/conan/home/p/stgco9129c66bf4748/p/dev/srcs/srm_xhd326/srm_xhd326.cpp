/*!
 * \addtogroup srm_xhd326Driver srm_xhd326
 * \ingroup curiEquipModules
 *
 * \section curisrm_xhd326Driver srm_xhd326 Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>No
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">srm_xhd326 Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH colspan="2">Description
 * <tr><td>Sites Supported</td><td>long</td><td>4</td><td>Default number of sites supported.</td></tr>
 * <tr><td>Handler Serial Number</td><td>string</td><td>"0"</td><td>Gets the handler serial number</td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Handler Serial Number</td><td>string</td><td>Gets the handler serial number</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 * \code
    <Equipment EquipmentName="SRM XHD 328" Library="srm_xhd326">
        <CommunicationsList>
            <GPIB_IF PrimaryAddress="10"/>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Sites Supported" value="4"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
// Copyright (c) 2011, LTX-Credence Corporation
// 
//  srm_xhd326.cpp :
//  Supports the SRM XHD326 Dual Temp Handler
//
//	Version 1.0
//	Updated by: Andrew Gilligan
//	Last Update: 11/10/2011
//	Update Notes: 
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <cmos_curi_barcode.h>


#define SRQ_VALID  0x40
#define SRQ_SOT    (SRQ_VALID | 0x01)
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
   bool m_dualMode;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, "srm_xhd326", "1.0");
	return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
    m_dualMode = false;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    CURI_LONG l_nSites = 4;
    ctrl().getL("Sites Supported", l_nSites);
    ctrl().sitesSupported(l_nSites);

    return true;
}
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    ctrl().mapSubstrateType(SUBSTRATETYPE_TRAY);

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    return true;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    CURI_LONG l_spoll = 0;

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;
    if ((l_spoll & SRQ_SOT) != SRQ_SOT) return false;

	std::string reply("");
    if (!ctrl().curiQuery("TESTSITES?", reply)) return false;

	if (_STRNICMP_("TESTSITES:", reply.c_str()) != 0) return false;

	size_t searchPos = 0;
	while ((searchPos = reply.find_first_of(",;", searchPos)) != std::string::npos) {
		reply[searchPos] = ' ';
	}

	std::istringstream l_siteData(reply.substr(strlen("TESTSITES:"), std::string::npos));

        m_dualMode = false;
        bool l_am = false, l_hot = false;
	#if (defined(WINDOWS_CURI))
	int l_siteActive, l_device, l_site = 0;
	#else
	int32_t l_siteActive, l_device, l_site = 0;
	#endif
	std::string l_siteStr;
        std::vector<uint32_t> l_allSites;
        while (!l_siteData.eof()) {
		l_siteData >> l_siteStr;
		l_siteData >> l_device;
		l_siteData >> l_siteActive;
		if (l_siteActive) {
			if      (_STRNICMP_("A1", l_siteStr.c_str()) == 0) { l_am = true; l_site = 0; }
			else if (_STRNICMP_("A2", l_siteStr.c_str()) == 0) { l_am = true; l_site = 1; }
			else if (_STRNICMP_("H1", l_siteStr.c_str()) == 0) { l_hot = true; l_site = 2; }
			else if (_STRNICMP_("H2", l_siteStr.c_str()) == 0) { l_hot = true; l_site = 3; }
     		        activeDuts[l_site] = 1;
                        l_allSites.push_back(l_site);
			int32_t tempSite = l_site, tempDevice = l_device;
		        ctrl().setL(tempSite, "Handler Serial Number", tempDevice);
		}
		evt = START_DEVICE;

        }
    if(evt == START_DEVICE) {
        getBarcodeHelper().process2DID(l_allSites);
    }

    m_dualMode = (l_am && l_hot);

    return ((evt == START_DEVICE) ? true : false);
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{

    binInfoArray::const_iterator binIter;

	std::ostringstream l_binData;
	l_binData << "BIN:";


	int32_t l_site = 0;
	bool haveBins = false;
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
		if (l_site < 4) {
		    l_site = binIter->second.siteNumber;
                    if      (0 == l_site) l_binData << "A1,";
                    else if (1 == l_site) l_binData << "A2,";
                    else if (2 == l_site) l_binData << "H1,";
                    else if (3 == l_site) l_binData << "H2,";
		    l_binData << binIter->second.hardBin << ",";
                    std::string l_handSer("0");
                    if (l_site < 2) { if (!ctrl().getS(l_site, "Handler Serial Number", l_handSer)) l_handSer = "0"; }
		    l_binData << l_handSer << ";";
		    haveBins = true;
		}
    }

	return  (haveBins ? ctrl().curiWrite(l_binData.str()) : false);
;
}
