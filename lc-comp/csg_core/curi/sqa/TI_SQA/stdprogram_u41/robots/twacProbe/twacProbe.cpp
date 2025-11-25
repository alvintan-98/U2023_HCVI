//
// twacProbe.cpp
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <iostream>
#include <sstream>
#include <math.h>

// Taken from TIHandler.cxx, do not need whole TWAC includes here, so just reproduce
// needed defines.

#define TWAC_ACK                      0x06
#define TWAC_NACK                     0x15


int zero_round(float val)
{
  return (int) (val > 0 ? val+0.5 : val-0.5);
}



std::string g_dumpStr("");

class theRobot : public curi::plugins::equipment {
private:
    std::string m_prober;
    std::string m_waferID;
    std::string m_bufferedReply;
    bool m_needTS; // Going to not send TE also
    bool m_haveCoOrds;
    long m_x;
    long m_y;
    long m_tw_x;
    long m_tw_y;

    std::vector<long> m_xOffset;
    std::vector<long> m_yOffset;
    bool m_addedBow;
    bool m_addedTs;

public:
    theRobot(curi::plugins::equipment_controller& ctrl,
             const std::string& name,
             const std::string& rev) : curi::plugins::equipment(ctrl) {
        m_prober = "";
        m_waferID = "";
        m_bufferedReply = "";
        m_needTS = true;
        m_x = (unsigned short) -1; // set to STDF unused value.
        m_y = (unsigned short) -1;
        m_haveCoOrds = false;
    }

    bool InitEquipment(void) {
        m_waferID = "";
        m_bufferedReply = "";
        m_needTS = true;
        m_haveCoOrds = false;
	ctrl().addVariable("TW_X", "");
	ctrl().addVariable("TW_Y", "");

#if 0
        std::string reply("");
        if (!ctrl().curiRead(reply)) return false; // init is true when we see setup.
        if (_STRNICMP_("SETUP", reply.c_str()) != 0) return false;

        return scanSetup(reply);
#else
        return true;
#endif
    }

    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    inline std::string::size_type getSpan(std::string::size_type start, std::string::size_type end) {
        return(std::string::npos == end ? end : (end - start));
    }

    bool twacStrToVector(const std::string& inStr, std::vector<std::string>& twacVector, bool keepParams = false, std::string& paramStr = g_dumpStr) {
        if (twacVector.size() > 0) try {
                twacVector.clear();
            }
            catch (...) {
            }
        std::string::size_type startPos, endPos;
        startPos = inStr.find_first_of("(");
        endPos = inStr.find_first_of(")");
        // Must be bracked, otherwise an incomplete message.
        if ((std::string::npos == startPos) || (std::string::npos == endPos)) return false;

        std::string scanMe = inStr.substr(startPos+1, getSpan(startPos, endPos-1));

        if (keepParams) paramStr = scanMe;

        endPos = std::string::npos; // seed.
        startPos = 0;
        do {
            startPos = scanMe.find_first_not_of(" \t:;,", startPos);
            if (std::string::npos == startPos) endPos = std::string::npos; // Something wrong, get out.
            else {
                endPos = scanMe.find_first_of(" \t;)\n", startPos);
                twacVector.push_back(scanMe.substr(startPos, getSpan(startPos, endPos)));
                if (std::string::npos != endPos) startPos = endPos + 1;
            }
        } while (std::string::npos != endPos);
        return(twacVector.size() > 0);
    }

    inline bool twacToTokenVector(const std::string& scanMe, std::string& token, std::string& value) {
        std::string::size_type eqLoc = scanMe.find_first_of("=");
        if (std::string::npos == eqLoc) return false;
        token = scanMe.substr(0, eqLoc);
        value = scanMe.substr(eqLoc+1);
        return true;
    }

