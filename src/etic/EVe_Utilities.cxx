
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Utilities.cxx
// Created: Feb 17, 1995
// Description:
//     This file holds any kind of support routines for the etics. This includes
//     routines that call old rtls etc.
// History:
//   JWY 6-14-95  Insert running mode condition in EVe_verifyPinGroup
//    05-20-99  vas  PMU/PPMU relay sequencing support for Test Methods (SPR LTXun02409).
//    08-03-99  vas  Correct coding error in ev_PpmuPostConnect() (SPR LTXun02409).
//    06-17-02  jw   Updated for VX4 (SPR LTXun21833)  
//    07-28-03  ss   Updated evWrite/evRead to evWriteDigital/evReadDigital to handle SSync Clk Pins.(SRP ID# 76631)

#include <etic/EVe_Utilities.hxx>
#include <tpa_stage3.h>
#include <memory.h>
#include "include/etic/EVe_PinTypeMix.hxx"
#include "include/etic/EVe_Validate.hxx"

// this conflicts with Xlib.h

/*-h- lwalign (num) 
 * 
 *      LWORD       num     - number to lword align
 * 
 *      lwalign lword aligns num.  This simply implies returning
 *      the next multiple-of-4 number if num is not a multiple of 4 yet.
 */ 

#define lwalign(num)     (((num) + 3) & ~3)

#ifdef TPA
// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( !ev_tpa_pause_flag )
#else

// HARD_RESET_TEST():
//   1 = No Reset
//   0 = Reset
#define HARD_RESET_TEST() ( tr_sp->reset_flag == EVs_RUN_MODE )
#endif

/*################################################################
  ##### Handshake routine with TPA.  Data is transfered back and
  ##### forth, as needed.
  ################################################################*/

EVe_TMSCommBlock::
EVe_TMSCommBlock() : ROff( 0 ), WOff( 0 ) {
	// Nothing to do
}
		
EVe_TMSCommBlock::
~EVe_TMSCommBlock() {
	// Nothing to do
}

int EVe_TMSCommBlock::
Send(void *data, int len) volatile {
	EV_ASSERT0(len >= 0, "EVe_TMSCommBlock::Send() - Length less than 0");

	char *data_int = (char*) data;
	char *data_end = data_int + len;

	// Gate on the size of the write
	if( len < 80000 ) {
		// Unoptimized for short writes (faster in this case)

		// Loop till all the data is gone
		int roff;
		while( data_int < data_end && HARD_RESET_TEST() ) {
			roff = ROff;
			if( WOff >= roff ) {
				if( (WOff == (EVe_TMS_MAX_BUFF_SIZE - 1)) && roff == 0 )
					continue;
				Data[WOff] = *data_int++;
				if( (WOff + 1) == EVe_TMS_MAX_BUFF_SIZE )
					WOff = 0;
				else
					WOff = WOff + 1;
			} else {
				if( WOff != (roff - 1) ) {
					Data[WOff] = *data_int++;
				        WOff = WOff + 1;
				}
			}
		}
	} else {
		// Optimized for longer writes (using memcpy)
		int roff;
		int size;
	
		// Loop till all the data is gone
		while( data_int < data_end && HARD_RESET_TEST() ) {
			// Cache the rptr because it can change
			roff = ROff;
	
			// Get the maximum linear send size
			if( roff <= WOff ) {
				if( roff != 0 ) {
					size = EVe_TMS_MAX_BUFF_SIZE - WOff;
				} else {
					size = EVe_TMS_MAX_BUFF_SIZE - WOff - 1;
				}
			} else {
				size = roff - WOff - 1;
			}
	
			// If the amount remaining is less, use it instead
			if( data_end - data_int < size ) {
				size = data_end - data_int;
			}
	
			// Write the data and update pointers
			memcpy( (void *) &Data[WOff], data_int, size );
			data_int += size;
		
			// Wrap the value if we are past the end of the buffer
			if( (WOff + size) >= EVe_TMS_MAX_BUFF_SIZE )
				WOff = WOff + (size - EVe_TMS_MAX_BUFF_SIZE);
			else
				WOff = WOff + size;
		}
	}
	return HARD_RESET_TEST();
}

