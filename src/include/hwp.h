#ifndef __HWP_H__
#define __HWP_H__

/***************************************************************************

	/tmp_mnt/net/disk3/project/bl5/sar/include/s.hwp.h

	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Header file for the Trillium Hardware primitives.

	Created: Don Organ, October 6, 1988

	History:
	  3-14-90 .MED.	Changed doubles to floats on HWP routines and removed
			declarations of tr_write_b_nc and tr_read_b_nc.
	  4-12-90 .MED. Changed include tr_reg_names.h to register_names.h.
          9-16-93 .Neela Modified to build under C++.
          2-28-95  vas  Added macro EV_ALLPIN_WRITE
         12-13-96  vas  Deleted declarations of short register primitives for Delta Series (SPR LTXtr08407)
         12-17-96  vas  Revised for Delta NT (SPR LTXtr08407).
         04-07-97  vas  Revised for Delta NT TPAT/TPATNT usage (SPR LTXtr08407).
         06-17-97  vas  Deleted EV_ALLPIN_WRITE macro (SPR LTXtr11584).
         10/24/97 -mpb- Added temporary #define for DeltaNT MarkerMulti.
         08-15-04  vas  Added EVH_PPMU_PINS & EVH_AP_PINS (SPR 89924).
	 11-30-04 niraj Moved #define EV_HWP_PIN_LOOP from hwp.cxx and evHWP.cxx (SPR : 95686)

 ***************************************************************************/

#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef STATEMENT_ID
#include <statement_id.h>
#endif

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef PHASE_SA_TOOLS
#include <Multi_Float.hxx>
#include <Multi_Int.hxx>
#include <Multi_UnsignedInt.hxx>
#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif
#endif

#include <stage_dependencies.h>

 /* Read a value from, or write a value to a hardware register. There are multiple versions, as
    distinguished by the suffixes:
 
 _b: Binary form - the value is read or written in the format described in the register manual.
    Calibration will take place if appropriate.
 
 _f: Floating point form - the value is a floating point representation. The floating point to (or
    from) binary conversion will be performed by this primitive. Calibration will take place.
 
 _nc: Modifies one of the two previous forms - No calibration will occur.
 
 The parameters have the following meanings:
 
 reg_name: This is an enumeration (not the address of the register) which identifies the register.
    This enumeration is used as an index into a run-time data table which will identify the
    address, as well as calibration and other information.
 
 pins: Not used for all registers. Indicates the channel number of the register to be accessed.
    (This may be a DPS number or some other non-pin function). If this value is between 0 and 1023,
    it indicates a specific device oriented pin-channel to be accessed (each TPA knows which which
    device pin-channels it can access). If it is a number greater than 1023, then (pins-1023)
    becomes an index into the pin-group table (stored locally in each TPA). If a pin-group is
    written to, each pin in that group is written to individually (in the order they exist in the
    pin-group table). If a pin-group is read from, the value of the first pin in the group is
    returned; if any other pin in the group has a different value, a error is generated. If a value
    of -1 is passed, all pins are accessed.
 
 value: The register value to be written. If floating point (_f form) a conversion will occur.
    Calibration factors will be applied to this value, if approriate.
 
 file: Identifies the C source file name which generated (either directly or indirectly) this call.
 
 line: The line number where this call was generated from in the above file.
 
 */
/* this is to make sure default arguments can be used in a mix environment */

enum digital_select{
    Digital_Pins = 1,
    SSync_Clk_Pins = 2
};

#ifndef __cplusplus
#define DEFAULT_ARGS( val )
#else
#define DEFAULT_ARGS( val ) = val
#endif

extern int32 hwp_first_hsio_instance; // Initialized by tr_set_hsio_resource_offset ()
extern int32 hwp_last_hsio_instance;  // Initialized by tr_set_hsio_resource_offset ()
extern void tr_set_hsio_resource_offset(int32 offset, int32 num_resources);  // Defined in FX1_hwp.cxx

