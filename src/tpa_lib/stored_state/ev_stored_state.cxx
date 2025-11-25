
/**************************************************************************

  History:
    07-17-97  vas  Revised for Delta NT (SPR LTXtr12059)
    09-23-98  vas  Revised for Fusion HF (SPR LTXsjxxxxx)
    12-16-02  vas  Digital pin expansion above 1024 (SPR LTXun23525)

**************************************************************************/

#include <stdio.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>
#include <tpa_context.h>



void ev_SS_Owner::
DeleteOwner(OwnerType type, int tcid, int id)
{	/* remove a owner from the usage list */
	ev_SS_Owner *tmp = (ev_SS_Owner *) Next();
	if (tmp != NULL) {
		TR_DEBUG4( EV_STORED_STATE, BIT_0, 0,
			"ev_StoredState DeleteOwner %d(%d) %d(%d)  ", tcid, tmp->TCID, id, tmp->TC_SS_ID);
		if (tmp->Type == type && tmp->TCID == tcid && tmp->TC_SS_ID == id) {	/* matched the data */
			/* extract this node */
			ev_SS_Owner *ptr = (ev_SS_Owner *) (tmp->Extract()); 
			TR_DEBUG4( EV_STORED_STATE, BIT_0, 0,
				"	Found ev_StoredState DeleteOwner %d(%d) %d(%d)", tcid, ptr->TCID, id, ptr->TC_SS_ID);
			delete ptr;	/* delete it */
		} else { /* More to check */
			tmp->DeleteOwner(type, tcid, id);
		} 
	}
}

int ev_SS_Owner::
Usage(OwnerType type, int tcid, int id, int count, boolean found) const
{
	found = TRUE;
	TR_DEBUG7( EV_STORED_STATE, BIT_0, 0,
		"ev_StoredState Usage %d(%d) %d(%d)  %d %d %x", tcid, TCID, id, TC_SS_ID, count, found, this);

	if (((ev_SS_Owner *) Next()) != (ev_SS_Owner *) NULL) {
		int Ret = ((ev_SS_Owner *) Next())->Usage(type, tcid, id, ++count, found);
	TR_DEBUG7( EV_STORED_STATE, BIT_0, 0,
		"    ev_StoredState Usage %d(%d) %d(%d)  %d %d %x", tcid, TCID, id, TC_SS_ID, Ret, found, this);
		return((found ?  Ret  : 0 ));
	} else return(count);
}

void ev_SS_Owner::
Dump(void *Stream, int count) const
{
 
	evFPrint(Stream,"Owner (%02d) TCID = %4d Context specific Id = %4d Type = ",
		count, TCID, TC_SS_ID);

	switch (Type) {
		case SubStateUsage	:
			evFPrint(Stream,"SubStateUsage\n");
			break;
		case StoredArcNode	:
			evFPrint(Stream,"StoredArcNode\n");
			break;
		case TestContext	:
			evFPrint(Stream,"TestContext\n");
			break;
		case Illegal	:
			evFPrint(Stream,"Illegal\n");
			break;
		default		:
			evFPrint(Stream,"Unknown(%08x)\n", Type);
			break;
	}
	if (((ev_SS_Owner *) Next()) != (ev_SS_Owner *) NULL) {
		((ev_SS_Owner *) Next())->Dump(Stream, count + 1);
	}
}

ev_StoredState::
ev_StoredState(int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id) :
	magic((unsigned32) EV_SS_HEAD_MAGIC),
	ss_id(Ss_id),
	ss_type(Type),
	status(EV_SS_STAT_CLOSE),
	un_map((boolean) FALSE), /* defaults to false because mapping is actively removed */
	un_cal((boolean) FALSE), /* defaults to false because cal is actively removed */
        block_cnt( 0 ),
	head((ev_sb_blk *) NULL),
	tail((ev_sb_blk *) NULL),
	Owner((ev_SS_Owner::OwnerType)0, 0, 0),
	CalID(-1),
	FlowNodeID (0),
	DigSS (NULL)
{
	TR_DEBUG4( EV_STORED_STATE, BIT_0, 0, 
		"ev_StoredState Constructor(%d,%d) magic = %08x CalID = %d",
		ss_type, ss_id, magic, CalID );
	Reg(ev_SS_Owner::TestContext, Tcid, tc_ss_id);	 /* the creator */
}

ev_StoredState::
~ev_StoredState()
{
	TR_DEBUG3( EV_STORED_STATE, BIT_0, 0,
		"ev_StoredState Destructor(%d,%d) magic = %08x",
		ss_type, ss_id, magic );
	ClearStoredBlock();
  	if (FlowNodeID > 0) {
	    FlowNodeID = 0;
	}
	if (DigSS != NULL)
	    delete DigSS;
	magic = 0;
}


boolean ev_StoredState::
Execute()
{
	TR_DEBUG8(EV_STORED_STATE, BIT_1, 0,
		"ev_StoredState->Execute: %x %d %d status = %d (%d %d %08x %08x)",
		magic, ss_type, ss_id, status, un_map, un_cal, head, tail);
	EV_ASSERT1 (magic == EV_SS_HEAD_MAGIC, "ev_StortedState->Execute: Corrupted Magic! %08x", magic );

//#ifdef MM  // Removed 9/29/95 -mpb-
	if ((CalID >= 0) && (cxt != NULL))
	        cxt->FocusCal.SetCal(CalID, TRUE, FlowNodeID);  /* set the calibration tables for this thing */
//#endif
	if (FlowNodeID > 0) {
		 ev_conf.SetCurrentFlowNodeId (FlowNodeID);
	}

	ev_sb_blk *tmp = head;
	boolean Ret = TRUE;
	while(tmp != (ev_sb_blk *) NULL && Ret) {    /* do until the end or a failure*/
		Ret = tmp->Execute();
		tmp = (ev_sb_blk *) tmp->Next();
	}

	/* Need to call DigSS after the LTX stored-state execution, because of
	   order dependency between registers for Differential Mux mode */
	if (DigSS != NULL)
	    DigSS->Execute ();

	ev_delay_wait();				// make SS consistent with car_dispatch
	TR_DEBUG1(EV_STORED_STATE, BIT_1, 0, 
		"ev_StoredState->Execute: returned %s", (Ret?"TRUE":"FALSE"));
	return (Ret);
}


ev_StoredStateArray::
~ev_StoredStateArray()
{
	TR_DEBUG1(EV_STORED_STATE, BIT_0, 0,
		"ev_StoredStateArray:: Destructor! size = %d", Size());
	for(int cnt = 0; cnt < Size(); cnt++) {
		if (List[cnt] != (ev_StoredState *) UNOCCUPIED) { 
			delete List[cnt];
			FreeId(cnt);
		}
	}
}

ev_StoredState*
ev_StoredStateArray::Allocate(int tcid, int tc_ss_id, ev_ss_type type) 
{	
			int Id = GetId();	/* get a new Id */

			/* allocate a Stored State here */
			if (type == EV_SS_TY_SEQ) {
				List[Id] = new ev_SS_Sequential(tcid, tc_ss_id, type, Id);
			} else List[Id] = new ev_SS_NonSequential(tcid, tc_ss_id, type, Id);
			TR_DEBUG3 ( EV_STORED_STATE, BIT_1, 0, 
				"ev_StoredStateArray:: Allocate() id=%d ptr=%08x type=%08x",
				Id, List[Id], type);
			return(List[Id]);
}



