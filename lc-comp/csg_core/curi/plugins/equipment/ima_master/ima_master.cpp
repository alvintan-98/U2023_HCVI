 /*!
 * \addtogroup ima_masterDriver ima_master
 * \ingroup curiEquipModules
 * The ima_master equipment module is used with Diamond IMA test systems,
 * in the Diamond ITE environment only. There are no user controls with
 * this library.
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>
#include <string.h>
#include <stdio.h>
#include <algorithm>


//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_showDebugInfo;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    bool recieveTestSites (std::string& cmd);
    bool handleTestSites (const std::string& cmd);
    bool handleTestSites (i2iMap &activeDuts, InterfaceControlEvent& evt, const std::string& response);
    bool handleOffsets (InterfaceControlEvent& evt, const std::string& response);
    bool handleNoMap (InterfaceControlEvent& evt, const std::string& response);
    bool handleStartOfWafer (InterfaceControlEvent& evt, const std::string& response);
    bool handleStartOfSubLot (InterfaceControlEvent& evt, const std::string& response);
    bool handleEndOfWafer (InterfaceControlEvent& evt, const std::string& response);
    bool handleEndOfLot (InterfaceControlEvent& evt, const std::string& response);
    bool handleEndOfSubLot (InterfaceControlEvent& evt, const std::string& response);
};

struct siteData {
    int siteNum;
    int retestFlag;
    int devNum;
};  

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "IMA Master", "1.0");
    return handler;
}


//////////////////////////////////////////////////////////////////////////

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

    m_showDebugInfo = false;
#ifdef DEBUG_LOG
    m_showDebugInfo = true;
#endif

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
    CURI_LONG l_nSites = 1;

    // If we did not get it from a compile flag, so use the configuration file
    if (!m_showDebugInfo) ctrl().getB("ShowDebugInfo", m_showDebugInfo);
    if (!m_showDebugInfo) m_showDebugInfo = getenv("IMA_CURI_DEBUG_LOG") ? true : false;

    // Get the number of sites from the configuration file as there
    // is no way to read it back from the handler.
    if (!ctrl().getL("Sites Supported", l_nSites)) l_nSites = 4;

    ctrl().sitesSupported(l_nSites);
    if (m_showDebugInfo) std::cout << "Sites Supported: " << l_nSites << std::endl;

    std::string result;
    if( !ctrl().getS("Diamond Production Hooks:Library:Loaded", result ) || result == "false" )
    {
        std::cerr << "Failed to load Diamond Production Hooks " << std::endl;
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// User Start Function
//
//

bool theHandler::StartAutoTest(void)
{
    static bool firstPass = true;
    static int atcount = 0;
    atcount++;
    // As this is a start, lets clear the communications first and only 1 time.
    if (firstPass)
    {
        if (!ctrl().clearAllComms()) return false;
        firstPass = false;
    }

    if (m_showDebugInfo) std::cout << "In StartAutoTest handshake" << atcount << std::endl;


    static bool sendHandshake = true;
    std::string response("");
    //if (!ctrl().curiQuery("IMA", response)) return false;  // sync with IMA Server
    if( sendHandshake )
    {
        if (m_showDebugInfo) std::cout << "Try to send handshake... " << std::endl;

        if(!ctrl().curiWrite ("IMA")) return false;
        sendHandshake = false;
        if (m_showDebugInfo) std::cout << "Handshake is sent... " << std::endl;
    }

    if (m_showDebugInfo) std::cout << "Try to get handshake responce... " << response << std::endl;    
    if (!ctrl().curiRead(response)) return false;
    if (m_showDebugInfo) std::cout << "Handshake responce... " << response << std::endl;

    if (_STRNICMP_("IMA Link", response.c_str()) != 0)
    {
        return false;
    }
    else
    {
        if(!ctrl().curiWrite ("CMD OK")) return false;
        sendHandshake = true;
        if (m_showDebugInfo) std::cout << "Handshake is finished... " << std::endl;
    }

    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// Ready To Test? function.
//
//
bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string response("");
    char * reply = "CMD OK";
    bool l_haveSite = false;

    // std::cout << "Trying to read..." << std::endl;
    if (!ctrl().curiRead(response)) {
	// std::cout << "Read failed..." << std::endl;
       return false;
    }
    //    std::cout << "Read: " << reply << std::endl;
    if (m_showDebugInfo) std::cout << "GetSitesReady From Server: " << response << std::endl;

    if (_STRNICMP_("TEST SITES", response.c_str()) == 0) {  // TEST SITES command
    recieveTestSites( response );
	// send response that we got the right command
	ctrl().curiWrite (reply);
	l_haveSite = handleTestSites (activeDuts, evt, response);
    }
    else if (_STRNICMP_("OFFSETS", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleOffsets (evt, response);
    }
    else if (_STRNICMP_("NO MAP", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleNoMap (evt, response);
    }
    else if (_STRNICMP_("SOW", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleStartOfWafer (evt, response);
    }
    else if (_STRNICMP_("SOSL", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleStartOfSubLot (evt, response);
    }
    else if (_STRNICMP_("EOW", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleEndOfWafer (evt, response);
    }
    else if (_STRNICMP_("EOL", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleEndOfLot (evt, response);
    }
    else if (_STRNICMP_("EOSL", response.c_str()) == 0) {
	ctrl().curiWrite (reply);
        //logic for probe
	handleEndOfSubLot (evt, response);
    }
    else {
	l_haveSite = false;
    }

    return l_haveSite;
}


//////////////////////////////////////////////////////////////////////////
//
// User Send Bin Info function
//

bool theHandler::BinOut(const binInfoArray& binMap)
{
    char binOut[256];

    binInfoArray::const_iterator binIter;

    // bin string looks like the following:
    // "BIN [siteNum,result,softBin,hardBin,softName,HardName,retestFlag]"
    // Send 1 bin command at a time each beginning with BIN.
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
	int siteRetest = (binIter->second.retest == false) ? 0 : 1;
	
	sprintf (binOut, "BIN [%ld,%d,%ld,%ld,%s,%s,%d]", 
		 binIter->second.siteNumber, binIter->second.status, binIter->second.softBin, binIter->second.hardBin,
		 binIter->second.softBinID.c_str(),binIter->second.hardBinID.c_str(),siteRetest);
	if (m_showDebugInfo) std::cout << "BinOut : " << binOut << std::endl;

	if (!ctrl().curiWrite(binOut)) return false; // Stop on comms error.
    }
    

    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// Recieve remaining command string if it is not complete
//

bool theHandler::recieveTestSites (std::string& response)
{
    int numSites = 0;
    sscanf( response.c_str(), "TEST SITES %d", &numSites );   
    if (numSites <= 0) return false; 
    
    int numSiteData = std::count( response.begin(), response.end(), ']');
    
    std::string response_got;    
    while( numSiteData < numSites )
    {
        if( !ctrl().curiRead( response_got ) )
            continue;
            
        if (m_showDebugInfo) std::cout << "Remaining TEST SITES: " << response_got << std::endl;
        
        response += response_got;
        
        numSiteData = std::count( response.begin(), response.end(), ']');
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleTestSites (i2iMap &activeDuts, InterfaceControlEvent & evt, const std::string& response)
{
    // parse the reply and fill in the data.
    // "TEST SITES numSites [X<x>,Y<y>,Z<z>],[siteNum,retestFlag,devNum],[],[]"
    bool l_haveSite = false;   
    int numSites = 0;
    int32_t xcoord = 0;
    int32_t ycoord = 0;
    int32_t zcoord = 0;
    bool have_coords = false;


    const char * command = response.c_str();
    const char * comp_str = "[";
    sscanf (command, "TEST SITES %d", &numSites);

    if (numSites <= 0) return l_haveSite;
    
    const char  * new_cmd = strstr(command, comp_str);
    if (m_showDebugInfo) std::cout << "handleTestSites new_cmd: " << new_cmd << std::endl;

    if (_STRNICMP_("[X", new_cmd) == 0) {
	if (new_cmd != NULL) {
	    have_coords = true;
	    sscanf (new_cmd, "[X%ld,Y%ld,Z%ld]", &xcoord, &ycoord, &zcoord);
	    // get past the"[" for the above;
	    new_cmd++;
	    new_cmd = strstr(new_cmd, comp_str);
	    if (m_showDebugInfo) std::cout << "XYZ: " << xcoord << " " << ycoord << " " << zcoord << std::endl;

	}
    }
    

    struct siteData *siteArray = new siteData[numSites];

    // get each site data;
    for (int site=0; site<numSites; site++) {
	if (new_cmd != NULL) {
	    sscanf (new_cmd, "[%d,%d,%d]", &siteArray[site].siteNum, &siteArray[site].retestFlag, &siteArray[site].devNum);
	    // get the next site string to parse if present
 	    ctrl().setDeviceNumber(siteArray[site].siteNum, siteArray[site].devNum);
	    new_cmd++;
	    new_cmd = strstr (new_cmd, comp_str);
	}
	
    }
    
    // send coords to CURI
    if (have_coords == true) {
	have_coords = false;
	if (m_showDebugInfo) std::cout << "Display mapped Coords " << std::endl;

	ctrl().mapSiteCoOrds (xcoord, ycoord, zcoord);
	int idx = 0;
	CURI_LONG xx, yy, zz;
	for (idx = 0; idx < ctrl().sitesSupported(); idx++) {
	    if (ctrl().getMapSiteCoOrds(idx, xx, yy, zz)) {
		if (m_showDebugInfo) {
		    std::cout << "Local Site: " << idx;
		    std::cout << ",X " << xx;
		    std::cout << ",Y " << yy;
		    std::cout << ",Z " << zz;
		    std::cout << std::endl;
		}

	    }
	}
    }
    
    // tanspose site data to CURI 
    int32_t idx, siteIdx;
    for (idx = 0; idx < ctrl().sitesSupported(); idx++) {
	for (siteIdx = 0; siteIdx < numSites; siteIdx++) {
	    if (idx == siteArray[siteIdx].siteNum) {
		l_haveSite = true;
		activeDuts[idx] = 1;
		break;
	    }
	}
    }
    
    if (siteArray != NULL) {
	delete []siteArray;
	siteArray = NULL;
    }
 
    if (l_haveSite) evt = START_DEVICE;
    return l_haveSite;

}

//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleOffsets (InterfaceControlEvent & evt, const std::string& response)
{
    // parse the reply and fill in the data.
    // "OFFSETS numSites [X<x>,Y<y>,Z<z>][X,x>,Y<y>,Z<z>][]"
    // if XYZ is given then per site xyz is not given.
    int numSites = 0;
    int32_t Xoff = 0;
    int32_t Yoff = 0;
    int32_t Zoff = 0;
    int32_t site = 0;

    const char * command = response.c_str();
    const char * comp_str = "[";
    sscanf (command, "OFFSETS %d", &numSites);
    
    if (numSites <= 0) return false;

    ctrl().isMapping (true);  // set this equipment to mapping.
    const char  * new_cmd = strstr(command, comp_str); 
    if (m_showDebugInfo) std::cout << "handleOffsets new_cmd: " << new_cmd << std::endl;

    for (int idx=0; idx<numSites; idx++) {
	if (new_cmd != NULL) {
	    sscanf (new_cmd, "[%ld,X%ld,Y%ld,Z%ld]", &site, &Xoff, &Yoff, &Zoff);
	    new_cmd++;
	    new_cmd = strstr (new_cmd, comp_str);
	    if (m_showDebugInfo) std::cout << "OFFSET site=" << site << " x:" << Xoff << " y:" << Yoff << " z:" << Zoff << std::endl;

	    ctrl().siteOffset (site, Xoff, Yoff, Zoff);
	}
    }
    evt = START_LOT;
    return true;


}


//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleNoMap (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleNoMap" << response << std::endl;

    ctrl().isMapping (false);
    evt = START_LOT;
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//

bool theHandler::handleStartOfWafer (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleStartOfWafer" << response << std::endl;

    evt = START_MAP;
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleStartOfSubLot (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleStartOfSubLot" << response << std::endl;

    evt = START_SUB_LOT;
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleEndOfWafer (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleEndOfWafer" << response << std::endl;

    evt = END_MAP;
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleEndOfLot (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleEndOfLot" << response << std::endl;

    evt = END_LOT;
    return true;
}


//////////////////////////////////////////////////////////////////////////
//
// 
//

bool theHandler::handleEndOfSubLot (InterfaceControlEvent & evt, const std::string& response)
{
    if (m_showDebugInfo) std::cout << "handleEndOfSubLot" << response << std::endl;

    evt = END_SUB_LOT;
    return true;
}
