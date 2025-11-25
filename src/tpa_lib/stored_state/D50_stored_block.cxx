
/*
  History:
    06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
    08-11-98  vas  Disable write to second TPAT stored state memory (SPR LTXsj22232)
    09-23-98  vas  Re-enable write to second TPAT stored state memory (SPR LTXsjxxxxx)
*/

#include <cstdint>
#include <stdio.h>
#include <ev_stored_state.h>
#include <tpa_test_context.h>

/********************************************************************************/
/* SubStoredState_BLK: Stored block of Stored states.                           */
/********************************************************************************/

boolean SubStoredState_BLK::
TypeChange(ev_sb_type &type) const
{
	return (boolean)(type != SubStoredState);
}


boolean SubStoredState_BLK::
Execute()
{
	boolean Ret = TRUE;
	ev_StoredState *ptr;
	int32 FinalSize = Size();	/* this save one load from memory per loop */
	for(int cnt = 0; cnt < FinalSize; cnt++) {
		ptr = Global_SS_Array -> GetSS((int) Id[cnt]);
		if (ptr != (ev_StoredState *) NULL) {   /* if stored state exists */
			Ret = ( ptr->Execute() ? 
					( Ret ? TRUE : FALSE )	
					:
					FALSE);
		}
	}
	return(Ret);
}

void SubStoredState_BLK::
Write (unsigned32 *, unsigned32 id )
{
	ev_StoredState *ptr = Global_SS_Array -> GetSS(id);
	if (ptr != (ev_StoredState *) NULL) {   /* if stored state exists */
		ptr->Execute();
		ptr->Reg(ev_SS_Owner::SubStateUsage, 0, CreatorId());	/* register the usage */
		Id[IncSize()] = id;
	}
}

SubStoredState_BLK::
~SubStoredState_BLK()
{
	for(int cnt = 0; cnt < Size(); cnt++) {
		if (Id[cnt] != EV_SS_ID_INVALID) { 
			Global_SS_Array -> DeAllocate(ev_SS_Owner::SubStateUsage, 
				0, CreatorId(), (int) Id[cnt]);
			Id[cnt] = EV_SS_ID_INVALID;
		}
	}
}


void SubStoredState_BLK::
Dump(void *Stream)
{

	evFPrint(Stream,"SubStoredState_BLK:: creator = %04d this = %08x\n", CreatorId(), this);

	ev_StoredState *ptr;
	for(int cnt = 0; cnt < Size(); cnt++) {
		ptr = Global_SS_Array -> GetSS((const int) Id[cnt]);

		evFPrint(Stream,"\t(%2d) ********** : ");

		if (ptr != (ev_StoredState *) NULL) {   /* if stored state exists */
			ptr->Dump(Stream);
		} else {
			evFPrint(Stream, " NULL\n");
		}
	}
}
/********************************************************************************/
/* Basic Address/Data Pair Class						*/
/********************************************************************************/
void evSS_AddrDataPair::
ProcessOneWrite( unsigned32 *Addr, unsigned32 Value, int BlkSize )
{
	if ((Data.size() % BlkSize) == 0) {
		APtr.reserve(APtr.size() + BlkSize);
		Data.reserve(Data.size() + BlkSize);
	}
	APtr.push_back(uintptr_t(Addr));
	Data.push_back(Value);
}

void evSS_AddrDataPair::
Close()
{
	if (Size()) { /* if there is something in the block, down size it */
#ifdef M64BIT
		APtr.shrink_to_fit();
		Data.shrink_to_fit();
#else
		APtr.resize(Size());
		Data.resize(Size());
#endif
	}
}

/* Execute method is in tester specific file */

void evSS_AddrDataPair::
BaseDump(void *Stream) const
{
	int lbreak = 0;


	evFPrint(Stream,"\t\t");

	for(int cnt = 0; cnt < Size(); cnt++) {
		evFPrint(Stream,"| %016lX : %08X (%d) ", APtr[cnt], Data[cnt], cnt);
		if (lbreak++ & 0x1) {
			evFPrint(Stream,"\n\t\t");
		}
	}
	evFPrint(Stream,"\n");
}