    bool scanTestStart(const std::string& tsStr, i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool scanSetup(const std::string& setupStr);
    bool scanBeginWafer(const std::string& bowStr);
    bool onEquipment(const std::string& command, const std::string& param, std::string& reply);

    bool getFirstSiteCoOrdinates(long& x, long& y, long& z);

    bool onLotStart(std::string& lotID, long& lotNumber) {
      //  m_haveCoOrds = false;
        return true;
    }

    bool onSubLotStart(std::string& subLotID, long& subLotNumber) {
   //     m_haveCoOrds = false;
        return true;
    }

    bool onMapStart(std::string& mapID, long& mapNumber) {
  //      m_haveCoOrds = false;
        mapID = m_waferID;
        m_bufferedReply = "";
//        m_needTS = true;
        return true;
    }

    bool onMapEnd(const std::string& mapID, long mapNumber) {
        m_haveCoOrds = false;
        m_waferID = "";
        m_bufferedReply = "";
        m_needTS = true;
        return true;
    }

    bool onLotEnd(const std::string& ID, long lotNumber) {
        m_haveCoOrds = false;
        m_waferID = "";
        m_bufferedReply = "";
        m_needTS = true;
        return true;
    }
};

// ***************************** Begin register functions ****************


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theRobot *thisRobot = new theRobot(ctrl, "TWAC Probe", "1.0");
    return thisRobot;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theRobot *) thisRobot;
    return true;
}

// ******************************* End register functions ****************

#ifdef _DEBUG
    #define new DEBUG_NEW
    #undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ****************************************************************
//              Global Variables & functions used by this Interface
// ****************************************************************



// ****************************************************************
//              REQUIRED Device Library Exported Routines
// ****************************************************************

