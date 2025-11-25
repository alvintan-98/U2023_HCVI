#ifndef rt_system_DEFINED
#define rt_system_DEFINED

#include "rt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Some functions declared in this file are exported
 * from the NT library etdc.lib. The macro ETDCAPI
 * sets the import/export condition.
 */
//##ModelId=3FCF75B403E7
#ifndef ELCAPI
#ifdef Kalos_NT
#if !defined(_insideELC_)
#define ELCAPI _declspec(dllimport)
#else
#define ELCAPI _declspec(dllexport)
#endif
#else
#define ELCAPI
#endif
#endif


#if 0
/******************************************
 ***          Virtual Pin Map           ***
 ******************************************/

enum RtVp {
  RT_VP_SYS_CH  = (S_OM_VP_RAM0-1),
  RT_VP_ALL_CH  = (RT_VP_SYS_CH-1),
  RT_VP_ODD_CH  = (RT_VP_ALL_CH-1),
  RT_VP_EVEN_CH = (RT_VP_ODD_CH-1),
  // cal/diag reserved 
  RT_VP_CD0		= (RT_VP_EVEN_CH-1),
  RT_VP_CD1		= (RT_VP_CD0-1),
  RT_VP_CD2		= (RT_VP_CD1-1),
  RT_VP_USER0	= (RT_VP_CD2-1),
  RT_VP_USER1	= (RT_VP_USER0-1),
  RT_VP_USER2	= (RT_VP_USER1-1),
  RT_VP_NULL    = (RT_VP_USER2-1), // null vpin (no chnls enabled) 
  //insert new definitions above this line and equate to the last below
  RT_VP_END_GLBL= RT_VP_NULL,
  
  RT_VP_UTIL_0	= N_CHNL,
  RT_VP_UTIL_1	= (RT_VP_UTIL_0+1),
  RT_VP_UTIL_2	= (RT_VP_UTIL_1+1),
  RT_VP_UTIL_3	= (RT_VP_UTIL_2+1),
  RT_VP_UTIL_4	= (RT_VP_UTIL_3+1),
  RT_VP_UTIL_5	= (RT_VP_UTIL_4+1),
  RT_VP_UTIL_6	= (RT_VP_UTIL_5+1),
  RT_VP_UTIL_7	= (RT_VP_UTIL_6+1),
  RT_VP_UTIL_8	= (RT_VP_UTIL_7+1),
  RT_VP_UTIL_9	= (RT_VP_UTIL_8+1),
  RT_VP_UTIL_10	= (RT_VP_UTIL_9+1),
  RT_VP_UTIL_11	= (RT_VP_UTIL_10+1),
  RT_VP_UTIL_12	= (RT_VP_UTIL_11+1),
  RT_VP_UTIL_13	= (RT_VP_UTIL_12+1),
  RT_VP_UTIL_14	= (RT_VP_UTIL_13+1),
  RT_VP_UTIL_15	= (RT_VP_UTIL_14+1),
  RT_VP_UTIL_16	= (RT_VP_UTIL_15+1),
  RT_VP_UTIL_17	= (RT_VP_UTIL_16+1),
  RT_VP_UTIL_18	= (RT_VP_UTIL_17+1),
  RT_VP_UTIL_19	= (RT_VP_UTIL_18+1),
  RT_VP_UTIL_20	= (RT_VP_UTIL_19+1),
  RT_VP_UTIL_21	= (RT_VP_UTIL_20+1),
  RT_VP_UTIL_22	= (RT_VP_UTIL_21+1),
  RT_VP_UTIL_23	= (RT_VP_UTIL_22+1),
  RT_VP_UTIL_24	= (RT_VP_UTIL_23+1),
  RT_VP_UTIL_25	= (RT_VP_UTIL_24+1),
  RT_VP_UTIL_26	= (RT_VP_UTIL_25+1),
  RT_VP_UTIL_27	= (RT_VP_UTIL_26+1),
  RT_VP_UTIL_28	= (RT_VP_UTIL_27+1),
  RT_VP_UTIL_29	= (RT_VP_UTIL_28+1),
  RT_VP_UTIL_30	= (RT_VP_UTIL_29+1),
  RT_VP_UTIL_31	= (RT_VP_UTIL_30+1),
  RT_VP_UTIL_ALL= (RT_VP_UTIL_31+1),
  