int EVe_TMSCommBlock::
Receive(void *data, int len) volatile {
	EV_ASSERT0(len >= 0, "EVe_TMSCommBlock::Receive() - Length less than 0");

	char *data_int = (char*) data;
	char *data_end = data_int + len;

	// Gate on the size of the read
	if( len < 80000 ) {

		// Unoptimized for short reads (faster in this case)
		while( data_int < data_end && HARD_RESET_TEST() ) {
			if( WOff != ROff ) {
				*data_int++ = Data[ROff];
				if( (ROff + 1) ==  EVe_TMS_MAX_BUFF_SIZE)
					ROff = 0;
				else
					ROff = ROff + 1;
			}
		}
	} else {
		// Optimized for longer reads (using memcpy)
		int woff;
		int size;

		while( data_int < data_end && HARD_RESET_TEST() ) {
			// Cache the wptr because it can change
			woff = WOff;
	
			// Get the maximum linear receive size
			if( woff < ROff ) {
				size = EVe_TMS_MAX_BUFF_SIZE - ROff;
			} else {
				size = woff - ROff;
			}
	
			// If the amount remaining is less, use it instead
			if( data_end - data_int < size ) {
				size = data_end - data_int;
			}
	
			// Write the data and update pointers
			memcpy( (void*) data_int, (void*) &Data[ROff], size );
			data_int += size;
		
			// Wrap the value if we are past the end of the buffer
			if( (ROff + size) >= EVe_TMS_MAX_BUFF_SIZE )
				ROff = ROff + (size - EVe_TMS_MAX_BUFF_SIZE);
			else
				ROff = ROff + size;
		}
	}
	return HARD_RESET_TEST();
}

int EVe_TMSCommBlock::
WaitTillReceived(void) volatile const {
	while( ROff != WOff && HARD_RESET_TEST() );
	
	return HARD_RESET_TEST();

}


#if defined(TPA)

void PinInfo::
SetInfo (unsigned16 channel, unsigned16 site) 
{ 
    Channel = channel; 
    Site = site; 
}

void PinInfo::
SetInfo (unsigned16 channel, unsigned16 site, int32 index) 
{
    Channel = channel; 
    Site = site; 
    Index = index; 
}

#endif//#if defined(TPA)

#if PHASE_EXEC_LIB 






const int MAX_SET_SIZE = 2048;
const int BPB         = 8; // number of bits per byte



#endif




#include<tpa.h>

/* Bits that can be set in EVt_DPR_NAME->TPA_RunTimeErrorFlags */

#define EV_NO_RUNTIME_ERR_CHECK 0x00000001
#define EV_RUNTIME_ERR_MASK     0xFFFFFFFE
#define EV_PEC_INTERRUPT        0x00000002
#define EV_DPRO_EXT_FIFO_OVFL   0x00000004
#define EV_DPRO_INT_FIFO_OVFL   0x00000008
#define EV_GLOBAL_FAIL_FAULT	0x00000010
#define EV_PATGEN_DISCREPANCY_FAULT	0x00000020
#define EV_ECPS_HIGH_TEMPERATURE_FAULT	0x00000040

/* Functions to set/clear/check bits in EVt_DPR_NAME->TPA_RunTimeErrorFlags */

void	EVe_ClearRunTimeErrorFlags()	{ EVt_DPR_NAME->TPA_RunTimeErrorFlags &= EV_NO_RUNTIME_ERR_CHECK;
                                          EVt_DPR_NAME->TPA_RunTimeErrorData = 0; }


void    EVe_EnableRunTimeErrorCheck ()  { EVt_DPR_NAME->TPA_RunTimeErrorFlags &= ~EV_NO_RUNTIME_ERR_CHECK; }












#if !defined(TPA)

void oops (char *buff) { tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff); }

#include<evx_commands.hxx>
#include<evIterator.hxx>
#include<rtts_stubs.h>
#include<Device.hxx>
#include<TestProg_TRIL.hxx>


#endif

#if !TPA

#define FORCE_MODE 0
#define MEASURE_MODE 1


// check for withing voltage clamp spec

// return a class that contains multiple Pgids based on the resources behind the pins
// derived from the input Pgid.
// divy up the pins for the case of Force V Measure I


evc_PecResourceGroups::
evc_PecResourceGroups():
    forceLoad(), forcePPMU(), forceCPMU(), measurePPMU(), measureCPMU() 
{
}
void evc_PecResourceGroups::
setF_Load(evc_Pgid &pins)    
{ 
    forceLoad = (EV_Pgid) pins; 
}

