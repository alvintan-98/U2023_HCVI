#ifndef USER_CONFIG_H
#define USER_CONFIG_H

/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 6/14/90

    Purpose: Define the user configuration structure.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	6-14-90 .MED.	Moved from shmem_struct.h to here.
	9-29-93  vas    Added system_config_struct with config and board array data
       12-08-93  vas    Added member functions for config structures
       12-16-93  vas    Added more member functions for config structures
       01-10-94  vas    Added WTM/EMM memories and member functions
       04-19-94  vas    Added function GetBoardStatus() to find a board by register name + instance in the system and return its status
         6-3-94  vas    Revised size of CPM_size[] for D50 (use MAX_CPM_BOARDS)
         9-21-94  vas    Added GetChannelRange(), revised GetPPMU() and SetPPMU()
         05-18-98 jmd    Added Synchro DPS devices
       07/21/98  vas    Revised for Fusion HF configuration (SPR LTXsj20758)
       10/01/98  vas    Added CTMU to Fusion HF configuration (SPR LTXun00529)
       12-03-98  vas    Added check for TSINTs used by test program: renamed APG_mux[] (SPR LTXun01461)
       07-21-99  vas    Added tester config baseline for Fusion HF (SPR LTXun05613)
       09-08-99  vas    Update TSW For Two Test Heads (SPR LTXun05291)
       09-23-99  vas    Added GetMaxTestHead() (SPR LTXun06665)
       01-12-00  vas    Added hardware licensing (SPR LTXun08265)
       06-14-00  vas    Added DPM memory size definition HWF_MIN_DPM_SIZE (SPR LTXun08265)
       07-05-00  eyy    Added Action Bus Distribution Board Info (SPR LTXun11993)
       08-23-00  vas    Added hardware licensing for VX500 (SPR LTXun12883)
       02-27-01  vas    Added VX4 DPM memory size HWF_MIN_DPM_SIZE (SPR LTXun15284)
       12-19-02  vas    Deleted obsolete data members (SPR LTXun23525)

   ***************************************************************************** */

#ifndef TR_TYPEDEFS
#endif

//#ifndef TESTER_CONFIG_H
//#include <tester_config.h>
//#endif

#ifndef RTUS_BIT_CODES_H
#include <rtus_bit_codes.h>
#endif

#ifndef WIN32 //added for porting to ASLX
#endif // WIN32 //added for porting to ASLX


/* licensed hardware feature enabled flags */
enum HWFeatures {
    NO_HWFEATURES       = 0x00000000,
    HWF_VX250           = 0x00000001,
    HWF_DEEP_SCAN       = 0x00000002,
    HWF_EXTEND_DPM      = 0x00000004,
    HWF_DIGITAL_SEND    = 0x00000008,
    HWF_FLMY            = 0x00000010,
    HWF_DIGITAL_RECV    = 0x00000020,
    HWF_MTO             = 0x00000040
};

/* Hardware Feature ID EEPROM bits */
#define FARM_DIGITAL_SEND_BIT   0x1
#define FARM_EXTEND_DPM_BIT     0x2
#define FARM_DEEP_SCAN_BIT      0x4
#define FARM_VX250_BIT          0x8
#define FARM_MTO_BIT            0x10

#define DPRO_DIGITAL_RECV_BIT   0x1
#define DPRO_FLMY_BIT           0x2

#define EVc_HI_BASELINE_MASK	0x0000003F
#define EVc_HI_BASELINE_SHIFT	0
#define EVc_LO_BASELINE_MASK	0x00000FC0
#define EVc_LO_BASELINE_SHIFT	6
#define EVc_GR_BASELINE_MASK	0x0FFFF000
#define EVc_GR_BASELINE_SHIFT	12
#define EVc_NUM_BASELINE_GR	16
#define EVc_NUM_BDS_PER_GR	4


#define HWF_EEPROM_ERROR        0x40000000  /* flags an Feature ID EEPROM read of 0 */
#define HWF_NON_EEPROM_BOARD    0x80000000  /* flags a lower board variation; defaults to "all features" */

#define ALL_FARM_FEATURES (FARM_VX250_BIT | FARM_DEEP_SCAN_BIT | FARM_EXTEND_DPM_BIT | FARM_DIGITAL_SEND_BIT | FARM_MTO_BIT)
#define ALL_DPRO_FEATURES (DPRO_FLMY_BIT | DPRO_DIGITAL_RECV_BIT)