  // aliases 
  RT_VP_ADC   = RT_VP_UTIL_1,
//   RT_VP_CLAMP = RT_VP_UTIL_0, 
//   RT_VP_VCC0  = RT_VP_UTIL_0, 
//   RT_VP_VCC1  = RT_VP_UTIL_0, 
//   RT_VP_VPP0  = RT_VP_UTIL_0, 
//   RT_VP_VPP1  = RT_VP_UTIL_0, 
  RT_VP_CAL   = RT_VP_UTIL_0,
  RT_VP_SYNC  = RT_VP_UTIL_0,
  RT_VP_VRLD  = RT_VP_UTIL_0,      // VRload VP 
};
#endif

#define FIRST_PRE_DEF	RT_VP_END_GLBL
#define CLEAR_TO_HERE	RT_VP_EVEN_CH

/* number of omni channels per register in RAM0 */
//##ModelId=3FCF75B5006D
#define RT_VP_RAM0_WDTH  24

/*
enum RtVpMap {
  RT_VP_MAP_OMNI = 1<<0,
  RT_VP_MAP_ANC  = 1<<1
};
*/

extern STATUS rt_vp_set_vp(UINT vp);
extern STATUS rt_vp_get_vp(UINT *vp);
extern STATUS rt_vp_set_vp_map(UINT vp, UINT *pinList);
extern STATUS rt_vp_clear(UINT first_vp, UINT last_vp);

/******************************************
 ***     Run-Time Mode of Operations    ***
 ******************************************/
extern STATUS rt_init_vars();
/******************************************
 ***           Channel Mapping          ***
 ******************************************/

/*
 * channel types 
 * PSUEDO channels are also PEPSUEDO, but the reverse is not true
 */
#define RT_CH_NORMAL   0x0100
#define RT_CH_PEPSUEDO 0x0200
#define RT_CH_PSUEDO   0x0400
#define RT_CH_UTILITY  0x0800
#define RT_CH_EXTRA    0x1000
/* Obsolete in K2, To be removed all the places refering them been cleaned */
#define RT_CH_MASTER   0x0800
#define RT_CH_SLAVE    0x1000

extern BOOL rt_kalos_check_chan(int ch, unsigned flags);
extern UINT rt_kalos_map_chan(UINT ch);
extern UINT rt_kalos_map_section(UINT ch);

/******************************************
 ***            Timers                  ***
 ******************************************/
extern STATUS rt_timer_set_smart_timer(REAL the_pause);
extern STATUS rt_timer_get_smart_timer(REAL *the_pause);
extern STATUS rt_timer_clear_smart_timer();

/******************************************
 ***      Initialization Routines       ***
 ******************************************/
extern STATUS rt_kalos_init(void);
extern STATUS rt_system_init(void);
/* Lisa: 7/20/2004
extern STATUS rt_vp_init(void);
*/
extern STATUS rt_vp_init(UINT board_offset);
extern STATUS rt_dc_init(void);
extern STATUS rt_tg_init(void);
extern STATUS rt_pg_init(void);

#if 0
/******************************************
 ***           Search Routine - moved to rt_search.h***
 ******************************************/
#define LINEAR  0
#define BINARY  1

typedef struct{ 
  int search_type;            /* binary or linear */
  UINT *vplist;               /* pointer to vplist */
  REAL lo_limit;              /* low end of the search */
  REAL hi_limit;              /* high end of the search */
  REAL lsb;                   /* system resolution */
  int low_pass;               /* flag, true if no fails are expected at lo_limit */
  UINT rule;                  /* number of fails which determines value has been found */
  REAL fail_val;              /* value assigned to channel if it failed */
  REAL *search_val;           /* pointer to array of search results values*/
  void (*setup_run)(UINT*);   /* this functions will load up the hardware, run the
                                 patgen burst, and collect the fail counter data 
                                 into fail-results array */
} SEARCH;

