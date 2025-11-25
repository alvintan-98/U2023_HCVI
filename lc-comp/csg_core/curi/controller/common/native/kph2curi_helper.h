/*!
 * \file kph2curi_helper.h
 *
 * \copyright 2003-2006 Credence Systems Corporation
 *
 */

#ifndef __KPH2CURI_HELPER_HEADER_INCLUDED__

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

#define SRQ_MASK    (0x7F) //!< todo
#define SRQ_VALID   (0x40) //!< todo
#define kph_return  int //!< todo
#define MAX_HARD_BINS   64 //!< todo



typedef enum _di_device_type {
  DI_SIMULATION, //!< todo
  DI_PROBER, //!< todo
  DI_HANDLER //!< todo
} DI_DEVICE_TYPE;


typedef enum _di_test_mode {
  DI_AUTO_TEST, //!< todo
  DI_DIRECTED_TEST //!< todo
} DI_TEST_MODE;

typedef enum _di_interface_type {
  DI_GPIB, //!< todo
  DI_RS_232, //!< todo
  DI_TTL, //!< todo
  DI_IF_SIMULATION //!< todo
} DI_INTERFACE_TYPE;

typedef enum _dev_event {
  DEV_NOT_READY, //!< todo
  DEV_READY, //!< todo
  DEV_START_OF_WAFER, //!< todo
  DEV_END_OF_WAFER, //!< todo
  DEV_START_OF_LOT, //!< todo
  DEV_END_OF_LOT, //!< todo
  DEV_WAFER_ALIGNMENT_ERROR, //!< todo
  DEV_COMM_ERROR //!< todo
} DEV_EVENT;

#define K_OKAY      (DEV_READY) //!< todo
#define kph_DevEvent    DEV_EVENT //!< todo
#define K_DEV_COMM_ERR  DEV_COMM_ERROR //!< todo

typedef enum _di_wafer_flat
{
  FLAT_TOP, //!< todo
  FLAT_BOTTOM, //!< todo
  FLAT_LEFT, //!< todo
  FLAT_RIGHT, //!< todo
  FLAT_UNDEFINED //!< todo
} DI_WAFER_FLAT;

typedef enum _di_wafer_size
{
  WAFER_SIZE_4, //!< todo
  WAFER_SIZE_4_5, //!< todo
  WAFER_SIZE_5, //!< todo
  WAFER_SIZE_6, //!< todo
  WAFER_SIZE_8, //!< todo
  WAFER_SIZE_9, //!< todo
  WAFER_SIZE_10, //!< todo
  WAFER_SIZE_11, //!< todo
  WAFER_SIZE_12, //!< todo
  WAFER_SIZE_UNDEFINED //!< todo
} DI_WAFER_SIZE;

typedef enum _di_wafer_origin
{
  ORIGIN_BOTTOM_LEFT, //!< todo
  ORIGIN_BOTTOM_RIGHT, //!< todo
  ORIGIN_TOP_LEFT, //!< todo
  ORIGIN_TOP_RIGHT, //!< todo
  ORIGIN_UNDEFINED //!< todo
} DI_WAFER_ORIGIN;

typedef enum _di_die_config
{
  DI_1_DIE,     //!< single die
  DI_2_DIAG_TL, //!< die 1 top left
  DI_2_DIAG_BL, //!< die 1 bottom left
  DI_2_DIAG_TR, //!< die 1 top right
  DI_2_DIAG_BR, //!< die 1 bottom right
  DI_2_VERT_T,  //!< die 1 top
  DI_2_VERT_B,  //< die 1 bottom
  DI_2_HORZ_L,  //!< die 1 left
  DI_2_HORZ_R,  //!< die 1 right
  DI_4_VERT_T,  //!< die 1 top
  DI_4_VERT_B,  //!< die 1 bottom
  DI_4_HORZ_L,  //!< die 1 left
  DI_4_HORZ_R,  //!< die 1 right
  DI_8_VERT_T_T,  //!< die 1 top die 4 top
  DI_8_VERT_T,  //!< die 1 top
  DI_8_VERT_B,  //!< die 1 bottom
  DI_8_HORZ_L,  //!< die 1 left
  DI_8_HORZ_R  //!< die 1 right
} DI_DIE_CONFIG;

#define NO_TERM              "" //!< todo
#define LF_TERM              "\n" //!< todo
#define CR_TERM              "\r" //!< todo
#define CRLF_TERM            "\r\n" //!< todo

#if (defined(WIN32) || defined(_WINDOWS))
CMOS_CURI_API void kph_set_handle(HINSTANCE h);
#endif


typedef kph_return   (*NO_PARAM_FUNC) (void);
typedef kph_DevEvent (*DEV_CHECK_FUNC)(int, int *);
typedef kph_return   (*DEV_BIN_FUNC)  (int, int *, int *, int *, int *);

class CMOS_CURI_API kph_helper: public curi::plugins::equipment {
private:
    int *actDuts;
    int *isPass;
    int *hBins;
    int *sBins;
    bool m_autoDec;
    bool m_syncAutoDec;
    bool m_sitesFailed;
    std::string m_settingsBuffer;

    void common_init(curi::plugins::equipment_controller& ctrl, const std::string& driverName, const std::string& driverRev, int32_t numSites);

public:
    kph_helper(curi::plugins::equipment_controller& ctrl);

    kph_helper(curi::plugins::equipment_controller& ctrl, const std::string& driverName, const std::string& driverRev, int32_t numSites = 1);

    kph_helper(curi::plugins::equipment_controller& ctrl, const std::string& driverName, bool mappingEquipment, const std::string& driverRev, int32_t numSites = 1);
    virtual ~kph_helper();


private:
    bool prepPassthoughData(int32_t nSites);

public:
    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool ph_set_numSites(int32_t numSites);