#define HWF_MIN_DPM_SIZE 16777215  /* maximum DPM address when "Extended DPM" is not licensed */
#define SMALL_BUFF_SIZE 64
#ifndef WIN32 //added for porting to ASLX
#if __cplusplus
const char *evC_PinResourceTypeName (evC_PinResourceType);
#endif

struct min_max_struct {
  int32 min;
  int32 max;
};


struct InstalledDigitalCagesInTester {
  private:
  int NumCages;
  int NumBoardPerCage[4];
  int ChannelInBoardPerCage[4][8];
  public:
  void SetDigitalNumCage(int cage) { NumCages = cage;}
  void SetNumBoardInCage(int cage, int board) {  NumBoardPerCage[cage] = board;}
  void SetChannelInBoardPerCage(int cage, int board, int channel) { ChannelInBoardPerCage[cage][board] = channel;}
  int GetDigitalNumCage() { return NumCages;}
  int GetNumBoardInCage(int cage) { if (cage >= 0 && cage < 4) return NumBoardPerCage[cage]; else return 0;}
  int GetChannelInBoardPerCage(int cage,int board){ return ChannelInBoardPerCage[cage][board];}
};


struct test_head_struct {
					/* test head configuration */
  int32 max_pin;					/* maximum pin number for loops */
  pe_type_t head_type;					/* general type of testhead */
  evC_board_types_t pe_type[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];	/* Pin electronics type for each board */

#if __cplusplus
    void                DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;
    void                Init();
#endif
};


enum evC_ctmu_type_t {          /* CTMU types */
    EVc_NoCTMU,                 /* CTMU is not installed */
    EVc_CTMU1,                  /* CTMU_1 - DTS2075, no direct path */
    EVc_CTMU2,                  /* CTMU_2 - DTS2075 and direct path */
    EVc_CTMU3SingleSite,        /* CTMU_3 - Femto3200, direct path, single site */
    EVc_CTMU3QuadSite           /* CTMU_3 - Femto3200, direct path, quad site */
};

struct InstalledDigitalbaselinePerBoard {
  evC_board_types_t board_types;
  int actual_board_baseline;
  int found_board_baseline;
};

struct ev_hsio_setup_t {
    // UHSIO char    ac_dc_coupling[EV_NUM_HSIO_PINS]; // cache 0 base
    // UHSIO evh_hsio_mode hsio_mode[EV_NUM_HSIO_BRDS];
    void    Init();                           // clears the ac_dc_coupling array to 0
};



