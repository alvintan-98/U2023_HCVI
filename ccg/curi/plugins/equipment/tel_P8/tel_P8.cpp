// tel_P8.cpp : Defines the initialization routines for the DLL.
//


#ifdef KALOS_KPH_MODE

#include <kph.h>

int tel_GetCurrentWafer(void);
char *tel_GetCurrentWaferID(char *wafID);
char *tel_bin_to_str(int bin, char *str);
int tel_SetAlarm(void);
int tel_ClearAlarm(void);
int ML2INT(char *s);
int tel_ChuckUp(void);
int tel_ChuckDown(void);
int tel_UnloadWafer(void);
bool m_firstTestAfterInit = false;
bool m_binaryBinning = false;
bool m_binHardBin = true;
bool m_passFailOnly =false;
bool m_inProbeWaitPhase =false;
bool m_AutoRestartAttempt = true;

#else // (!defined(KALOS_KPH_MODE) && (defined(WIN32) || defined(_WINDOWS)))

#include <kph2curi_helper.h>
#ifdef _DEBUG
#include <iostream>
#endif

#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut
#define tel_bin_to_str	  theHandler::bin_to_str

#define tel_ChuckUp       theHandler::connectDevice
#define tel_ChuckDown     theHandler::disconnectDevice
#define tel_UnloadWafer   theHandler::noop_unload
#define tel_SetAlarm      theHandler::noop_SetAlarm
#define tel_ClearAlarm    theHandler::noop_ClearAlarm

// Must add these to the callbacks.
#define tel_GetCurrentWafer    theHandler::GetCurrentWaferNumber
#define tel_GetCurrentWaferID    theHandler::GetCurrentWaferID

#define ia_set_GetCurrentWafer_func(a) {}
#define ia_set_GetCurrentWaferID_func(a) {}
#define ia_set_SetAlarm_func(a) {}
#define ia_set_ClearAlarm_func(a) {}



class theHandler : public kph_helper {
    char m_idBuffer[1024];
	std::string m_lotID;
	bool m_isEow;
	bool m_firstTestAfterInit;
	bool m_binaryBinning;
	bool m_binHardBin;
	bool m_passFailOnly;
    bool m_inProbeWaitPhase;
	bool m_AutoRestartAttempt;



	std::string& ph_set_lotName(char *lotID) { m_lotID = lotID; return m_lotID; }
	bool ph_EOW(void) {return m_isEow; }
	char *bin_to_str(int bin, char *str);
public:
	theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev)
	{ m_idBuffer[0] = '\0'; m_isEow = false; m_lotID = "UnknownLot"; m_firstTestAfterInit = false;
	  m_binaryBinning = false; m_binHardBin = true; m_passFailOnly = false; m_inProbeWaitPhase = false;
	  m_AutoRestartAttempt = true;
	}

	kph_return kph_init(void);
	kph_return kph_go(void);
	kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
	kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

    int GetCurrentWaferNumber(void);
	char *GetCurrentWaferID(char *buf);

    int connectDevice(void);
    int disconnectDevice(void);
	int noop_unload(void);
	int noop_SetAlarm(void);
	int noop_ClearAlarm(void);

	// bool getFirstSiteCoOrdinates(long& x, long& y, long& z);

	bool onLotStart(std::string& lotID, long& lotNumber) {
		GetCurrentWaferID(m_idBuffer);
		lotID = m_lotID;
		lotNumber = GetCurrentWaferNumber();
		return true;
	}

	bool onMapStart(std::string& mapID, long& mapNumber) {
		mapNumber = GetCurrentWaferNumber();
                sprintf(m_idBuffer, "%ld", mapNumber);
		mapID = GetCurrentWaferID(m_idBuffer);
		m_isEow = false;
		return true;
	}
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
#ifdef _DEBUG
	std::cout << "Registering driver" << std::endl;
#endif
	theHandler *handler = new theHandler(ctrl, "TEL_Series", "4.0");
	return handler;
}

#endif