/********************************************************************************/
/* LTX_AddrDataPair_BLK:	Address/Data Pairs over the LTX bus 		*/
/********************************************************************************/

/* Execute method is in tester specific file */


/* return TRUE if the requested type must require a new block to stored */ 
boolean LTX_AddrDataPair_BLK::
TypeChange(ev_sb_type &type) const
{
	switch(type) {
#if defined(NO_TPAT)
		case ev_sb_blk::Tri_AddrDataPair	:
#endif
		case ev_sb_blk::Tri_AddrDataPair	:
		case ev_sb_blk::LTX_AddrDataPair	:
		case ev_sb_blk::CatchUpdate		:
			if (ev_GPCI_System) {
				type = LTX_AddrDataPair;
				return(FALSE);	/* all these can be lumped together */
			} else {
				return(type == ev_sb_blk::Tri_AddrDataPair ? TRUE : FALSE);
			}
		case ev_sb_blk::DelayOperation		:
			type = ev_sb_blk::ReadModWrite;
#if !defined(NO_TPAT) && 0
		case ev_sb_blk::Tri_AddrDataPair	:
#endif
		case ev_sb_blk::SubStoredState		:	
		case ev_sb_blk::ReadModWrite		:
		case ev_sb_blk::RMW_Catch		:
		case ev_sb_blk::LTX_DataBlock		:
		case ev_sb_blk::Tri_DataBlock		:
		case ev_sb_blk::HW_OINT_Block		:
			return(TRUE);
		case ev_sb_blk::Illegal			:
		default					:
			EV_ASSERT1(FALSE,"TypeChange: illegal type %08x\n",type);
			break;
	}
	return((boolean) 0); //shut up the compiler
}
		
/********************************************************************************/
/* Tri_AddrDataPair_BLK:	Address/Data Pairs over the Trillium bus	*/
/********************************************************************************/


/* return TRUE if the requested type must require a new block to stored */ 
boolean Tri_AddrDataPair_BLK::
TypeChange(ev_sb_type &type) const
{
	switch(type) {
		case ev_sb_blk::Tri_AddrDataPair	:
		case ev_sb_blk::CatchUpdate		:
			type = Tri_AddrDataPair;
			return(FALSE);	/* all these can be lumped together */
		case ev_sb_blk::DelayOperation		:
			type = ev_sb_blk::ReadModWrite;
		case ev_sb_blk::LTX_AddrDataPair	:
		case ev_sb_blk::SubStoredState		:	
		case ev_sb_blk::ReadModWrite		:
		case ev_sb_blk::RMW_Catch		:
		case ev_sb_blk::LTX_DataBlock		:
		case ev_sb_blk::Tri_DataBlock		:
		case ev_sb_blk::HW_OINT_Block		:
			return(TRUE);
		case ev_sb_blk::Illegal			:
		default					:
			EV_ASSERT1(FALSE,"TypeChange: illegal type %08x\n",type);
			break;
	}
	return((boolean) 0); //shut up the compiler
}

/********************************************************************************/
/* ReadModWrite:		Read Modify Write registers 			*/
/********************************************************************************/

boolean ReadModWrite_BLK::
TypeChange(ev_sb_type &type) const
{
	switch(type) {
		case ev_sb_blk::ReadModWrite		:
		case ev_sb_blk::RMW_Catch		:
		case ev_sb_blk::DelayOperation		:
			type = ReadModWrite;
			return(FALSE);	/* all these can be lumped together */

		case ev_sb_blk::Tri_AddrDataPair	:
		case ev_sb_blk::CatchUpdate		:
		case ev_sb_blk::LTX_AddrDataPair	:
		case ev_sb_blk::SubStoredState		:	
		case ev_sb_blk::LTX_DataBlock		:
		case ev_sb_blk::Tri_DataBlock		:
		case ev_sb_blk::HW_OINT_Block		:
			return(TRUE);
		case ev_sb_blk::Illegal			:
		default					:
			EV_ASSERT1(FALSE,"TypeChange: illegal type %08x\n",type);
			break;
	}
	return((boolean) 0); //shut up the compiler
}