extern void tr_write(reg_names reg_name, int32 instance, int32 value);
extern void tr_write_hsio(reg_names reg_name, int32 instance, int32 value);
extern void tr_write_2TP(reg_names reg_name, int32 instance, int32 value);
extern int32 tr_read(reg_names reg_name, int32 instance);
extern int32 tr_read_hsio(reg_names reg_name, int32 instance);
extern void tr_write_b( reg_names reg_name, int32 pins, int32 value);
extern void tr_write_f( reg_names reg_name, int32 pins, tr_float_t value, int32 range = 0);
extern void tr_write_f_nc( reg_names reg_name, int32 pins, tr_float_t value);
extern int32 tr_read_b( reg_names reg_name, int32 pins);
extern tr_float_t tr_read_f( reg_names reg_name, int32 pins, int32 range = 0);
extern int32 tr_read_FirstInstancePerSystem (reg_names reg_name, int32 instance);
extern int32 tr_read_FirstInstancePerBoard (reg_names reg_name, int32 instance);
extern int32 tr_read_AllInstancePerSystem (reg_names reg_name, int32 instance);
extern int32 tr_read_AllPinRead (reg_names reg_name, int32 instance);
extern int32 tr_read_AllPinRead_hsio (reg_names reg_name, int32 instance);
extern int32 tr_read_busy_poll (reg_names reg_name, int32 instance);

extern void ev_write_marker(reg_names reg, int32 t_pin, tr_float_t value, int32 actual_ts, int32 *last_ts);
extern void ev_write_dr_marker(reg_names reg, int32 pins, tr_float_t value, int32 virtual_ts);
extern void ev_write_cp_marker(reg_names reg, int32 pins, tr_float_t value, int32 virtual_ts);

extern void tr_write_dma32(reg_names reg_name, int32 instance, int32 *data, int32 size);
extern void tr_write_dma64(reg_names reg_name, int32 instance, int32 *data, int32 size);
extern void tr_all_reg_write(reg_names reg_name, int32 instance, int32 num_vectors, int32 *data);
extern void tr_all_reg_write_same_data(reg_names reg_name, int32 instance, int32 num_vectors, int32 data);
extern void tr_block_reg_write(reg_names reg_name, int32 instance, int32 num_vectors, int32 *data);
extern void tr_block_reg_write_same_data(reg_names reg_name, int32 instance, int32 num_vectors, int32 data);
extern void tr_all_reg_write16_same_data(reg_names reg_name, int32 instance, int32 num_vectors, int16 data);


/* enum used for source sync loading for VX5.  Used in the functions below. */
/* The values are what the BIBB needs in BBCMPMOD */
/* Bit0 and Bit1 are from HFM modes: 00= DMM, 01=TMM, 02=QMM	*/
/* Bit2 is single channel used or both channels of pair used: 0=single_used, 1=pair_used  */
/* Bit3 is normal mode or source sync mode: 0=Normal, 1=SourceSync	*/
/* Bit8 is the XOR bit. 0=XOR not enable, 1=XOR enable */
enum EVP_HFM_SS_LOAD_MODE {
    EVP_LOAD_DMM_NORMAL_SINGLE_CHAN 	= 0x210, /* Normal DMM Loading single chan used */ 
    EVP_LOAD_TMM_NORMAL_SINGLE_CHAN 	= 0x211, /* Normal TMM Loading single chan used */ 
    EVP_LOAD_QMM_NORMAL_SINGLE_CHAN 	= 0x212, /* Normal QMM Loading single chan used */ 
    EVP_LOAD_DMM_NORMAL			= 0x214, /* Normal DMM loading both chan used  	*/
    EVP_LOAD_TMM_NORMAL			= 0x215, /* Normal TMM loading both chan used  	*/
    EVP_LOAD_QMM_NORMAL 		= 0x216, /* Normal QMM loading both chan used  	*/
    EVP_LOAD_DMM_SS 			= 0x218, /* Source Sync DMM loading Single chan used */
    EVP_LOAD_QMM_SS 			= 0x21A, /* Source Sync QMM loading Single chan used */
    EVP_LOAD_DMM_SS_MODE4 		= 0x21C, /* Source Sync DMM loading both chan used */
    EVP_LOAD_QMM_SS_MODE4 		= 0x21E, /* Source Sync QMM loading both chan used */
    EVP_LOAD_XOR_QMM			= 0x316, /* XOR QMM loading both chan used */
    EVP_LOAD_XOR_TMM			= 0x315  /* XOR TMM loading both chan used */
};

