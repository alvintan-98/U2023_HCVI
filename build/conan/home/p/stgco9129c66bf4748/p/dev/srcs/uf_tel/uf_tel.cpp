/*!
 * \addtogroup uf_telDriver uf_tel
 * \ingroup curiEquipModules
 *
 * \section curiuf_telDriver uf_tel Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiNiGpibComms <TD>Yes
 * </TABLE><br>
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">uf_tel Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>Attempt Restart During Test</td><td>bool</td><td>FALSE</td><td></td></tr>
 * <tr><td>MAP_ORIGIN</td><td>string</td><td></td><td>"ORIGIN_TOP_LEFT", "ORIGIN_TOP_RIGHT", "ORIGIN_BOTTOM_LEFT", or "ORIGIN_BOTTOM_RIGHT"</td></tr>
 * <tr><td>Die Index</td><td>string</td><td>""</td><td></td></tr>
 * <tr><td>Per Die OverDrive</td><td>string</td><td>""</td><td></td></tr>
 * <tr><td>Per Die Temperature</td><td>string</td><td>""</td><td></td></tr>
 * <tr><td>Commands Version</td><td>string</td><td></td><td></td></tr>
 * <tr><td>USE_ML</td><td>bool</td><td>Defaults to true if
 *  model revision &gt;= 14.05</td><td>Uses the "ML" command to query for sites. If false, "G#003" is used.</td></tr>
 * <tr><td>Use H</td><td>bool</td><td>FALSE</td><td>Use "H" command to get the wafer parameters, if false use "G".</td></tr>
 * <tr><td>Use g</td><td>bool</td><td>FALSE</td><td>Use "g" command to get lot ID, otherwise the lotID comes from the tester.</td></tr>
 * <tr><td>Use f2</td><td>bool</td><td>FALSE</td><td>Use "f2" command to retrieve the "Set To Temperature".</td></tr>
 * <tr><td>Use RC</td><td>bool</td><td>FALSE</td><td>Use "RC" command to retrieve the "RC" setting.</td></tr>
 * <tr><td>Use WI</td><td>bool</td><td>FALSE</td><td>Use "WI" command to retrieve values for "Number of Wafers" and "Wafers Remaining"</td></tr>
 * <tr><td>Use IDR</td><td>bool</td><td>FALSE</td><td>Use "IDR" command to retrieve the "IDR" setting.</td></tr>
 * <tr><td>Prober Sets Origin Translation</td><td>bool</td><td>FALSE</td><td>If set, the "orFlatAngle" reported by the prober in the "ku" query will set the origin</td></tr>
 * </TABLE><br>
 * \note This driver defaults the "Binning Mode" global setting to "Parallel".
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Machine Number</td><td>string</td><td>Machine ID</td></tr>
 * <tr><td>Equipment Model</td><td>string</td><td>Equipment Model</td></tr>
 * <tr><td>LONG_MODEL_NAME</td><td>string</td><td>Set same as Equipment Model</td></tr>
 * <tr><td>xReference</td><td>long</td><td>X reference die coordinate</td></tr>
 * <tr><td>yReference</td><td>long</td><td>Y reference die coordinate</td></tr>
 * <tr><td>Equipment Temperature</td><td>string</td><td>Chuck temperature</td></tr>
 * <tr><td>LOC_CODE</td><td>string</td><td></td></tr>
 * <tr><td>Set To Temperature</td><td>double</td><td>Chuck temperature setting, requires "Use f2" true.</td></tr>
 * <tr><td>RC</td><td>string</td><td>Requires "Use RC" true.</td></tr>
 * <tr><td>Number of Wafers</td><td>long</td><td>Requires "Use WI" true.</td></tr>
 * <tr><td>Wafers Remaining</td><td>long</td><td>Requires "Use WI" true.</td></tr>
 * <tr><td>Wafer Scribe</td><td>string</td><td>Wafer Scribe</td></tr>
 * <tr><td>IDR</td><td>string</td><td>Requires "Use IDR" true.</td></tr>
 * <tr><td>Cassette Number</td><td>long</td><td></td></tr>
 * <tr><td>Cassette Slot</td><td>string</td><td></td></tr>
 * <tr><td>Number Of Wafers</td><td>long</td><td></td></tr>
 * <tr><td>Over Drive</td><td>string</td><td>Die OverDrive</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip Library="uf_tel"
 * \until /Equipment
 *
 */
// uf_tel_tosh.cpp :
//
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include "kuDecode.h"
#include <sstream>
#include <cmos_curi_barcode.h>

#ifdef DEBUG
#include <iostream>
#endif

#define SRQ_VALID   0x40

std::string& trimLeft(std::string& s, const std::string& ws = " \t\n\r") {
    size_t pos = s.find_first_not_of(ws);
    if (pos != std::string::npos) s = s.substr(pos);
    else if (s.length()) s = ""; // all trim chars.
	return s;
}

std::string& trimRight(std::string& s, const std::string& ws = " \t\n\r")
{
	size_t pos = s.length();

	std::string::reverse_iterator rs = s.rbegin();

	size_t idx = 0;
	while ((idx < pos) && (std::string::npos != ws.find_first_of((*rs)))) { idx++; rs++; }
	
	if (idx) s = s.substr(0, pos-idx);
	return s;
}



class theRobot : public curi::plugins::equipment {
	CkuDecode m_kuDataMap;
    bool m_binaryBinning;
    bool m_binHardBin;
    bool m_passFailOnly;
    bool m_inProbeWaitPhase;
    bool m_AutoRestartAttempt;
    int32_t m_spollCount;
    std::string m_dieIndex;
    std::string m_overDrivePerDevice;
    std::string m_chuckTempPerDevice;
    int32_t m_maxSpollCount;
    bool m_sitesFailed;
    bool m_isTestingSequence;
    bool m_lastIsBinning;
    bool m_needBinning;
    int32_t m_bufferedPoll;
    SUBSTRATE_TYPE m_substratetype;
    bool m_useMapIDAsLotID;


public:

    theRobot(curi::plugins::equipment_controller& ctrl,
             const std::string& name,
             const std::string& rev) : curi::plugins::equipment(ctrl) {

        m_binaryBinning = false;
        m_binHardBin = true;
        m_passFailOnly = false;
        m_inProbeWaitPhase = false;
        m_AutoRestartAttempt = true;
        m_dieIndex = "";
        m_overDrivePerDevice = "";
        m_chuckTempPerDevice = "";
        m_spollCount = 0;
        m_maxSpollCount = 20;
        m_sitesFailed = false;
	m_isTestingSequence = false;
        m_lastIsBinning = false;
        m_needBinning = false;
        m_bufferedPoll = 0;
        m_substratetype = SUBSTRATETYPE_WAFER;
        m_useMapIDAsLotID = false;
    }


    bool InitEquipment(void);
    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber);
    bool onLotEnd(const std::string& lotID, CURI_LONG& lotNumber) {
                m_needBinning = false;
                return true;
    }
    bool onMapStart(std::string& mapID, CURI_LONG& mapNumber);
    bool onMapEnd(const std::string& ID, CURI_LONG mapNumber) {
		m_isTestingSequence = false;
                m_needBinning = false;
        return UnloadWafer();
    }

    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap& activeDuts, InterfaceControlEvent& evt);
    bool BinOut(const binInfoArray& binMap);



    int connectDevice(void);
    int disconnectDevice(void);
    int noop_unload(void);
    int noop_SetAlarm(void);
    int noop_ClearAlarm(void);

    int ML2INT(char *s) {
        int retVal = 0;
        char c1, c2;

        c1 = s[0]; c1 &= 0x1F;
        c2 = s[1]; c2 &= 0x0F;

        retVal |= c1; retVal <<= 4;
        retVal |= c2;

        if (s[0] & 0x020) retVal |= ~(0x01FF);

        return retVal;
    }


    bool scan_xy_string(const std::string& xyStr, int32_t& x, int32_t& y) {
        if (xyStr.length() < 6) return false;
        size_t x_len = 3;

        if (('+' == xyStr[0]) || ('-' == xyStr[0])) x_len++;


        bool ok1 = (1 == sscanf(xyStr.substr(0, x_len).c_str(), "%d", &x));
        bool ok2 = (1 == sscanf(xyStr.substr(x_len).c_str(),    "%d", &y));

        return (ok1 && ok2);
    }


    bool getFirstSiteCoOrdinates(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z) {
        std::string reply("");
        bool ok = ctrl().curiQuery("A", reply);
        int32_t intX = x, intY = y;
	if (ok) ok = scan_xy_string(reply, intX, intY);
        return ok;
    }

    const std::string& tel_bin_to_str(int bin, std::string& str);

    inline bool ChuckUp(void) { return ctrl().curiWrite("Z"); }
    inline bool ChuckDown(void) { return ctrl().curiWrite("D"); }
    inline bool UnloadWafer(void) { 
        _SLEEP_MSEC_(20);
        bool ok = ctrl().curiWrite("U");
        _SLEEP_MSEC_(20);
        return ok;
    }

    inline bool SetAlarm(void) {
        m_lastIsBinning = false;
        return ctrl().curiWrite("e");
    }
    inline bool ClearAlarm(void) { return ctrl().curiWrite("T"); }
};


// ***************************** Begin register functions ****************


CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) {
    theRobot *uf_tel_series = new theRobot(ctrl, "UF_TEL", "1.0");
    return uf_tel_series;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment *thisRobot) {
    if (NULL == thisRobot) return false;
    delete (theRobot*)thisRobot;
    return true;
}

// ***************************** End register functions ****************



#define SRQ_X_DRIVE_COMPLETE    0x41
#define SRQ_Y_DRIVE_COMPLETE    0x42
#define SRQ_Z_UP_COMPLETE       0x43
#define SRQ_Z_DOWN_COMPLETE     0x44
#define SRQ_MARKING_COMPLETE    0x45
#define SRQ_TEST_FIRST_DIE      0x46
#define SRQ_INDEX_COMPLETE      0x47
#define SRQ_LOT_END             0x48
#define SRQ_TEST_PREP_COMPLETE  0x49
#define SRQ_FIRST_WAFER         0x4a
#define SRQ_END_WAFER           0x4b
#define SRQ_ALIGNMENT_ERROR     0x4c
#define SRQ_CONT_FAIL_ERROR     0x4d
#define SRQ_PROBER_ASSIST       0x4e
#define SRQ_OFF_WAFER           0x4f
#define SRQ_PROBER_ERROR        0x50
#define SRQ_TEST_PREP_ERROR     0x51
#define SRQ_PARM_RECV_COMPLETE  0x52
#define SRQ_Z_LIMIT             0x53
#define SRQ_RECEIVED_PASS       0x58
#define SRQ_RECEIVED_FAIL       0x59
#define SRQ_PRINTER_OK          0x59
#define SRQ_FAILMORE            0x63
#define SRQ_MANUAL_TEST         0x68
#define SRQ_X69			0x69
#define SRQ_ALUMINUM_PLANE_WAF  0x6A
#define SRQ_PRODUCT_WAFER       0x6C
#define SRQ_X7F			0x7F







