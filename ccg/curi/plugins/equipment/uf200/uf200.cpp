//
// UF200.cpp : Defines the initialization routines for the DLL.
//

#define MAX_STR 256

#ifdef KALOS_KPH_MODE

#include <kph.h>

int uf200_ChuckUp(void);
int uf200_ChuckDown(void);
int uf200_LoadWafer(void);
int uf200_SetXY(int x, int y);
int uf200_UnloadWafer(void);
int uf200_GetCurrentWafer(void);
char *uf200_GetCurrentWaferID(char *wafID);
int uf200_GetXY(void);
int uf200_ChuckStatus(void);
int GetOnwaferInfo(int numDuts, int *activeDuts);
int uf200_parse_wafer_id_and_lot(void);

int waferNumber = 1;
char waferID[MAX_STR];
bool waferInfoSet = false;
bool autoSplitLotID = true;

#else // (!defined(KALOS_KPH_MODE) && (defined(WIN32) || defined(_WINDOWS)))

// #define SHOW_DEBUG_BINNING
// #define _USING_EPEE_FOR_DEBUG_
#include <kph2curi_helper.h>


#include <iostream>


#define kph_initialize    theHandler::kph_init
#define kph_start         theHandler::kph_go
#define kph_DevReady      theHandler::kph_isReady
#define kph_SendBinInfo   theHandler::kph_binOut
#define uf200_SetXY       theHandler::kph_goto_XY
#define uf200_ChuckUp     theHandler::connectDevice
#define uf200_ChuckDown   theHandler::disconnectDevice
#define uf200_ChuckStatus theHandler::deviceConnected

// Must add these to the callbacks.
#define GetOnwaferInfo    theHandler::h_GetOnwafer
#define uf200_GetCurrentWafer    theHandler::h_GetCurrentWafer
#define uf200_GetCurrentWaferID    theHandler::v_GetCurrentWaferID
#define uf200_parse_wafer_id_and_lot theHandler::v_parseInfo
#define uf200_LoadWafer    theHandler::h_LoadWafer
#define uf200_UnloadWafer    theHandler::h_unloadWafer


class theHandler : public kph_helper {
private:
    int waferNumber;
    // std::string waferID;
    char waferID[MAX_STR];
    bool waferInfoSet;
    bool autoSplitLotID;


public:
    theHandler(curi::plugins::equipment_controller& ctrl, const std::string& name, const std::string& rev) : kph_helper(ctrl, name, rev)
    { waferNumber = 1; waferInfoSet = false; /* waferID = "notSet"; */ strcpy(waferID, "TRIAL"); autoSplitLotID = false; }
    kph_return kph_init(void);
    kph_return kph_go(void);
    kph_DevEvent kph_isReady(int numDuts, int *activeDuts);
    kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);


    int kph_goto_XY(int x, int y);
    int connectDevice(void);
    int disconnectDevice(void);
    int deviceConnected(void);
    bool getFirstSiteCoOrdinates(long& x, long& y, long& z);
    // Must fix these later.
    int h_GetOnwafer(int numDuts, int *activeDuts);
    int h_GetCurrentWafer(void);
    char *v_GetCurrentWaferID(char *wafID);
    int v_parseInfo(void);
    int h_LoadWafer(void);
    int h_unloadWafer(void);

    bool onLotStart(std::string& lotID, long& lotNumber) {
        if (!waferInfoSet) return false;
        lotID = waferID;
        lotNumber = waferNumber;
        return true;
    }

    bool onMapStart(std::string& mapID, long& mapNumber) {
        if (!waferInfoSet) return false;
        mapID = waferID;
        mapNumber = waferNumber;
        return true;
    }

};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    theHandler *handler = new theHandler(ctrl, "TSK_Series", "4.1");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

#endif

// #define SHOW_EXTRA_INFO

#ifdef SHOW_EXTRA_INFO
#include <iostream>
#endif

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ****************************************************************
//              Global Variables & functions used by this Interface
// ****************************************************************

#ifdef KALOS_KPH_MODE
#define SRQ_VALID                     0x40
#endif // This is declared in kph2curi_helper.h now