extern boolean tr_write_decompression(int32 vsegid, unsigned32 t_pin, unsigned32 start_addr, int start_addr_mod, int lookup_table_size, int num_vec_words, int *LookupBuffer, int *DataBuffer, boolean write_decomp_addr_reg, boolean store_cache_lookup_table, boolean use_cache_lookup_table, int pat_pid, boolean print_debug);
extern boolean tr_init_decompression(int pat_pid, boolean print_debug);
extern boolean tr_wait_decompression_complete(boolean print_debug, unsigned32 start_addr, int pat_pid);
/*
extern void verilog_register_write (int32,int32);
extern void verilog_register_read (int 32);
*/



extern void ev_PPMU_Cache_Reset();
extern void ev_PPMU_Cache_Config();
extern int32 ev_GetActiveInstrument(int32 channel);

extern int write_sim_reg(int32 reg_name,int32 reg_offset,int32 data);
extern int32 read_sim_reg(int32 reg_name,int32 reg_offset);


/************************ routines that have to deal with test context  ************/

extern int32 evCxt_TestHead();
extern int32 *evCxt_PinFlag();
extern int32 *evCxt_PmuConfig();
extern int32 evCxt_TpaNum();
extern void evCxt_GetFirstinstalledChannel(int);

/************************ routines that deals with Stored State stuff ***************/
extern boolean InStoredStateMode;	/* the flag to check to see if we are in stored state */
extern boolean evInStoredState();
extern void ev_SwitchToSS();
extern void ev_SwitchToNormal();
extern void ev_SS_Exception(reg_names reg_name, int32 instance, int32 value);
extern void tr_write_SS(reg_names reg_name, int32 instance, int32 value);
extern void tr_write_SS_hsio(reg_names reg_name, int32 instance, int32 value);
extern void tr_write_2TP_SS(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_wpb_SS(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_std_SS(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_std_allpin_SS(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_StoredState(reg_names reg_name, int32 instance, int32 value);


/************************ routines to deal with Big Space Reads/Writes for FX hardware ****/
// extern void tr_write_ssba (unsigned int slot, unsigned int big_reg_name, unsigned short val);
// extern unsigned short tr_read_ssba (unsigned int slot, unsigned int big_reg_name);

// const unsigned shorts are for Big Space Registers.
// The addresses come from the spec.
// const unsigned short    B_SSBA_SYNC	= 0x84; /* cage is not decoded with this addr. */

/************************ Done with Big Space Stuff *******************************/



#ifdef	__cplusplus	/* inline only in C++ */
inline unsigned32 ev_ss_RMW_encode( reg_names reg, int32 inst )
{
	return( (((unsigned32) reg << 16) & 0xFFFF0000) | 
		(((unsigned32) inst) & 0xFFFF) );
}

inline reg_names ev_ss_RMW_decode_name(unsigned32 data)
{
	return( (reg_names) ((data >> 16) & 0xFFFF) );
}

inline reg_names ev_ss_RMW_decode_instance(unsigned32 data)
{
	return( (reg_names) (data & 0xFFFF) );
}


/* C++ HWP */

#ifndef PHASE_SA_TOOLS
#include <evPin.hxx>
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range);
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value); /* no range, no cal */
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_int32 &value);
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_unsigned_int &value);

void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range, digital_select pin_select);
void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, digital_select pin_select); /* no range, no cal */
void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_int32 &value, digital_select pin_select);
// void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_unsigned_int &value, digital_select pin_select);	// HELP: Where is the definition?

void 		evWrite(reg_names reg_name, const evPin &Pgid, ev_multi_float &value, ev_multi_int32 &range);
void 		evWrite(reg_names reg_name, const evPin &Pgid, ev_multi_float &value); /* no range, no cal */
void 		evWrite(reg_names reg_name, const evPin &Pgid, ev_multi_int32 &value);
void 		evWrite(reg_names reg_name, const evPin &Pgid, ev_multi_unsigned_int &value);