void evc_PecResourceGroups::
setF_PPMU(evc_Pgid &pins) 
{ 
    forcePPMU = (EV_Pgid) pins; 
}
void evc_PecResourceGroups::
setF_CPMU(evc_Pgid &pins) 
{ 
    forceCPMU = (EV_Pgid) pins; 
}
void evc_PecResourceGroups::
setM_PPMU(evc_Pgid &pins) 
{ 
    measurePPMU = (EV_Pgid) pins; 
}
void evc_PecResourceGroups::
setM_CPMU(evc_Pgid &pins) 
{
    measureCPMU = (EV_Pgid) pins; 
}

evc_TesterResourceGroups::
evc_TesterResourceGroups():
    memberPins(), nonmemberPins() 
{
}

evc_Pgid evc_TesterResourceGroups::
GetMemberPins()    
{ 
    return (evc_Pgid)memberPins; 
}

evc_Pgid evc_TesterResourceGroups::
GetNonMemberPins()    
{ 
    return (evc_Pgid)nonmemberPins; 
}

void
evc_TesterResourceGroups::AddMemberPin( int pin )
{
	if( memberPins == EV_Pgid::NIL )
	{
		memberPins = pin;
	}
	else if(memberPins.IsPin())
	{
		int this_pin = memberPins;
		memberPins = EV_CURTP->ev_GetCachedPgid();
		memberPins +=  this_pin;
	        memberPins +=  pin;
	}
	else
	    memberPins +=  pin;
}

void
evc_TesterResourceGroups::AddNonMemberPin( int pin )
{
	if( nonmemberPins == EV_Pgid::NIL )
	{
		nonmemberPins = pin;
	}
	else if(nonmemberPins.IsPin())
	{
		int this_pin = nonmemberPins;
		nonmemberPins = EV_CURTP->ev_GetCachedPgid();
		nonmemberPins +=  this_pin;
	        nonmemberPins +=  pin;
	}
	else
	    nonmemberPins +=  pin;
}

void
evc_TesterResourceGroups::clear()
{ 
  memberPins = EV_Pgid::NIL, nonmemberPins = EV_Pgid::NIL;
}

evc_TesterResourceGroups& 
evc_TesterResourceGroups::operator= (const evc_TesterResourceGroups& other)
{
    if( this != &other )
    {
        memberPins = other.memberPins;
        nonmemberPins  = other.nonmemberPins;
    }
    return (*this);
}

evc_TesterResourceGroups::evc_TesterResourceGroups( const evc_TesterResourceGroups& other )
    : memberPins(other.memberPins), nonmemberPins(other.nonmemberPins)
{   
}

evc_Pgid get_tester_resource_pins(evc_TesterResourceGroups &groups, const EV_Pgid &pgid, ...) {
                                  // variable arguments expects one or more ev_TesterResourceType arguments
    int num_pins = 0;
    int *pins = pgid.GetPinList(num_pins);

    // make sure the groups structure is clean
    groups.clear();

    // now make sure the passed in pin group is all happy (resources setup)
    EVe_VerifyPinGroup(pgid);

    // walk the pin loop, add the pins to the appropriate groups
    for( int pin = 0; pin < num_pins; pin++ ) {
         boolean resource_found = FALSE;
         EV_PinResourceFlags ResFlag;
         ev_TesterResourceType tmp_type;

         ResFlag = EV_CURTP -> GetPinResourceFlags (pins[pin]);

         va_list argp;
         va_start(argp,&pgid);

         while (1) {
	   tmp_type = (ev_TesterResourceType) va_arg(argp, int /*ev_TesterResourceType*/ );
	    if( tmp_type >= evDigitalPin && tmp_type < ev_MaxResourceType) 
	    {
             if (ResFlag.TestBit(tmp_type))
	     {
                 resource_found = TRUE;
                 groups.AddMemberPin(pins[pin]);
                 break; 
             }
	    }
	    else break;
	 }
         va_end(argp);

         if (!resource_found) {
              groups.AddNonMemberPin(pins[pin]);
	 }
    }
    return(groups.GetMemberPins());
}

evc_PecResourceGroups& 
evc_PecResourceGroups::operator= (const evc_PecResourceGroups& other)
{
    if( this != &other )
    {
        forceLoad = other.forceLoad;
        forcePPMU = other.forcePPMU;
        forceCPMU = other.forceCPMU;
        measurePPMU = other.measurePPMU;
        measureCPMU = other.measureCPMU;
    }
    return (*this);
}