bool scan_xy_string(char *xyStr, int *x, int *y);


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define SRQ_X_DRIVE_COMPLETE	0x41
#define SRQ_Y_DRIVE_COMPLETE	0x42
#define SRQ_Z_UP_COMPLETE		0x43
#define SRQ_Z_DOWN_COMPLETE		0x44
#define SRQ_MARKING_COMPLETE	0x45
#define SRQ_TEST_FIRST_DIE		0x46
#define SRQ_INDEX_COMPLETE		0x47
#define SRQ_LOT_END				0x48
#define SRQ_TEST_PREP_COMPLETE	0x49
#define SRQ_FIRST_WAFER			0x4a
#define SRQ_END_WAFER			0x4b
#define SRQ_ALIGNMENT_ERROR		0x4c
#define SRQ_CONT_FAIL_ERROR		0x4d
#define SRQ_PROBER_ASSIST		0x4e
#define SRQ_OFF_WAFER			0x4f
#define SRQ_PROBER_ERROR		0x50
#define SRQ_TEST_PREP_ERROR		0x51
#define SRQ_PARM_RECV_COMPLETE	0x52
#define SRQ_Z_LIMIT				0x53
#define SRQ_RECEIVED_PASS		0x58
#define SRQ_RECEIVED_FAIL		0x59
#define SRQ_PRINTER_OK			0x59
#define SRQ_FAILMORE			0x63
#define SRQ_MANUAL_TEST			0x68



static int	maxSpollCount = 20;	// wait for maxSpollCount * timeout(T3s).


