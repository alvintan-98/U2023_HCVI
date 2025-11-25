#ifndef EXTM_INIT_H
#define EXTM_INIT_H

#include "ICompatibility.h"
#include "extm_shared.h"

class ev_multi_int32;
extern int evm_is_sync_table_obj ();

#define MAX_TMS 10

#define MAX_CHANS 2048
#define SIZE 1024
#define MAX_HEAD_NUM 2

//#ifdef COBRA
#define DDP_MAX_CHANS 512
//#else
//#define DDP_MAX_CHANS 128
//#endif

typedef struct
    { 
    unsigned short *data;  /* Points to malloc'ed memory containing all pinmap and apk data */
    unsigned short *pin_instr_to_ipin_array; 
    unsigned short *ipin_site_to_chan_array; 
    unsigned short *pin_info_vector; 
    unsigned short *pin_activate_vector; 
    unsigned short *pin_deactivate_vector; 
    unsigned short n_pins;
    unsigned short n_instrs;
    unsigned short n_sites;
    unsigned short n_pin_groups;
    unsigned short first_pin_group;
    } PINMAP_STRUCT;

extern void * getVptrFrmAP(void);
extern unsigned short getWdFrmAP(void);
extern unsigned int getLWdFrmAP(void);
extern float getFltFrmAP(void);
extern double getDblFrmAP(void);
extern char * get_string(void);
extern int getIntFrmAP(void);

extern int get_chan(void);
extern int get_set(void);
extern int get_list_c(void);
extern int get_list_v(void);
extern int get_chan2(void);
extern int get_set2(void);
extern int get_list_c2(void);
extern int get_list_v2(void);

extern int extm_check_power(void);

extern int ipin_to_chan(unsigned short ipin, unsigned int site);
extern bool ExtmMapDigitalPins ( PINMAP_STRUCT * pinmap_ptr, unsigned int n_pins, unsigned int n_instrs, 
				 unsigned int n_sites, bool HVDP );
extern void ResetDigitalMap ( void );

extern char tester_name[SIZE];
extern char ltx_path[SIZE];
extern char tester_dir[SIZE];

extern void write_to_tester(char *buff);
extern void read_from_tester(char *buff);

/* definitions of flags for printing to log file*/
/* flags may be ored */
#define EXTM_P_FILE   0x0004    /* Causes msg to be written to tc log file*/
#define EXTM_P_PRT    0x0008    /* Cuases msg to be printf'd */
#define EXTM_P_DATAVIEWER   0x0010    /* BOOTUP_MSG  to dataviewer */
#define EXTM_P_BTUP     (EXTM_P_DATAVIEWER | EXTM_P_FILE)    /* BOOTUP_MSG  to dataviewer */

extern void tcLog (unsigned int flags, const char *format, ...);

extern int extm_interface_version;
extern int tc_debug_flag;
extern unsigned short driver_debug_flag; 
extern unsigned short ap_tmid;

extern unsigned int * extm_abort_flag;

typedef union
{
  unsigned char    *bptr;
  unsigned short   *wptr;
  unsigned int    *lptr;
  float            *fptr;
  double           *dptr;
}  AP_PTR ;

typedef union
{
  unsigned short w[2];
  float f;
  unsigned int lw;
  void * adr;
  int i;
} FOUR_BYTE;

typedef union
{
  unsigned short w[4];
  double d;
  unsigned int l[2];
} EIGHT_BYTE;

extern AP_PTR ap_ptr;

extern unsigned short chan_list[MAX_CHANS];
extern unsigned short num_chans;

extern unsigned short chan_list2[MAX_CHANS];
extern unsigned short num_chans2;

/* Start of PIN Stuff */

#define EXTM_MAX_SITES 16
#define PINMAP_BOUND_ERR  0xfffd

extern int using_pins;
extern int using_pins2;
extern unsigned int   chan_output_index[MAX_CHANS];