/******************************************************************************\
*
*   FUNCTION:   StartAutoTest
*
*   PURPOSE:    
*
*   INPUTS:
*
*   RETURNS:    True/False
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/


bool theRobot::StartAutoTest(void)
{
    m_haveCoOrds = false;

#if 0
    if (!ctrl().clearAllComms()) return false;
    std::string reply("");
    if (!ctrl().curiRead(reply)) return false; // init is true when we see setup.
    if (_STRNICMP_("SETUP", reply.c_str()) != 0) return false;

    return scanSetup(reply);

#else

    return true;
#endif

}



/******************************************************************************\
*
*   FUNCTION:   GetSitesReady
*
*   PURPOSE:    Check for device to be ready for testing
*
*   INPUTS:     activeDuts
*               Map of ints filled in by function indicating which probe sites
*               are ready to test
*
*   RETURNS:    True/False
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

// kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
bool theRobot::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    bool startNextTest = false;

    std::string reply("");
    std::string toTwac("NACK");
    bool needAckNak = true;

    if (m_bufferedReply.length() > 0) {
        reply = m_bufferedReply;
        m_bufferedReply = "";
    }
    else {
        if (!ctrl().curiRead(reply)) return false;
    }

    if (_STRNICMP_("TS", reply.c_str()) == 0) {
        if ((startNextTest = scanTestStart(reply, activeDuts, evt))) {
            toTwac = "ACK";
            m_needTS = false;
        }
    }
    else if (_STRNICMP_("SETUP", reply.c_str()) == 0) {
        if (scanSetup(reply)) {
            needAckNak = false; // SETUP is responded to with INFO.
            // If we get a new setup, mark end of lot, 
            // if we are not in a lot, this will have no effect.
            // In both cases, the system will be ready to start testing.
            //evt = END_LOT; 
        }
    }
    else if (_STRNICMP_("BOW", reply.c_str()) == 0) {
        if (scanBeginWafer(reply)) {
            toTwac = "ACK";
            // evt = START_MAP; // Let TS trigger START_MAP, looks like threads are stomping
        }
    }
    else if (_STRNICMP_("EOC", reply.c_str()) == 0) {
        toTwac = "ACK";
        evt = END_LOT;
    }
    else if (_STRNICMP_("EOW", reply.c_str()) == 0) {
        toTwac = "ACK";
        evt = END_MAP;
    }
    else if (_STRNICMP_("ZSETUP", reply.c_str()) == 0) {
        needAckNak = false; // ZSETUP is responded to with TP Sequence
        ctrl().setAlarm("ZSETUP", reply);
    }
    else if (_STRNICMP_("ZTEST", reply.c_str()) == 0) {
	std::cout << "Trigger ZTEST: " << reply << "                  <====" << std::endl;
        needAckNak = false; // ZTEST is responded to with TP Sequence
        ctrl().setAlarm("ZTEST", reply);
    }
    else if (_STRNICMP_("ZPINS", reply.c_str()) == 0) {
	std::cout << "Trigger ZPINS: " << reply << "                  <====" << std::endl;
        needAckNak = false; // ZPINS is responded to with TP Sequence
        ctrl().setAlarm("ZPINS", reply);
    }
    else if (_STRNICMP_("ZDONE", reply.c_str()) == 0) {
	std::cout << "Trigger ZDONE: " << reply << "                  <====" << std::endl;
        //needAckNak = false; // ZDONE is responded to with TP Sequence
        ctrl().setAlarm("ZDONE", reply);
	toTwac = "ACK";
    }
    else if (TWAC_ACK == reply[0]) { needAckNak = false; std::cout << "   *** twacProbe, got ACK for unknown reason" << std::endl; }
    else if (TWAC_NACK == reply[0]) { needAckNak = false; std::cout << "   *** twacProbe, got NACK for unknown reason" << std::endl; }
    else std::cout << "        Unknown TWAC command: " << reply << std::endl;

    bool ok = true;
    if (needAckNak) ok = ctrl().directCommand(toTwac, reply);

    return(ok && startNextTest);
}


/******************************************************************************\
*
* FUNCTION:   DLGetXY
*
* PURPOSE:    Get the X-Y coordinates of current die
*
* INPUTS:     dut is which site
*
* RETURNS:    x and y coordinates of current die
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/

bool theRobot::getFirstSiteCoOrdinates(long& x, long& y, long& z)
{
    if (m_haveCoOrds) {
        x = m_x;
        y = m_y;
    }

    return m_haveCoOrds;
} // end uf200_GetXY


/******************************************************************************\
*
*   FUNCTION: BinOut
*
*   INPUTS:   binMap
*             Array of binInfo classes contining the bin per active site info.
*
*   RETURNS:  True/False
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::BinOut(const binInfoArray& binMap)
{
    if (m_needTS) return true; // just bypass second errant binning, debug further inhouse

    m_haveCoOrds = false;

    std::string l_binOut("TE(");
    l_binOut += m_prober;


    binInfoArray::const_iterator binIter;

    char binBuf[256];
    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
        sprintf(binBuf, " SITE=%ld BIN=%ld", (binIter->second.siteNumber+1), binIter->second.hardBin);
        l_binOut += binBuf;
    }
    l_binOut+=";";
//     l_binOut+=" PROBER=2; PROBER=3; PROBER=4;"; // Not in TIHandler, just doc. so removing.
    l_binOut+=")";

    std::string reply;
    bool ok = ctrl().curiQuery(l_binOut, reply);
    if (ok) ok = (TWAC_ACK == reply[0]);

    // Dont buffer ACK/NACK char
    if (reply.length() > 1) m_bufferedReply = reply;
    else m_bufferedReply = ""; // Just to be sure.
    m_needTS = true;
    return ok;

}


/******************************************************************************\
*
*   FUNCTION:
*
*   INPUTS:
*
*   RETURNS:  True/False
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
bool theRobot::scanTestStart(const std::string& tsStr, i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    m_haveCoOrds = false;
    if (!m_prober.length()) return false; // Did not get a setup, so return false.

    std::vector<std::string> l_twacParams;
    if (!twacStrToVector(tsStr, l_twacParams)) return false;

    size_t probeTsInfo = 0;

    bool foundProbe = false;

    while ((probeTsInfo < l_twacParams.size()) &&
           !(foundProbe = (_STRNICMP_(m_prober.c_str(), l_twacParams[probeTsInfo].c_str()) == 0))) probeTsInfo++;

    if (!foundProbe) return false; // did not find our prober, get out.

    probeTsInfo++; // Get past PROBER=i location.

    std::string l_token(""), l_value("");
    std::string l_onSite("");

    bool l_haveX = false, l_haveY = false;
    while ((probeTsInfo < l_twacParams.size()) &&
           (_STRNICMP_("PROBER", l_twacParams[probeTsInfo].c_str()) != 0)) {
        if (twacToTokenVector(l_twacParams[probeTsInfo], l_token, l_value)) {
	    ctrl().setS("TS:" + l_token, l_value);
            if (l_token.compare("TW_X") == 0) {
                if (1 != sscanf(l_value.c_str(), "%ld", &m_tw_x)) m_tw_x = -99999;
            }
            else if (l_token.compare("TW_Y") == 0) {
                if (1 != sscanf(l_value.c_str(), "%ld", &m_tw_y)) m_tw_x = -99999;
            }
            else if (l_token.compare("X") == 0) { // not using macro as we compare to strlen this time.
                if (1 == sscanf(l_value.c_str(), "%ld", &m_x))l_haveX = true;
                else m_x = (unsigned short) -1;
            }
            else if (l_token.compare("Y") == 0) { // not using macro as we compare to strlen this time.
                if (1 == sscanf(l_value.c_str(), "%ld", &m_y)) l_haveY = true;
                else m_y = (unsigned short) -1;
            }
            else if (_STRNICMP_("ACT", l_token.c_str()) == 0) l_onSite = l_value; // ACT is before TW_X/Y in TS string
        }
        probeTsInfo++;
    }

    if (l_onSite.length()) {
                unsigned long actSites = 0;
                size_t idx, blocIter;
                unsigned long mask;
                std::vector<unsigned long> l_activeSites;
                size_t l_start = 0, l_pos = 0, len  = std::string::npos;
		do {
                    l_pos = l_onSite.find_first_of(":", l_start);
                    if (std::string::npos == l_pos) len = l_pos;
                    else len = l_pos - l_start;
                      
                    if (sscanf(l_onSite.substr(l_start, l_pos).c_str(), "%lx", &actSites)) {
		        // fprintf(stdout, "l_activesites:%lx\n", actSites);
                        l_activeSites.push_back(actSites);
                    }
 
                    l_start = l_pos+1;
                } while (std::string::npos != l_pos);
                for (blocIter = 0, idx = 0; blocIter < l_activeSites.size(); blocIter++) {
                    actSites = l_activeSites[(l_activeSites.size() - blocIter -1 )];
		    int j = 0; 
                    for (j = 0, mask = 0x01; j < 32; idx++, j++, mask <<= 1) {
                        if (mask & actSites) {
                            activeDuts[idx] = 1;
			    // fprintf(stdout, "idx : %d\n", idx);
                            evt = START_DEVICE;
                            // Set the TW_X & TW_Y now
                            ctrl().setL(idx, "TW_X", m_tw_x + m_xOffset[idx]); // site 0 based
                            ctrl().setL(idx, "TW_Y", m_tw_y + m_yOffset[idx]); // site 0 based
                        }
                    }
                }
            }
    if (l_haveX && l_haveY) m_haveCoOrds = true;    

    m_addedTs = true;
    return(START_DEVICE == evt);
}

bool theRobot::scanSetup(const std::string& setupStr)
{
    std::vector<std::string> l_twacParams;
    if (!twacStrToVector(setupStr, l_twacParams)) return false;


    if (_STRNICMP_("PROBER", l_twacParams[0].c_str()) != 0) return false; // Not a setup string.
    m_prober=l_twacParams[0];
    // We don't bother scanning the prober number, we can just use the string given here.

    std::string l_info("INFO(");


    l_info += m_prober; // Put the same prober string back in.

    ctrl().sitesSupported(ctrl().testerAsyncGroupSize() * ctrl().testerSyncGroupSize());

    l_info += " NUM_SITES=";
    char buf[256];

    sprintf(buf, "%ld", ctrl().sitesSupported());

    l_info += buf;


    l_info += " SEND_DATA=MAX_XY";
    l_info += " SEND_DATA=SOFFSET";
    l_info += " SEND_DATA=REF_VECTOR";
    l_info += " SEND_DATA=NORMALIZED_XY";
    l_info += " SEND_DATA=CASSETTE_END";
    l_info += " SEND_DATA=REPROBE_INDICATOR";

    l_info += ")";

    return ctrl().curiWrite(l_info);
}



bool theRobot::scanBeginWafer(const std::string& bowStr)
{
    std::vector<std::string> l_twacParams;
    std::string paramStr("");
    if (!twacStrToVector(bowStr, l_twacParams, true, paramStr)) return false;

    ctrl().setS("BOW", paramStr); // for other modules to see.

    size_t probeTsInfo = 0;
    bool foundProbe = false;

    while ((probeTsInfo < l_twacParams.size()) &&
           !(foundProbe = (_STRNICMP_(m_prober.c_str(), l_twacParams[probeTsInfo].c_str()) == 0))) probeTsInfo++;

    if (!foundProbe) return false; // did not find our prober, get out.

    probeTsInfo++; // Get past PROBER=i location.

    std::string l_token(""), l_value("");

    int l_rot = 0;
    while ((probeTsInfo < l_twacParams.size()) &&
           (_STRNICMP_("PROBER", l_twacParams[probeTsInfo].c_str()) != 0)) {
        if (twacToTokenVector(l_twacParams[probeTsInfo], l_token, l_value)) {
	    ctrl().setS(std::string("BOW:") + l_token, l_value);
            if (_STRNICMP_("PROG", l_token.c_str()) == 0) {
                ctrl().setS("Testware Program Name", l_value);
            }
            else if (_STRNICMP_("ROT", l_token.c_str()) == 0) {
                if (1 == sscanf(l_value.c_str(), "%d", &l_rot)) {
                    ctrl().mapFlatPosition(l_rot * 90.0);
                }
            }
            else if (_STRNICMP_("WAFID", l_token.c_str()) == 0) {
                m_waferID = l_value;
            }
            else if (_STRNICMP_("SOFFSET", l_token.c_str()) == 0) {
                std::string::size_type pos = std::string::npos, startOffset = 0;
                long l_x = 0, l_y = 0, l_site = 0;
                if (m_xOffset.size())  m_xOffset.clear();
                if (m_yOffset.size())  m_yOffset.clear();
                
                do {
                    pos = l_value.find_first_of("|", startOffset);
                    if (2 == sscanf(l_value.substr(startOffset, pos).c_str(), "%ld,%ld", &l_x, &l_y)) {
                        ctrl().siteOffset(l_site, l_x, l_y);
#if 1
// 90 degree boundary rotations:
                        if (1 == l_rot) {
                            long l_tmp = l_x;
                            l_x = -l_y;
                            l_y = l_tmp;
                        }
                        else if (2 == l_rot) {
                            l_x = -l_x;
                            l_y = -l_y;
                        }
                        else if (3 == l_rot) {
                            long l_tmp = l_x;
                            l_x = l_y;
                            l_y = -l_tmp;
                        }
#else
                        if (l_x && l_y) {
                             float flat_radians = -1 * l_rot * (M_PI/2);
                             float XY_radians;
                             int signs = 1;
                             if (l_x == 0) {
                                 if (l_y >= 0) { signs = 1; }
                                 else { signs = -1; }
                                 XY_radians = (M_PI/2) * signs;
                             }
                             else {
                                 if (l_x > 0) { signs = 1; }
                                 else { signs = -1; }
                                 XY_radians = atan(l_y / l_x) + ((M_PI/2) * (signs-1));
                            }
        	            float totalradians = flat_radians + XY_radians;

                            l_x =  zero_round(cos(totalradians) * 
                                                sqrt(pow(l_x, 2) + pow(l_y, 2)));
                            l_y = zero_round(sin(totalradians) * 
                                                sqrt(pow(l_x,2) + pow(l_y,2)));
                        }
#endif
                        m_xOffset.push_back(l_x);                                
                        m_yOffset.push_back(l_y);                                
                        
                    }
                    else {
                        m_xOffset.push_back(-9999);                                
                        m_yOffset.push_back(-9999);                                
                    }
                    if (std::string::npos != pos) startOffset = pos + 1;
                    l_site++;
                } while (std::string::npos != pos);
            }
        }
        probeTsInfo++;
    }

    // ctrl().mapSiteOffsetTranslation(1, -1, 1); // uf 200 hard codes to top left co-ords

    return(m_waferID.length() > 0);
}

/******************************************************************************\
*
*   FUNCTION:
*
*   INPUTS:
*
*   RETURNS:  True/False
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

bool theRobot::onEquipment(const std::string& command, const std::string& param, std::string& reply)
{
    if (_STRNICMP_("SendACK", command.c_str()) == 0) ctrl().curiWrite("ACK");
    else if (_STRNICMP_("Write", command.c_str()) == 0) ctrl().curiWrite(reply);
    else return false;
    return true;
}