void ev_StoredStateArray::
DeAllocate(ev_SS_Owner::OwnerType type,int tcid, int tc_ss_id, int Id) /* deallocate the stored state */
{
  	if (Id < Size() && Id > 0) {	/* if within the Id range */
		if (List[Id] != (ev_StoredState *) NULL) {
			if (List[Id]->Status() != EV_SS_STAT_CLOSE) { /* still open */
				List[Id]->Close(); /* close it off first */
			}
			/* test for more than one user */
			int use;
			if ((use  = List[Id]->Usage(type, tcid, tc_ss_id)) > 1) {	
				/* unregister this user of the stored state */
				List[Id]->UnReg(type,tcid, tc_ss_id);
			} else if (use == 1) { /* last one of the owners */
				/* kill the object if it is owned by it */
				delete List[Id];
				FreeId(Id);
			} else {
				EV_ASSERT2(FALSE, "DeAllocte(%d %d) not owner",
					tcid, tc_ss_id);
			}

		}
	} else {
		EV_ASSERT1(FALSE,"Error! deallocating an illegal Id %d", Id);
	}
}


void ev_StoredState::
Dump(void *Stream) const
{
	evFPrint(Stream,"ev_StoredState::\n");
	evFPrint(Stream,"\tmagic		= %08x\n",magic);
	evFPrint(Stream,"\tss_id		= %08x\n",ss_id);
	evFPrint(Stream,"\tss_type		= %08x\n",ss_type);
	evFPrint(Stream,"\tstatus		= ");
	switch(status) {
		case EV_SS_STAT_OPEN	: 
			evFPrint(Stream,"EV_SS_STAT_OPEN\n");
			break;
		case EV_SS_STAT_CLOSE	: 
			evFPrint(Stream,"EV_SS_STAT_CLOSE\n");
			break;
		case EV_SS_STAT_EXEC	: 
			evFPrint(Stream,"EV_SS_STAT_EXEC\n");
			break;
		default			:
			evFPrint(Stream,"ERROR!!!\n");
			break;
	}
	evFPrint(Stream,"\tun_map		= %s\n",(un_map? "TRUE" : "FALSE"));
	evFPrint(Stream,"\tun_cal		= %s\n",(un_cal? "TRUE" : "FALSE"));
	evFPrint(Stream,"\tblock_cnt	= %4d\n", block_cnt);

	if (head != (ev_sb_blk *) NULL) {
		evFPrint(Stream,"\tHead points to : %08x\n", head);
		ev_sb_blk *ptr = head;
		while(ptr != (ev_sb_blk *) NULL) {
			ptr->Dump(Stream);
			ptr = (ev_sb_blk *) ptr -> Next();
		}
	} else {
		evFPrint(Stream,"\thead		= NULL\n");
	}
	evFPrint(Stream,"\tTail points to : %08x\n",tail);

	Owner.Dump(Stream);
}

void ev_StoredStateArray::
Dump(void *Stream) const
{
	evFPrint(Stream,"** Dumping ev_StoredStateArray: size = %d \n", Size());
	for (int cnt = 0; cnt < Size(); cnt++) {
		ev_StoredState *ptr = List[cnt];
		evFPrint(Stream,"\tentry %4d : ",cnt);
		if (ptr != (ev_StoredState *) UNOCCUPIED && ptr != (ev_StoredState *) NULL) {
			evFPrint(Stream,"%08x \n",ptr);
			ptr->Dump(Stream);
		} else {
			evFPrint(Stream,"EMPTY\n");
		}
	}
}


#ifdef cc_3
ev_sb_blk *ev_StoredState::
NewBlk(ev_sb_blk::ev_sb_type Type)
#else
ev_sb_blk *ev_StoredState::
NewBlk(ev_sb_blk::ev_sb_type Type)
#endif
{
	TR_DEBUG1(EV_STORED_STATE , BIT_2, 0, "ev_StoredState::NewBlk(%08x)",Type);
        block_cnt++;
	ev_sb_blk *ptr = 0;
	switch(Type) {
		case ev_sb_blk::SubStoredState		:	
			ptr = new SubStoredState_BLK(ss_id);
			return(ptr);

		case ev_sb_blk::Tri_AddrDataPair	:
		{
#if defined(NO_TPAT)
			ptr = new LTX_AddrDataPair_BLK(ss_id);
#else
			if (ev_GPCI_System) { // no TPAT stored state
				ptr = new LTX_AddrDataPair_BLK(ss_id);
				fprintf(stderr,"no Stored State with GPCI %d\n", ss_id);
			} else { // use TPAT stored state
				ptr = new Tri_AddrDataPair_BLK(ss_id);
			}
#endif
		}
			return(ptr);

		case ev_sb_blk::LTX_AddrDataPair	:
			ptr = new LTX_AddrDataPair_BLK(ss_id);
			return(ptr);

		case ev_sb_blk::ReadModWrite		:
			ptr = new ReadModWrite_BLK(ss_id);
			return(ptr);

		case ev_sb_blk::RMW_Catch		:
			ptr = new RMW_Catch_BLK(ss_id);
			return(ptr);

		case ev_sb_blk::CatchUpdate		:
			ptr = new Tri_AddrDataPair_BLK(ss_id);
			return(ptr);

		case ev_sb_blk::HW_OINT_Block		:
			ptr = new HW_OINT_Data_BLK (ss_id);
			return(ptr);
				
		case ev_sb_blk::DelayOperation		:
		case ev_sb_blk::LTX_DataBlock		:
		case ev_sb_blk::Tri_DataBlock		:


		case ev_sb_blk::Illegal			:

		default					:
			EV_ASSERT1(FALSE,"ev_StoredState::NewBlk() illegal type %08x\n",Type);
			break;
	}
        return( (ev_sb_blk *)NULL); // shut up the compiler
}


void ev_StoredState::
ClearStoredBlock()
{
	TR_DEBUG0(EV_STORED_STATE , BIT_6, 0, "ev_StoredState::ClearStoredBlock()");

	EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC,
		"Not a Stored state %08x != %08x",
		magic, (unsigned32) EV_SS_HEAD_MAGIC);
	ev_sb_blk *current = head;
	/*while(current  != (ev_sb_blk *) NULL ) {
	  head = (ev_sb_blk *) head->Next();
	  delete current;
	  current = head;
	}
	Since "ev_sb_blk" being a derived class of  "dlist", 'delete current' calls
	the destructor of dlist class which deletes the whole dlist so no need to
	traverse the whole list and delete */
	if (current != (ev_sb_blk *) NULL )  delete current;
	head = (ev_sb_blk *) NULL;
	tail = (ev_sb_blk *) NULL;
	block_cnt = 0;
}

ev_SS_Owner::ev_SS_Owner(OwnerType type, int tcid, int tc_ss_id)  :
	Type(type),
	TCID(tcid),
	TC_SS_ID(tc_ss_id)
{
}

void ev_SS_Owner::AddOwner(OwnerType type, int tcid, int id)	/* add owner tcid */
{
		ev_SS_Owner *ptr = new ev_SS_Owner(type, tcid, id);
		Append(ptr);
}


	

void ev_SS_Owner::
ClearOwner()
{
	TR_DEBUG0(EV_STORED_STATE , BIT_7, 0, "ev_SS_Owner::ClearOwner()");
	switch (Type) {
		case SubStateUsage	:
			/* no notification is needed */
			break;
		case StoredArcNode	:
			/* Have to tell the Arc to calculate itself */
			break;
		case TestContext	:
			/* no notification is needed */
			break;
		case Illegal	:
		default		:
			break;
	}
	if (Next() != NULL) { /* something to check */
		((ev_SS_Owner *) Next())->ClearOwner();
	}
}

ev_SS_NonSequential::
ev_SS_NonSequential( int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id ) : ev_StoredState ( Tcid, tc_ss_id, Type, Ss_id)
{
	EV_ASSERT1(Type == EV_SS_TY_NON_SEQ, "Creating with wrong type %d", Type);
}

ev_SS_NonSequential::
~ev_SS_NonSequential() 
{
}

/************************************************************
 *
 ************************************************************/