#define SRQ_GPIB_INIT_DONE            0x40
#define SRQ_ABS_XY_TRAVEL_DONE        0x41
#define SRQ_COORD_TRAVEL_DONE         0x42
#define SRQ_Z_UP_DONE                 0x43
#define SRQ_Z_DOWN_DONE               0x44
#define SRQ_MARKING_DONE              0x45
#define SRQ_WAFER_LOAD_DONE           0x46
#define SRQ_WAFER_UNLOAD_DONE         0x47
#define SRQ_UNUSED1                   0x48
#define SRQ_UNUSED2                   0x49
#define SRQ_OUT_OF_PROBE_AREA         0x4A
#define SRQ_PROBE_INIT_DONE           0x4B
#define SRQ_ERROR                     0x4C
#define SRQ_INDEX_SETTING_DONE        0x4D
#define SRQ_PASS_COUNT_UP_DONE        0x4E
#define SRQ_FAIL_COUNT_UP_DONE        0x4F
#define SRQ_WAFER_COUNT               0x50
#define SRQ_MANUAL_UNLOAD             SRQ_WAFER_COUNT
#define SRQ_WAFER_END                 0x51
#define SRQ_CASSETTE_END              0x52
#define SRQ_UNUSED3                   0x53
#define SRQ_ALLIGN_REJECT_ERROR       0x54
#define SRQ_STOP_CMD_RCVD             0x55
#define SRQ_PRINT_CMD_RCVD            0x56
#define SRQ_WARNING_ERROR             0x57
#define SRQ_TEST_START                0x58
#define SRQ_NEEDLE_CLEAN_DONE         0x59
#define SRQ_PROBE_STOP                0x5A
#define SRQ_PROBE_START               0x5B
#define SRQ_Z_UP_DOWN_DONE            0x5C
#define SRQ_HOT_CHUCK_CMD_RCVD        0x5D
#define SRQ_LOT_DONE                  0x5E
#define SRQ_UNUSED4                   0x5F
#define SRQ_UNUSED5                   0x60
#define SRQ_UNUSED6                   0x61
#define SRQ_CMD_NORM_DONE             0x62
#define SRQ_CMD_ABNORM_DONE           0x63
#define SRQ_TEST_DONE_RCVD            0x64
#define SRQ_EM_RCVD                   0x65
#define SRQ_UNUSED7                   0x66
#define SRQ_MAP_DATA_DNLD_NORM        0x67
#define SRQ_MAP_DATA_DNLD_ABNORM      0x68
#define SRQ_NEEDLE_HIGHT_ADJUST       0x69
#define SRQ_UNUSED8                   0x6A
#define SRQ_BIN_UPLOAD_START          0x6B
#define SRQ_BIN_UPLOAD_END            0x6C
#define SRQ_J2_RCVD                   0x6D
#define SRQ_NEEDLE_MARK_OK            0x6E
#define SRQ_NEEDLE_MARK_NG            0x6F
#define SRQ_UNUSED9                   0x70
#define SRQ_REALIGN_DONE              0x71
#define SRQ_NDL_ALIGN_NORM_DONE       0x72
#define SRQ_NDL_ALIGN_ABNORM_DONE     0x73
#define SRQ_CHUCK_HIGHT_DONE          0x74
#define SRQ_CONT_FAIL_ERROR           0x75
#define SRQ_WAFER_LOAD2_DONE___       0x76
#define SRQ_ERROR_RECOVER_DONE        0x77
#define SRQ_START_NORM_DONE           0x78
#define SRQ_START_ABNORM_DONE         0x79
#define SRQ_PROB_MARK_INSP_DONE       0x7A
#define SRQ_FAIL_MARK_INSP_DONE       0x7B

// device states
typedef enum _device_states {
    ALIGNING_WAFER,
    POSITIONING_DIE,
    UNLOADING_WAFER,
    DEVICE_ERROR,
    DEVICE_TESTING
} DEVICE_STATES;

static int      g_deviceState=DEVICE_ERROR; // initial state in device state map

#define CHUCK_DOWN 0
#define CHUCK_UP   1
int chuck_stat = CHUCK_DOWN;


struct kuData {
    //#ifdef _USING_EPEE_FOR_DEBUG_
    //  char waferName[11]; // epee bug has this at 11, not 12
    //#else
    char waferName[12];
    //#endif
    char waferSize;
    char orFlatAngle[3];
    char xAxis[5];
    char yAxis[5];
    char xTheta[4];
    char yTheta[4];
    char xStart[5];
    char yStart[5];
    char alignAxis;
    char chipSizeCheck;
    char xAlignSize;
    char yAlignSize;
    char probeSize[4];
    char TargetSense;
    char TargetPosX1[3];
    char TargetPosX2[3];
    char TargetPosY1[3];
    char TargetPosY2[3];
    char standardChipX[3];
    char standardChipY[3];
    char TargetPatternCheck;
    char RefChipX[3];
    char RefChipY[3];
    char orFlatSelect;
    char numFlat;
    char orFlatPos;
    char probeAreaSel;
    char edgeCorrect[3];
    char sampleProbe;
    char sampleStep1X[3];
    char sampleStep1Y[3];
    char sampleStep2X[3];
    char sampleStep2Y[3];
    char sampleStep3X[3];
    char sampleStep3Y[3];
    char sampleStep4X[3];
    char sampleStep4Y[3];
    char sampleStep5X[3];
    char sampleStep5Y[3];
    char sampleStep6X[3];
    char sampleStep6Y[3];
    char sampleStep7X[3];
    char sampleStep7Y[3];
    char sampleStep8X[3];
    char sampleStep8Y[3];
    char passNet[5];
    char illumMode;
    char startPosi;
    char microPosi;
    char alighAxis;
    char autoFocus;
    char xDieGroupSize;
    char yDieGroupSize;
    char monitorChipX;
    char monitorChipY;
    char monitorSizeChipX[4];
    char monitorSizeChipY[4];
    char multiChip;
    char multiLocation[2];
    char unloadStop;
    char stopCounter[2];
    char testRejectCassette;
    char alignRejectCassette;
    char continProcess;
#ifdef _MANUAL_NOT_WRONG_
    char continProcess2;
#endif
    char continPreset[3];
    char skipChipRow[2];
    char checkBackCount;
    char rejectWaferCount;
    char polishAfterCheckBack;
    char polish;
    char zCount[2];
    char chipCount[4];
    char waferCount[2];
    char overDrive[3];
    char totalCount[4];
    char hotChuck[3];
    char presetX[2];
    char presetY[2];
};