/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool theRobot::InitEquipment(void)
{
    m_bufferedPoll = 0;

    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


bool theRobot::StartAutoTest(void) 
{
    CURI_LONG spoll = 0;

    ctrl().mapSubstrateType(m_substratetype);

    if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;
    if ((spoll & SRQ_VALID) != SRQ_VALID) return false;

    if ((SRQ_TEST_FIRST_DIE == spoll) ||
        (SRQ_FIRST_WAFER == spoll) ||
	(SRQ_PRODUCT_WAFER == spoll) ||
	(SRQ_ALUMINUM_PLANE_WAF == spoll) || 
	(SRQ_X69 == spoll) || (SRQ_X7F == spoll)) m_bufferedPoll = spoll;
    else return false;


    m_AutoRestartAttempt = false;
    ctrl().getB("Attempt Restart During Test", m_AutoRestartAttempt);

	std::string strBuf("Parallel");
    if (ctrl().getS("Binning Mode", strBuf)) {
        if (_STRNICMP_("Binary", strBuf.c_str()) == 0) m_binaryBinning = true;
        else if (_STRNICMP_("Pass Fail", strBuf.c_str()) == 0) m_passFailOnly = true;
    }

    if (ctrl().getS("BIN_TYPE", strBuf)) {
        if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_binHardBin = false;
    }

    if (ctrl().getS("MAP_ORIGIN", strBuf)) {
        if      (_STRNICMP_("ORIGIN_TOP_LEFT", strBuf.c_str()) == 0) ctrl().mapOriginPosition(90.0);
        else if (_STRNICMP_("ORIGIN_TOP_RIGHT", strBuf.c_str()) == 0) ctrl().mapOriginPosition(180.0);
        else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", strBuf.c_str()) == 0) ctrl().mapOriginPosition(0.0);
        else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", strBuf.c_str()) == 0) ctrl().mapOriginPosition(270.0);
    }

    m_dieIndex = "";
    ctrl().getS("Die Index", m_dieIndex);
    m_overDrivePerDevice = "";
    ctrl().getS("Per Die OverDrive", m_overDrivePerDevice);

    m_chuckTempPerDevice = "";
    ctrl().getS("Per Die Temperature", m_chuckTempPerDevice);

    m_useMapIDAsLotID = false;
    ctrl().getB("Use Map ID as Lot ID", m_useMapIDAsLotID);

    //
    // Get the Machine ID.
    //

	if (!ctrl().curiQuery("F", strBuf)) return false;

    ctrl().setS("Machine Number", strBuf);

    char mName[32], rev[32], mType[32];
    std::string model("");

    float revF = 0.0;
    bool mlRev = false;

    memset(mName, 0, 32);
    memset(rev, 0, 32);
    memset(mType, 0, 32);


    if (ctrl().getS("Commands Version", strBuf)) {
        strcpy(mName, strBuf.c_str());
        strcpy(mType, "FixedVersion");
        strcpy(rev, strBuf.c_str());
    } else {
        if (!ctrl().curiQuery("?V", strBuf)) return false;

		char *res = new char [strBuf.length()+2];
		memset(res, 0, strBuf.length()+2);
		strcpy(res, strBuf.c_str());

        char *p = strchr(res, ',');
        if (p) {
            *p = '\0'; p++;
            strcpy(mName, res);

            char *p2 = p;
            p = strchr(p2, ',');

            if (p) {
                *p = 0; p++;
                strcpy(rev, p2);

                char *p2 = p;
                p = strchr(p2, ',');

                if (p) {
                    *p = 0; p++;
                    strcpy(mType, p2);
                }
            }
        }


        int sl = strlen(mName);

        if ((sl > 0) && (sl < 32)) {
            p = mName; p+= sl;
            p--;
            while (sl && ((*p == ' ') || (*p == '\t'))) { *p ='\0'; p--; sl--; }
        }


		if (NULL != res) delete [] res;

    }

    char *p = rev; p += 7;
    char *p2 = strchr(p, '-');
    if (p2) *p2 = '\0';


    sscanf(p, "%f", &revF);

    model = mName;
    model += " (";
    model += mType;
    model += ") ";
    model += rev;
    //sprintf(model, "%s (%s) %s", mName, mType, rev);

    ctrl().setS("Equipment Model", model);
    ctrl().setS("LONG_MODEL_NAME", model);

    if (revF >= 14.05) mlRev = true;

    if (mlRev) ctrl().getB("USE_ML", mlRev);

    int32_t xr, yr;
    //
    // Get the reference die co-ords
    //
	if (!ctrl().curiQuery("a", strBuf)) return false;

	scan_xy_string(strBuf, xr, yr);
	ctrl().mapXYReference(xr, yr);	

    // Get the chuck temperature.

    if (!ctrl().curiQuery("f1", strBuf)) return false;

	ctrl().setS("Equipment Temperature", strBuf);

    //
    // Get the wafer parameters
    //

    std::string hCode("");


    if (!ctrl().curiQuery("G", strBuf)) return false;

	bool usingHcode = false;
	ctrl().getB("Use H", usingHcode);
	if (usingHcode) ctrl().curiQuery("H", hCode);

	m_kuDataMap.scanKuData(ctrl(), strBuf, hCode, "G");

#if 0

    p = res;

    strncpy(buf, p, 20);

    buf[20] = '\0';

    ph_set_waferName(buf);
    // This string can also be a TEL device setup, so pass as hidden
    // string to datalogger.

    kph_dlog_key_value("WAFER_SETUP_NAME", buf);

    p+= 20;


    switch (*p) {
    case '4' : ph_set_waferSize(WAFER_SIZE_4); break;
    case '5' : ph_set_waferSize(WAFER_SIZE_5); break;
    case '6' : ph_set_waferSize(WAFER_SIZE_6); break;
    case '8' : ph_set_waferSize(WAFER_SIZE_8); break;
    case '9' : ph_set_waferSize(WAFER_SIZE_9); break;
    case 'A' : ph_set_waferSize(WAFER_SIZE_10); break;
    case 'B' : ph_set_waferSize(WAFER_SIZE_11); break;
    case 'C' : ph_set_waferSize(WAFER_SIZE_12); break;
    default  : ph_set_waferSize(WAFER_SIZE_UNDEFINED);
    }

    p++;

    switch (*p) {
    case '0' : ph_set_waferFlat(FLAT_TOP);      break;
    case '3' : ph_set_waferFlat(FLAT_RIGHT);    break;
    case '5' : ph_set_waferFlat(FLAT_BOTTOM);   break;
    case '7' : ph_set_waferFlat(FLAT_LEFT);     break;
    default  : ph_set_waferFlat(FLAT_UNDEFINED);
    }

    p++;

    int val;

    strncpy(buf, p, 5);
    buf[5] = '\0';
    xr = atoi(buf); // Was looking at atoi(p), should be buf

    p+= 5;
    strncpy(buf, p, 5);
    buf[5] = '\0';
    yr = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setDieSize(xr, yr);


    p+= 5;
    strncpy(buf, p, 3);
    buf[3] = '\0';
    val = atoi(buf); // Was looking at atoi(p), should be buf

    ph_setOverDrive(val);

    p+= 3;
    strncpy(buf, p, 2);
    buf[2] = '\0';
    ph_set_edgeCorrection(buf);

    p+= 2;
    strncpy(buf, p, 1);
    buf[1] = '\0';
    ph_set_consecFailMode(buf);
    p++;

    strncpy(buf, p, 2);
    buf[2] = '\0';
    val = atoi(buf);
    ph_set_consecFailCount(val);


    p+= 2;

    ph_set_consecFailSkip((int)(*p));

    p++;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    xr = atoi(buf);
    p+= 3;

    strncpy(buf, p, 3);
    buf[3] = '\0';
    yr = atoi(buf);
    p+= 3;
    //
    // The preset is over-riding the center co-ords for wafermap
    // offseting! Remove reference to this.
    //
    //    ph_set_presetXY(xr, yr);

    p+=15; // Skip Dummy "0"'s


#endif

	//
    // Now Check the multi-die portion of the string.
    //	
	

     if (!ctrl().curiQuery("G#003", strBuf)) return false;

    ctrl().sitesSupported(1);
       
        if (strBuf.length() == 2) {
            ctrl().setS("LOC_CODE", strBuf);
            ctrl().useXmlLocationCode(strBuf);
        }
	else if ('0' == strBuf[0]) { // standard single site
            ctrl().sitesSupported(1);
        }
	else if ('1' == strBuf[0]) { // standard multiDie with location code.
		int mode = 0;
		int loc = 0;
        int ch2loc = 0;

	    sscanf(strBuf.substr(1, 1).c_str(), "%d", &mode);
	    sscanf(strBuf.substr(2, 2).c_str(), "%d", &loc);
	    sscanf(strBuf.substr(4, 1).c_str(), "%d", &ch2loc);

        switch (mode) {
        case 2 :
			ctrl().sitesSupported(2);
            if (ch2loc) loc += 4;
            switch (loc) {
            case 1:
                ctrl().siteOffset(1, 1, -1);

                break;
            case 2:
                ctrl().siteOffset(1, 0, -1);
                break;
            case 3:
                ctrl().siteOffset(1, -1, -1);
                break;
            case 4:
                ctrl().siteOffset(1, -1, 0);
                break;
            case 5:
                ctrl().siteOffset(1, -1, 1);
                break;
            case 6:
                ctrl().siteOffset(1, 0, 1);
                break;
            case 7:
                ctrl().siteOffset(1, 1, 1);
                break;
            case 8:
                ctrl().siteOffset(1, 1, 0);
                break;
            case 11:
                ctrl().siteOffset(1, -2, -1);
                break;
            case 12:
                ctrl().siteOffset(1, -2, 1);
                break;
            case 13:
                ctrl().siteOffset(1, 2, 1);
                break;
            case 14:
                ctrl().siteOffset(1, 2, -1);
                break;
            case 15:
                ctrl().siteOffset(1, 1, -2);
                break;
            case 16:
                ctrl().siteOffset(1, -1, -2);
                break;
            case 17:
                ctrl().siteOffset(1, -1, 2);
                break;
            case 18:
                ctrl().siteOffset(1, 1, 2);
                break;
            default :
                break;
			}
            break; // case 2

        case 3:
			ctrl().sitesSupported(4);
            switch (loc) {
            case 9:
                ctrl().siteOffset(1, 1, 0);
                ctrl().siteOffset(2, 2, 0);
                break;
            case 10:
                ctrl().siteOffset(1, 0, 1);
                ctrl().siteOffset(2, 0, 2);
                break;
            default:
                break;
            }
            break; // case 3

        case 4:
			ctrl().sitesSupported(4);
            switch (loc) {
            case 9:
                ctrl().siteOffset(1, 1, 0);
                ctrl().siteOffset(2, 2, 0);
                ctrl().siteOffset(3, 3, 0);
                break;
            case 10:
                ctrl().siteOffset(1, 0, 1);
                ctrl().siteOffset(2, 0, 2);
                ctrl().siteOffset(3, 0, 3);
                break;
            case 16:
                ctrl().siteOffset(1, 0, -1);
                ctrl().siteOffset(2, 0, -2);
                ctrl().siteOffset(3, 0, -3);
                break;
            case 18:
                ctrl().siteOffset(1, -1, 0);
                ctrl().siteOffset(2, -2, 0);
                ctrl().siteOffset(3, -3, 0);
                break;
                // The following are taken from GPIB manual Ref: 3297-420003-28, Dec 15 2005, pg 20, 21
            case 25:
                ctrl().siteOffset(1, 1,  0);
                ctrl().siteOffset(2, 0, -1);
                ctrl().siteOffset(3, 1, -1);
                break;
            case 26:
                ctrl().siteOffset(1, 0, -1);
                ctrl().siteOffset(2, 1,  0);
                ctrl().siteOffset(3, 1, -1);
                break;
            case 27:
                ctrl().siteOffset(1, 1, 0);
                ctrl().siteOffset(2, 0, 1);
                ctrl().siteOffset(3, 1, 1);
                break;
            case 28:
                ctrl().siteOffset(1, 0, 1);
                ctrl().siteOffset(2, 1, 0);
                ctrl().siteOffset(3, 1, 1);
                break;
            case 29:
                ctrl().siteOffset(1, -1,  0);
                ctrl().siteOffset(2,  0, -1);
                ctrl().siteOffset(3, -1, -1);
                break;
            case 30:
                ctrl().siteOffset(1,  0, -1);
                ctrl().siteOffset(2, -1,  0);
                ctrl().siteOffset(3, -1, -1);
                break;
            case 31:
                ctrl().siteOffset(1, -1, 0);
                ctrl().siteOffset(2,  0, 1);
                ctrl().siteOffset(3, -1, 1);
                break;
            case 32:
                ctrl().siteOffset(1,  0, 1);
                ctrl().siteOffset(2, -1, 0);
                ctrl().siteOffset(3, -1, 1);
                break;
            case 33:
                ctrl().siteOffset(1, 1, -1);
                ctrl().siteOffset(2, 2, -2);
                ctrl().siteOffset(3, 3, -3);
                break;
            case 34:
                ctrl().siteOffset(1, 1, 1);
                ctrl().siteOffset(2, 2, 2);
                ctrl().siteOffset(3, 3, 3);
                break;
            case 35:
                ctrl().siteOffset(1, -1, -1);
                ctrl().siteOffset(2, -2, -2);
                ctrl().siteOffset(3, -3, -3);
                break;
            case 36:
                ctrl().siteOffset(1, -1, 1);
                ctrl().siteOffset(2, -2, 2);
                ctrl().siteOffset(3, -3, 3);
                break;
            default :
                break;
			}

            break; // case 4

        case 8:
			ctrl().sitesSupported(8);
            switch (loc) {
            case 15:
                ctrl().siteOffset(1, 0, 1);
                ctrl().siteOffset(2, 0, 2);
                ctrl().siteOffset(3, 0, 3);
                ctrl().siteOffset(4, 0, 4);
                ctrl().siteOffset(5, 0, 5);
                ctrl().siteOffset(6, 0, 6);
                ctrl().siteOffset(7, 0, 7);
                break;
            case 17:
                ctrl().siteOffset(1, 1, 0);
                ctrl().siteOffset(2, 2, 0);
                ctrl().siteOffset(3, 3, 0);
                ctrl().siteOffset(4, 4, 0);
                ctrl().siteOffset(5, 5, 0);
                ctrl().siteOffset(6, 6, 0);
                ctrl().siteOffset(7, 7, 0);
                break;
            case 19:
                ctrl().siteOffset(1, -1, 0);
                ctrl().siteOffset(2, -2, 0);
                ctrl().siteOffset(3, -3, 0);
                ctrl().siteOffset(4, -4, 0);
                ctrl().siteOffset(5, -5, 0);
                ctrl().siteOffset(6, -6, 0);
                ctrl().siteOffset(7, -7, 0);
                break;
            case 20:
                ctrl().siteOffset(1, 0, -1);
                ctrl().siteOffset(2, 0, -2);
                ctrl().siteOffset(3, 0, -3);
                ctrl().siteOffset(4, 0, -4);
                ctrl().siteOffset(5, 0, -5);
                ctrl().siteOffset(6, 0, -6);
                ctrl().siteOffset(7, 0, -7);
                break;
            default :
                break;
            }
            break; // case 8
        default :
            break; // switch mode

        }

        // Check for translation requirements on location code settings, this is
        // not needed for ML codes as they are already translated by the prober.
#if 0
        long l_xTrans = 1, l_yTrans = 1;
        switch (l_origin) {
        case ORIGIN_TOP_LEFT:
            l_xTrans = 1;
            l_yTrans = -1;
            break;
        case ORIGIN_TOP_RIGHT:
            l_xTrans = -1;
            l_yTrans = -1;
            break;
        case ORIGIN_BOTTOM_LEFT:
            l_xTrans = 1;
            l_yTrans = 1;
            break;
        case ORIGIN_BOTTOM_RIGHT:
            l_xTrans = -1;
            l_yTrans = 1;
            break;
        case ORIGIN_UNDEFINED:
            break;
        }
        ph_set_xy_translation(l_xTrans, l_yTrans);
#endif

    }  // end else if *p == '1'
    else { // Free form multiDie, need to check command "G#003"
        int i, nX, nY, xSign = 1, ySign = 1, cX, cY, nSites;
        char tmpCoord[32];
        bool horz=true;

        if (mlRev) {
            char *mlBuf = NULL;

			if (!ctrl().curiQuery("ML", strBuf)) return false;

			mlBuf = new char [strBuf.length() + 2];
			if (NULL == mlBuf) return false;
			memset(mlBuf, 0, strBuf.length() + 2);
			strcpy(mlBuf, strBuf.c_str());
                  

            char *p = mlBuf;
            nSites = ML2INT(p); p+= 2;

#if 0
            char msgHdr[256], msgBdy[256];
            sprintf(msgHdr, "ML SITE COUNT");
            sprintf(msgBdy, "Sites = %d", nSites);
            MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif

                ctrl().sitesSupported(nSites);


            for (i = 0; i < nSites; i++) {
                cX = ML2INT(p); p += 2;
                cY = ML2INT(p); p += 2;
#if 0
                sprintf(msgHdr, "ML SITE %d", i);
                sprintf(msgBdy, "X Offset = %d\r\nY Offset = %d", cX, cY);
                MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif
                ctrl().siteOffset(i, cX, cY, 0);
            }

			delete [] mlBuf;

        } else {

        //    if (!ctrl().curiQuery("G#003", strBuf)) return false; // already have from abvoe.
			char *res = new char [strBuf.length() + 2];
			if (NULL == res) return false;

                        memset(res, 0, strBuf.length() + 2);
                        strcpy(res, strBuf.c_str());

			p = res;

			if ((*p != 'F') && (*p != 'Y')) {
				delete [] res;
				return false; // Somehow we got to free form and are wrong.
			}
            bool isF = (*p == 'F');
          
            p++;
            strncpy(tmpCoord, p, 2);
            tmpCoord[2] = '\0'; // Never terminated before.
            nX = atoi(tmpCoord);
            if (!nX) nX = 1; // Insure never 0
            p+=2;
            strncpy(tmpCoord, p, 2);
            tmpCoord[2] = '\0'; // Never terminated before.
            nY = atoi(tmpCoord);
            if (!nY) nY = 1; // Insure never 0
            p+=2;

            if (nX > 1) {
                if (*p == 'R') xSign = -1;
            }

            p++;
            if (nY > 1) {
                if (*p == 'D') ySign = -1;
            }

            p++;
            if (*p == 'Y') horz=false;
            bool isDiag = false;
            if (!isF && (*p == 'N')) isDiag = true;
            int32_t xMult = 1;
            int32_t yMult = 1;
            if (!isF && !isDiag) {
                if (*p == 'X') xMult = 2;
                else if (*p == 'Y') yMult = 2;
            }
    	    delete [] res;

            if (isDiag) nSites = (nY > nX ? nY : nX);
            else nSites = nX * nY;

            ctrl().sitesSupported(nSites);
            ctrl().siteOffset(0, 0, 0, 0);

            for (i=1; i<nSites; i++) {
                if (isDiag) {
                    cX = cY = i;
                }
                else {
                    if (horz == true) {
                        cX = i%nX;
                        cY = (int)(i/nX);
                    } else {
                        cX = (int)(i/nY);
                        cY = i%nY;
                    }
                    cX *= xMult;
                    cY *= yMult;
                }

                ctrl().siteOffset(i, (cX*xSign), (cY*ySign), 0);
            }
        }



	}

    //
    // GIL UPDATE 28 Jan 2003 : Added code to retrieve the center x and y
    //
#if 0
    //JR 5/22/06  - Only do if USE_ML is TRUE
    if(mlRev == true){
        //JR 5/22/06

        if (revF > 12.11) {
            if (!(phQuery("CD", res, sizeof(res)) < 0)) {
                int xo, yo;
                p = res;
                p++; // Go past X
                strncpy(buf, p, 3);
                buf[3] = '\0';
                xo = atoi(buf);

                p+=4;
                strncpy(buf, p, 3);
                buf[3] = '\0';
                yo = atoi(buf); // To be sure
                ph_set_XYcenter(xo, yo);
            }
            if (!(phQuery("CO", res, sizeof(res)) < 0)) {
                p = strchr(res, 'Y');
                if (!p) p = strchr(res, 'y');
                if (p) {
                    *p = '\0';
                    p++;
                    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", p);
                } else {
                    kph_dlog_key_value("CENTER_DIE_OFFSET_Y", "");
                }
                p = res; p++;
                kph_dlog_key_value("CENTER_DIE_OFFSET_X", p);

            }
            if (!(phQuery("pt", res, sizeof(res)) < 0)) {
                kph_dlog_key_value("CARD_TYPE", res);
            }
            if (!(phQuery("pc", res, sizeof(res)) < 0)) {
                kph_dlog_key_value("card_id", res);
            }
            if (!(phQuery("F1", res, sizeof(res)) < 0)) {
                ph_set_handler_id(res);
            }
            if (!(phQuery("Ft", res, sizeof(res)) < 0)) {
                kph_dlog_key_value("HANDLER_TYPE", res);
            }
        }
        //JR 5/22/06
    }
    //JR 5/22/06
#endif

    // set the Robot ID if available.
    std::string l_reply("");
    std::string l_cmd("");
    if (ctrl().getS("RobotIDCommand", l_cmd)) {
	ctrl().curiQuery(l_cmd, l_reply);
	ctrl().setS("RobotID", l_reply);
    }

    //
    // END GIL UPDATE 28 Jan 2003
    //
    //
    // Send Test Start signal to indicate Start button has been pressed.
    //
	bool las = true;
	ctrl().getB("AutoStart", las); 

    if (las) {
        m_bufferedPoll = 0;
        ctrl().curiWrite("T"); // Send 'T' for Test Start.
    }
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/



bool theRobot::onLotStart(std::string& lotID, CURI_LONG& lotNumber) 
{ 
    std::string reply("");
    bool valIsSet = false;

    if (m_useMapIDAsLotID) {
        ctrl().curiQuery("n", lotID);
    }
    else {
        valIsSet = false;
	ctrl().getB("Use g", valIsSet);
	if (valIsSet) {
            reply = lotID;
            if (ctrl().curiQuery("g", reply)) {
                size_t lotLen = std::string::npos;
                if (reply.length() > 21) lotLen = 18;
                lotID = reply.substr(3, lotLen);
            }
        }
    }

    trimRight(trimLeft(lotID));
    if (lotID.length() < 1) SetAlarm();

    std::istringstream istr(lotID);

    lotID = "";

    std::string ts("");
    while (!istr.eof()) { istr >> ts; lotID += ts; }

    if (lotID.length() < 1) SetAlarm();

    valIsSet = false;
    ctrl().getB("Use f2", valIsSet);
    reply = "";
    if (valIsSet && ctrl().curiQuery("f2", reply)) {
        double l_setTo = 0.0;
        if (1 == sscanf(reply.c_str(), "%lf", &l_setTo)) ctrl().setD("Set To Temperature", l_setTo);
    }

	m_isTestingSequence = false;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


bool theRobot::onMapStart(std::string& mapID, CURI_LONG& mapNumber)
{
    std::string reply("");


	bool valIsSet = false;


	valIsSet = false;
	ctrl().getB("Use RC", valIsSet);
	if (valIsSet) {
        if (ctrl().curiQuery("RC", reply)) {
            ctrl().setS("RC", reply);
        }
    }

	valIsSet = false;
	ctrl().getB("Use WI", valIsSet);
	if (valIsSet) {
        if (ctrl().curiQuery("WI", reply)) {
            int32_t wafLeft = -1, numWafs = -1;
	    if (1 != sscanf(reply.substr(0, 2).c_str(), "%d", &numWafs)) numWafs = -1;
            if (1 != sscanf(reply.substr(2).c_str(), "%d", &wafLeft)) wafLeft = -1;
            ctrl().setL("Number of Wafers", numWafs);
            ctrl().setL("Wafers Remaining", wafLeft);
        }
    }

    if (!ctrl().curiQuery("n", mapID)) mapID = ""; // force to fail logic.

    // Collapse spaces

    trimRight(trimLeft(mapID));

    std::istringstream istr(mapID);

    mapID = "";

    std::string ts("");
    while (!istr.eof()) { istr >> ts; mapID += ts; }

    ctrl().setS("Wafer Scribe", mapID);
    if (m_useMapIDAsLotID) {
        ctrl().setS("equipLotID",mapID);
    }

    if (mapID.length() < 1) SetAlarm();

	valIsSet = false;
	ctrl().getB("Use IDR", valIsSet);

    if (valIsSet) {
        if (ctrl().curiQuery("IDR", reply)) {
            ctrl().setS("IDR", reply);
        }
    }

    if (!ctrl().curiQuery("S", reply)) return false;

 
	std::string slotBuf = reply.substr(0, 2);
	std::string wafRem  = reply.substr(2, 2);
	std::string cas1  = reply.substr(4, 1);
	std::string cas2  = reply.substr(5, 1);

    int32_t scanSlot = 0;
    if (1 == sscanf(slotBuf.c_str(), "%d", &scanSlot)) mapNumber = scanSlot;

    int32_t cas = 0;
	if (cas1.compare("2") == 0) cas = 1;
	else if (cas2.compare("2") == 0) cas = 2;

    ctrl().setL("Cassette Number", cas);
	ctrl().setS("Cassette Slot", slotBuf);
	ctrl().setS("Number Of Wafers", wafRem);

	m_isTestingSequence = false;
    return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


bool theRobot::GetSitesReady(i2iMap& activeDuts, InterfaceControlEvent& evt) {
    CURI_LONG spoll = m_bufferedPoll;
    int l_isRetest = 0;

    if (!m_bufferedPoll) {
        if (!ctrl().directCommand("SERIAL_POLL", spoll)) return false;
    }
    else m_bufferedPoll = 0;

    if ((spoll & SRQ_VALID) != SRQ_VALID) {
        if (!m_AutoRestartAttempt) return false;
        m_spollCount++;
        // If the number of attempts to communcate with the prober results
        // in no responce more than masxSpollCount times, then send the "T" command
        // to start testing. This command responds with the Z status
        // of the prober over serial poll, and thus should allow for the
        // prober and tester to sync up if the tester misses the LOT START
        // or WAFER START serial poll from the prober.
        //
        if ((m_spollCount > m_maxSpollCount) && (m_isTestingSequence)) {
            m_spollCount = 0;
            if (!m_inProbeWaitPhase) {
                ctrl().curiWrite("T"); // Send test start signal.
            }
        }
        return false;
    }

    m_spollCount = 0; // Reset here as we have a serial poll.

    switch (spoll) {

    case SRQ_CONT_FAIL_ERROR :
        m_inProbeWaitPhase = true;
    case SRQ_MARKING_COMPLETE :
    case SRQ_Z_DOWN_COMPLETE :
    case SRQ_Y_DRIVE_COMPLETE :
    case SRQ_X_DRIVE_COMPLETE :
    case SRQ_OFF_WAFER :
    case SRQ_PROBER_ERROR :
    case SRQ_PARM_RECV_COMPLETE :
    case SRQ_Z_LIMIT :
    case SRQ_ALIGNMENT_ERROR :
    case SRQ_PROBER_ASSIST :
        return false;
        break;

    case SRQ_FIRST_WAFER :
        m_inProbeWaitPhase = false;
        evt = START_LOT;
        return false;
        break;

    case SRQ_LOT_END :
        m_inProbeWaitPhase = false;
        evt = END_LOT;
        return false;
        break;

    case SRQ_Z_UP_COMPLETE :
    case SRQ_INDEX_COMPLETE :
    case SRQ_TEST_PREP_COMPLETE :
    case SRQ_MANUAL_TEST :
        break;
    case SRQ_FAILMORE :
        l_isRetest = 1;
        break;

    case SRQ_TEST_FIRST_DIE :
        m_inProbeWaitPhase = false;
        ctrl().curiWrite("T"); // Send 'T' for Test Start. Next pass through will check for contact.
        return false;
        // return DEV_START_OF_WAFER;
        break;

    case SRQ_END_WAFER :
        m_inProbeWaitPhase = false;

        evt = END_MAP;
        return false;
        break;

    case SRQ_TEST_PREP_ERROR :
        m_inProbeWaitPhase = false;
        // T command returned 51 => Z seperate, so send Z command
        ChuckUp();
        return false;
        break;

    case SRQ_RECEIVED_PASS :
    case SRQ_RECEIVED_FAIL :
        if (!m_lastIsBinning) return false;
        m_lastIsBinning = false;
        m_inProbeWaitPhase = false;
        if (m_dieIndex.length()) ctrl().curiWrite(m_dieIndex);
        else {
            if (m_sitesFailed) ctrl().curiWrite("r");
            else ctrl().curiWrite("Q");
        }
        return false;
        break;

        //      case SRQ_PRINTER_OK :
        //          break;
    case SRQ_ALUMINUM_PLANE_WAF:
        ctrl().triggerCommand("EVOF_USR_DEF_0", "", spoll, false);
        return false;
    case SRQ_X69:
        return false;
        break;
    case SRQ_PRODUCT_WAFER:
        ctrl().triggerCommand("EVOF_USR_DEF_1", "", spoll, false);
        return false;
        break;
    case SRQ_X7F:
	ctrl().triggerCommand("EVOF_USR_DEF_3", "", spoll, false);
        return false;
        break;

    default:
        return false;
        break;
    }

    m_inProbeWaitPhase = false;
    //
    // If we get this far, then should be ready to test.
    //

    std::string reply("");

    if (m_overDrivePerDevice.length()) {
        ctrl().curiQuery(m_overDrivePerDevice, reply);
        ctrl().setS("Over Drive", reply);
    }
    // Get the on-wafer codes.
    //

    if (!ctrl().curiQuery("O", reply)) return false;


    bool l_haveDevices = false;
    uint32_t mask = 0x01;
    int32_t perQuad = 0;
    std::vector<uint32_t> l_allSites;
    for (size_t idx = 0, site = 0; idx < reply.length(); idx++) {
        char quadSites = reply[idx];
        for (perQuad = 0, mask = 0x01; perQuad < 4; perQuad++, site++, mask <<= 1) {
            if (quadSites & mask) {
                activeDuts[site] = 1 + l_isRetest;
                l_allSites.push_back(site);
                evt = START_DEVICE;
                l_haveDevices = true;
                m_isTestingSequence = true;
                m_needBinning = true;
            }
        }
    }




    if (l_haveDevices) {
        getBarcodeHelper().process2DID(l_allSites);
        m_sitesFailed = false;
        if (m_chuckTempPerDevice.length()) {
            std::string reply("");
            ctrl().curiQuery(m_chuckTempPerDevice, reply);
            ctrl().setS("Equipment Temperature", reply);
        }
    }
    return l_haveDevices;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool theRobot::BinOut(const binInfoArray& binMap) {
    if (binMap.size() < 1) return false; // How?
    if (!m_needBinning) return true;
    m_needBinning = false;

    std::string binOutStr = "C";

    if (m_passFailOnly) binOutStr = "c";

    if (ctrl().sitesSupported() == 1) {
        char pfStat = 0x40;

        if (binMap.begin()->second.status != TEST_PASS) {
            pfStat |= 0x01;
            m_sitesFailed = true;
        }
        binOutStr += pfStat;

        if (!m_passFailOnly) {
            std::string b1("");
            binOutStr += tel_bin_to_str((m_binHardBin ? binMap.begin()->second.hardBin : binMap.begin()->second.softBin), b1);
        }
        m_inProbeWaitPhase = true;
        return ctrl().curiWrite(binOutStr);
    }

    //
    // From here on it is for multi-site.
    //



    int32_t pfCnt = (int32_t)(ctrl().sitesSupported() / 4); // Get the main count.
    if ((ctrl().sitesSupported() % 4)) pfCnt++;     // Add 1 if remainders


    std::vector<char> l_pfQuads;
    std::vector<std::string> l_bins;

    try { l_pfQuads.resize(pfCnt, 0x40); }
    catch (...) {return false; }

    if (!m_passFailOnly) {
        try {
            if (l_bins.size()) l_bins.clear(); // should not happen, but hey
            l_bins.resize((pfCnt * 4), "@@@@@@@@");
        }
        catch (...) {return false; }
    }

    binInfoArray::const_iterator bIter;

    for (bIter = binMap.begin(); bIter != binMap.end(); bIter++) {
        int32_t s = bIter->second.siteNumber;
        if (s > (pfCnt * 4)) return false;
        if (bIter->second.status != TEST_PASS) {
            m_sitesFailed = true;
            try {
                l_pfQuads[(int32_t)(s / 4)] |= (0x01 << (s % 4));
            }
            catch (...) {return false; }
        }
        if (!m_passFailOnly) tel_bin_to_str((m_binHardBin ? bIter->second.hardBin : bIter->second.softBin), l_bins[s]);
    }


    for (int32_t idx = 0; idx < pfCnt; idx++) {
        binOutStr += l_pfQuads[idx];
        if (!m_passFailOnly) {
            int32_t binIdx = idx * 4;
            for (int32_t j = 0; ((j < 4) && (binIdx < ctrl().sitesSupported())); j++, binIdx++) binOutStr += l_bins[binIdx];

        }
    }

    m_inProbeWaitPhase = true;
    m_lastIsBinning = true;
    return ctrl().curiWrite(binOutStr);

} // SendBinInfo


const std::string& theRobot::tel_bin_to_str(int bin, std::string& str) {
    static char binStr[9];
    unsigned char maskChar = 0x40;
    unsigned int sendBin = 0;

    memset(binStr, 0, sizeof(binStr));

#if 0 // Leaving here, as we need to check on the binning mode for older releases.
    if (m_binaryBinning) {
	if (bin > 255) maskChar = 0x00;
	else sendBin = bin;
	if ((bin < 0) || (bin > 255)) sendBin = 0;
    } else { // Parallel mode.
	if (bin > 31) maskChar = 0x00;
	else sendBin = 0x01 << bin; // Create single line bin
	if ((bin < 0) || (bin > 31)) sendBin = 0;
    }
#else
    sendBin = bin; // Let CURI binning control the mode.
#endif

    for (unsigned int i = 0; i < 8; i++, sendBin >>= 4) {
	binStr[i] = (maskChar | (sendBin & 0x0F));
    }

    str = binStr;

    return str;
}