unsigned32
ev_GetRegAddress (reg_names reg_name, int instance)
{
    unsigned32 reg_addr = reg_info[reg_name].reg_base_addr & 0xFFFFFFFC;
    if (instance)
    {
	reg_addr = reg_addr +
	    ((instance & reg_info[reg_name].addr_mask) << reg_info[reg_name].addr_shift);
    }
#if 0 /* if simulated TPA */
    reg_addr = reg_addr & 0xFFFFFF;
#else                    /* if hardware mode TPA */
    reg_addr = reg_addr - ev_TPAT_Register_Pointer;

    if ((reg_addr & 0xFF000000) != 0)
    {
	fprintf(stderr,"Error: reg_addr %08X is too big\n", reg_addr);
    }
#endif
    return reg_addr;
}


struct ev_DigSS_StartStop
{
    int32 start;
    int32 stop;
};

const ev_DigSS_StartStop ev_DigSS_QuadToPin[(int)(ev_Quad_All + 1)] =
	{ {  0,  255},
	  {256,  511},
	  {512,  767},
	  {768, 1023},
	  {  0, 1023} };

ev_Digital_SS::
ev_Digital_SS () : SSId (-1)
{
}

ev_Digital_SS::
~ev_Digital_SS ()
{
}


// Stored States for the VX6 utilize new hardware that reads stored state data from DPM memory
// and writes the data to the hardware registers via holding registers in the BIBB. 
//
// Unlike previous stored state software, the DPM stored state data are not organized as an address/data
// pairs in DPM memory. Instead, only the data are stored in DPM and the register names for the data are
// stored in the stored state object, in a list, in the same order as the associated data in DPM.
//
// Stored state data are stored in DPM memory and sent directly to the hardware during stored state
// execution when the "Stored State Mode" is set in the PECVX BIBB Mode Control register (PEBIBBMD).
// When the mode is set, data read from DPM are held in BIBB holding registers. The next register write
// will send the data from the BIBB to the designated registers. Only registers on the PECVX board may be
// written from the BIBB holding registers on the PECVX.
//
// Data stored in DPM are only the 32 bit data to be written to a register. The name of the destination
// register and instance are maintained by the software. The stored state execution begins with the
// setting of the mode and the DPM pointer register, DPASTR. The DPASTR register will be initially set for
// write/read operations by the software before each group of _SQSA4, _SQSO4 and _SQCN4 registers are used.
// The DPM data are accessed from the four PATIs on each PECVX. Each PATI supports four channels. The local
// registers _SQSA4, _SQSO4 and _SQCN4 are used to store the data for one of four channels. When the data
// are written to the hardware during stored state execution, the selection of which of the registers is
// actually written is controlled by the lower bits of the pin field in the register address. Thus, the
// write during stored state execution will go to a maximum of 256 channels and four register writes will
// write all 1024 channels.
//
// Stored state DPM data on each PECVX is written using the local _SQSA4, _SQSO4 and _SQCN4 registers in
// "non-all-pin-write"mode and read using the same registers in "all-pin" mode which provides global read
// operation. During Stored State Mode, the write of a register following a read of the _SQSA4, _SQSO4 or
// SQCN4 data will send the to the destination registers. The data in the register write statement is
// irrelevant since the actual data written to the register comes from the BIBB holding register.
//
// Stored state DPM data may also be written directly from the hardware registers in stored state mode in
// a complementary procedure to that used to load the hardware from DPM.
//
// During stored state execution mode the normal operation of an "all-pin" write is inhibited and only the
// selected register groups are written.
//
//----------------------------------------------------------------------------------------------------
//
// ParseArray Generalized Format
//
//
//    +-------------------------+
//    | FATSPTR - TS: 0         |    Only Timesets and TG's with programmed data are entered
//    +-------------------------+    into the ParseArray
//    | TGD1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD3 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD4 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD12EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGD34EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGR1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR2 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR3 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR4 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR12EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGR34EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGD1 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD3 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD4 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD12EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGD34EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGR1 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR2 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR3 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR4 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR12EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGR34EV - TS: 0, CH: 1  |
//    +-------------------------+
//    |        -----            |
//    +-------------------------+
//    | FATSPTR - TS: 1         |
//    +-------------------------+
//    | TGD1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 0     |
//    +-------------------------+
//    |        -----            |
//    +-------------------------+
//    |
//    +-------------------------+
//    |
//    +----------
//

reg_names TimeSet_SS_Reg[] = {  // timing registers for stored state
    FATSPTR,
    TGD1   ,
    TGD2   ,
    TGD3   ,
    TGD4   ,
    TGD12EV,
    TGD34EV,
    TGR1   ,
    TGR2   ,
    TGR3   ,
    TGR4   ,
    TGR12EV,
    TGR34EV
};

const int NUM_SS_TIMESET_REG = 13;
const int DPM_VECS_PER_REG = 4;
const int DPM_VECS_PER_TIMSET = NUM_SS_TIMESET_REG * DPM_VECS_PER_REG;

// #define EV_TGD12EV_WP 0x00A000A0    /* TGD12EV write protect bits */
// #define EV_TGD34EV_WP 0x00A000A0    /* TGD34EV write protect bits */
// #define EV_TGR12EV_WP 0x00A000A0    /* TGR12EV write protect bits */
// #define EV_TGR34EV_WP 0x00A000A0    /* TGR34EV write protect bits */

reg_names DPM_SS_Reg[] = {   // DPM registers for stored state data
    _SQSA4,
    _SQSO4,
    _SQCN4
};

const int NUM_DPM_SS_REG = sizeof (DPM_SS_Reg) / sizeof (reg_names);	// 3 for VX6

ev_DigSS_Cache *ev_DPM_SS::Cache = NULL;
	
ev_DPM_SS::
ev_DPM_SS () :
    ev_Digital_SS (),
    DPM_Pid (-1),
    DPMLoadAddr (0),
    SoftwareSS (NULL),
    Size (0),
    NumSoftwarePairs (0)
{
    if (ValidCache ()) {	// Clear the global cache for current StoreState object
	Cache -> Init ();
    }
    for (int ii = 0; ii < MAX_TS_GRP; ii++) {
        TS_Grp[ii].TS = -1;
        TS_Grp[ii].Grp = -1;
    }
    for (int ts = 0; ts < TOTAL_WAVEFORM_SETS; ts++) {
        for (int chgrp = 0; chgrp < TOTAL_CHAN_GROUPS; chgrp++) {
	    TimeSetChanGroup[ts][chgrp] = FALSE;
	}
    }
}

ev_DPM_SS::
~ev_DPM_SS ()
{
    /* Delete the DPM memory allocated */
    if (DPM_Pid > 0) {
        ev_PT_dealloc (DPM_Pid);
	DPM_Pid = -1;
    }
    if (SoftwareSS != NULL) {
        delete []SoftwareSS;
    }
}

boolean ev_DPM_SS::
Write (reg_names reg, int32 t_pin, unsigned32 data)
{
    if (ValidCache (TRUE)) {
	return (Cache -> Write (reg, t_pin, data));
    }
    return FALSE;
}

void ev_DPM_SS::
Open ()
{
    // Nothing to do at present
}

// int ev_DPM_SS::
// GetTGInitData (int SS_reg_index)
// {
//     int init_data = 0;
//     switch (TimeSet_SS_Reg[SS_reg_index]) {
//         case TGD12EV: return EV_TGD12EV_WP;
//         case TGD34EV: return EV_TGD34EV_WP;
//         case TGR12EV: return EV_TGR12EV_WP;
//         case TGR34EV: return EV_TGR34EV_WP;
//     }
//     return (init_data);
// }