bool _doCatWithBin = true;
bool _softBin = true;
int _catMode = 0;
// ****************************************************************
//              REQUIRED Device Library Exported Routines
// ****************************************************************

/******************************************************************************\
*
*   FUNCTION:   ia_init_ph
*
*   PURPOSE:    init the prober
*
*   INPUTS:
*
*   RETURNS:    K_OKAY
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/


kph_return kph_initialize(void) {

#ifdef KALOS_KPH_MODE

    ia_set_ChuckUp_func           (uf200_ChuckUp);
    ia_set_ChuckDown_func         (uf200_ChuckDown);
    ia_set_LoadWafer_func         (uf200_LoadWafer);
    ia_set_UnloadWafer_func       (uf200_UnloadWafer);
    ia_set_GetCurrentWafer_func   (uf200_GetCurrentWafer);

    ia_set_SetXY_func             (uf200_SetXY);
    ia_set_ChuckStatus_func       (uf200_ChuckStatus); //Interactive WMAP

    ia_set_GetCurrentWaferID_func (uf200_GetCurrentWaferID);

#endif
    // Must implement this in kph2curi_helper class...

    ph_sync_autoDec(true);

    return 1;
}



kph_return kph_start(void)
{
    char str[10];
    char buf[MAX_STR];
    clearGPIB_buffer();

    _softBin = true;
    if (ph_get_kpi_string("BIN_TYPE", buf)) {
        if      (_STRNICMP_("hard", buf) == 0) _softBin = false;
        else if (_STRNICMP_("1", buf) == 0) _softBin = false;
    }

    if (ph_get_kpi_string("AUTOSPLIT_LOTID", buf)) {
        if      (_STRNICMP_("true", buf) == 0) autoSplitLotID = true;
        else if (_STRNICMP_("yes", buf) == 0) autoSplitLotID = true;
        else if (_STRNICMP_("1", buf) == 0) autoSplitLotID = true;
        else if (_STRNICMP_("false", buf) == 0) autoSplitLotID = false;
        else if (_STRNICMP_("no", buf) == 0) autoSplitLotID = false;
        else if (_STRNICMP_("0", buf) == 0) autoSplitLotID = false;
    }

    _doCatWithBin = true;
    if (ph_get_kpi_string("BIN_WITH_CATEGORY", buf)) {
        if      (_STRNICMP_("false", buf) == 0) _doCatWithBin = false;
        else if (_STRNICMP_("0", buf) == 0) _doCatWithBin = false;
    }

    _catMode = 0; // set default category mode
    if (ph_get_kpi_string("CATEGORY_DATA", buf)) {
        if      (_STRNICMP_("BINARY_MODE_0", buf) == 0) _catMode = 0; // binary: <64 bins
        else if (_STRNICMP_("BINARY_MODE_1", buf) == 0) _catMode = 1; // binry: 64+ bins
        else if (_STRNICMP_("16_BIT", buf) == 0) _catMode = 2; // 16 bit category data
        else if (_STRNICMP_("32_BIT", buf) == 0) _catMode = 3; // 32 bit category data
    }

    // request user defined prober ID
    if (phQuery("B", buf, 11) < 1) return false;

    if (strlen(buf) < 2) strcpy(buf, "BUF200"); // For older equipment

    char *p = buf;
    p++; // Get rid of Starting B response
    ph_set_model(p);

    buf[0] = '\0'; // Reset for next data.

    // the following parameters require reading back the settings on the prober
    if (phQuery("ku", buf, MAX_STR) < 1) return false;

    struct kuData *ku;

    ku = (struct kuData *) (buf+2); // buf+2 bypasses ku response.

    //    strncpy(str, buf+UF200_FLAT_INDEX, 3);

    strncpy(str, ku->orFlatAngle, 3);
    str[3] = '\0';

    kph_dlog_key_value("WAFER_FLAT_LOC", str);

    char tmp_buf[1024];

    sprintf(tmp_buf, "FLAT : %s,", str);

    char oBuf[256];
    if (ph_get_kpi_string("ORIGIN", oBuf) == true) {
        if (_STRNICMP_("ORIGIN_TOP_LEFT", oBuf) == 0)
            ph_set_origin(ORIGIN_TOP_LEFT);
        else if (_STRNICMP_("ORIGIN_TOP_RIGHT", oBuf) == 0)
            ph_set_origin(ORIGIN_TOP_RIGHT);
        else if (_STRNICMP_("ORIGIN_BOTTOM_LEFT", oBuf) == 0)
            ph_set_origin(ORIGIN_BOTTOM_LEFT);
        else if (_STRNICMP_("ORIGIN_BOTTOM_RIGHT", oBuf) == 0)
            ph_set_origin(ORIGIN_BOTTOM_RIGHT);
        else
            ph_set_origin(ORIGIN_TOP_LEFT);
    }
    else {
        ph_set_origin(ORIGIN_TOP_LEFT);  // this parameter is not a readable from UF200
    }

	long xfTrans = 1, yfTrans = 1;

    switch (atoi(str))
    {
    case 0:   ph_set_waferFlat(FLAT_TOP);
		xfTrans = 1;
		yfTrans = 1;
        //            ph_set_xy_translation(1, 1);
        break; //multiplier for all co-ords
    case 90:  ph_set_waferFlat(FLAT_RIGHT);
		xfTrans = 1;
		yfTrans = -1;
        //            ph_set_xy_translation(-1, 1);
        break; //multiplier for all co-ords
    case 180: ph_set_waferFlat(FLAT_BOTTOM);
		xfTrans = -1;
		yfTrans = -1;
        //            ph_set_xy_translation(1, -1);
        break; //multiplier for all co-ords
    case 270: ph_set_waferFlat(FLAT_LEFT);
        //            ph_set_xy_translation(1, 1);
		xfTrans = -1;
		yfTrans = 1;
        break; //multiplier for all co-ords
    default:  ph_set_waferFlat(FLAT_UNDEFINED); break;
    }

    //            ph_set_xy_translation(1, -1);

    //    ph_set_origin(ORIGIN_BOTTOM_LEFT); // this parameter is not a readable from UF200
    //    ph_set_origin(ORIGIN_TOP_RIGHT); // this parameter is not a readable from UF200
    char wafSize = ku->waferSize;

    //    switch ((buf[UF200_WAFER_SIZE_INDEX]))
    switch (wafSize)
    {
    case '4':   ph_set_waferSize(WAFER_SIZE_4); break;
    case '5':   ph_set_waferSize(WAFER_SIZE_5); break;
    case '6':   ph_set_waferSize(WAFER_SIZE_6); break;
    case '8':   ph_set_waferSize(WAFER_SIZE_8); break;
    case '9':   ph_set_waferSize(WAFER_SIZE_4_5); break;
    default:  ph_set_waferSize(WAFER_SIZE_UNDEFINED); break;
    }

    int xIdx, yIdx;
    strncpy(str, ku->xAxis, 5);
    str[5] = '\0';
    xIdx = atoi(str);  // X index in um

    strncpy(str, ku->yAxis, 5);
    str[5] = '\0';
    yIdx = atoi(str);  // Y index in um

    ph_setDieSize(xIdx, yIdx);


    strncpy(str, ku->multiLocation, 2);
    str[2] = '\0';

    char tbuf[MAX_STR];

    if (phQuery("H", tbuf, 11) > 0) //get multi loc code from H command
    {  //tbuf[0] will contain "H" for response to H command, first valid value is at tbuf[1]
        str[0] = tbuf[1];//copy first code val
        str[1] = tbuf[2];//copy second code val
        str[2] = '\0';
    }

    // ph_set_prober_code() will scan the xml file listed in
    // EQUIPMENT_SETTINGS.
    // EQUIPMENT_SETTINGS is assigned using the new function:
    // bool ph_get_kpd_string(char *key, char *str);
    //
    // This function searches the kpj file first, if the key is not
    // found in the kpj file, then the kalos_production.ini is scanned
    // for the key.
    //
    // For the UF200, the installer will add to the [UF200]
    // EQUIPMENT_SETTINGS = <>\test\deviceIF\uf_series_maps.xml
    //
    // CURI drivers will search the <install>/config directory for this file.
    //
    // The above map will be searched for the prober code, if found, then
    // the x/y offset table will be built from the external file, else we
    // fail
    //
	// Clear translations for multiLot bug. Fixed in CURI, only needed for pre 1.4 CURI releases.
    ph_set_xy_translation(1, 1); 

#if 0
    char kuSite[2];

    kuSite[0] = ku->multiChip;
    kuSite[1] = '\0';
    unsigned int kuVal;
    sscanf(kuSite, "%d", &kuVal);
    if (kuVal < 1) kuVal = 1; // In case of any strange errors or == 0

    ph_set_numSites(kuVal);

    if (kuVal > 1) {
        if (ph_set_prober_code(str) == false) return false;
    }
#else
// Always get sites from xml if sites is not 1.

   if (ku->multiChip == '1') ph_set_numSites(1);
   else {
#if (!defined(KALOS_KPH_MODE) && defined(UF_XML_LOCAL_CODE_FIX))
// ph_set_numSites() is needed to set the passthrough arrays correctly
// in releases earlier than curi v34, once CURI core is updated, this
// workaround can be removed.
        if (ph_set_prober_code(str) == false) return false;
    	ph_set_numSites(ctrl().sitesSupported());
	// We need to rescan the location code so that the new arrays are used.
	// they got reset with the ph_set_numSites() call.
#endif
        if (ph_set_prober_code(str) == false) return false;
   }
#endif

    kph_dlog_key_value("LOC_CODE", str);

    bool l_useProberTranslation = false;
    char otBuf[256];
    memset(otBuf, 0, sizeof(otBuf));

    if (ph_get_kpi_string("Prober Sets Origin Translation", otBuf) == true) {
        if (_STRNICMP_("TRUE", otBuf) == 0) l_useProberTranslation = true;
    }

    if (l_useProberTranslation) {
        ph_set_xy_translation(xfTrans, yfTrans); // must be after the table is created.
    }
//    else {
//        ph_set_xy_translation(1, 1); // must be after the table is created.
//    }

    strncpy(str, ku->hotChuck, 3);
    str[3] = '\0';

    ph_set_chuckTemp((atoi(str)));

    strncpy(str, ku->presetX, 2);
    str[2] = '\0';
    int pX = atoi(str);

    strncpy(str, ku->presetY, 2);
    str[2] = '\0';
    int pY = atoi(str);

    ph_set_presetXY(pX, pY);

    g_deviceState = ALIGNING_WAFER;

    if (ph_autoStart()) {
        if (phQuery("ms", buf, 32) < 1) return false;

        if (buf[2] == 'R') {
            int spoll;
            phWrite("st");
            if ((spoll = ph_serial_poll()) < 0) return false;
            spoll &= SRQ_MASK;
            if (spoll == SRQ_START_ABNORM_DONE) phWrite("D"); // Write Z down and get SRQ back for autoStart
        }
    }

    return true;
}



/******************************************************************************\
*
*   FUNCTION:   ia_DevReady
*
*   PURPOSE:    Check for device to be ready for testing
*
*   INPUTS:     activeDuts
*               array of ints filled in by function indicating which probe sites
*               are ready to test
*
*   RETURNS:    DEV_EVENT code (eg, DEV_READY, DEV_START_OF_WAFER etc.
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
kph_DevEvent kph_DevReady(int numDuts, int *activeDuts)
{
    int spoll = 0;
    static bool firstDie = true;

	// Not sure what this check is about, removing.
#if 0
	if ((g_deviceState == POSITIONING_DIE) && (firstDie == true)) {
        firstDie = false;
        return DEV_READY;
    }
#endif

    if ((spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;

    spoll &= SRQ_MASK;


    if (spoll == SRQ_ERROR) return DEV_NOT_READY; // indicate error

    switch (g_deviceState)
    {
    case ALIGNING_WAFER:

        // wait for a response byte of 0x46 to indicate wafer aligned


        if (spoll == SRQ_ALLIGN_REJECT_ERROR) return DEV_WAFER_ALIGNMENT_ERROR;

        if (spoll == 0x4e /* SRQ_PASS_COUNT_UP_DONE? */) return DEV_COMM_ERROR; // gpib error

        if (spoll != SRQ_Z_UP_DONE) {
#ifdef _USING_EPEE_FOR_DEBUG_
            if (spoll == SRQ_VALID) phWrite("Z");
#endif
            if ((spoll != SRQ_WAFER_LOAD_DONE) &&
                (spoll != SRQ_PROBE_START) &&
                (spoll != SRQ_Z_DOWN_DONE)) return DEV_NOT_READY;

                int next_spoll = 0;
                if ((next_spoll = ph_serial_poll()) < 0) return DEV_COMM_ERROR;
                if (next_spoll & SRQ_VALID) spoll = (next_spoll & SRQ_MASK);


        }

        if (uf200_parse_wafer_id_and_lot() < 0) return DEV_COMM_ERROR;