evc_PecResourceGroups::evc_PecResourceGroups( const evc_PecResourceGroups& other )
    : forceLoad(other.forceLoad), forcePPMU(other.forcePPMU), forceCPMU(other.forceCPMU),measurePPMU(other.measurePPMU), measureCPMU(other.measureCPMU)
{   
}
#endif//#if !TPA

#if TPA

// check for withing voltage spec
boolean within_ppmu_voltage_spec(int mode, tr_float_t minV, tr_float_t maxV, int channel)
{
    channel = channel; // to get ride of compiler warnings

    // get the V constraints on the PPMU
	tr_float_t min_v = 0;
	tr_float_t max_v = 0;
	switch (mode)
	{
		case FORCE_MODE:
		min_v = ev_conf.MinPpmuFV;
		max_v = ev_conf.MaxPpmuFV;
		break;
		case MEASURE_MODE:
		min_v = ev_conf.MinPpmuMV;
		max_v = ev_conf.MaxPpmuMV;
		break;
	}
    
#define MINV_GOOD ((minV >= min_v) && (minV <= max_v))
#define MAXV_GOOD ((maxV >= min_v) && (maxV <= max_v))
    
    if(maxV != TR_NO_FLOAT){
	if(minV != TR_NO_FLOAT){
	    if( MINV_GOOD && MAXV_GOOD ) return TRUE;
	}
	else{
	    if( MAXV_GOOD ) return TRUE;
	}
    }
    else{
	if( minV != TR_NO_FLOAT ){
	    if( MINV_GOOD ) return TRUE;
	}
	else{
	    return TRUE;
	}
    }
    return FALSE;
}
#endif

#if !TPA
boolean ev_StuffPinNameFromChannel(char *buff, int buff_len, int &sitenum, int32 channel)
{
    const int num_tester_pins =  EV_MAX_POSSIBLE_TESTER_PINS;
    int Sites[ev_MaxSite+1];
    int NSites = 0;
    ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
    int site = 0;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        Sites[NSites++] = site;

    for (int ii = 0; ii < num_tester_pins; ii++) {
        for (site = 0; site < NSites; site++) {
             if (EV_CURTP -> GetPinLog (ii, Sites[site]) == channel) {
                 EV_Pgid pgid = ii;
                 const char *pname = pgid.GetName();
                 if (pname != NULL) {
                      int len = strlen(pname);
                      if (len >= buff_len)
                           len = buff_len - 1;
                      strncpy(buff, pname, len+1);
                      sitenum = Sites[site];
                      return TRUE;
                 }
             }
        }
    }
    sitenum = -1;
    sprintf(buff, "Unknown resource : %s", evX_ResourceName(ev_TesterResource(channel)).c_str());
    return FALSE;
}
#endif

#if TPA
#endif /* TPA */


#if PHASE_EXEC_LIB



boolean IsHSIOPinType(const EV_Pgid& pin_def, const char *funcName )
{
    char error_msg[512];
    boolean ret_val = TRUE;
    ev_pintype_states_t types_used;
    evc_TesterResourceGroups groups;
    get_tester_resource_pins(groups,(EV_Pgid)pin_def,evHSIO,ev_MaxResourceType);
    if (groups.GetNonMemberPins().Valid()) {
	pin_type_mix(groups.GetNonMemberPins(), types_used );
	if (!types_used.NullPin) {
	    sprintf(error_msg,"Pins are not capable of serdes_pins function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
	    ret_val = FALSE;
	}
    }

    if( ret_val == FALSE ) {
	StoreTextError(error_msg, funcName );
    }

    return ret_val;    
}

boolean IsHSIOACCouple(const EV_Pgid& Pgid)
{
// UHSIO, Deprecated, always returns 0
    return FALSE;
//     bool ret_val = true;
    
//     evPinIterator PIter(Pgid);
//     ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
//     for (EV_Pgid pin = PIter.Next(); !PIter.Done(); pin = PIter.Next()) {
// 	int iTchNum = pin.GetTCNum( Iter.Start() );	
// 	ret_val = ev_ts->UserConfig.GetHSIOCoupling ( iTchNum ) || ret_val;
//     }

//     if( !ret_val )
// 	return FALSE;

//     return TRUE;
}
#endif