boolean ev_DPM_SS::
Close ()
{
    if (ValidCache ()) {
        if (TR_DEBUG (EV_STORED_STATE, BIT_18, 0)) {
	    Cache -> Dump (stderr);      // Dump TimeSet Data Array
	}
	// Process the data in the TimeSet data array to produce the ParseArray
        int array_size = 0;
	ev_AddrDataFlags *ptr = Cache -> Parse (array_size);
	int num_entries = array_size;	// CalcEntries (ptr, array_size); /* num_entries is the number of addr/data pairs */
	if (num_entries > 0) {
	    // calculate amount of DPM memory required
	    int dpm_size = CalcDPMSize (ptr, num_entries);
	    if (TR_DEBUG (EV_STORED_STATE, BIT_18, 0)) {
		Verify ();  // Display the TimeSet/ChannelGroup array (TS_Grp[])
	    }
	    // Deallocate the previously allocated pattern (if any)
	    if (DPM_Pid > 0) {
		ev_PT_dealloc (DPM_Pid);
		DPM_Pid = -1;
	    }
	    // allocate the stored state memory in DPM
	    DPM_Pid = ev_PT_alloc (EVr_PT_INVALID_VSEGID, EVr_DPM, dpm_size, EVr_PT_NO_PMID, EVr_LOAD_NONE, EVP_END_EXECUTE_MODE);
	    if (DPM_Pid != EVe_PT_MEM_FULL) {
	        DPMLoadAddr = PatternManagement::GetPidAddr(DPM_Pid);
// 		// initialize DPM stored state memory: markers to 0s/NO_ACTION
// 		int SS_reg_index = 0;  // index into TimeSet_SS_Reg[]
// 		for (int ii = 0; ii < dpm_size / DPM_VECS_PER_REG; ii++) {
// 		    tr_write(DPASTR, 0, DPMLoadAddr + ii * DPM_VECS_PER_REG);
// 		    tr_write(SQSA, 0, GetTGInitData(SS_reg_index));
// 		    tr_write(SQSO, 0, GetTGInitData(SS_reg_index));
// 		    tr_write(SQCN, 0, GetTGInitData(SS_reg_index));
// 		    SS_reg_index++;
// 		    if (SS_reg_index >= NUM_SS_TIMESET_REG) {
// 			SS_reg_index = 0;
// 		    }
// 		}
	        LoadHW (ptr, array_size, num_entries, DPM_SS_LOAD_FROM_HW);
	    }
	    else {	/* Out of DPM SS Memory, must use SoftwareSS */
	        DPM_Pid = -1;	// invalid pid
	        if (SoftwareSS != NULL) {
		    delete []SoftwareSS;
		}
		NumSoftwarePairs = CalcSoftwareUsage (ptr, num_entries);
		SoftwareSS = new unsigned32 [NumSoftwarePairs * 2];
		if (SoftwareSS != NULL) {
		    LoadHW (ptr, array_size, num_entries, DPM_SS_USE_SW_SS);
		}
	    }
	}
	return TRUE;
    }
    return FALSE;
}

int ev_DPM_SS::
CalcSoftwareUsage (ev_AddrDataFlags *ptr, int array_size)
{
    if (ptr == NULL) {
	return 0;
    }
    int num_entries = array_size;
    boolean allpin_state = FALSE;
    for (int ii = 0; ii < array_size; ii++) {
	if (ptr[ii].Flags & EV_DIGSS_ALLPIN) {
	    if (allpin_state == FALSE) {	/* Need to add allpin write on */
		num_entries++;
		allpin_state = TRUE;
	    }
	}
	else if (!(ptr[ii].Flags & EV_DIGSS_ALLPIN)) {
	    if (allpin_state == TRUE) {		/* Need to add allpin write off */
		num_entries++;
		allpin_state = FALSE;
	    }
	}
// 	if (((ii + 1) == array_size) && (allpin_state == TRUE)) {
// 	    num_entries++;
// 	}
    }
    return num_entries;
}

// int ev_DPM_SS::
// CalcEntries (ev_AddrDataFlags *ptr, int array_size)
// {
//     if (ptr == NULL)
// 	return 0;
//     return array_size;
// }

// int ev_DPM_SS::
// GetTGRegIndex (reg_names reg)
// {
//     for (int index = 0; index < NUM_SS_TIMESET_REG; index++) {
// 	if (TimeSet_SS_Reg[index] == reg) {
// 	    return index;
// 	}
//     }
//     return 0;
// }

// int ev_DPM_SS::
// FindSetIndex (int ts, int channel)
// {
//     // The 'index' value returned is used to determine which DPM register is used for data:
//     //   _SQSA4, _SQSO4 or _SQCN4. The data for seven TG registers are stored in seven
//     //   sequential DPM register locations.
//     int index = 0;
//     while (index < MAX_TS_GRP) {
//         if ((TS_Grp[index].TS == ts) && (TS_Grp[index].Grp == channel % TOTAL_CHAN_GROUPS)) {
// 	    break;
// 	}
// 	else {
// 	    index++;
// 	    if (TS_Grp[index].TS == -1) {	// if end of valid list, return max index
// 	        index = MAX_TS_GRP;
// 	    }
// 	}
//     }
//     return (index);
// }

int ev_DPM_SS::
CalcDPMSize (ev_AddrDataFlags *parse_array, int num_entries)
{
    int parse_index = 0;  // Index into the ParseArray 
    int ts = 0;           // TimeSet number
    int chgrp = 0;        // channel group number
    int num_ts_chgrp = 0; // number of time set channel groups for DPM stored state memory

    // Clear the TS_Grp, TimeSetChanGroup before computing num_ts_chgrp
    for (int ii = 0; ii < MAX_TS_GRP; ii++) {
        TS_Grp[ii].TS = -1;
        TS_Grp[ii].Grp = -1;
    }
    for (ts = 0; ts < TOTAL_WAVEFORM_SETS; ts++) {
        for (chgrp = 0; chgrp < TOTAL_CHAN_GROUPS; chgrp++) {
	    TimeSetChanGroup[ts][chgrp] = FALSE;
	}
    }
    while (num_entries > 0) {
        // first get the time set associated with the pointer register
        if (parse_array[parse_index].Addr == FATSPTR) {
	    // get the timeset
	    ts = parse_array[parse_index].Data & 0x7F;
	    parse_index++;
	    num_entries--;
	    // set the channel group flag for all the channels for all TG's for this time set
	    while ((parse_array[parse_index].Addr != FATSPTR) && (num_entries > 0)) {
	        chgrp = parse_array[parse_index].Flags & 0x3;
		// keep a running total of timeset/channel groups for DPM Stored State memory
		if (TimeSetChanGroup[ts][chgrp] == FALSE) {
		    TimeSetChanGroup[ts][chgrp] = TRUE;
		    TS_Grp[num_ts_chgrp].TS  = ts;      // Set the Time Set/Channel Group array
		    TS_Grp[num_ts_chgrp].Grp = chgrp;
		    num_ts_chgrp++;
		}
		parse_index++;
		num_entries--;
	    }
	}
	else {
	    parse_index++;
	    num_entries--;
	}
    }

    Size = num_ts_chgrp;
    // number of DPM vectors needed for stored states
    int DPM_size = ((num_ts_chgrp + (NUM_DPM_SS_REG - 1)) / NUM_DPM_SS_REG) * DPM_VECS_PER_TIMSET;
    return (DPM_size);
}


boolean ev_DPM_SS::
ValidCache (boolean create)
{
    if (Cache != NULL) {
	return TRUE;
    }
    else if (create) {
	Cache = new ev_VX6_DigSS_Cache;
	return (Cache != NULL);
    }
    return FALSE;
}