int ML2INT(char *s)
{
 int retVal = 0;
 char c1, c2;
 
 c1 = s[0]; c1 &= 0x1F;
 c2 = s[1]; c2 &= 0x0F;

 retVal |= c1; retVal <<= 4;
 retVal |= c2;

 if (s[0] & 0x020) retVal |= ~(0x01FF);

 return retVal;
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

int tel_configGpib(void)
{

#if 0
    gpibConfig(ph_GPIB_dev(), 3, T10s);	  // timeout
    gpibConfig(ph_GPIB_dev(), 4, 1);	  // no EOT on writes
    gpibConfig(ph_GPIB_dev(), 6, 0);	  // no parallel poll
    gpibConfig(ph_GPIB_dev(), 12, 1);	  // EOS detection disabled
    gpibConfig(ph_GPIB_dev(), 13, 0);	  // no EOI with EOS
    gpibConfig(ph_GPIB_dev(), 15, 0xA);   // EOS char = LF
    gpibConfig(ph_GPIB_dev(), 19, 0);	  // gpibRead byte swapping disabled      
    gpibConfig(ph_GPIB_dev(), 20, 0);	  // ibwrt byte swapping disabled
    gpibConfig(ph_GPIB_dev(), 24, 4);	  // serial poll timeout 300 us
#endif
//    gpibConfig(ph_GPIB_dev(), 13, 1);	  // no EOI with EOS
    
    return K_OKAY;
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

kph_return kph_initialize(void)
{
//	ia_set_if_config_func(tel_configGpib); // Should be taken care if by kph.dll now
	ia_set_GetCurrentWafer_func(tel_GetCurrentWafer);
	ia_set_GetCurrentWaferID_func(tel_GetCurrentWaferID);

	ia_set_SetAlarm_func(tel_SetAlarm);// added for alarm, May 25,2004
	ia_set_ClearAlarm_func(tel_ClearAlarm);// added for alarm, Aug 26,2004

	return 1;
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

kph_return kph_start(void) { // This function is called when the start button is pressed on Front Panel
	char res[512], *p, buf[512];
	p = res;

    DI_WAFER_ORIGIN l_origin = ORIGIN_TOP_LEFT;

	clearGPIB_buffer();

	std::string strBuf("TRUE");

	if (ph_get_kpi_string("Attempt Restart During Test", strBuf)) {
		if (_STRNICMP_("FALSE", strBuf.c_str()) == 0) m_AutoRestartAttempt = false;
	}

	strBuf = "Parallel";

	if (ph_get_kpi_string("Binning Mode", strBuf)) {
		if (_STRNICMP_("Binary", strBuf.c_str()) == 0) m_binaryBinning = true;
		else if (_STRNICMP_("Pass Fail", strBuf.c_str()) == 0) m_passFailOnly = true;
	}

	if (ph_get_kpi_string("BIN_TYPE", strBuf)) {
		if (_STRNICMP_("SOFT", strBuf.c_str()) == 0) m_binHardBin = false;
	}

    if (ph_get_kpi_string("MAP_ORIGIN", strBuf)) {
		if      (_STRNICMP_("ORIGIN_TOP_LEFT", strBuf.c_str()) == 0) l_origin = ORIGIN_TOP_LEFT;
        else if (_STRNICMP_("ORIGIN_TOP_RIGHT", strBuf.c_str()) == 0) l_origin = ORIGIN_TOP_RIGHT;
        else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", strBuf.c_str()) == 0) l_origin = ORIGIN_BOTTOM_LEFT;
        else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", strBuf.c_str()) == 0) l_origin = ORIGIN_BOTTOM_RIGHT;
	}

	ph_set_origin(l_origin);

//
// Get the Machine ID.
//

	if (phQuery("F", res, sizeof(res)) < 0) return false;

    ph_set_machineNumber(res);

	if (phQuery("?V", res, sizeof(res)) < 0) return false;


	char mName[32], rev[32], mType[32];

	memset(mName, 0, 32);
	memset(rev, 0, 32);
	memset(mType, 0, 32);


	p = strchr(res, ',');
	if (p) {
		*p = '\0'; p++;
		strcpy(mName, res);

		char *p2 = p;
		p = strchr(p2, ',');

		if (p) {
			*p = 0; *p++;
			strcpy(rev, p2);

			char *p2 = p;
			p = strchr(p2, ',');

			if (p) {
				*p = 0; *p++;
				strcpy(mType, p2);
			}
		}
	}

	char model[64];

	int sl = strlen(mName);

	if ((sl > 0) && (sl < 32)) {
	    p = mName; p+= sl;
	    p--;
	    while (sl && ((*p == ' ') || (*p == '\t'))) { *p ='\0'; p--; sl--; }
	}

	sprintf(model, "%s (%s) %s", mName, mType, rev);

	ph_set_model(model);
	kph_dlog_key_value("LONG_MODEL_NAME", model);


	bool mlRev = false;

	p = rev; p += 7;
	char *p2 = strchr(p, '-');
	if (p2) *p2 = '\0';

	float revF = 0.0;

	sscanf(p, "%f", &revF);

	// sprintf(buf, "%s (%f)", p, revF);
	// MessageBox(GetFocus(), p, buf, MB_OK | MB_TOPMOST);
	if (revF >= 14.05) mlRev = true;
	if (mlRev && ph_get_kpi_string("USE_ML", buf)) {
		if (_STRNICMP_("FALSE", buf) == 0) mlRev = false;
		else if (_STRNICMP_("0", buf) == 0) mlRev = false;
	}

	
    int xr, yr;
//
// Get the reference die co-ords
//
	if (phQuery("a", res, sizeof(res)) < 0) return false;


	res[6] = '\0';
	p = &(res[3]);
	yr = atoi(p);
	res[3] = '\0';
	xr = atoi(res);

    ph_set_refCoords(xr, yr);

// Get the chuck temperature.

    int ctemp=25;

	if (phQuery("f1", res, sizeof(res)) < 0) return false;

    p = res;

    if (res[3] == '.') {
        res[3] = '\0';
        ctemp = atoi(res);
    }
    else {
        res[5] = '\0';
        p++;
        ctemp = atoi(p);
        if (res[0] == '-') ctemp *= -1;
    }

    ph_set_chuckTemp(ctemp);

//
// Get the wafer parameters
//

	if (phQuery("G", res, sizeof(res)) < 0) return false;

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

//
// Now Check the multi-die portion of the string.
//
	if (*p == '0') { // Single die.
        ph_make_offset_table(1);
	}
	else if (*p == '1') { // standard multiDie with location code.
		int mode, loc, ch2loc;

        p++;
		mode = (int)((*p) - '0');
		p++;
		
		strncpy(buf, p, 2);
		buf[2] = '\0';
		loc = atoi(buf);
		p+= 2;

		if (*p == '0') ch2loc = 0;
		else ch2loc = 1;


		switch (mode) {
		case 2 : 
			if (ch2loc) loc += 4;
			switch (loc) {
			case 1: 
				ph_set_dieConfig(DI_2_DIAG_TL); 
				ph_make_offset_table(2, 1, -1);
				break;
			case 2: 
				ph_set_dieConfig(DI_2_VERT_T);  
				ph_make_offset_table(2, 0, -1);
				break;
			case 3: 
				ph_set_dieConfig(DI_2_DIAG_TR); 
				ph_make_offset_table(2, -1, -1);
				break;
			case 4: 
				ph_set_dieConfig(DI_2_HORZ_R); 
				ph_make_offset_table(2, -1, 0);
				break;
			case 5: 
				ph_set_dieConfig(DI_2_DIAG_BR); 
				ph_make_offset_table(2, -1, 1);
				break;
			case 6:
				ph_set_dieConfig(DI_2_VERT_B); 
				ph_make_offset_table(2, 0, 1);
				break;
			case 7: 
				ph_set_dieConfig(DI_2_DIAG_BL); 
				ph_make_offset_table(2, 1, 1);
				break;
			case 8: 
				ph_set_dieConfig(DI_2_HORZ_L); 
				ph_make_offset_table(2, 1, 0);
				break;
			case 11:
				ph_make_offset_table(2, -2, -1);
				break;
			case 12:
				ph_make_offset_table(2, -2, 1);
				break;
			case 13:
				ph_make_offset_table(2, 2, 1);
				break;
			case 14:
				ph_make_offset_table(2, 2, -1);
				break;
			case 15:
				ph_make_offset_table(2, 1, -2);
				break;
			case 16:
				ph_make_offset_table(2, -1, -2);
				break;
			case 17:
				ph_make_offset_table(2, -1, 2);
				break;
			case 18:
				ph_make_offset_table(2, 1, 2);
				break;
			default :
				break;
			}
			break; // case 2

		case 3:
			switch (loc) {
			case 9: 
				ph_make_offset_table(3, 1, 0, 2, 0);
				break;
			case 10: 
				ph_make_offset_table(3, 0, 1, 0, 2);
				break;
			default:
				break;
			}
			break; // case 3

		case 4:
			switch (loc) {
			case 9: 
				ph_set_dieConfig(DI_4_HORZ_L); 
				ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);
				break;
			case 10: 
				ph_set_dieConfig(DI_4_VERT_B); 
				ph_make_offset_table(4, 0, 1, 0, 2, 0, 3);
				break;
			case 16: 
				ph_set_dieConfig(DI_4_VERT_T); 
				ph_make_offset_table(4, 0, -1, 0, -2, 0, -3);
				break;
			case 18: 
				ph_set_dieConfig(DI_4_HORZ_R); 
				ph_make_offset_table(4, -1, 0, -2, 0, -3, 0);
				break;
				// The following are taken from GPIB manual Ref: 3297-420003-28, Dec 15 2005, pg 20, 21
			case 25: 
				ph_make_offset_table(4, 1, 0, 0, -1, 1, -1);
				break;
			case 26: 
				ph_make_offset_table(4, 0, -1, 1, 0, 1, -1);
				break;
			case 27: 
				ph_make_offset_table(4, 1, 0, 0, 1, 1, 1);
				break;
			case 28: 
				ph_make_offset_table(4, 0, 1, 1, 0, 1, 1);
				break;
			case 29: 
				ph_make_offset_table(4, -1, 0, 0, -1, -1, -1);
				break;
			case 30: 
				ph_make_offset_table(4, 0, -1, -1, 0, -1, -1);
				break;
			case 31: 
				ph_make_offset_table(4, -1, 0, 0, 1, -1, 1);
				break;
			case 32: 
				ph_make_offset_table(4, 0, 1, -1, 0, -1, 1);
				break;
			case 33: 
				ph_make_offset_table(4, 1, -1, 2, -2, 3, -3);
				break;
			case 34: 
				ph_make_offset_table(4, 1, 1, 2, 2, 3, 3);
				break;
			case 35: 
				ph_make_offset_table(4, -1, -1, -2, -2, -3, -3);
				break;
			case 36: 
				ph_make_offset_table(4, -1, 1, -2, 2, -3, 3);
				break;
			default :
				break;
			}

			break; // case 4

		case 8:
			switch (loc) {
			case 15: 
				ph_set_dieConfig(DI_8_VERT_B); 
				ph_make_offset_table(8, 0, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7);
				break;
			case 17: 
				ph_set_dieConfig(DI_8_HORZ_L); 
				ph_make_offset_table(8, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0);
				break;
			case 19: 
				ph_set_dieConfig(DI_8_HORZ_R); 
				ph_make_offset_table(8, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7, 0);
				break;
			case 20: 
				ph_set_dieConfig(DI_8_VERT_T); 
				ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7);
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

	}  // end else if *p == '1'
	else { // Free form multiDie, need to check command "G#003"
        int i, nX, nY, xSign = 1, ySign = 1, cX, cY, nSites;
        char tmpCoord[32];
        bool horz=true;
		
		if (mlRev) {
			char mlBuf[2048]; // Plenty of space for 256 sites.

			if (phQuery("ML", mlBuf, sizeof(mlBuf)) < 0) return false;

			p = mlBuf;
			nSites = ML2INT(p); p+= 2;

#if 0
			char msgHdr[256], msgBdy[256];
			sprintf(msgHdr, "ML SITE COUNT");
			sprintf(msgBdy, "Sites = %d", nSites);
	                MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif

			ph_init_offset_table(nSites);

			for (i = 0; i < nSites; i++) {
				cX = ML2INT(p); p += 2;
				cY = ML2INT(p); p += 2;
#if 0
				sprintf(msgHdr, "ML SITE %d", i);
				sprintf(msgBdy, "X Offset = %d\r\nY Offset = %d", cX, cY);
	                	MessageBox(GetFocus(), msgBdy, msgHdr, MB_OK | MB_TOPMOST);
#endif
				ph_set_xy_offset(i, cX, cY);
			}
			

		}
		else {
			
			if (phQuery("G#003", res, sizeof(res)) < 0) return false;
			p = res;
			
			if (*p != 'F') return false; // Somehow we got to free form and are wrong.
			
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
			
			nSites = nX * nY;
			
			ph_init_offset_table(nSites);
			ph_set_xy_offset(0, 0, 0);
			
			for (i=1; i<nSites; i++) {
				if (horz == true) {
					cX = i%nX;
					cY = (int)(i/nX);
				}
				else {
					cX = (int)(i/nY);
					cY = i%nY;
				}
				
				ph_set_xy_offset(i, (cX*xSign), (cY*ySign));
			}
		}
		
		
		
    }

//
// GIL UPDATE 28 Jan 2003 : Added code to retrieve the center x and y
//

//JR 5/22/06  - Only do if USE_ML is TRUE
	if(mlRev == true)
	{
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
	    }
	    else {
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

	
//
// END GIL UPDATE 28 Jan 2003
// 
//
// Send Test Start signal to indicate Start button has been pressed.
//

    if (ph_autoStart()) phWrite("T"); // Send 'T' for Test Start. kph_DevReady() will check for this.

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


kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
	int spoll;
	static char buf[512], *p;
    static int spollCount = 0;
	

	spoll = ph_directRSP();
    if ((spoll & SRQ_VALID) != SRQ_VALID) {
        // This ph_serial_poll() does an ibwait, which is helpful to
        // insure the device waits long enough for an answer from
        // the prober.
        spoll = ph_serial_poll();
    }

    if ((spoll & SRQ_VALID) != SRQ_VALID) {
		if (!m_AutoRestartAttempt) return DEV_NOT_READY;
        spollCount++;
            // If the number of attempts to communcate with the prober results
            // in no responce more than masxSpollCount times, then send the "T" command
            // to start testing. This command responds with the Z status
            // of the prober over serial poll, and thus should allow for the
            // prober and tester to sync up if the tester misses the LOT START
            // or WAFER START serial poll from the prober.
            //
        if ((spollCount > maxSpollCount) && (ph_EOW() == false)) {
            spollCount = 0;
			if (!m_inProbeWaitPhase) {
				clearGPIB_buffer(); // clear all info before SRQ 49/51
				phWrite("T"); // Send test start signal.
			}
        }
        return DEV_NOT_READY;
    }

    spollCount = 0; // Reset here as we have a serial poll.

	switch (spoll) {

		case SRQ_CONT_FAIL_ERROR :
			m_inProbeWaitPhase =true;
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
			return DEV_NOT_READY;
			break;

		case SRQ_FIRST_WAFER :
			m_inProbeWaitPhase =false;
			return DEV_START_OF_LOT;
			break;

		case SRQ_LOT_END :
			m_inProbeWaitPhase =false;
			return DEV_END_OF_LOT;
			break;

		case SRQ_Z_UP_COMPLETE :
		case SRQ_INDEX_COMPLETE :
		case SRQ_TEST_PREP_COMPLETE :
		case SRQ_MANUAL_TEST :
		case SRQ_FAILMORE :
			break;

		case SRQ_TEST_FIRST_DIE :
			m_inProbeWaitPhase =false;
            phWrite("T"); // Send 'T' for Test Start. Next pass through will check for contact.
			return DEV_NOT_READY;
			// return DEV_START_OF_WAFER;
			break;

		case SRQ_END_WAFER :
			m_inProbeWaitPhase =false;
			phWrite("U");
#ifndef KALOS_KPH_MODE
			m_isEow = true;
#endif
			return DEV_END_OF_WAFER;
			break;

		case SRQ_TEST_PREP_ERROR :
			m_inProbeWaitPhase =false;
            // T command returned 51 => Z seperate, so send Z command
            phWrite("Z");
			return DEV_NOT_READY;
			break;

		case SRQ_RECEIVED_PASS :
		case SRQ_RECEIVED_FAIL :
			m_inProbeWaitPhase =false;
			if (ph_sitesFailed() == true) phWrite("r");
			else phWrite("Q");
			return DEV_NOT_READY;
			break;

//		case SRQ_PRINTER_OK :
//			break;

        default: 
            return DEV_NOT_READY;
            break;
		}


			m_inProbeWaitPhase =false;
//
// If we get this far, then should be ready to test.
//
// Get the on-wafer codes.
//

    if (phQuery("O", buf, sizeof(buf)) < 0) {
        return DEV_COMM_ERROR;
    }

	int i;
	char mask;

	p = buf;

	for (i = 0, mask=0x01; i < numDuts; i++, mask<<=1) {
		if (mask & 0x10) {
			mask = 0x01;
			p++;
		}

        if (*p & mask) {
            activeDuts[i] = 1;
		}
	}


    if (phQuery("A", buf, sizeof(buf)) < 0) {
        return DEV_COMM_ERROR;
    }

	int curX = 0, curY = 0;

	if (scan_xy_string(buf, &curX, &curY)) ph_set_xy(curX, curY);
	else return DEV_NOT_READY;
    return DEV_READY;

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


char *tel_bin_to_str(int bin, char *str)
{
    static char binStr[9];
	unsigned char maskChar = 0x40;
	unsigned int sendBin = 0;

    binStr[8] ='\0';

	if (m_binaryBinning) {
		if (bin > 255) maskChar = 0x00;
		else sendBin = bin;
	    if ((bin < 0) || (bin > 255)) sendBin = 0;
	}
	else { // Parallel mode.
		if (bin > 31) maskChar = 0x00;
		else sendBin = 0x01 << bin; // Create single line bin
	    if ((bin < 0) || (bin > 31)) sendBin = 0;
	}

	for(unsigned int i=0; i<8; i++, sendBin >>= 4) {
		binStr[i] = (maskChar | (sendBin & 0x0F));
	}

    if (str != NULL) {
        strncpy(str, binStr, 9);
        return str;
    }
    return str;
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

kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
	int i, j, ec, probeSite;
	static char buf[2048], *p;
	static int multPoff = (8*4);
    static char b1[9], b2[9], b3[9], b4[9];

    if (nDuts == 1) {
		if (!m_passFailOnly) {
			sprintf(buf, "C%c%s", 0x40, tel_bin_to_str((m_binHardBin ? hardBin[0] : softBin[0]), b1));
		}
		else {
			sprintf(buf, "c%c", 0x40); // Small "c" to indicate Pass/Fail binning.
		}
        if ((activeDuts[0] < 1) || (isPass[0] < 1)) buf[1] |= 0x01;
        phWrite(buf);
        return K_OKAY;
    }
//
// From here on it is for multi-site.
//
    j = (int)(nDuts/4); // Get the main count.
    ec = nDuts % 4;
    if (ec) j++; // Add 1 if remainders

	if (!m_passFailOnly) buf[0] = 'C';
	else                 buf[0] = 'c';

   	p = buf;
    p++; // Bypass "C" command.
    probeSite = 0;

    int bins[4], ii;

    for (i = 0; i < j; i++, p += multPoff) {
        *p = 0x40;
        for (ii = 0; ii < 4; ii++, probeSite++) {
			if (probeSite >= nDuts) bins[ii] = 256;
            else {
                if (isPass[probeSite] < 1) *p |= (0x01 << ii);
				bins[ii] = (m_binHardBin ? hardBin[probeSite] : softBin[probeSite]); 
			}
        }
        p++;
		if (!m_passFailOnly) {
			sprintf(p, "%s%s%s%s", 
				tel_bin_to_str(bins[0], b1),
	            tel_bin_to_str(bins[1], b2),
			    tel_bin_to_str(bins[2], b3),
		        tel_bin_to_str(bins[3], b4));
		}
    }

    phWrite(buf);

    return K_OKAY;

} // SendBinInfo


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


int tel_ChuckUp(void)
{
    if (phWrite("Z") < 0) {
        return K_DEV_COMM_ERR;
    }
	return K_OKAY;
	
} // end tel_ChuckUp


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

int tel_ChuckDown(void)
{
    if (phWrite("D") < 0) {
        return K_DEV_COMM_ERR;
    }
	return K_OKAY;
	
} // end tel_ChuckDown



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
int tel_UnloadWafer(void)
{

	if (phWrite("U") < 0) return K_DEV_COMM_ERR;

	return K_OKAY;
	
} // end tel_UnloadWafer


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
int tel_GetCurrentWafer(void)
{
	char buf[256], *p;
    int i, waf = 0;  //len was defined in orginal code
	bool waf_sl_val = false;  //JR 5/22/06  return slot number if no ECR

// The following wafer lot strings can be used to extract wafer number
// 5038035-03E7:
// lllllll-wwpp
// where:
// lllllll-  lot name
// ww        wafer number
// pp        parity chech
// The second format:
// F614901402E7
// llllllllwwpp
// where:
// llllllll  lot name (in particular m is the manufacturer idenfifier)
// ww        wafer number
// pp        parity chech
//

    if (phQuery("n", buf, sizeof(buf)) < 0) {
        return K_DEV_COMM_ERR; // Use OCR
    }

//JR 5/22/06	
	// **** Need to make sure name is not all spaces ****
	// default TelP8 lot name is 20 spaces which indicates no OCR.
	// NOTE: Setting ph_set_lotName() with spaces will over write operator input.
    
	if(strncmp(buf, "                    ",20) !=0)  //if not a string with 20 spaces
	{
		waf_sl_val = false; //dont assign the slot# to the waf#

		//look for '-' to find the lllllll-wwpp otherwise use llllllllwwpp
//JR 5/22/06		
		if ((p = strchr(buf, '-')) != NULL) {
			*p = '\0';
			p++;
			p[2] = '\0'; // Need to remove checksum at end.
			waf = atoi(p);
		}
		else
		{ 
			i = strlen(buf);
			if (i > 0) {
			    p = &buf[i];
			    p-=2; *p ='\0'; // Terminate the parity.
			    p-=2; // go to the waf number
			    waf = atoi(p);
                        }
		}
	
//JR 5/22/06		
	}
	else
	{
		waf_sl_val = true;//assign the slot# to the waf#
	}
//JR 5/22/06

	// Get the cassette slot number now.
#if 1
	if (phQuery("S", buf, sizeof(buf)) < 0) return K_DEV_COMM_ERR;
	char slotBuf[8], wafRem[8], cas1, cas2;
	slotBuf[0] = buf[0]; slotBuf[1] = buf[1]; slotBuf[2] = '\0';
	wafRem[0] = buf[2]; wafRem[1] = buf[3]; wafRem[2] = '\0';
	cas1 = buf[4];
	cas2 = buf[5];

	int cas = 0;
	if (cas1 == '2') cas = 1;
	else if (cas2 == '2') cas = 2;

	int sl = atoi(slotBuf);
	ph_set_cassette_slot(cas, sl);

	int wr = atoi(wafRem);

	ph_set_numWafers(wr);

//JR 5/22/06
	if(waf_sl_val) { waf = sl; }  	//if no waf# read in OCR use slot num  
//JR 5/22/06
#else
	if (phQuery("d", buf, sizeof(buf)) < 0) return K_DEV_COMM_ERR;

	int len = strlen(buf);
	int nCass = (int) len/26;
	int j;
	p = buf;
	p++;

	for (j = 0; j < nCass; j++) {
		i = 0;
		while ((i < 25) && (*p != '2')) { i++; p++; }
		if (*p == '2') {
			ph_set_cassette_slot(j, i);
		}
		else p++; // Go past cassette number
	}
#endif
	
    return waf;
} // end DLGetCurrentWafer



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
char *tel_GetCurrentWaferID(char *buf)
{
    static char lotNameBuffer[32];
    static char wafFailed[] = "Unknown Wafer";
    char *lotName, *p;

    memset(lotNameBuffer, 0, sizeof(lotNameBuffer));

	// Query Tel for Wafer ID.
    if (phQuery("n", lotNameBuffer, (sizeof(lotNameBuffer)-1)) < 0) {
        return wafFailed;
    }

    lotName = lotNameBuffer;
    while ((*lotName == ' ') || (*lotName == '\t')) lotName++;
    
    // Dont read lot, use what is passed in.
    if (strlen(lotName) < 1) return buf;

    strcpy(buf, lotName); // Copy the origional first.

	// Determine if response is in format "waferID-waferNum" or "waferID".
	//	This can be determined by checking for '-'.
    p = strchr(lotName, '-');
	if (p != NULL) {
		// found a valid lotname.
		*p = '\0';
		ph_set_lotName(lotName);
	} else {

		// **** Need to make sure name is not all spaces ****
		// default TelP8 lot name is 20 spaces which indicates no OCR.
		// NOTE: Setting ph_set_lotName() with spaces will over write operator input.
		int i;
		for (i = 0; i < (int) strlen(lotName); i++) {
			if (lotName[i] != ' ') {
				// found a valid lotname.

//***  modified by JR for STM 8/2/04
//*** if no "-" in lot name terminate parity and waf#

				i = strlen(lotName);
				p = &lotName[i];
				p-=2; 
				*p ='\0'; // Terminate the parity.
				p-=2; // go to the waf number
				*p ='\0'; // Terminate the wafernum.

//*** 

				ph_set_lotName(lotName);
				break;
			}
		}
	}

	return buf;
} // end DLGetCurrentWaferID



bool scan_xy_string(char *xyStr, int *x, int *y)
{
	if (!xyStr) return false;

	int len = strlen(xyStr);

	if (len < 6) return false;

	char xS[32], yS[32], *p;

	strcpy(xS, xyStr);
	p = xS;

	if ((*p == '-') || (*p == '+')) p++;

	p+= 3;

	strcpy(yS, p);
	*p = '\0';

	*x = atoi(xS);
	*y = atoi(yS);

	return true;
}


/******************************************************************************\
*
*    FUNCTION:	tel_SetAlarm
*
*    PURPOSE:	Set Alarm on Prober	
*    
*    INPUTS:	None
*
*    RETURNS:	K_OKAY, K_ERROR
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

// added for alarm, May 25,2004

int tel_SetAlarm(void)
{
    if (phWrite("e") < 0) {
        return K_DEV_COMM_ERR;
    }

    return K_OKAY;
	
} // end tel_SetAlarm

int tel_ClearAlarm(void)
{
	clearGPIB_buffer();
    if (phWrite("T") < 0) {
        return K_DEV_COMM_ERR;
    }

    return K_OKAY;
}