// Even if we got a ZUP, lets ask again so that positioning die see's the new zup
//        if (spoll != SRQ_Z_UP_DONE) {
		if (phWrite("Z") < 0) return DEV_COMM_ERROR;
//	}

        g_deviceState = POSITIONING_DIE;
        firstDie = true;


        return DEV_NOT_READY;   // indicate device not yet ready to test

    case POSITIONING_DIE:

        // wait for a response byte of 0x43 to indicate die is in position


        if (spoll == 0x4e /* SRQ_PASS_COUNT_UP_DONE ? */) return DEV_COMM_ERROR;

        if ((spoll == SRQ_WAFER_END) || (spoll == SRQ_MANUAL_UNLOAD))
        {

            // last die -- wait to see if end of wafer or end of lot
#if 0
            if (phWrite("U") < 0) return DEV_COMM_ERROR;   // error sending "unload wafer" command
#else
            if (phWrite("L") < 0) return DEV_COMM_ERROR;   // error sending "Load wafer" command
#endif
            g_deviceState = UNLOADING_WAFER;

            return DEV_END_OF_WAFER;
        }


        if (spoll == SRQ_MARKING_DONE)
        {
            if (phWrite("J") < 0) return DEV_COMM_ERROR;   // error sending "index to next die" command
            else return DEV_NOT_READY;   // now wait for SRQ 43h
        }

        if (spoll == SRQ_PROBE_START) {
            // if (!firstDie) return DEV_NOT_READY;
            return DEV_NOT_READY; // Looks like this is a multi block SRQ, SRQ_PROBE_START followed by SRQ_Z_UP_DONE, so pass back.
        }

        if (spoll != SRQ_Z_UP_DONE) return DEV_NOT_READY;   // die not yet in position

        if (GetOnwaferInfo(numDuts, activeDuts)==DEV_COMM_ERROR) return DEV_COMM_ERROR;

        g_deviceState = DEVICE_TESTING;

