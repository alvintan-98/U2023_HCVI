#ifndef _DATA_ENGINE_IF_H_INCLUDED


typedef enum {
	KDX_BEGIN_LIST = 0,

	KDX_START_LOT,
	KDX_START_WAFER,
	KDX_START_DEVICE,
	KDX_DUT_TEST,
	KDX_END_DEVICE,
	KDX_END_WAFER,
    KDX_SUB_LOT,
	KDX_END_LOT,

    KDX_PARTIAL_LOG,

    KDX_DLOG_TYPE,
    KDX_USER_MSG,

    KDX_TEST_NODE_CTRL,
    KDX_XY_NODE_CTRL,

    KDX_CHK_WAFER,

    KDX_USER_PRINTF,

    KDX_END_LIST
} KDX_TRIGGER;

#define KDX_CREATE_USER_NODE    1
#define KDX_CLEAR_USER_NODE     2
#define KDX_DELETE_USER_NODE    4


#ifndef __DATA_ENGINE_MASTER__
#define dll_dataEng __declspec(dllimport)
//#define kdx_return int __declspec(dllexport) CALLBACK
#else
#define dll_dataEng __declspec(dllexport) 
//#define kdx_return int CALLBACK
//#define KDX_CALLBACK CALLBACK
#endif

//#define KDX_CALLBACK WINAPIV
#define KDX_CALLBACK CALLBACK

#define kdx_return int KDX_CALLBACK


struct _DutTestInformation_ {
    int baseTestNumber;
    int autoTestNumber;
    void *RESERVED1;
    int site;
    unsigned int sublotNumber;
    unsigned int lotNumber;
    int isPass;
    int isParam;
    double paramResult;
    bool inWafer;
    int x;
    int y;
};

typedef _DutTestInformation_ dutTestInfo;

#define INVALID_DATA          0x00000000

#define RESULT_VALID          (1<<0)
#define RESULT_RANGE_VALID    (1<<1)

#define LOWER_LIMIT_VALID     (1<<2)
#define UPPER_LIMIT_VALID     (1<<3)

#define FORCE_VALUE_VALID     (1<<4)
#define FORCE_RANGE_VALID     (1<<5)

#define PINGROUP_VALID        (1<<6)
#define PINGROUP_ELEM_VALID   (1<<7)

#define AXIS_STR_VALID        (1<<8)
#define SCAN_TYPE_VALID       (1<<9)
#define RESO_VALID            (1<<10)
#define TRANS_FLAG_VALID      (1<<11)


#define MAX_DLOG_MODS	    32  // Was 16, now 32 for XW machine
#define MAX_DLOG_MOD_SITES	4
#define MAX_DLOG_SITES	    ((MAX_DLOG_MODS * MAX_DLOG_MOD_SITES) + 1)
#define DLOG_ERROR_SITE		(MAX_DLOG_SITES-1)
#define MAX_DLOG_BINS		1024

typedef enum {
    NO_SEARCH = 0,
    SEARCH_LEFT_TO_RIGHT,
    SEARCH_RIGHT_TO_LEFT,
    SEARCH_BINARY
} SEARCH_METHOD;



struct _paramData_ {
    unsigned int   isValid;
    unsigned int   TesterSpecificType; // Sometimes it's nice to know what tester specific
                                       // function generated this data. This is not needed
                                       // to use the rest of this structure correctly and
                                       // is only for information purposes.

    ELEC           result;
    ELEC           result_range;
    LIMIT          lower_limit;
    LIMIT          upper_limit;
    ELEC           force_value;
    ELEC           force_range;
    char           pingroup[SYMBOL_LEN];
    int            pingroup_element;
    char           axis_str[SYMBOL_LEN];
    SEARCH_METHOD  search_type;
    ELEC           resolution;
    int            trans_flag;
};

typedef _paramData_ ParamData;


// FuncData is similar to ParamData for functional tests

#define CYCL_CNT_VALID          (1<<0)
#define REL_VADR_VALID          (1<<1)
#define REPT_CNT_VALID          (1<<2)
#define NUM_FAIL_VALID          (1<<3)
#define XFAIL_AD_VALID          (1<<4)
#define YFAIL_AD_VALID          (1<<5)
#define VECT_OFF_VALID          (1<<6)
#define RTN_INDX_VALID          (1<<7)
#define RTN_STAT_VALID          (1<<8)
#define PGM_INDX_VALID          (1<<9)
#define PGM_STAT_VALID          (1<<10)
#define FAIL_PIN_VALID          (1<<11)
#define VECT_NAM_VALID          (1<<12)
#define TIME_SET_VALID          (1<<13)


// FuncData like STDF.FTR to be non tester specific
struct  _funcData {
    unsigned long   isValid;
    unsigned int   TesterSpecificType;	// Sometimes it's nice to know what tester specific
										// function generated this data. This is not needed
										// to use the rest of this structure correctly and
										// is only for information purposes.
	