extern int get_pin(void);
extern int get_pin2(void);
extern int get_pinlist_c(void);
extern int get_pinlist2_c(void);
extern int get_pinlist_v(void);
extern int get_pinlist2_v(void);
extern int extm_load_pinmap(void);
extern void set_active_sites(void);

extern int get_num_sites(void);

/* End of PIN Stuff */

extern void add_data_buffer ( void * buffer, unsigned int size, bool unload = true );
extern void add_pin_data    ( void * buffer, unsigned int size, bool unload = true );

extern unsigned short LoadBoardList ( const char * driverId, CHANNEL_MAP ** map );

typedef int (*EXTM_FPTR)(void);

/**********************************************/
/* Things that have to be defined in wrappers */
/**********************************************/

extern int extm_gen_status ( void );
extern int extm_get_status_args ( void );
extern int extm_get_inventory ( void );
extern int extm_gen_user_config ( void );
extern int extm_set_active_sites ( void );
extern int extm_wrapper_load ( void );

extern void extm_init_status ( void );

extern EXTM_FPTR extm_func[];
extern unsigned short StartOpcode;
extern unsigned short EndOpcode;

extern unsigned short ExtmID;

extern EXTM_BUFF  *get_data (void);
extern void       init_data_buff (void);

extern void extm_activate_head(unsigned short);
extern void extm_reinitialize_cookie(void);

extern bool extm_init_wrapper ( void );
extern bool extm_reset_wrapper ( void );
extern int  extm_set_tip(void);
extern int  extm_clr_tip(void);

extern PINMAP_STRUCT extm_pinmap;

extern int (*extmGetPin)(char *);
extern int (*extmGetPingroupID)(char *);
extern int (*extmGetPingroup)(int, unsigned short *, unsigned int);
extern int (*extmGetPinlist)(char *, unsigned short *, unsigned int);


/* Enumeration of GPIB addresses.
   Note: Do not use EIM addresses in any way in instrument drivers
*/
enum
{
    GPIB_ADDR_PROBER_HANDLER_1  =  1,   /* EIM: Prober/Handler default address */
    GPIB_ADDR_PROBER_HANDLER_2  =  2,	/* EIM: Prober/Handler (legacy head 2 default) */
    GPIB_ADDR_UHIB_DEFAULT      =  5,	/* EIM: UHIB (parallel interface) */
    GPIB_ADDR_SMA_1             =  8,	/* Used by applications */
    GPIB_ADDR_SMA_2             =  9,	/* Used by applications */
    GPIB_ADDR_RF_URV5_METER     =  9,	/* Used in RF  Calibration */
    GPIB_ADDR_RF_SMIQ_SMATE_1   = 11,	/* Used in RF subsystem */
    GPIB_ADDR_RF_SMIQ_SMATE_2   = 12,	/* Used in RF subsystem */
    GPIB_ADDR_RF_SMIQ_SMATE_3   = 13,	/* Used in RF subsystem */
    GPIB_ADDR_RF_SMIQ_SMATE_4   = 14,	/* Used in RF subsystem */
    GPIB_ADDR_RF_SMIQ_SMATE_5   = 15,	/* Used in RF subsystem */
    GPIB_ADDR_LOW_JITTER_GEN    = 19,	/* Used in GTOs subsystem */
    GPIB_ADDR_DVM_3458A         = 20,	/* DCTM calibration and in applications */
    GPIB_ADDR_DVM_DC34401A      = 22,	/* X-series calibration programs as a system DVM */
    GPIB_ADDR_NRVD_PWR_METER    = 23,	/* Used in GTOs calibration */
    GPIB_ADDR_END           	= -1	/* END OF LIST MARKER */
};

/* get list of instrument GPIB addresses terminated with GPIB_ADDR_END */
const short* get_instrument_gpib_addr_list();
size_t       get_instrument_gpib_addr_list_size(); /* size not counting GPIB_ADDR_END */

#endif