#ifdef KALOS_KPH_MODE
        uf200_GetXY();
#endif

        if (firstDie == true) {
            //          firstDie = false;
            return DEV_START_OF_WAFER;
        }

        return DEV_READY;   // indicate device ready to test

    case UNLOADING_WAFER:

        if (spoll == 0x4e /* SRQ_PASS_COUNT_UP_DONE ? */) return DEV_COMM_ERROR;

        if (spoll == SRQ_MANUAL_UNLOAD) {
            g_deviceState = ALIGNING_WAFER;
            return DEV_NOT_READY;
        }

        if ((spoll == SRQ_CASSETTE_END) || (spoll == SRQ_LOT_DONE))
        {
            g_deviceState = ALIGNING_WAFER;

            return DEV_END_OF_LOT;   // indicate end of lot (last wafer)
        }

#if 0
        if (spoll != SRQ_WAFER_UNLOAD_DONE) return DEV_NOT_READY;   // still unloading wafer
        // end of wafer -- prepare next wafer
        if (phWrite("L") < 0) return DEV_COMM_ERROR;   // error sending "Load" command
#else
        if (spoll != SRQ_WAFER_LOAD_DONE) return DEV_NOT_READY;   // still unloading wafer
        if (phWrite("Z") < 0) return DEV_COMM_ERROR;