void ReadModWrite_BLK::
Dump(void *Stream)
{

	evFPrint(Stream,"ReadModWrite: Size = %08x MemSize = %08x BlockSize = %08x Data = %08x\n", 
		Size(), Data.size(), BlockSize, &(Data.at(0)));
	for (int cnt = Size(); cnt > 0; cnt--) {
		reg_names reg_name = ev_ss_RMW_decode_name(APtr[cnt]);
		int32 instance = ev_ss_RMW_decode_instance(APtr[cnt]);
		evFPrint(Stream,"\t%10s[%08x, %4d] = %08x\n", reg_info[reg_name].name,
			reg_name, instance, Data[cnt]);
	}
}

boolean ReadModWrite_BLK::
Execute()
{
	int32 FinalSize = Size() - 1; /* This saves one load from memory per loop */
	for (int cnt = FinalSize; cnt >= 0; cnt--) {
		reg_names reg_name = ev_ss_RMW_decode_name(APtr[cnt]);
		int32 instance = ev_ss_RMW_decode_instance(APtr[cnt]);
		evReg.Write(reg_name, instance, Data[cnt]);
	}
	return(TRUE);
}



/********************************************************************************/
/* RMW_Catch:		Read Modify Write catch registers 			*/
/********************************************************************************/

boolean RMW_Catch_BLK::
TypeChange(ev_sb_type &type) const
{
	return (boolean)(!(type == RMW_Catch));
}


/********************************************************************************/
/* CatchUpdate:			Registers with catch updates 			*/
/********************************************************************************/

boolean CatchUpdate_BLK::
TypeChange(ev_sb_type &type) const
{
	fprintf(stderr,"ERROR: CatchUpdate_BLK::TypeChange () never should be here! type = %d", type);
	return(FALSE);
}

void CatchUpdate_BLK::
Write( unsigned32 *Addr, unsigned32 Value)
{
	ProcessOneWrite(Addr, Value, BlockSize);
}

void CatchUpdate_BLK::
Dump(void *Stream)
{
	BaseDump(Stream);
}




/********************************************************************************/
/* SubStoredState_BLK: Stored block of Stored states.				*/
/********************************************************************************/

SubStoredState_BLK::
SubStoredState_BLK(int CreatorId) : ev_sb_blk(CreatorId), 
				  Id( 1 /* initial number of Id's allocated */,
				      1 /* additional number of Id's to allocate */,
				      EV_SS_ID_INVALID /* filler for unused slots */)
{
}

void SubStoredState_BLK::
Close()
{
}


/********************************************************************************/
/* Basic Address/Data Pair class						*/
/********************************************************************************/
evSS_AddrDataPair::
evSS_AddrDataPair(int CreatorId) : ev_sb_blk(CreatorId), APtr(), Data()
{
}

evSS_AddrDataPair::
~evSS_AddrDataPair() 
{
}


/********************************************************************************/
/* LTX bus Address/Data Pairs							*/
/********************************************************************************/


LTX_AddrDataPair_BLK::
LTX_AddrDataPair_BLK(int CreatorId) : evSS_AddrDataPair(CreatorId) 
{
}

LTX_AddrDataPair_BLK::
~LTX_AddrDataPair_BLK() 
{
}

void LTX_AddrDataPair_BLK::
Dump(void *Stream)
{
	evFPrint(Stream,"LTX_AddrDataPair: Size = %08x MemSize = %08x BlockSize = %08x Data = %08x\n",
		Size(), Data.size(), BlockSize, &Data.at(0));
	BaseDump(Stream);
}

		
/********************************************************************************/
/* Trillium bus Address/Data Pairs							*/
/********************************************************************************/

Tri_AddrDataPair_BLK::
Tri_AddrDataPair_BLK(int CreatorId) : evSS_AddrDataPair(CreatorId), CatchBlock(CreatorId), ExecuteBit(0)
{
}

Tri_AddrDataPair_BLK::
~Tri_AddrDataPair_BLK() 
{
}