void ev_DPM_SS::
LoadHW (ev_AddrDataFlags *ptr, int array_size, int /* num_entries */, ev_DPM_SS_Load hw_load_mode)
{
    if (hw_load_mode == DPM_SS_USE_SW_SS) {
        // DPM memory was not available for Stored States
	unsigned32 *ssmem = SoftwareSS;
	unsigned32 addr_offset = 0;
	addr_offset = (unsigned32) ev_TPAT_Register_Pointer;	/* Need to compensate for physical address */
	for (int ii = 0; ii < array_size; ii++) {
// 	    // FATSPTR entries are always "all-pin-write"
// 	    if (ptr[ii].Addr == FATSPTR)
// 	    { 
// 	        /* add allpin write on */
// 	        *ssmem++ = ev_GetRegAddress (CBALL, 0) + addr_offset;
// 		*ssmem++ = 0x3;
// 		/* write FATSPTR */
// 		unsigned32 reg_addr = ev_GetRegAddress (FATSPTR, 0); 
// 		*ssmem++ = reg_addr + addr_offset;
// 		*ssmem++ = ptr[ii].Data;
// 		/* add allpin write off */
// 		*ssmem++ = ev_GetRegAddress (CBALL, 0) + addr_offset;
// 		*ssmem++ = 0x2;
// 	    }
// 	    else
// 	    {
	        // timeset data are reg_name, data and TS number + channel
	        unsigned32 reg_addr = ev_GetRegAddress ((reg_names)ptr[ii].Addr, ptr[ii].Flags & 0xFFFF); 
		*ssmem++ = reg_addr + addr_offset;
		*ssmem++ = ptr[ii].Data;
// 	    }
	}
    } else if (hw_load_mode == DPM_SS_LOAD_FROM_HW) {  // store data in DPM stored state memory directly from hardware
	TR_DEBUG2( EV_STORED_STATE, BIT_18, 0, "ev_DPM_SS::LoadHW DPMLoadAddr = %d (0x%08x)", DPMLoadAddr, DPMLoadAddr);
	int32 local_num_entries = GetSize ();	/* this is the number of time set/chan groups */
	// need to save the SQST register since it is incremented when autoincrementing
	int32 saved_sqst = evReg.Read (SQST, 0);
	tr_write(CBALL, 0, 0xF);	// set "EXEC" and "all-pin" modes
	for (int ii = 0; ii < local_num_entries; ii++) {
	    int grp = TS_Grp[ii].Grp;	// 0 = 0,4,8,12,..1020; 1 = 1,5,9,13,..1021; .. 3 = 3,7,11,..1023
	    // copy the markers for one channel group (256 channels * 6 TG's) into DPM
	    tr_write (DPASTR, 0, DPMLoadAddr + DPM_VECS_PER_TIMSET * (ii / NUM_DPM_SS_REG));
	    int32 DPM_reg_index = ii % NUM_DPM_SS_REG;	// index for DPM_SS_Reg[] (_SQSA4, _SQSO4, _SQCN4)
	    reg_names reg = DPM_SS_Reg[DPM_reg_index];
	    TR_DEBUG4 (EV_STORED_STATE, BIT_18, 0, "ev_DPM_SS::LoadHW - TS = %d, Grp = %d DPASTR = %d, DPM Reg = %s",
		       TS_Grp[ii].TS, TS_Grp[ii].Grp, DPMLoadAddr + DPM_VECS_PER_TIMSET * (ii/NUM_DPM_SS_REG), reg_info[reg].name);
	    tr_write (PEBIBBMD, 0, 0x8);				// reset "stored state execute" mode
	    tr_write (FATSPTR,  0, EVr_FATSPTR_WP | TS_Grp[ii].TS);	// preset to the proper timeset
	    tr_write (PEBIBBMD, 0, 0xC);				// set "stored state execute" mode
	    // Read  FATSPTR, TGD[1..4], TGD12EV, TGD34EV, TGR[1..4], TGR12EV, TGR34EV
	    // Write _SQSA4, _SQSO4, _SQCN4
	    for (int jj = 0; jj < NUM_SS_TIMESET_REG; jj++) {
		tr_read  (TimeSet_SS_Reg[jj], grp);
		tr_write (reg, grp, 0);		// Stored State hardware inserts the write-protect bits
	    }
	}
	tr_write (PEBIBBMD, 0, 0x8);	// reset "stored state execute" mode
	tr_write (CBALL,    0, 0xA);	// reset "EXEC" and "all-pin" modes
	// restore SQST register with saved value;
	evReg.Write (SQST, 0, saved_sqst);
    }
}

void ev_DPM_SS::
Execute ()
{
    if (DPM_Pid > 0) {
	int32 num_entries = GetSize ();		/* this is the number of time set/chan groups */
	// need to save the SQST register since it is incremented when autoincrementing
	int32 saved_sqst = evReg.Read (SQST, 0);
	tr_write (CBALL,    0, 0xF);		// set "EXEC" and "all-pin" modes
	tr_write (PEBIBBMD, 0, 0xC);		// set "stored state execute" mode
	for (int ii = 0; ii < num_entries; ii++) {
	    int grp = TS_Grp[ii].Grp;		// 0 = 0,4,8,12,..1020; 1 = 1,5,9,13,..1021; .. 3 = 3,7,11,..1023
	    // load the markers for one channel group (256 channels * 6 TG's)
	    tr_write (DPASTR, 0, DPMLoadAddr + DPM_VECS_PER_TIMSET * (ii / NUM_DPM_SS_REG));
	    int32 DPM_reg_index = ii % NUM_DPM_SS_REG;	// index for DPM_SS_Reg[] (_SQSA4, _SQSO4, _SQCN4)
	    reg_names reg = DPM_SS_Reg[DPM_reg_index];
	    TR_DEBUG4 (EV_STORED_STATE, BIT_18, 0, "ev_DPM_SS::Execute - TS = %d, Grp = %d DPASTR = %d, DPM Reg = %s",
		       TS_Grp[ii].TS, TS_Grp[ii].Grp, DPMLoadAddr + DPM_VECS_PER_TIMSET * (ii/NUM_DPM_SS_REG), reg_info[reg].name);
	    // Read  _SQSA4, _SQSO4, _SQCN4
	    // Write FATSPTR, TGD[1..4], TGD12EV, TGD34EV, TGR[1..4], TGR12EV, TGR34EV
	    for (int jj = 0; jj < NUM_SS_TIMESET_REG; jj++) {
		tr_read  (reg, grp);
		tr_write (TimeSet_SS_Reg[jj], grp, 0);
	    }
	}
	tr_write (PEBIBBMD, 0, 0x8);	// reset "stored state execute" mode
	tr_write (CBALL,    0, 0xA);	// reset "EXEC" and "all-pin" modes
	// restore SQST register with saved value;
	evReg.Write (SQST, 0, saved_sqst);
    }
    else if (SoftwareSS != NULL)
    {
#if 0		// This appears to not be used. FX digital uses ev_FX1_DPM_SS. There is one method of this class called by that class. If we
		// relocate that we should be able to remove this class.
	for (int ii = 0; ii < NumSoftwarePairs; ii++) {
	    *((unsigned32 *)(SoftwareSS[ii * 2])) = (unsigned32)SoftwareSS[(ii * 2) + 1];
	}
#endif
    }
}

boolean ev_DPM_SS::
Verify ()
{
    boolean ret = TRUE;
    if (ValidCache ())
    {
        // Dump out Stored State data list for DPM
        fprintf (stderr, "TimeSet  Chan/Group\n");
	int32 num_entries = GetSize(); /* this is the number of time set/chan groups */
	for (int ii = 0; ii < num_entries; ii++) {
	    fprintf (stderr, "%2d      %d\n", TS_Grp[ii].TS, TS_Grp[ii].Grp);
	}
    }
    return ret;
}

void ev_DPM_SS::
Dump (FILE *fp)
{
    fprintf (fp, "Begin Dump of ev_DPM_SS:  DPM Load Addr = %8d\n", DPMLoadAddr);
    fprintf (fp, "  Verify = %s\n", (Verify () ? "TRUE" : "FALSE"));
    if (SoftwareSS != NULL) {
        fprintf (fp, "SoftwareSS used: Size = %05d 0x%08tX\n", NumSoftwarePairs * 2, (uintptr_t)SoftwareSS);
	for (int ii = 0; ii < NumSoftwarePairs; ii++) {
	    fprintf (fp, "0x%08tX:A: 0x%08X\n", (uintptr_t)&SoftwareSS[ii * 2], SoftwareSS[ii * 2]);
	    fprintf (fp, "0x%08tX:D: 0x%08X\n", (uintptr_t)&SoftwareSS[(ii * 2) + 1], SoftwareSS[(ii * 2) + 1]);
	}
    }
    if (ValidCache ()) {
	Cache -> Dump (fp);
    }
    fprintf (fp, "End   Dump of ev_DPM_SS:\n");
}