extern STATUS rt_search(SEARCH *);

#endif

/******************************************
 ***           Conversions              ***
 ******************************************/
/*
 * runtime allow the conversion between runtime standard uints
 * and kalos binary coded decimal.
 */
/*
typedef enum {
  RT_CONV_TG_TSET     =  0,         // TG TSET                  
  RT_CONV_TG_PER      =  1,         // TG Period                
  RT_CONV_TG_CAL      =  2,         // TG EVEN/ODD CAL          
  RT_CONV_PE_VIH      =  3,         // VIH                      
  RT_CONV_PE_VIL      =  4,         // VIL                      
  RT_CONV_PE_VOH      =  5,         // VOH                      
  RT_CONV_PE_VOL      =  6,         // VOL                      
  RT_CONV_PE_IOH      =  7,         // IOH                      
  RT_CONV_PE_IOL      =  8,         // IOL                      
  RT_CONV_PE_VTH      =  9,         // VTH                      
  RT_CONV_PE_VIHH     =  10,        // VIHH                     
  RT_CONV_PMU_FV      =  11,        // PMU Force V              
  RT_CONV_PMU_MV      =  12,        // PMU Measure V            
  RT_CONV_PMU_FFV     =  13,        // PMU Fast Force V         
  RT_CONV_PMU_FI_2D5UA=  14,        // PMU Force I @2.5uA       
  RT_CONV_PMU_FI_25UA =  15,        // PMU Force I @25uA        
  RT_CONV_PMU_FI_250UA=  16,        // PMU Force I @250uA       
  RT_CONV_PMU_FI_2D5MA=  17,        // PMU Force I @2.5mA       
  RT_CONV_PMU_FI_25MA =  18,        // PMU Force I @25mA        
  RT_CONV_PMU_MI_2D5UA=  19,        // PMU Measure I @2.5uA     
  RT_CONV_PMU_MI_25UA =  20,        // PMU Measure I @25uA      
  RT_CONV_PMU_MI_250UA=  21,        // PMU Measure I @250uA     
  RT_CONV_PMU_MI_2D5MA=  22,        // PMU Measure I @2.5mA     
  RT_CONV_PMU_MI_25MA =  23,        // PMU Measure I @25mA      
  RT_CONV_ADC_X1      =  24,        // ADC X1 Input             
  RT_CONV_ADC_X10     =  25,        // ADC X10 Input            
  RT_CONV_PMU_VLIM       =  26,     // PMU Cmp Limit Voltage    
  RT_CONV_PMU_ILIM_2D5UA =  27,     // PMU Cmp Limit I @2.5uA   
  RT_CONV_PMU_ILIM_25UA  =  28,     // PMU Cmp Limit I @25uA    
  RT_CONV_PMU_ILIM_250UA =  29,     // PMU Cmp Limit I @250uA   
  RT_CONV_PMU_ILIM_2D5MA =  30,     // PMU Cmp Limit I @2.5mA   
  RT_CONV_PMU_ILIM_25MA  =  31,     // PMU Cmp Limit I @25mA    
  RT_CONV_VCC_VOLT   = 32,          // DPS VCC Voltage          
  RT_CONV_VPP_VOLT   = 33,          // DPS VPP Voltage          
  RT_CONV_VCC_ILIMIT = 34,          // DPS VCC Current Limit    
  RT_CONV_VPP_ILIMIT = 35,          // DPS VPP Current Limit    
  RT_CONV_VCC_ICOMP  = 36,          // DPS VCC Current Compare  
  RT_CONV_VPP_ICOMP  = 37,          // DPS VPP Current Compare  
  RT_CONV_CLAMP_VOLT = 38,          // PE Clamp Voltage         
  RT_CONV_CLAMP_ALRM = 39,          // PE Clamp Alarm           
  RT_CONV_VCC_MON    = 40,          // DPS VCC Current Monitor  
  RT_CONV_VPP_MON    = 41,          // DPS VPP Current Monitor  
  RT_CONV_CLAMP_MON  = 42,          // PE Clamp Current Monitor 
  RT_CONV_TIMER      = 43,          // ABC 24/32 bit timers     
  RT_CONV_ADC_HIRES  = 44,          // * A/D average with 32 bits resolution
} RtConvKey;
*/