#endif
        g_deviceState = ALIGNING_WAFER;

        return DEV_NOT_READY;   // indicate end of wafer

    default:
        return DEV_NOT_READY;   // indicate device is busy testing with 0 DUT mask

    }   // end switch on g_deviceState

	return DEV_NOT_READY; // Always have a return for all exit stratigies.

} // end DLDevReady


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
#ifdef KALOS_KPH_MODE
int uf200_GetXY(void)
#else
bool theHandler::getFirstSiteCoOrdinates(long& x, long& y, long& z)
#endif
{
    char xyStr[20];
#ifdef KALOS_KPH_MODE
    int x = 0;
    int y = 0;
    if (phQuery("Q", xyStr, 11) < 0) return K_DEV_COMM_ERR;
#else
    if (phQuery("Q", xyStr, 11) < 1) return false;
#endif


    xyStr[5] = '\0';
    y = atoi(&xyStr[2]);
    x = atoi(&xyStr[6]);

#ifdef SHOW_EXTRA_INFO
    std::cout << "X : " << x << " Y : " << y << std::endl;
#endif

#ifdef KALOS_KPH_MODE
    ph_set_xy(x, y);
#else
    z = 0;
#endif


#ifdef KALOS_KPH_MODE
    return K_OKAY;
#else
    return true;
#endif
} // end uf200_GetXY


////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////

int GetOnwaferInfo(int numDuts, int *activeDuts)
{
    int i = 0, j = 0;

    char buf[MAX_STR];
    unsigned char flag = 0x0;

    if (phQuery("O", buf, (MAX_STR-1)) < 1) return K_DEV_COMM_ERR;   // error sending on-wafer command

    if (buf[0] != 'O') return K_DEV_COMM_ERR;  // didn't get O returned

    for (i=0, j=0; i < numDuts; i++)
    {

        if (i % 4 == 0)
        {
            j++;
            flag = (unsigned char)buf[j];
        }

        if (flag % 2)
        {
            activeDuts[i] = 1;
        }

        flag >>= 1;
    }

#ifdef SHOW_EXTRA_INFO
    std::cout << "Sites     :";
    for (i= 0; i < numDuts; i++) {
        if (activeDuts[i] == 1) {
            std::cout << " " << i;
        }
    }
    std::cout << std::endl;
#endif

    return K_OKAY;

} // end GetOnwaferInfo