void Tri_AddrDataPair_BLK::
Dump(void *Stream)
{
	evFPrint(Stream,"Tri_AddrDataPair: Size = %08x MemSize = %08x BlockSize = %08x Data = %08x\n",
		Size(), Data.size(), BlockSize, &Data.at(0));
	BaseDump(Stream);
	evFPrint(Stream,"***** Catch Block for this Tri_AddrDataPair :\n");
	CatchBlock.Dump(Stream);
}

void Tri_AddrDataPair_BLK::
Write(unsigned32 *Addr, unsigned32 Value)
{
		CatchBlock.Write(Addr, Value);
		return;
}


boolean Tri_AddrDataPair_BLK::
Execute()
{
    if (tr_sp->hwp_to_hw) {
	unsigned32 datasize = Size() * 2; /* Size is starting with 0 */
	unsigned32 loopcnt = 0x1000000;	/* if we looped 16M counts, then we must have a lock DMA */

	if (datasize != 0) {


	} else	CatchBlock.Execute();	/* execute any CatchBlock */
    }
    else
	CatchBlock.Execute();	/* execute any CatchBlock */

	return TRUE;	/* always TRUE for executing address/data pairs */
}

void Tri_AddrDataPair_BLK::
Close()
{
        if (Size()) { /* if there is something in the block, down size it */
#ifdef M64BIT
		APtr.shrink_to_fit();
		Data.shrink_to_fit();
#else
		APtr.resize(Size());
		Data.resize(Size());
#endif
        }
}

/********************************************************************************/
/* Read Modify Write 								*/
/********************************************************************************/

ReadModWrite_BLK::
ReadModWrite_BLK(int CreatorId) : evSS_AddrDataPair(CreatorId) 
{
}

ReadModWrite_BLK::
~ReadModWrite_BLK() 
{
}


/********************************************************************************/
/* Read Modify Write  With Catch						*/
/********************************************************************************/

RMW_Catch_BLK::
RMW_Catch_BLK(int CreatorId) : ReadModWrite_BLK(CreatorId) { }

RMW_Catch_BLK::
~RMW_Catch_BLK() { }

ev_sb_blk::
ev_sb_blk(int CreatorId) : magic(EV_SB_MAGIC), size(0), Creator(CreatorId)
{
}

ev_sb_blk::
~ev_sb_blk() 
{ 
	magic = ~EV_SB_MAGIC;
}


/********************************************************************************/
/* HW_OINT packet stored block.							*/
/********************************************************************************/

HW_OINT_Data_BLK::
HW_OINT_Data_BLK (int CreatorId) :
     ev_sb_blk (CreatorId),
     OINTData (sizeof (HW_OINT_DATA_struct), 8, 8),
     NumOintData (0)
{
}

/* ********************************************************************** */

HW_OINT_Data_BLK::
~HW_OINT_Data_BLK ()
{
    NumOintData = 0;
}

/* ********************************************************************** */

static boolean ev_valid_rec_sites(const ev_SiteInfo &Sites, const HW_OINT_DATA_struct &rec, boolean &Changing)
{
    //unsigned int act_bits = 0;
    int ii = 0;
    boolean valid = FALSE;
				/* Check that the record's sites is a subset of the original active sites */
    for (ii = 0; ii < SiteArrayWords; ii++) {
	if (rec.sites[ii] & Sites.GetSiteBits(ii)) {
	    valid = TRUE;
	    break;
	}
    }

    if (valid) {		/* Check for a change needed on the active sites */
    	unsigned int bits = 0;
    	for (ii = 0; ii < SiteArrayWords; ii++) {
            //act_bits = Sites.GetSiteBits(ii);
	    if ((rec.sites[ii] & Sites.GetSiteBits(ii)) != cxt -> ActiveSites.GetSiteBits(ii)) {	/* sites changing */
		ev_SiteInfo tmp;
	    	for (int zz = 0; zz < SiteArrayWords; zz++)
		    tmp.SetSiteBits(rec.sites[ii] & Sites.GetSiteBits(zz), zz);
	    	cxt -> SetActiveSites(tmp);
		Changing = TRUE;
	    	return TRUE;
	    }
	}
	return TRUE;
    }
    return FALSE;
}