ELCAPI STATUS rt_conv_int_to_kalos(RtConvKey key, INT val, UINT *data);
ELCAPI STATUS rt_conv_real_to_kalos(RtConvKey key, REAL val, UINT *data);
ELCAPI STATUS rt_conv_kalos_to_int(RtConvKey key, UINT data, INT *val);
ELCAPI STATUS rt_conv_kalos_to_real(RtConvKey key, UINT data, REAL *val);
/* conversion to and from fundamental units of volts and amps.  The         */
/* original  functins mentioning real use units of microvolts and nanoamps. */
/***************************************
 ***            EEPROM               ***
 ***************************************/

/* Obsolete - Use Nvm interface (hwconf.h) */
//##ModelId=3FCF75AD0346
typedef enum {
  KALOS_EEPROM_SRAM0         = 0,
  KALOS_EEPROM_SRAM1         = 1,
  KALOS_EEPROM_PMU             = 2,
  KALOS_EEPROM_DPS              = 3,
  KALOS_EEPROM_DAC             = 4,
  KALOS_EEPROM_ONBOARD  = 5,
  KALOS_EEPROM_I960              = 6,
  KALOS_EEPROM_BACKPLANE = 7
} RtKalosEEPROM;

//##ModelId=3FCF75AE00BD
typedef enum {
  LDBOARD_EEPROM_X24C02  = 0,
  LDBOARD_EEPROM_X24C04  = 1,
  LDBOARD_EEPROM_X24C08  = 2,
  LDBOARD_EEPROM_X24C16  = 3,
} RtLdboardEEPROM;

/* Obsolete - disabled for all but PMU factory cal data */
/* Use Nvm interface (hwconf.h)                         */
extern STATUS  rt_kalos_eeprom_get (
    int which_eeprom,   /* which eeprom                */
    char *p_data,       /* where to put data in memory */
    int  nbytes,        /* number of bytes to read     */
    int  offset         /* byte offset into EEPROM     */
    );

extern STATUS rt_ldboard_eeprom_set 
    (
    int  which_type,    /* which eeprom type           */
    const char *p_data, /* where to get data in memory */
    int  nbytes,        /* number of bytes to write    */
    int  offset         /* byte offset into EEPROM     */
    );

extern STATUS rt_ldboard_eeprom_get
    (
    int  which_type,    /* eeprom type                 */
    char *p_data,       /* where to put data in memory */
    int  nbytes,        /* number of bytes to read     */
    int  offset         /* byte offset into EEPROM     */
    );



/***************************************
 ***         128-Mbit Flash           ***
 ***************************************/

extern STATUS rt_kalos_flash_read
    (
    char *p_data,       /* where to put data in memory  */
    int  nbytes,        /* nmuber of words to read      */
    int  block,         /* flash block to read from     */
    int  block_offset,   /* byte offset into flash block */
	UINT slice_number	/* target slice */
    );

extern STATUS rt_kalos_flash_write
    (
    char *p_data,       /* where to get data in memory  */
    int  nbytes,        /* nmuber of words to write     */
    int  block,         /* flash block to write to      */
    int  block_offset,   /* byte offset into flash block */
	UINT slice_number	/* target slice */
    );

extern STATUS rt_kalos_flash_erase
    (
    int  block,          /* flash block to be erased     */
	UINT slice_number    /* slice where flash block is*/
    );

extern STATUS rt_flash_init_hdr(void);

/* Busy error */
void RtBusyError(const char* format,...);


#ifdef __cplusplus
}
#endif

#endif /* rt_system_DEFINED */