/******************************************************************************\
*
*   FUNCTION:   ia_SendBinInfo
*
*   PURPOSE:    Indicate Marking of die:  M p/f CR LF
*             p/f is the bit pattern 0100xxxx FAIL=1, PASS=0
*               bit positions 4 3 2 1 correspond to DUT locations 4 3 2 1
*
*   INPUTS:     pResult
*             result struct passed from target
*
*   RETURNS:    K_OKAY or knet error
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
kph_return kph_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
{
    int i, j, jndx, cndx, cndxMax;
    char categoryStr[16] = "@";
    char binStr[4096];
    unsigned int flag, bin=0;

#ifdef SHOW_EXTRA_INFO
    std::cout << "Bin Sites :";
    for (i= 0; i < nDuts; i++) {
        if (activeDuts[i] == 1) {
            std::cout << " " << i << "(" << hardBin[i] << ":" << softBin[i] << ")";
        }
    }
    std::cout << std::endl;
#endif

    categoryStr[1] = '\0';
    binStr[0] = '\0';

    // determine Marking command mode & set variables
    switch (_catMode) {
case 1: // binary category data; bin > 64
    // 8 sites: "MPS1AS1BS2AS2BS3AS3BS4AS4BPS5AS5BS6AS6BS7AS7BS8AS8B"
    jndx = 9; // P/F byte offset; 2-bytes per site
    cndxMax = 2;
    break;
case 2: // 16 bit category data
    // 8 sites: "MPccccccccccccccccPcccccccccccccccc"
    jndx = 17; // P/F byte offset
    cndxMax = 4; // 4 btyes per site
    break;
case 3: // 32 bit category data
    // 8 sites: "MPccccccccccccccccccccccccccccccccPcccccccccccccccccccccccccccccccc"
    jndx = 33; // P/F byte offset
    cndxMax = 8; // 8 bytes per site
    break;
case 0: // binary category data; bin <= 64
default: // 8 sites: "MPS1S2S3S4PS5S6S7S8"
    jndx = 5; // P/F byte offset; 1-byte per site
    cndxMax = 1;
    break;
    }

    strcpy(binStr, "M");
    flag = 1; // flag selects site bit in P/F byte
    for (i=0, j=(1-jndx); i < nDuts; i++) // Note: initial 'j' value must be offset
    {
        if ((i % 4) == 0) // every 4 sites must add P/F byte
        {
            j += jndx; // j indexes P/F byte
            strcat(binStr, "@");  // add P/F byte for next four sites at index j
            flag = 1; // flag selects site bit in P/F byte
        }

        // determine if site failed
        if (isPass[i] < 1)
            binStr[j] |= flag;  // set FAIL bit for this site

        flag <<= 1;  // reference next site

        if (_doCatWithBin) {
            if (activeDuts[i] > 0) {
                // OR in 6 bits category data
                if (_softBin)
                    bin = softBin[i];
                else
                    bin = hardBin[i];
            }

            switch (_catMode) {
    case 1: // binary: bin > 64
        categoryStr[0] = 0x40;    // to take care of less tester sites
        categoryStr[1] = 0x40;
        if (activeDuts[i] > 0) {
            // OR in 4/6 bits category data
            categoryStr[0] |= ((bin & 0xffc0) >> 6 ) & 0x3f;
            categoryStr[1] |= ( bin & 0x3f);
        }
        //categoryStr[2] = '\0';  // make sure string is NULL terminated
        break;

    case 2: // 16-bit category data
    case 3: // 32-bit category data
        for (cndx = 0; cndx < cndxMax; cndx++) {
            categoryStr[cndx] = 0x40; // to take care of less tester sites
            if (activeDuts[i] > 0) {
                // OR in category data
                categoryStr[cndx] |= (bin & (0x3f << (cndx * 4)));
            }
        }
        //categoryStr[cndxMax] = '\0';    // make sure string is NULL terminated
        break;

    case 0: // default: binary: bin < 64
    default:
        categoryStr[0] = 0x40;    // to take care of less tester sites
        if (activeDuts[i] > 0)
            // OR in 6 bits category data
            categoryStr[0] |= (bin & 0x3f);
        //categoryStr[1] = '\0';  // make sure string is NULL terminated
        break;
            }

            categoryStr[cndxMax] = '\0';  // make sure string is NULL terminated
            strcat(binStr, categoryStr);  // append category byte for current DUT
        }
    }

    if (phWrite(binStr) < 0) return K_DEV_COMM_ERR;

    g_deviceState = POSITIONING_DIE;   // expect next call to DevReady

    return K_OKAY;

} // SendBinInfo



// ****************************************************************
//                        OPTIONAL Device Library Exported Routines
// ****************************************************************


/******************************************************************************\
*
* FUNCTION:   uf200_ChuckUp
*
* PURPOSE:    Move the chuck to the up position
*
* INPUTS:     None
*
* RETURNS:    K_OKAY or knet error code
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/
int uf200_ChuckUp(void)
{
    int spoll = 0x0;

    if (phWrite("Z") < 0) return K_DEV_COMM_ERR;

    if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error

    spoll &= SRQ_MASK;

    // check if the prober is marking  or positioning die
    // when it is paused during auto mode
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
        if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x44 instead of x43 even though it executes fine
    if ((spoll != SRQ_Z_UP_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) return K_DEV_COMM_ERR;

    chuck_stat=CHUCK_UP;// Interactive WMAP ChuckStatus

    return K_OKAY;

} // end DLChuckUp


/******************************************************************************\
*
*   FUNCTION:   uf200_ChuckDown
*
*   PURPOSE:    Move the chuck to the down position
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
int uf200_ChuckDown(void)
{
    int spoll = 0x0;

    if (phWrite("D") < 0) return K_DEV_COMM_ERR;   // error sending command

    if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error

    spoll &= SRQ_MASK;

    //check if the prober is marking or positioning die when it is stopped
    if ((spoll == SRQ_MARKING_DONE) || (spoll == SRQ_COORD_TRAVEL_DONE))
    {
        if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error
        spoll &= SRQ_MASK;
    }

    // found that ibrsp gets x43 instead of x44 even though it executes fine
    if ((spoll != SRQ_Z_DOWN_DONE) && (spoll != SRQ_Z_UP_DOWN_DONE)) return K_DEV_COMM_ERR;

    chuck_stat=CHUCK_DOWN;// Interactive WMAP ChuckStatus

    return K_OKAY;

} // end DLChuckDown


/******************************************************************************\
*
*   FUNCTION:   uf200_LoadWafer
*
*   PURPOSE:    Load and align wafer
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
int uf200_LoadWafer(void)
{
    int spoll = 0x0;

    if (phWrite("L") < 0) return K_DEV_COMM_ERR;   // error sending command

    if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error

    if ((spoll & SRQ_MASK) != SRQ_WAFER_LOAD_DONE) return K_DEV_COMM_ERR;   // indicate error executing commmand

    return K_OKAY;

} // end DLLoadWafer


/******************************************************************************\
*
*   FUNCTION:   uf200_SetXY
*
*   PURPOSE:    Move to X-Y position
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
int uf200_SetXY(int x, int y)
{
    int spoll = 0x0;
    char buf[MAX_STR];

    sprintf(buf,"JY%.3dX%.3d", y, x);

    if (phWrite(buf) < 0) return K_DEV_COMM_ERR;   // error sending command

    if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error

    spoll &= SRQ_MASK;

    if ((spoll == SRQ_Z_UP_DONE) ||
        (spoll == SRQ_COORD_TRAVEL_DONE) ||
        (spoll == SRQ_TEST_DONE_RCVD)
        )
    {
        ph_set_xy(x, y);//added for interactive WMAP XY Update
        return K_OKAY;
    }

    if (spoll == SRQ_WAFER_END) return K_DEV_COMM_ERR;   // gpib error
    if (spoll == SRQ_OUT_OF_PROBE_AREA) return K_DEV_COMM_ERR;   // gpib error

    return K_DEV_COMM_ERR;

} // end DLSetXY


/******************************************************************************\
*
*   FUNCTION:   uf200_UnloadWafer
*
*   PURPOSE:    Unload wafer from chuck
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/
int uf200_UnloadWafer(void)
{
    int spoll = 0x0;

    if (phWrite("U") < 0) return K_DEV_COMM_ERR;   // error sending command

    if ((spoll = ph_serial_poll()) < 0) return K_DEV_COMM_ERR;   // gpib error

    if ((spoll & SRQ_MASK) == SRQ_WAFER_UNLOAD_DONE) return K_OKAY;

    return K_DEV_COMM_ERR;

} // end DLUnloadWafer


/******************************************************************************\
*
*   FUNCTION:   uf200_GetCurrentWafer
*
*   PURPOSE:    get the next wafer number for sorting
*
*   INPUTS:     None
*
*   RETURNS:    K_OKAY or knet error code
*
*   REMARKS:
*
*   EXAMPLE:
*
\******************************************************************************/