typedef struct tester_config_struct {   /* hardware configuration summary struct */

  boolean full_config_loaded;				/* FALSE when initially created. TRUE means this struct
							   has "real" data loaded */
  int32 tester_type;					/* tester type bit */
  int32 baseline;					/* system hardware baseline */
private:
  int32 low_baseline;					/* mixed baseline support */
  int32 baseline_groups;				/* mixed baseline support */

public:
  boolean valid_baseline_for_hw_ss;                     /* Hardware Stored States enable flag based on baseline */
  boolean valid_baseline_for_ppmu_fi;                        /* Force Current enable flag based on baseline */
  int32 test_head;					/* test head selection */
  int32 max_test_head;					/* maximum amount of test heads */
  int32 max_segments;                                   /* maximum number of segments / igens */
  int32 max_digital_pins;                               /* maximum number pins set by 'user_config' file */

  int32 first_hvdp_farm;
  int32 last_hvdp_chan;					/* last HVDP tester channel */

  int abdb_start_chan;					/* Starting Channel for ABDB */
  struct test_head_struct head[MAX_TEST_HEAD];		/* test head information */
  evC_ctmu_type_t ctmu;				        /* CTMU type */
  boolean split_mem;				        /* memories split between test heads */
  evC_bus_type_t bus_type;                              /* standard or glink bus type*/
  boolean dvm_hw_decompress;				/* cbifgl2 dvm capability */

  evC_dps_board_types ps_type[MAX_DPS_CONTROLLERS_ARRAYSIZE];	/* dps board type ( Synchro and enVision DPS ) */

  boolean time_sets[TOTAL_TIMING_SETS];			/* array of used timesets */

  evC_board_types_t FX_BoardChan_Map[MAX_TESTER_PINS_ARRAYSIZE]; /* array to Map a Channel to the Board Type */
  evC_board_types_t HSIO_BoardChan_Map[EV_HSIO_MAX_CHANNEL];     /* array to Map a Channel to the Board Type */
  boolean FXSlot32ModeChanMap[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];

  int32 DPM_size[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_DPM];		/* per board DPM sizes */
  int32 CPM_size[MAX_CPM_BOARDS];       	        /* per board CPM sizes */
  boolean form_used[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_FARM];	/* format/response selections */
  int32   period_mask;					/* period vernier mask */
  int32   digital_crate;				/* digital crate type */
  int32   test_head_type;                               /* test head type */

  boolean quad_used[MAX_QUAD];				/* quad selections */
  struct min_max_struct CPM;				/* CPM size selection */
  struct min_max_struct DPM;				/* DPM size selection */
  struct min_max_struct DWSM;				/* DWSM size selection */
  struct min_max_struct RLM;				/* RLM size selection */
  boolean tsint_used[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_TSEQ];    /* TSINTs used by Test Program */
  boolean diag_mode;                                    /* diagnostic mode flag */
  int  EX2HFi_adapter_rev;                           /* HFi adapter board revision in FX1 tester */
  char EX2HFi_adapter_name[SMALL_BUFF_SIZE];          /* HFi adapter board name in FX1 tester*/

  // bitwise digital pin used array, used to send info to TPA
  int32 digital_pin_used[EV_NUM_LOGIC_PINS / 32];

  struct InstalledDigitalCagesInTester InstalledDigitalCages;
  struct InstalledDigitalbaselinePerBoard  DigitalbaselineInBoard[MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_PE];
  boolean PpmuInFIMode;
  ev_hsio_setup_t hsio_setup;

private:
  HWFeatures hw_features;                               /* licensed & installed hardware features */
public:
  unsigned32 user_controls_low;


#if __cplusplus
    void       DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;
    void       Init();
    boolean    GetCTMUStatus();                          /* CTMU resource status */
    void       SetHeadType(int32 tester_type);     /* Set the Head Type */
    evC_board_types_t GetPREF();      /* PREF board type */
    boolean    GetResponse(int index);     /* response board status */
    int32      GetTesterType();            /* bit encoded tester type */
    void       SetBaseline(int baseline);  /* hardware baseline */
    int        GetBaseline() const;
    int        GetLowBaseline() const;
    evC_board_types_t GetPECType(int32 head, int32 channel);

    /* return number of test heads configured */

    int32      GetMaxDigitalPins() {return max_digital_pins;}

    int32      GetMaxTestHead() {return max_test_head;}

    int32      GetTestHead()    {return test_head;}       /* currently selected test head */

    int GetMinBaselineFoundByBoardtype(evC_board_types_t);

    int GetBoardBaseline(evD_DigitalTypes type);
    /* highest numbered tester channel available for a test head */

    int32      GetMaxPin(int Head) {return head[Head].max_pin;}
    HWFeatures GetHWFeature();             /* get HW feature enable flag(s) */

    // UHSIO void       SetHSIOCoupling (int32 tpin, bool value);

#endif
} tester_config_struct;


typedef struct system_config_struct {    /* system configuration - full complement of data */

    struct tester_config_struct      tester_config;                         /* configuration summary */
    struct evC_board_id_struct_t     bd_array[MAX_BOARDS_PER_SYS];          /* configuration by boards */

#if __cplusplus
    void     DebugDump(FILE *fout=stderr,unsigned int indent=0, const char* section=NULL) const;
    void     Init();
    boolean  GetDiagMode();
    boolean  GetCTMUStatus();
    void     SetBaseline(int baseline);           /* hardware baseline */
    int      GetBaseline() const;
    int      GetLowBaseline() const;
    int32    GetTestHead();                       /* currently selected test head */
    HWFeatures GetHWFeature();                        /* get HW feature enable flag(s) */

    int GetPeTypeSize();            /* get pe_type[] array size */
    int GetHeadSize();              /* get head[] array size */
    int GetPsTypeSize();            /* get ps_type[] array size */
    int GetTimeSetSize();           /* get time_sets[] array size */
    int GetDpmSize();               /* get DPM_size[] array size */
    int GetCpmSize();               /* get CPM_size[] array size */
    int GetFormatUsedSize();        /* get form_used[] array size */
    int GetQuadUsedSize();          /* get quad_used[] array size */
    int GetBoardIndex(evC_board_cat_t category, int32 head, int32 tpa, int32 instance);  /* find a board and return its array location */
    boolean AddBoardToArray (evC_board_id_struct_t *bd);  /* add a board to the end of the board array */
    void BdsToConfig();  /* generate a summary config based on the board array data */
    void SetInstalledDigitalCages(evC_board_id_struct_t *bds );
    void IntializationInstalledDigitalCages( );
#endif

} system_config_struct;

#endif // WIN32 //added for porting to ASLX

#endif				       /* USER_CONFIG_H */