/* ********************************************************************** */

// Defined in $ms/rtts/oint/car_dispatch.cxx
extern int32 execute_car_function (int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);

boolean HW_OINT_Data_BLK::
Execute ()
{
    ev_SiteInfo SaveSites = cxt -> ActiveSites;
    boolean SiteChange = FALSE;
    for (int ii = 0; ii < NumOintData; ii++) {
	HW_OINT_DATA_struct &OINT_data = (HW_OINT_DATA_struct &)(OINTData[ii]);
	if (ev_valid_rec_sites(SaveSites, OINT_data, SiteChange))
	    execute_car_function (OINT_data.param, OINT_data.instance, OINT_data.fvalue, OINT_data.dvalue, OINT_data.range);
    }
    if (SiteChange)
	cxt -> SetActiveSites(SaveSites);
    return TRUE;
}

/* ********************************************************************** */

void HW_OINT_Data_BLK::
Dump (void *Stream)
{
    evFPrint (Stream,"HW_OINT_Data_BLK: NumOintData = %d\n", NumOintData);
    for (int ii = 0; ii < NumOintData; ii++) {
	HW_OINT_DATA_struct &OINT_data = (HW_OINT_DATA_struct &)(OINTData[ii]);
	evFPrint (Stream,"    [%2d] param: %8d : instance: %4d, fvalue: %f, dvalue: %g, range: %d, sites 0x08x\n", 
		  ii, OINT_data.param, OINT_data.instance, OINT_data.fvalue, OINT_data.dvalue, OINT_data.range, OINT_data.sites[0]);
    }
}

/* ********************************************************************** */

ev_sb_blk::ev_sb_type HW_OINT_Data_BLK::
Type () const
{
    return HW_OINT_Block;
}

/* ********************************************************************** */

void HW_OINT_Data_BLK::
Write ( unsigned32 * /* Addr */, unsigned32 /* Value */ )
{
    // Not supported for HW_OINT_Data_BLK
}

/* ********************************************************************** */

void HW_OINT_Data_BLK::
Write ( int /* IType */, unsigned32 * /* Addrs */, int /* NumAddr */, unsigned32 * /* Datas */, int /* NumData */ )
{
    // Not supported for HW_OINT_Data_BLK
}

/* ********************************************************************** */

void HW_OINT_Data_BLK::
Write ( int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range)
{
    HW_OINT_DATA_struct &OINT_data = (HW_OINT_DATA_struct &)(OINTData[NumOintData]);
    OINT_data.param    = param;
    OINT_data.instance = instance;
    OINT_data.fvalue   = fvalue;
    OINT_data.dvalue   = dvalue;
    OINT_data.range    = range;
    for (int ii = 0; ii < SiteArrayWords; ii++)
	OINT_data.sites[ii] = cxt -> ActiveSites.GetSiteBits(ii);
    // Increment the number of OINT records
    NumOintData++;
}

/* ********************************************************************** */

void HW_OINT_Data_BLK::
Close ()
{
    // Intentinally kept blank
}

/* ********************************************************************** */

boolean HW_OINT_Data_BLK::
TypeChange (ev_sb_blk::ev_sb_type &type) const
{
    return (boolean)(type != HW_OINT_Block);
}

/* ********************************************************************** */

HW_OINT_StoredState::
HW_OINT_StoredState (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range) :
    StoredStateDisabled (FALSE)
{
    if ((Current_SS_Open != NULL) && (evInStoredState () == TRUE)) {
	ev_SwitchToNormal ();
	StoredStateDisabled = TRUE;
	Current_SS_Open -> Write (ev_sb_blk::HW_OINT_Block, param, instance, value, value64, range);
    }
}

/* ********************************************************************** */

HW_OINT_StoredState::
~HW_OINT_StoredState ()
{
    if (StoredStateDisabled == TRUE) {
	ev_SwitchToSS ();
	StoredStateDisabled = FALSE;
    }
}

/* ********************************************************************** */