/***************************************************/

ev_DigSS_Cache::
ev_DigSS_Cache ()
{
}

/***************************************************/

extern const unsigned32 EV_DIGSS_DEF_VALUE = 0xffffffff;	// Used by FX1_ev_stored_state.cxx
#define EV_DIGSS_TS_MASK	(TOTAL_WAVEFORM_SETS - 1)
#define EV_DIGSS_TS_WP		TOTAL_WAVEFORM_SETS
#define EV_DIGSS_TS_WPM		(EV_DIGSS_TS_WP | EV_DIGSS_TS_MASK)
/* TGD12EV/TGR12EV Register Fields */
#define EV_DIGSS_EV1_MASK	0x0000001F
#define EV_DIGSS_EV1_WP		0x00000020
#define EV_DIGSS_EV1_WPM	(EV_DIGSS_EV1_WP | EV_DIGSS_EV1_MASK)
#define EV_DIGSS_E1_MASK	0x00000040
#define EV_DIGSS_E1_WP		0x00000080
#define EV_DIGSS_E1_WPM		(EV_DIGSS_E1_WP | EV_DIGSS_E1_MASK)
#define EV_DIGSS_EV2_MASK	0x001F0000
#define EV_DIGSS_EV2_WP		0x00200000
#define EV_DIGSS_EV2_WPM	(EV_DIGSS_EV2_WP | EV_DIGSS_EV2_MASK)
#define EV_DIGSS_E2_MASK	0x00400000
#define EV_DIGSS_E2_WP		0x00800000
#define EV_DIGSS_E2_WPM		(EV_DIGSS_E2_WP | EV_DIGSS_E2_MASK)
/* TGD34EV/TGR34EV Register Fields */
#define EV_DIGSS_EV3_MASK	0x0000001F
#define EV_DIGSS_EV3_WP		0x00000020
#define EV_DIGSS_EV3_WPM	(EV_DIGSS_EV3_WP | EV_DIGSS_EV3_MASK)
#define EV_DIGSS_E3_MASK	0x00000040
#define EV_DIGSS_E3_WP		0x00000080
#define EV_DIGSS_E3_WPM		(EV_DIGSS_E3_WP | EV_DIGSS_E3_MASK)
#define EV_DIGSS_EV4_MASK	0x001F0000
#define EV_DIGSS_EV4_WP		0x00200000
#define EV_DIGSS_EV4_WPM	(EV_DIGSS_EV4_WP | EV_DIGSS_EV4_MASK)
#define EV_DIGSS_E4_MASK	0x00400000
#define EV_DIGSS_E4_WP		0x00800000
#define EV_DIGSS_E4_WPM		(EV_DIGSS_E4_WP | EV_DIGSS_E4_MASK)
#define EV_DIGSS_ALL_WP         (EV_DIGSS_EV1_WP | EV_DIGSS_E1_WP | EV_DIGSS_EV2_WP | EV_DIGSS_E2_WP);

ev_VX6_DigSS_Cache::
ev_VX6_DigSS_Cache () :
    AllPin (FALSE),
    TimesetsUsed (FALSE),
    UsesEMR (FALSE),
    OtherIndex (0),
    OtherRegs  (BASE_SHMINFO,  0, MAX_TESTER_PINS, 0),
    OtherChans (BASE_SHMINFO, -1, MAX_TESTER_PINS, 0),
    OtherVals  (BASE_SHMINFO,  0, MAX_TESTER_PINS, 0),
    OtherFlags (BASE_SHMINFO,  0, MAX_TESTER_PINS, 0),
    ParseArray ()
{
    Init ();
}

boolean ev_VX6_DigSS_Cache::
Write (reg_names reg, int32 t_pin, unsigned32 data)
{
    TR_DEBUG5 (EV_STORED_STATE, BIT_17, 0, "ev_VX6_DigSS_Cache::Write(%s, %d, %10d (0x%08x)), APW = %d",
	       reg_info[reg].name, t_pin, data, data, ev_conf.GetAllPinWrite());

    switch (reg) {
	case TGD1:	SetMarker (t_pin, 0, data); break;
	case TGD2:	SetMarker (t_pin, 1, data); break;
	case TGD3:	SetMarker (t_pin, 2, data); break;
	case TGD4:	SetMarker (t_pin, 3, data); break;
	case TGD12EV:	SetEvent  (t_pin, 0, data); break;
	case TGD34EV:	SetEvent  (t_pin, 1, data); break;
	case TGR1:	SetMarker (t_pin, 4, data); break;
	case TGR2:	SetMarker (t_pin, 5, data); break;
	case TGR3:	SetMarker (t_pin, 6, data); break;
	case TGR4:	SetMarker (t_pin, 7, data); break;
	case TGR12EV:	SetEvent  (t_pin, 2, data); break;
	case TGR34EV:	SetEvent  (t_pin, 3, data); break;
	case FATSPTR:
	    if (data & EV_DIGSS_TS_WP) {
		SetPointer (t_pin, data & EV_DIGSS_TS_MASK);
	    }
	    break;
	default:	AddOther (reg, t_pin, data); break;
    }
    return TRUE;
}

ev_AddrDataFlags *ev_VX6_DigSS_Cache::
Parse (int &num_entries, ev_DigSS_Quad /* quad */)
{
    if (OtherIndex > 0) {
    	ParseArray.reserve(OtherIndex);
	for (int ii = 0; ii < OtherIndex; ii++) {
	    reg_names reg_name = (reg_names) OtherRegs[ii];
	    unsigned32 reg_addr = ev_GetRegAddress (reg_name, OtherChans[ii]);
            ev_AddrDataFlags addrData;
            addrData.Addr = reg_addr;
	    addrData.Data = static_cast<unsigned32>(OtherVals[ii]);
	    addrData.Flags = static_cast<unsigned32>(OtherFlags[ii]);
	    ParseArray.push_back(addrData);
	}
    }
    if (TimesetsUsed) {
	for (int ts = 0; ts < TOTAL_WAVEFORM_SETS; ts++) {
	    /* check each timeset and add modifications to ParseArray */
	    int numused = GetNumEntries (ts);
	    if (numused > 0) {
	        boolean first_channel = TRUE;	// first channel programmed after FATSPTR needs to be saved with the pointer data

                ev_AddrDataFlags addrData;
                addrData.Addr = FATSPTR;
                addrData.Data = static_cast<unsigned32>(EV_DIGSS_TS_WP  | ts);
                addrData.Flags = static_cast<unsigned32>(EV_DIGSS_ALLPIN | (ts << 16));
	        ParseArray.push_back(addrData);
	        // channel will be added next

		for (int pin = 0; pin < MAX_TESTER_PINS; pin++) {
		    for (int tg = 0; tg < EV_DIGSS_NUM_TG_REG; tg++) {
			if (Fatg[tg][ts][pin] != EV_DIGSS_DEF_VALUE) {
			    if (first_channel) {	// insert channel for FATSPTR
				ParseArray[ParseArray.size()-1].Flags |= pin;
				first_channel = FALSE;
			    }

			    /* add this reg write to the ParseArray */
                            ev_AddrDataFlags addrDataLoop;
                            addrDataLoop.Addr = GetTGName (tg);
                            addrDataLoop.Data = static_cast<unsigned32>(Fatg[tg][ts][pin]);
                            addrDataLoop.Flags = static_cast<unsigned32>((ts << 16) | pin);
			    ParseArray.push_back(addrDataLoop);
			}
		    }
		    for (int ev = 0; ev < EV_DIGSS_NUM_EV_REG; ev++) {
			if (Fatgev[ev][ts][pin] != EV_DIGSS_DEF_VALUE) {
			    if (first_channel) {	// insert channel for FATSPTR
				ParseArray[ParseArray.size()-1].Flags |= pin;
				first_channel = FALSE;
			    }

			    /* add this reg write to the ParseArray */
                            ev_AddrDataFlags addrDataLoop;
                            addrDataLoop.Addr = GetEVName (ev);
                            addrDataLoop.Data = static_cast<unsigned32>(Fatgev[ev][ts][pin]);
                            addrDataLoop.Flags = static_cast<unsigned32>((ts << 16) | pin);
			    ParseArray.push_back(addrDataLoop);
			}
		    }
		}
	    }
	}
    }
    num_entries = ParseArray.size();
    return ParseArray.data();
}