void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value, int32 range);
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value); /* no range, no cal */
void 		evWrite(reg_names reg_name, const EV_Pgid &Pgid, int32 value);

void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value, int32 range, digital_select pin_select);
void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value, digital_select pin_select); /* no range, no cal */
void            evWriteDigital(reg_names reg_name, const EV_Pgid &Pgid, int32 value, digital_select pin_select);

void 		evWrite(reg_names reg_name, const evTestCh &Channel, tr_float_t value, int32 range);
void 		evWrite(reg_names reg_name, const evTestCh &Channel, tr_float_t value); /* no range, no cal */
void 		evWrite(reg_names reg_name, const evTestCh &Channel, int32 value);
// void 		evWrite(reg_names reg_name, const evTestCh &Channel, int32 value);	// HELP : Duplicate declaration

void 		evWriteDigital(reg_names reg_name, const evTestCh &Channel, int32 value, digital_select pin_select);

void 		evWrite(reg_names reg_name, const evPin &Pgid, tr_float_t value, int32 range);
void 		evWrite(reg_names reg_name, const evPin &Pgid, tr_float_t value); /* no range, no cal */
void 		evWrite(reg_names reg_name, const evPin &Pgid, int32 value);
// void 		evWrite(reg_names reg_name, const evPin &Pgid, int32 value);	// HELP : Dulicate declaration

void 		evWrite(reg_names reg_name, int32 Pgid, tr_float_t value); /* to keep the old stuff alive */
void 		evWrite(reg_names reg_name, int32 Pgid, tr_float_t value, int32 range);
void 		evWrite(reg_names reg_name, int32 Pgid, int32 value);
// void 		evWrite(reg_names reg_name, int32 Pgid, int32 value);	// HELP : Duplicate declaration

void            evWriteDigital(reg_names reg_name, int32 Pgid, tr_float_t value, digital_select pin_select); /* to keep the old stuff alive */
void            evWriteDigital(reg_names reg_name, int32 Pgid, tr_float_t value, int32 range, digital_select pin_select);
void            evWriteDigital(reg_names reg_name, int32 Pgid, int32 value, digital_select pin_select);
// void            evWriteDigital(reg_names reg_name, int32 Pgid, int32 value, digital_select pin_select);	// HELP : Duplicate declaration

void 		evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range);
void 		evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value);
void 		evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_int32 &value);
void 		evRead(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_unsigned_int &value);

void            evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value, ev_multi_int32 &range);
void            evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_float &value);
void            evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_int32 &value);
void            evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, ev_multi_unsigned_int &value);

void 		evRead(reg_names reg_name, const evPin &Pgid, ev_multi_float &value, ev_multi_int32 &range);
void 		evRead(reg_names reg_name, const evPin &Pgid, ev_multi_float &value);
void 		evRead(reg_names reg_name, const evPin &Pgid, ev_multi_int32 &value);
void 		evRead(reg_names reg_name, const evPin &Pgid, ev_multi_unsigned_int &value);

tr_float_t 	evRead(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value, int32 range);
tr_float_t 	evRead(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value);
int32 		evRead(reg_names reg_name, const EV_Pgid &Pgid, int32 &value);

tr_float_t      evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value, int32 range);
tr_float_t      evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t &value);
int32           evReadDigital(reg_names reg_name, const EV_Pgid &Pgid, int32 &value);

tr_float_t 	evRead(reg_names reg_name, const evTestCh &Channel, tr_float_t &value, int32 range);
tr_float_t 	evRead(reg_names reg_name, const evTestCh &Channel, tr_float_t &value);
int32 		evRead(reg_names reg_name, const evTestCh &Channel, int32 &value);

tr_float_t 	evReadDigital(reg_names reg_name, const evTestCh &Channel, tr_float_t &value, int32 range);
tr_float_t 	evReadDigital(reg_names reg_name, const evTestCh &Channel, tr_float_t &value);
int32 		evReadDigital(reg_names reg_name, const evTestCh &Channel, int32 &value);