int uf200_parse_wafer_id_and_lot(void)
{
    char buf[MAX_STR], *p;
    int nChar;


    // Need to convert waferID to std::string later.
    strcpy(waferID, "TRIAL");
    waferNumber = 1;
    waferInfoSet = false;

    if ((nChar = phQuery("b", buf, MAX_STR)) < 1) return DEV_COMM_ERROR;

    if (nChar < 3) {
        if (ph_ocrWfrID()) return DEV_COMM_ERROR;

        if ((nChar = phQuery("X", buf, MAX_STR)) < 1) return DEV_COMM_ERROR;

        p = buf; p++;
        p[2] = '\0';

        if (*p != '*') waferNumber = atoi(p);
    }
    else { // scan the "b" response.

        char seps[] = " ._-=/";
        char *token;

        p = buf; p++;

        if (!autoSplitLotID) strcpy(waferID, p);

        token = strtok(p, seps);

        // We know that the string is greater than 5 chars because of the above check
        // therefore we can assume that token holds the ID now. quick sanity check first.

        if (token == NULL) return -1;

        if (autoSplitLotID) strcpy(waferID, token); // Above will copy the whole string if needed.

        // Try to get wafer Number now.

        token = strtok(NULL, seps);

        // If null, take last 2 chars in waferID as the waferNum.

        if (token == NULL) {
            int len = strlen(waferID);
            char *q = &(waferID[len-2]);
            waferNumber = atoi(q);
            *q = '\0';
        }
        else {
            char tmp[MAX_STR];
            strcpy(tmp, token);
            while ((token = strtok(NULL, seps))) strcpy(tmp, token);
            waferNumber = atoi(tmp);
        }
    }

    waferInfoSet = true;

    return waferNumber;

} // end uf200_parse_wafer_id_and_lot

int uf200_GetCurrentWafer(void)
{
    return waferNumber;
}


/******************************************************************************\
*
* FUNCTION:   uf200_GetCurrentWaferID
*
* PURPOSE:    get the next wafer ID for sorting
*
* INPUTS:     None
*
* RETURNS:    pointer to wafer ID string
*
* REMARKS:
*
* EXAMPLE:
*
\******************************************************************************/
char *uf200_GetCurrentWaferID(char *wafID)
{
    char *p = waferID;

    if (wafID != NULL) {
        strcpy(wafID, waferID);
        p = wafID;
    }

    return p;

}

/******************************************************************************\
*
* FUNCTION:   uf200_ChuckStatus
*
* PURPOSE:    Set Chuck Status
*
* INPUTS:     None
*
* RETURNS:    chuck_stat
*
* REMARKS:    0 = chuck down
*             1 = chuck up
*
* EXAMPLE:
*
\******************************************************************************/
int uf200_ChuckStatus()
{
    //Query prober for chuck status

    return chuck_stat;

} // end DLChuckStatus