void ev_VX6_DigSS_Cache::
SetMarker  (int32 t_pin, int marker, unsigned32 value)
{
    if (ValidChan (t_pin) && ValidMarker (marker)) {
	if (ev_conf.GetAllPinWrite()) {
	    for (int pin = 0; pin < MAX_TESTER_PINS; pin++) {
		if (Fatg[marker][Fatsptr[pin]][pin] == EV_DIGSS_DEF_VALUE) {
		    NumEntries[Fatsptr[pin]]++;
		    SetTGTChUsed (pin);
		}
		Fatg[marker][Fatsptr[pin]][pin] = value;
	    }
	}
	else {
	    if (Fatg[marker][Fatsptr[t_pin]][t_pin] == EV_DIGSS_DEF_VALUE) {
		NumEntries[Fatsptr[t_pin]]++;
		SetTGTChUsed (t_pin);
	    }
	    Fatg[marker][Fatsptr[t_pin]][t_pin] = value;
	}
	TimesetsUsed = TRUE;
    }
}

/* SetEvent - event is the event register (FATG12EV or FATG34EV), not the event */

void ev_VX6_DigSS_Cache::
SetEvent (int32 t_pin, int event, unsigned32 value)
{
    if (ValidChan (t_pin) && ValidEvent (event)) {
	if (ev_conf.GetAllPinWrite()) {
	    for (int pin = 0; pin < MAX_TESTER_PINS; pin++) {
		unsigned32 newval = GetEventValue (event, Fatgev[event][Fatsptr[pin]][pin], value, &NumEntries[Fatsptr[pin]]);
		Fatgev[event][Fatsptr[pin]][pin] = newval;	// Read-Modify-Write value
		SetTGTChUsed (pin);
		if ((newval & (EV_DIGSS_E1_MASK | EV_DIGSS_E2_MASK)) != 0)
		    UsesEMR = TRUE;
	    }
	}
	else {
	    unsigned32 newval = GetEventValue (event, Fatgev[event][Fatsptr[t_pin]][t_pin], value, &NumEntries[Fatsptr[t_pin]]);
	    Fatgev[event][Fatsptr[t_pin]][t_pin] = newval;	// Read-Modify-Write value
	    SetTGTChUsed (t_pin);
	    if ((newval & (EV_DIGSS_E1_MASK | EV_DIGSS_E2_MASK)) != 0)
		UsesEMR = TRUE;
	}
	TimesetsUsed = TRUE;
    }
}

unsigned32 ev_VX6_DigSS_Cache::
GetEventValue (int event, int currentval, unsigned32 changeval, int *inc_if_default)
{
    /* The values are stored as ints, but must be managed as unsigned32s - could use memcpy */
    unsigned32 retval = *((unsigned32 *)(&currentval));

    if (retval == EV_DIGSS_DEF_VALUE) {	/* This is the first value programmed into this register */
	retval = 0;
	if (inc_if_default != NULL) {
	    (*inc_if_default)++;
	}
    }
    if ((event == 0) || (event == 2)) {			/* register TGD12EV or TGR12EV */
	if (changeval & EV_DIGSS_EV1_WP) {
	    retval &= ~(EV_DIGSS_EV1_MASK);		/* Clear EV1 field */
	    retval |= (changeval & EV_DIGSS_EV1_WPM);	/* Set EV1 field   */
	}
	if (changeval & EV_DIGSS_E1_WP){
	    retval &= ~(EV_DIGSS_E1_MASK);		/* Clear E1 field  */
	    retval |= (changeval & EV_DIGSS_E1_WPM);	/* Set   E1 field  */
	}
	if (changeval & EV_DIGSS_EV2_WP) {
	    retval &= ~(EV_DIGSS_EV2_MASK);		/* Clear EV2 field */
	    retval |= (changeval & EV_DIGSS_EV2_WPM);	/* Set EV2 field   */
	}
	if (changeval & EV_DIGSS_E2_WP) {
	    retval &= ~(EV_DIGSS_E2_MASK);		/* Clear E2 field  */
	    retval |= (changeval & EV_DIGSS_E2_WPM);	/* Set   E2 field  */
	}
    }
    else if ((event == 1) || (event == 3)) {		/* register TGD34EV, TGR34EV */
	if (changeval & EV_DIGSS_EV3_WP) {
	    retval &= ~(EV_DIGSS_EV3_MASK);		/* Clear EV3 field */
	    retval |= (changeval & EV_DIGSS_EV3_WPM);	/* Set EV3 field   */
	}
	if (changeval & EV_DIGSS_E3_WP){
	    retval &= ~(EV_DIGSS_E3_MASK);		/* Clear E3 field  */
	    retval |= (changeval & EV_DIGSS_E3_WPM);	/* Set   E3 field  */
	}
	if (changeval & EV_DIGSS_EV4_WP){
	    retval &= ~(EV_DIGSS_EV4_MASK);		/* Clear EV4 field */
	    retval |= (changeval & EV_DIGSS_EV4_WPM);	/* Set   EV4 field */
	}
	if (changeval & EV_DIGSS_E4_WP) {
	    retval &= ~(EV_DIGSS_E4_MASK);		/* Clear E4 field  */
	    retval |= (changeval & EV_DIGSS_E4_WPM);	/* Set   E4 field  */
	}
    }
    return retval;
}

unsigned32 ev_VX6_DigSS_Cache::
GetMarker (int32 t_pin, int marker, int32 ts, boolean return_valid_value) const
{
    unsigned32 ret_value = EV_DIGSS_DEF_VALUE;
    if (ValidChan (t_pin) && ValidMarker (marker) && ValidTimeset (ts)) {
	ret_value = Fatg[marker][ts][t_pin];
	if ((ret_value == EV_DIGSS_DEF_VALUE) && (return_valid_value == TRUE)) {
	    ret_value = 0;	// For TG 0 is valid value
	}
    }
    else {
	if (return_valid_value == TRUE) {
	    ret_value = 0;	// For TG 0 is valid value
	}
    }
    return (ret_value);
}

unsigned32 ev_VX6_DigSS_Cache::
GetEvent (int32 t_pin, int event, int32 ts, boolean return_valid_value) const
{
    unsigned32 ret_value = EV_DIGSS_DEF_VALUE;
    if (ValidChan (t_pin) && ValidEvent (event) && ValidTimeset (ts)) {
	ret_value = Fatgev[event][ts][t_pin];
	if (return_valid_value == TRUE) {
	    if (ret_value == EV_DIGSS_DEF_VALUE) {
		ret_value = EV_DIGSS_ALL_WP;
	    }
	    else {
		ret_value |= EV_DIGSS_ALL_WP;
	    }
	}
    }
    else {
	if (return_valid_value == TRUE) {
	    ret_value = EV_DIGSS_ALL_WP;
	}
    }
    return (ret_value);
}