tr_float_t 	evRead(reg_names reg_name, const evPin &Pgid, tr_float_t &value, int32 range);
tr_float_t 	evRead(reg_names reg_name, const evPin &Pgid, tr_float_t &value);
int32 		evRead(reg_names reg_name, const evPin &Pgid, int32 &value);

tr_float_t 	evRead(reg_names reg_name, int32 Pgid, tr_float_t &value, int32 range);
tr_float_t 	evRead(reg_names reg_name, int32 Pgid, tr_float_t &value);
int32 		evRead(reg_names reg_name, int32 Pgid, int32 &value);

tr_float_t      evReadDigital(reg_names reg_name, int32 Pgid, tr_float_t &value, int32 range);
tr_float_t      evReadDigital(reg_names reg_name, int32 Pgid, tr_float_t &value);
int32           evReadDigital(reg_names reg_name, int32 Pgid, int32 &value);

#endif

#endif /* __cplusplus */

/************************ catch memory routines **********************/
extern int32 catch_mem_init();
extern int32 catch_mem_free();
extern void wr_catch_wpb(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_std(reg_names reg_name, int32 instance, int32 value);
extern void wr_catch_std_allpin(reg_names reg_name, int32 instance, int32 value);
extern int32 rd_catch_std(reg_names reg_name, int32 instance);


/**** Delay functions *****/
extern int ev_delay( tr_float_t dtime /* time to delay in seconds */);
extern int ev_set_delay( tr_float_t dtime /* time to delay in seconds */);
extern int ev_delay_wait();
extern int ev_delay_reset();

/**** EEPROM functions *****/
extern int ee_read( int32 instance, int32 address );
    
/************* handle interrupts *******************/
extern void handle_ltx_bus_interrupt();
extern void handle_tr_bus_interrupt();

#define EVH_PPMU_PINS                   0x1            /* digital pin PPMU resource */
#define EVH_AP_PINS                     0x2            /* analog pin AP resource    */   
#define EVH_OVI_PINS                    0x4            /* analog pin OVI resource   */  
#define EVH_VI16_PINS                   0x8            /* analog pin VI16 resource  */  
#define EVH_HCOVI_PINS                  0x10           /* analog pin HCOVI resource*/  
#define EVH_VI16B_PINS                  0x20           /* analog pin VI16B resource  */ 
#define EVH_INSTRUMENT_MASK             (EVH_PPMU_PINS | EVH_AP_PINS | EVH_OVI_PINS | EVH_VI16_PINS | EVH_HCOVI_PINS | EVH_VI16B_PINS)
#define EVH_ENABLE_VCLAMPS              0x40000000     /* flag indicating whether to enable PPMU Vclamps */

#define EVH_DIFF_NON_INVERTING		0x10
#define EVH_DIFF_INVERTING		0x20
#define EVH_DIFF_SETUP_MASK		0x30
#define EVH_DIFF_DISABLE		0x40
#define EVH_DIFF_ENABLE			0x80
#define EVH_DIFF_CONTROL_MASK		0xC0
#define EVH_DIFF_VX5_PROGRAM		0x80000000 
#define EVH_DIFF_MASK_BIT		1	/* 0 = non-inverting, 1 = inverting */
#define EVH_DIFF_COMPARE_MODE_CNTL      0x0
#define EVH_DIFF_COMP_BY_PIN_MODE       0x100
#define EVH_VOC_SPECIFIED               0x200
#define EVH_VOL_VOH_NATIVE              0x400
#define EVH_VOL_VOH_CALCULATED          0x800

inline int EVH_PeBoardNum (int t_pin)	{
return ((t_pin / PINS_PER_PE) & 0x1F); 
}
#define EVH_TIMESET_SWITCH_BOTH		0x100	/* Redundant dual mode */
#define EVH_TIMESET_SWITCH_DATA0	0x200	/* Data 0 independent dual mode */
#define EVH_TIMESET_SWITCH_DATA1	0x300	/* Data 1 independent dual mode */
#define EVH_TIMESET_SWITCH_DATA		0x400	/* Place holder to identify independent data mode needed */
#define EVH_ALL_TIMESETS_BIT		0x500	/* Sync clock, load all timesets with redundant values */
#define EVH_MULTI_TIMESETS_BIT		0x600	/* Sync clock, load (bit 0 - 5) number of timesets */
#define EVH_NO_ACTION_DEF		0x700	/* No action for pins during instrument setup */
#define EVH_INST_SETUP			0x800	/* Instrument setup definition */
#define EVH_AS_SETUP			0x900	/* Instrument setup definition for analog send (HR) */
#define EVH_AR_SETUP			0xA00	/* Instrument setup definition for analog receive (HR) */
#define EVH_DIFF_SETUP			0xB00	/* Inverting diff pins setup */
#define EVH_AS_SETUP			0x900	/* Instrument setup definition for analog send (HR) */
#define EVH_AR_SETUP			0xA00	/* Instrument setup definition for analog receive (HR) */
#define EVH_TIMESET_FIELD_MASK		0x7FFFFFF
#define EVH_CONTROL_FIELD_MASK		0xFFFF0000
#define EVH_CONTROL_TYPE_MASK		0x7F00
#define EVH_CONTROL_COUNT_MASK		0xFF

#define EVH_FD2_TS_OFFSET		16

/**** handle sync clock free running *****/
/**** handle pin state during multisite suspend *****/
#define EVr_PIN_STATE_OFF       1
#define EVr_PIN_STATE_ON_LO     2
#define EVr_PIN_STATE_ON_HI     3
#define EVr_PIN_STATE_PAT       4
#define EVr_PIN_STATE_DISC      5

#define EVr_EEP_PART_NUM        0
#define EVr_EEP_REV             1
#define EVr_EEP_SRNUM_HI        2
#define EVr_EEP_SRNUM_LO        3
#define EVr_EEP_VAR             4
#define EVr_EEP_CHKSUM          4

#if defined(TPA)

#ifndef TR_PIN_GROUPS
#include <pin_group.h>
#endif
#ifndef STORED_STATE_HXX__
#include <StoredState.hxx>
#endif

/* Note : #define EV_HWP_PIN_LOOP have been moved here, as its used by multiple files. */

/* this macro, yes it is a macro because the pin loop needed a bunch of local variables  	*/
/* that are required by the caller, that will expand the pgid into tester channels and execute  */
/* the statements once per channel.								*/
/*  example:											*/
/*												*/
/*	EV_HWP_PIN_LOOP ( Pgid, site, channel, reg_info[reg_name].mapped, 			*/
/*		{ 										*/
/*		bvalue = reg_info[reg_name].write_cal(reg_name,channel,value[site],range[site]);*/
/*		routine ( reg_name, channel, bvalue );						*/
/*		}										*/
/*												*/
/* Please use this only under extreme cases otherwise use:					*/
/*												*/
/*	evChannelIterator Loop(Pgid, reg_info[reg_name].mapped);				*/
/*	while((channel = Loop.Next()) != TR_NULL_PIN) {						*/
/*		bvalue = reg_info[reg_name].write_cal(reg_name,channel,				*/
/*						value[Loop.GetSite()],range[Loop.GetSite()]);	*/
/*		routine ( reg_name, channel, bvalue );						*/
/*												*/

#define EV_HWP_PIN_LOOP( hide_pgid, hide_site, hide_channel, hide_mapped, hide_to_do) \
    int hide_index = 0; \
    int hide_site = 1; \
    evPin *hide_ptr = NULL; \
    int (*hide_GetTestCh)(const evPin &, int &, int&) = NULL; \
    if ( hide_mapped ) { \
        hide_GetTestCh =  evMultiPinMap::GetMappedTesterChannel; \
    } else { \
        hide_GetTestCh = evMultiPinMap::GetTesterChannel; \
    } \
    int hide_channel = 0; \
    if (EV_IsPin(hide_pgid)) { /* just do one pin */ \
        evPin Pin; \
        Pin.Set(hide_pgid); \
        while((hide_channel = hide_GetTestCh( Pin, hide_site, hide_index)) != TR_NULL_PIN ) { \
            hide_to_do; \
            if (hide_site == ev_NoSite) \
                break; \
        } \
    } else  /* deal with pin groups */ if (EV_ValidGroup(hide_pgid)) { \
        hide_ptr =  EV_GetGroup((int32) hide_pgid).GetPins(); \
        while( (*hide_ptr).Get() != END_OF_ITEM && (*hide_ptr).Get() == TR_NULL_PIN) \
            hide_ptr++; \
        while ((*hide_ptr).Get() != END_OF_ITEM) { \
            hide_index = 0; \
            hide_site = 0; \
            while((hide_channel=hide_GetTestCh(*hide_ptr,hide_site,hide_index))!=TR_NULL_PIN) { \
                hide_to_do; \
                if (hide_site == ev_NoSite) \
                    break; \
            } \
            hide_ptr++; \
            while( (*hide_ptr).Get() != END_OF_ITEM && (*hide_ptr).Get() == TR_NULL_PIN) \
                hide_ptr++; \
        } \
    } else { \
        EV_WARNING1(FALSE,"Invalid Pin group %d called in Hardware primitive pin loop", (int)hide_pgid); \
    }

#define EV_HWP_DIG_PIN_LOOP( hide_pgid, hide_site, hide_channel, hide_mapped, hide_pin_select, hide_to_do) \
    int hide_index = 0; \
    int hide_site = 1; \
    evPin *hide_ptr = NULL; \
    int (*hide_GetTestCh)(const evPin &, int &, int&) = NULL; \
    if ( hide_mapped ) { \
        hide_GetTestCh =  evMultiPinMap::GetMappedTesterChannel; \
    } else { \
        hide_GetTestCh = evMultiPinMap::GetTesterChannel; \
    } \
    int hide_channel = 0; \
    if (EV_IsPin(hide_pgid)) { /* just do one pin */ \
        evPin Pin; \
        Pin.Set(hide_pgid); \
        while((hide_channel = hide_GetTestCh( Pin, hide_site, hide_index)) != TR_NULL_PIN ) \
	   if ((hide_channel >= 0) && (hide_channel < EV_NUM_LOGIC_PINS) && (hide_pin_select & Digital_Pins)) { \
               hide_to_do; \
               if (hide_site == ev_NoSite) \
                   break; \
           } \
	   else if((hide_channel >= ev_FIRST_EXT_SS_CLOCK) && (hide_channel <= ev_LAST_EXT_SS_CLOCK) && (hide_pin_select & SSync_Clk_Pins)) { \
               hide_to_do; \
               if (hide_site == ev_NoSite) \
                   break; \
           } \
    } else  /* deal with pin groups */ if (EV_ValidGroup(hide_pgid)) { \
        hide_ptr =  EV_GetGroup((int32) hide_pgid).GetPins(); \
        while( (*hide_ptr).Get() != END_OF_ITEM && (*hide_ptr).Get() == TR_NULL_PIN) \
            hide_ptr++; \
        while ((*hide_ptr).Get() != END_OF_ITEM) { \
            hide_index = 0; \
            hide_site = 0; \
            while((hide_channel=hide_GetTestCh(*hide_ptr,hide_site,hide_index))!=TR_NULL_PIN) { \
	        if ((hide_channel >= 0) && (hide_channel < EV_NUM_LOGIC_PINS) && (hide_pin_select & Digital_Pins)) { \
                    hide_to_do; \
                    if (hide_site == ev_NoSite) \
                        break; \
                } \
	        else if((hide_channel >= ev_FIRST_EXT_SS_CLOCK) && (hide_channel <= ev_LAST_EXT_SS_CLOCK) && (hide_pin_select & SSync_Clk_Pins)) { \
                    hide_to_do; \
                    if (hide_site == ev_NoSite) \
                        break; \
                } \
            } \
            hide_ptr++; \
            while( (*hide_ptr).Get() != END_OF_ITEM && (*hide_ptr).Get() == TR_NULL_PIN) \
                hide_ptr++; \
        } \
    } else { \
        EV_WARNING1(FALSE,"Invalid Pin group %d called in Hardware primitive pin loop", (int)hide_pgid); \
    }


/*
  A driver which sets no-action to upper 64 timesets.
  Upon successful completion a TRUE is returned, FALSE otherwise.
 */
boolean ev_VLSI_clear_upper_timesets ();

#endif /* TPA */

#endif /*!__HWP_H__ */