    // Functions available to the kph interfaces
    virtual kph_return kph_init(void);
    virtual kph_return kph_go(void);
    virtual kph_DevEvent kph_isReady(int numDuts, int *activeDuts) = 0;
    virtual kph_return kph_binOut(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin) = 0;

    // Extra control functions

    bool settingCondition(const std::string& token, bool defaultCondition = false);

    virtual int kph_goto_XY(int x, int y);
    virtual int connectDevice(void);
    virtual int disconnectDevice(void);
    virtual int deviceConnected(void);


    // helper functions

    void clearGPIB_buffer(void);
    int phWrite(const char *cmd);
    int phQuery(const char *cmd, char *reply, int len);
    int phRead(char *buf, int len);
    unsigned char ph_directRSP(void);
    int ph_serial_poll(void);
    const char *ph_gpibTerm(const char *term);

    unsigned int ph_get_num_test_modules(void) { return ctrl().testerAsyncGroupSize(); }
    unsigned int ph_get_num_test_duts(void) { return ctrl().testerSyncGroupSize(); }
    void ph_set_waferSize(DI_WAFER_SIZE wafSize); // Convert enum to real value.
    bool ph_setDieSize(int xSize, int ySize) { return ctrl().mapDieSize(xSize, ySize); }
    void ph_set_origin(DI_WAFER_ORIGIN origin);
    bool ph_set_waferFlat(DI_WAFER_FLAT flat);
    void ph_set_xy_offset(int site, int x, int y) {ctrl().siteOffset(site, x, y, 0); }
    void ph_set_xy(int x, int y) {ctrl().mapSiteCoOrds(x, y); }
    bool ph_get_site_xy(int probeSite, int *x, int *y);
    bool ph_isProber(void) { return ctrl().isMapping(); }

    // MUST FIX THESE FUNCTIONS!!!
    inline bool ph_sync_autoDec(bool b) { m_syncAutoDec = b; return m_syncAutoDec; }
    inline bool ph_sync_autoDec(void) { return m_syncAutoDec; }


    inline bool ph_get_kpi_string(const std::string& token, std::string& value) { return ctrl().getS(token, value); }
    bool ph_get_kpi_string(const std::string& token, char *value);

    inline bool ph_set_model(const std::string& value) {return ctrl().setS("Equipment Model", value); }
    inline bool ph_set_model(char *value) {return ctrl().setS("Equipment Model", std::string(value)); }

    inline bool kph_dlog_key_value(const std::string& token, const std::string& value) {return ctrl().setS(token, value); }
    inline bool kph_dlog_key_value(const std::string& token, const char *value) {return ctrl().setS(token, std::string(value)); }


    // To be implemented
    bool ph_set_prober_code(const std::string& code);

    bool ph_set_dieConfig(DI_DIE_CONFIG dieConfig);

    bool ph_make_offset_table(int32_t numSites, ...);

    bool ph_set_xy_translation(int32_t x_translation, int32_t y_translation);

    inline bool ph_set_chuckTemp(int32_t temp) { return ctrl().setL("Equipment Temperature", temp); }

    bool ph_set_presetXY(int32_t presetX, int32_t presetY) { return ((ctrl().setL("Preset X", presetX)) && (ctrl().setL("Preset Y", presetY))); }

    inline bool ph_autoStart(void) { return settingCondition("AutoStart", true); }

    inline bool ph_ocrWfrID(void) { return settingCondition("OCRWfrID", true); }

    inline bool ph_set_machineNumber(char *value) { return ctrl().setS("Machine Number", value); }
    inline bool ph_set_refCoords(int32_t xReference, int32_t yReference) { return ((ctrl().setL("xReference", xReference)) && (ctrl().setL("yReference", yReference))); }
    inline bool ph_set_XYcenter(int32_t xCenter, int32_t yCenter) { return ((ctrl().setL("xCenter", xCenter)) && (ctrl().setL("yCenter", yCenter))); }
    inline bool ph_set_waferName(char *value) { return ctrl().setS("Wafer Name", value); }
    inline bool ph_setOverDrive(int32_t value) {return ctrl().setL("Over Drive", value);}
    inline bool ph_set_edgeCorrection(char *value) { return ctrl().setS("Edge Correction", value); }
    inline bool ph_set_consecFailMode(char *value) { return ctrl().setS("Consecutive Fail Mode", value); }
    inline bool ph_set_consecFailCount(int32_t value) {return ctrl().setL("Consecutive Fail Count", value);}
    inline bool ph_set_consecFailSkip(int32_t value) {return ctrl().setL("Consecutive Fail Skip", value);}
    inline bool ph_init_offset_table(int32_t nSites) { return ph_set_numSites(nSites);}
    inline bool ph_set_handler_id(char *value) { return ctrl().setS("Handler ID", value); }
    inline bool ph_sitesFailed(void) { return m_sitesFailed; }

    inline bool ph_set_cassette_slot(int32_t cassette, int32_t slot) {
        return ((ctrl().setL("Cassette Number", cassette)) && (ctrl().setL("Cassette Slot", slot)));
    }

    inline bool ph_set_numWafers(int32_t value) {return ctrl().setL("Number Of Wafers", value);}

    inline int ph_ErrorBin(void) { return getHardErrorBin(); }

    inline bool ph_set_device(char *value) { return ctrl().setS("Device ID", value); }
};

#define __KPH2CURI_HELPER_HEADER_INCLUDED__
#endif // __KPH2CURI_HELPER_HEADER_INCLUDED__