unsigned32 ev_VX6_DigSS_Cache::
GetTGData (int32 t_pin, int32 ts, reg_names tg_reg, boolean return_valid_value) const
{
    unsigned32 tg_data = EV_DIGSS_DEF_VALUE;
    switch (tg_reg) {
	case TGD1:	tg_data = GetMarker (t_pin, 0, ts, return_valid_value); break;
	case TGD2:	tg_data = GetMarker (t_pin, 1, ts, return_valid_value); break;
	case TGD3:	tg_data = GetMarker (t_pin, 2, ts, return_valid_value); break;
	case TGD4:	tg_data = GetMarker (t_pin, 3, ts, return_valid_value); break;
	case TGD12EV:	tg_data = GetEvent  (t_pin, 0, ts, return_valid_value); break;
	case TGD34EV:	tg_data = GetEvent  (t_pin, 1, ts, return_valid_value); break;
	case TGR1:	tg_data = GetMarker (t_pin, 4, ts, return_valid_value); break;
	case TGR2:	tg_data = GetMarker (t_pin, 5, ts, return_valid_value); break;
	case TGR3:	tg_data = GetMarker (t_pin, 6, ts, return_valid_value); break;
	case TGR4:	tg_data = GetMarker (t_pin, 7, ts, return_valid_value); break;
	case TGR12EV:	tg_data = GetEvent  (t_pin, 2, ts, return_valid_value); break;
	case TGR34EV:	tg_data = GetEvent  (t_pin, 3, ts, return_valid_value); break;
    }
    return (tg_data);
}

void ev_VX6_DigSS_Cache::
SetPointer (int32 t_pin, unsigned32 pointer)
{
    if (ValidChan (t_pin) && ValidTimeset (pointer)) {
	if (ev_conf.GetAllPinWrite()) {
	    for (int pin = 0; pin < MAX_TESTER_PINS; pin++) {
		Fatsptr[pin] = pointer;
	    }
	}
	else {
	    Fatsptr[t_pin] = pointer;
	}
    }
}

void ev_VX6_DigSS_Cache::
AddOther (reg_names reg, int32 t_pin, unsigned32 data)
{
    if (ValidChan (t_pin)) {
	unsigned32 flags = 0;
	if (ev_conf.GetAllPinWrite()) {
	    flags |= EV_DIGSS_ALLPIN;
	}
	OtherRegs [OtherIndex] = reg;
	OtherChans[OtherIndex] = t_pin;
	OtherVals [OtherIndex] = data;
	OtherFlags[OtherIndex] = flags;
	OtherIndex++;
    }
}

void ev_VX6_DigSS_Cache::
SetTGTChUsed (int32 t_pin)
{
    if (ValidChan (t_pin)) {
	TGTChUsed [t_pin >> 5] |= (0x1 << (t_pin & 0x1F));
    }
}

boolean ev_VX6_DigSS_Cache::
IsTGTChUsed (int32 t_pin) const
{
    boolean tg_tch_used = FALSE;
    if (ValidChan (t_pin)) {
	if ((TGTChUsed [t_pin >> 5] & (0x1 << (t_pin & 0x1F))) != 0) {
	    tg_tch_used = TRUE;
	}
    }
    return (tg_tch_used);
}

boolean ev_VX6_DigSS_Cache::
ValidChan (int32 t_pin) const
{
    return (boolean)((t_pin >= 0) && (t_pin < MAX_TESTER_PINS));
}

boolean ev_VX6_DigSS_Cache::
ValidMarker (int marker) const
{
    return (boolean)((marker >= 0) && (marker < EV_DIGSS_NUM_TG_REG));
}

boolean ev_VX6_DigSS_Cache::
ValidEvent (int event) const
{
    return (boolean)((event >= 0) && (event < EV_DIGSS_NUM_EV_REG));
}

boolean ev_VX6_DigSS_Cache::
ValidTimeset (unsigned32 timeset) const
{
//     timeset &= EV_DIGSS_TS_MASK;
    return (boolean)((timeset >= 0) && (timeset < TOTAL_WAVEFORM_SETS));
}

int ev_VX6_DigSS_Cache::
GetNumEntries (int ts, ev_DigSS_Quad /* quad */)
{
    return NumEntries[ts];
}

reg_names ev_VX6_DigSS_Cache::
GetTGName (int tg)
{
    switch (tg) {
	case 0: return TGD1;
	case 1: return TGD2;
	case 2: return TGD3;
	case 3: return TGD4;
	case 4: return TGR1;
	case 5: return TGR2;
	case 6: return TGR3;
	case 7: return TGR4;
    }
    return TGD1;	// If unknown TG, map to TGD1
}

reg_names ev_VX6_DigSS_Cache::
GetEVName (int ev)
{
    switch (ev) {
	case 0: return TGD12EV;
	case 1: return TGD34EV;
	case 2: return TGR12EV;
	case 3: return TGR34EV;
    }
    return TGD12EV;	// If unknown event, map to TGD12EV
}

void ev_VX6_DigSS_Cache::
Init ()
{
    OtherIndex = 0;
    OtherRegs.Zap  ();
    OtherChans.Zap ();
    OtherVals.Zap  ();
    OtherFlags.Zap ();
    ParseArray.clear ();

    AllPin = FALSE;
    memset ((void *)Fatsptr, 0, sizeof (Fatsptr));
    memset ((void *)Fatg, EV_DIGSS_DEF_VALUE, sizeof (Fatg));
    memset ((void *)Fatgev, EV_DIGSS_DEF_VALUE, sizeof (Fatgev));
    memset ((void *)NumEntries, 0, sizeof (NumEntries));
    memset ((void *)TGTChUsed, 0, sizeof (TGTChUsed));
    TimesetsUsed = FALSE;
    UsesEMR = FALSE;
}

void ev_VX6_DigSS_Cache::
Dump (FILE *fp)
{
    for (int ii = 0; ii < OtherIndex; ii++) {
	fprintf (fp, "REG: %10s CHAN: %04d VAL: 0x%08X FLAGS: 0x%04X\n",
		 reg_info[OtherRegs[ii]].name, OtherChans[ii], OtherVals[ii], OtherFlags[ii]);
    }

    if (TimesetsUsed) {
	int num_entries = 0;
	for (int ts = 0; ts < TOTAL_WAVEFORM_SETS; ts++) {
	    if ((num_entries = GetNumEntries (ts)) > 0) {
		fprintf (fp, "Timeset: %2d NumEntries: %4d\n", ts, num_entries);
		for (int pin = 0; pin < MAX_TESTER_PINS; pin ++) {
		    for (int tg = 0; tg < EV_DIGSS_NUM_TG_REG; tg++) {
			if (Fatg[tg][ts][pin] != EV_DIGSS_DEF_VALUE) {
			    fprintf (fp, "PIN: %04d %s: 0x%08X\n", pin, reg_info[GetTGName (tg)].name, Fatg[tg][ts][pin]);
			}
		    }
		    for (int ev = 0; ev < EV_DIGSS_NUM_EV_REG; ev++) {
			if (Fatgev[ev][ts][pin] != EV_DIGSS_DEF_VALUE) {
			    fprintf (fp, "PIN: %04d %s: 0x%08X\n", pin, reg_info[GetEVName (ev)].name, Fatgev[ev][ts][pin]);
			}
		    }
		}
	    }
	}
	fprintf (fp, "\n");
	for (int index = 0; index < (MAX_TESTER_PINS / 32); index++) {
	    fprintf (fp, "TGTChUsed[%4d] = 0x%08x\n", index, TGTChUsed[index]);
	}
    }
}


struct ev_SS_sort_blk
{
    int index;
    int size;
    ev_SS_sort_blk (int i, int s) : index (i), size (s) {}
    void Set (int i, int s) { index = i; size = s; }
    ev_SS_sort_blk &operator= (const ev_SS_sort_blk &other) { index = other.index; size = other.size; return *this; }
    boolean operator> (const ev_SS_sort_blk &blk1) const;
    boolean operator< (const ev_SS_sort_blk &blk1) const;
};

boolean ev_SS_sort_blk::
operator> (const ev_SS_sort_blk &blk1) const
{
    return (boolean)(size > blk1.size);
}

boolean ev_SS_sort_blk::
operator< (const ev_SS_sort_blk &blk1) const
{
    return (boolean)(size < blk1.size);
}