	unsigned int cycl_cnt;    /* Cycle count of failing vector */
	unsigned int rel_vadr;    /* Relative vector address */
	unsigned int rept_cnt;    /* Repeat count of vector */
	unsigned int num_fail;    /* # of pins with 1 or more failures */
	int xfail_ad;             /* X logical device failure address*/
	int yfail_ad;             /* Y logical device failure address*/
	short vect_off;           /* Offset from vector of interest */
	unsigned short rtn_icnt;  /* Count of return data lot_stats::DpinTable indexes */
	unsigned short pgm_icnt;  /* Count of programmed state lot_stats::DpinTable indexes */
	unsigned short rtn_indx[KALOS_PINS];	/*Array of return data lot_stats::DpinTable indexes */
	unsigned char rtn_stat[KALOS_PINS/2+1];/*Array of returned states */
	unsigned short pgm_indx[KALOS_PINS];  /*Array of programmed state lot_stats::DpinTable indexes */
	unsigned char pgm_stat[KALOS_PINS/2+1];/*Array of programmed states */
	unsigned short fail_pin_size;			/*Size of Failing pin bitfield*/
	unsigned char fail_pin[KALOS_PINS/8+1];	/*Failing pin bitfield */
	char vect_nam[SYMBOL_LEN];				/*Vector module pattern name */
	char time_set[SYMBOL_LEN];				/*Time set name */
};

typedef _funcData FuncData;


#define UNKNOWN_TEST_TYPE   0
#define FUNCTIONAL_TEST     1
#define PARAMETRIC_TEST     2
#define MULTI_PARA_TEST     4

#define ALL_PARA_TESTS      (PARAMETRIC_TEST | MULTI_PARA_TEST)


typedef struct  {
	char     test_name[SYMBOL_LEN];
	char     test_label[SYMBOL_LEN];
	int      test_number;
	int      test_type;
	unsigned int  exec_count;
	unsigned int  fail_count;
	unsigned int  alarm_count;

    double  loVal;
    double  hiVal;
    double  Sum;
    double  SumSquare;

} testNodeInfo;


dll_dataEng int test_library_attachment(int num, char *txt);
dll_dataEng int kdx_printf(char *format, ...);
dll_dataEng bool kdx_add_callback(const type, char *CB_FuncName, const dlogType = 0 /* MSG_EMPTY */);

dll_dataEng bool kdx_get_device_info(DI_DEVICE_INFO *DI);
dll_dataEng int kdx_get_site(int mod, int site, int phy_dut);
dll_dataEng unsigned long kdx_getTestTime(int site);
dll_dataEng long kdx_get_time_diff(struct _timeb tb);

dll_dataEng char *kdx_get_unit(ELEC *elec);
dll_dataEng const char *kdx_getElecStr(ELEC *elec);
dll_dataEng const char *kdx_getElecStr(ELEC elec, char *elecStr);
dll_dataEng const char *kdx_getLimitStr(LIMIT *limit);

dll_dataEng int kdx_getNumDpins(void);
dll_dataEng int kdx_getDutsPerModule(void);

dll_dataEng const char *kdx_get_pintype_str(int ref);
dll_dataEng const char *kdx_get_pinassign_str(int ref);
dll_dataEng bool kdx_getDpinEntry(int entry, int *numChan, int *chan, char *pinName,
                                  char *pinType, char *assign,
                                  char *pinType_exp, char *assign_exp);

// dll_dataEng char *kdx_get_base_output_dir(char *buf);
dll_dataEng bool kdx_get_output_filename(char *dir = NULL, char *name = NULL, char *ext = NULL);

dll_dataEng const char *kdx_get_program_name(char *buf = NULL);
dll_dataEng const char *kdx_get_device_name(char *buf = NULL);
dll_dataEng const char *kdx_get_flow_id(char *buf = NULL);
dll_dataEng const char *kdx_get_lot_id(char *buf = NULL);
dll_dataEng const char *kdx_get_operator_id(char *buf = NULL);
dll_dataEng const char *kdx_get_user_text(char *buf = NULL);
dll_dataEng const char *kdx_get_user_comment(char *buf = NULL);
dll_dataEng const char *kdx_get_machine_id(char *buf = NULL);
dll_dataEng const char *kdx_get_tester_id(char *buf = NULL);
dll_dataEng const char *kdx_get_tester_type(char *buf = NULL);
dll_dataEng const char *kdx_get_wafer_id(char *buf = NULL);
dll_dataEng const char *kdx_get_part_type(char *buf);

dll_dataEng int   kdx_get_wafer_num(void);

dll_dataEng const char *kdx_get_time_str(const char *fmtStr = "%b_%d_%Y_%H%M%S");
dll_dataEng const char *kdx_get_start_time_str(const char *fmtStr = "%b_%d_%Y_%H%M%S");
dll_dataEng const char *kdx_get_finish_time_str(const char *fmtStr = "%b_%d_%Y_%H%M%S");
dll_dataEng const char *kdx_get_start_wafer_time_str(const char *fmtStr = "%b_%d_%Y_%H%M%S");
dll_dataEng const char *kdx_get_wafer_finish_time_str(const char *fmtStr = "%b_%d_%Y_%H%M%S");

dll_dataEng time_t kdx_get_time(void);
dll_dataEng time_t kdx_get_start_lot_time(void);
dll_dataEng time_t kdx_get_finish_lot_time(void);
dll_dataEng time_t kdx_get_start_wafer_time(void);
dll_dataEng time_t kdx_get_wafer_finish_time(void);

dll_dataEng int kdx_get_current_site(void);
dll_dataEng int kdx_get_device_number(int site = -1);
dll_dataEng int kdx_get_total_part_count(void);
dll_dataEng int kdx_get_good_part_count(void);

dll_dataEng int kdx_get_lot_device_number(int site = -1);
dll_dataEng int kdx_get_lot_total_part_count(void);
dll_dataEng int kdx_get_lot_good_part_count(void);

dll_dataEng int kdx_get_site_info(int *sites);

dll_dataEng char *kdx_get_binName(int binNum, char *buf, bool isSoftBin = true);
dll_dataEng int kdx_get_binNums(int *bins, bool isSoftBin = true);
dll_dataEng int kdx_get_bin_pf(int bin, bool isSoftBin = true);
dll_dataEng int kdx_get_bin_site_cnt(int site, int bin, bool isSoftBin = true);
dll_dataEng int kdx_get_total_bin_cnt(int bin, bool isSoftBin = true);
dll_dataEng int kdx_get_bin_lot_site_cnt(int site, int bin, bool isSoftBin = true);
dll_dataEng int kdx_get_total_lot_bin_cnt(int bin, bool isSoftBin = true);

dll_dataEng int kdx_getNumTests(int site);
			
dll_dataEng int kdx_getTestNum(int site, int *baseTnum = NULL);
dll_dataEng int kdx_getCurTestNum(int *baseTnum);

dll_dataEng bool kdx_isWafer(void);
dll_dataEng bool kdx_inWafer(void);

dll_dataEng bool kdx_isK96(void);
dll_dataEng bool kdx_isProduction(void);
dll_dataEng bool kdx_isMultisite(void);
dll_dataEng bool kdx_useNTprofiling(void);
dll_dataEng char *kdx_getProdProfile(void);
dll_dataEng const char *kdx_get_userName(char *buf = NULL);



dll_dataEng const char *kdx_get_output_file(void);
dll_dataEng const char *kdx_get_destination_file(void);
dll_dataEng const char *kdx_get_output_dir(void);
dll_dataEng const char *kdx_get_destination_dir(void);
dll_dataEng bool kdx_runBatchFile(const char *fileName);


dll_dataEng int kdx_get_min_x(void);
dll_dataEng int kdx_get_max_x(void);
dll_dataEng int kdx_get_min_y(void);
dll_dataEng int kdx_get_max_y(void);
dll_dataEng bool kdx_get_xy_info(int x, int y, int *sbin, int *hbin, int *site, int *dieNum);
dll_dataEng void * kdx_get_xy_uNode(int x, int y);

dll_dataEng const char *kdx_add_runtime_str(const char *key, const char *defaultValue);
dll_dataEng const char *kdx_get_runtime_str(const char *key);

dll_dataEng const char *kdx_add_string_value(const char *key, const char *buf);
dll_dataEng bool kdx_remove_string_value(const char *key);
dll_dataEng const char *kdx_get_string_value(const char *key);

dll_dataEng int  kdx_get_kpi_bool(const char *entry); // val < 0 => not exist else bool val
dll_dataEng bool kdx_get_kpi_int(const char *entry, int *val);
dll_dataEng bool kdx_get_kpi_float(const char *entry, float *val);
dll_dataEng bool kdx_get_kpi_static_str(const char *entry, char *buffer);

dll_dataEng bool kdx_set_trigger_test_numbers(int numTrigs, int *TrigNums = NULL, bool useAutoNums = false);
dll_dataEng bool kdx_is_tNum_trigger(int *index);

dll_dataEng char *kdx_get_dlogtype_str(unsigned int dt);
dll_dataEng char *kdx_get_vlogtype_str(int vt);
dll_dataEng char *kdx_get_RESULT_str(RESULT r);
dll_dataEng char *kdx_get_dev_info_type_str(DI_DEVICE_TYPE t);
dll_dataEng char *kdx_get_dev_info_testmode_str(DI_TEST_MODE t);
dll_dataEng char *kdx_get_dev_info_ifType_str(DI_INTERFACE_TYPE t);
dll_dataEng char *kdx_get_dev_info_flat_str(DI_WAFER_FLAT t);
dll_dataEng char *kdx_get_dev_info_origin_str(DI_WAFER_ORIGIN t);
dll_dataEng char *kdx_get_dev_dieConfig_str(DI_DIE_CONFIG t);
dll_dataEng ParamData* kdx_get_parametric_data(void);
dll_dataEng const char *kdx_get_current_testName(void);
dll_dataEng const char *kdx_get_pattern_name(char *name);
dll_dataEng int kdx_get_num_testNodes(void);
dll_dataEng testNodeInfo * kdx_getIndexed_testNodeInfo(int idx, int site = -1);
dll_dataEng FuncData* kdx_get_functional_data(void);




#define _DATA_ENGINE_IF_H_INCLUDED
#endif // _DATA_ENGINE_IF_H_INCLUDED
