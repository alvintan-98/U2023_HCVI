// Module: EVm_SyncBus.cpp

// FAFMTMDCTC : pin C on a CT responsible for SyncBus clock and trigger
// FRCDRV[0,1] : 0 - normal, 2 - driver off, 3 - driver on  - trigger
// FRCDAT[2,3] : 0 - normal, 2 - force 0, 3 - force 1 - syncbus clock
// Bit 5 - write enable

#define CTC_TRIGGER_OFF     0x22
#define CTC_TRIGGER_ON      0x20

#define CTC_CLOCK_OFF       0x28
#define CTC_CLOCK_ON        0x20

#define TMU_INST_TRIG       0x800
#define TMU2_INST_TRIG      0x80000000
#define NUM_FLUSH_CLOCKS    6
#define PRESET_CLOCK_H      0x300
#define PRESET_CLOCK_L      0x200

// FCSNKBEN : SyncBus Slave Interface
// SB_ENB[0..7] enable/disable SyncFlag
#define FAC_SB_ENABLE_RW	0x20000
#define FAC_SB_ENABLE		0xFF

// FCSNKFLGS0/1 : SyncBus flag select for segments 0-3/4-7

#define FAC_SB_FLAG_RW 		0x80
#define FAC_SB_FLAG_ENABLE 	0x40

#define MIN_SEG_NO 0
#define MAX_SEG_NO 7

#define EV_MAX_CRATES 4

#include <EVm_WriteReg.h>
#include <EVm_ReadReg.h>
#include <EVm_Iterator.h>
#include <FXInstrumentShadow.h>
#include "msd/etic/EVm_ChanMap.h"
#include "IDrivers.h"
#include "InitTester.h"
#include "VirtualSlotTable.h"
#include <EVm_Trace.h>
#include <Sba/SbaIDriver.h>
#include <etic/EVe_VXControl.hxx>

#ifndef WIN32
extern int PecfxGetPhysicalSlot (int virtual_slot); // in Pecfx.cpp
#else
static const int pecfxVirtualSlotMap[][2]={{13,6},{14,4},{15,2},{16,0},{18,1},{19,3},{20,5},{21,7},
				    {45,14},{46,12},{47,10},{48,8},{50,9},{51,11},{52,13},{53,15}, 
				    {77,22},{78,20},{79,18},{80,16},{82,17},{83,19},{84,21},{85,23}, 
				    {109,30},{110,28},{111,26},{112,24},{114,25},{115,27},{116,29},{117,31}, 
				    {-1,-1}};

static int PecfxGetPhysicalSlot (int virtual_slot) 
{
    int physical_slot = -1;
    if ((virtual_slot > 31) || (virtual_slot < 0))
	return physical_slot;
    
    int ii = 0;
    for (ii = 0; pecfxVirtualSlotMap[ii][0] >= 0; ii++) {
	if (pecfxVirtualSlotMap[ii][1] == virtual_slot) {
	    physical_slot = pecfxVirtualSlotMap[ii][0];
	    break; // found location of virtual slot
	}
    }
    return physical_slot;
}

#endif

static void SyncBusConnectDriver (bool connect, UINT slot, SYNCBUS_LINE line, SyncBusConnectionState connection)
{
    if (connect)
        SbaAddSyncBusConnection    (slot, line, connection);
    else
        SbaRemoveSyncBusConnection (slot, line, connection);
}
static void SyncBusConnection (UINT slot, UINT channel, BOOL connect, SYNCBUS_LINE line)
{
    char text[64];
    SyncBusConnectionState connection;
    connection.channel = channel;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_PECFX;
    sprintf (text, "DP%d, A0 clock", channel);
    connection.master = TRUE;
    connection.slave  = FALSE;
    connection.usageMode = connect;
    connection.pinName[0] = '\0';
    strncpy (connection.pinName, text, PIN_NAME_LENGTH);

    // connect syncbus
    SyncBusConnectDriver (connect, slot, line, connection);
}


static void SyncBusConnection (BOOL connect, SYNCBUS_LINE line)
{
    char text[64];
    SyncBusConnectionState connection;
    connection.channel = 0;
    connection.slot    = 0;
    connection.channelType = TH_SLOT_PECFX;
    sprintf (text, "Digital pattern GF");
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = connect;
    connection.pinName[0] = '\0';
    strncpy (connection.pinName, text, PIN_NAME_LENGTH);

    // connect syncbus
    SyncBusConnectDriver (connect, SBASLOT, line, connection);
}


//EVm_EnablePatternGlobalFlagOnSync for multisite support
//1. Enable All global SyncBus flag
//2. Enable only selected segments on base of site  with the selected sync lines (FCSNKFLGS0, FCSNKFLGS1)
MSD_ETIC_API MSD_STATUS EVm_GlobalSyncBusLineToGlobalFlag (const ev_multi_int32 &global_line, const bool conn_gf, const ev_SiteInfo &ActiveSites)
{	
    // Read site/segment data from tpa
    ev_multi_int32 seg_ps_info = ev_get_segment_per_site_info ();
    unsigned int fac_sb_enable = msd_read_int (FCSNKBEN);

    ev_SiteIterator sIter (ActiveSites);
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	unsigned short sync_line = global_line.GetValue (site);
	int seg_id = seg_ps_info.GetValue (site);

	if ((sync_line <= SYNCBUS_LINE_8) && (seg_id >= MIN_SEG_NO) && (seg_id <= MAX_SEG_NO)) {
	    unsigned int mask, value;
	    if (conn_gf == true) {  // connect syncflag to global flag.
		mask  =  FAC_SB_FLAG_RW | FAC_SB_FLAG_ENABLE | sync_line;
		fac_sb_enable |= (1 << sync_line);
		SyncBusConnection (TRUE, (SYNCBUS_LINE) sync_line);
	    }
	    else {  // disconnect syncflag from global flag
		mask =  FAC_SB_FLAG_RW;
		fac_sb_enable &= ~(1 << sync_line);
		SyncBusConnection (FALSE, (SYNCBUS_LINE) sync_line);
	    }

	    value = mask << ((seg_id % 4) * 8);
	    if (seg_id < 4) msd_write_int (FCSNKFLGS0, value);
	    else            msd_write_int (FCSNKFLGS1, value);
	}
    }

    // Enable All global SyncBus lines
    msd_write_int (FCSNKBEN, FAC_SB_ENABLE_RW | fac_sb_enable);
	
    return MSD_OK;
}

//EVm_DisablePatternGlobalFlagOnSync
//1. Disable SyncBus flag for all segments
//2. clear up all SyncBus flag select regs
MSD_ETIC_API MSD_STATUS EVm_DisablePatternGlobalFlagOnSync ()
{
	//disable SyncFlag
	msd_write_int(FCSNKBEN, FAC_SB_ENABLE_RW);

	//go through all segments and clear all values
	unsigned int mask =  FAC_SB_FLAG_RW;
	unsigned int value = 0;
	for (int i=0; i<4; i++) {
		value = value | (mask << (i*8));
	}
	msd_write_int(FCSNKFLGS0, value);
	msd_write_int(FCSNKFLGS1, value);
    SyncBusConnection (FALSE, SYNCBUS_LINE_1);
    SyncBusConnection (FALSE, SYNCBUS_LINE_2);
    SyncBusConnection (FALSE, SYNCBUS_LINE_3);
    SyncBusConnection (FALSE, SYNCBUS_LINE_4);
    SyncBusConnection (FALSE, SYNCBUS_LINE_5);
    SyncBusConnection (FALSE, SYNCBUS_LINE_6);
    SyncBusConnection (FALSE, SYNCBUS_LINE_7);
    SyncBusConnection (FALSE, SYNCBUS_LINE_8);

	return MSD_OK;
}


// Connect src cage syncline (local syncbus) to destination cage syncline (local syncbus) through system syncbus line.
MSD_ETIC_API bool EVm_ConnCageToDestSync (const int Src_cage_s, const unsigned short Cage_line_s, const unsigned short System_line_s, const int *Dest_cage_arr_s)
{
    StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA);
    if ((sba != NULL) && (System_line_s <= SYNCBUS_LINE_8) && (Cage_line_s <= SYNCBUS_LINE_8) && (Dest_cage_arr_s != NULL)) {
	// Setup as system syncbus drive and local syncbus line receive.
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if ((sba -> IsSba (Dest_sba_slot_no)) && (Dest_cage_arr_s [Cage_index] != -1)) {
		sba -> ReceiveSysSyncBusLine (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
		sba -> DriveBPSyncBusLine    (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
	    }
	}
	// Setup the source syncbus line to drive the system syncbus line.
	int Src_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Src_cage_s + 1));
	if (sba -> IsSba(Src_sba_slot_no)) {
	    sba -> DriveSysSyncBusLine  (Src_sba_slot_no, (SYNCBUS_LINE)System_line_s, (SYNCBUS_LINE)Cage_line_s);
	    sba -> ReceiveBPSyncBusLine (Src_sba_slot_no, (SYNCBUS_LINE)Cage_line_s);
	    sba -> SsbiSysSyncBusMasterDisable (Src_sba_slot_no, (SYNCBUS_LINE)System_line_s);
	}
    }

    return true;
}

MSD_ETIC_API bool EVm_ConnDUTSyncAsSrc (const int DUT_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s)
{
    StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA); 
    if ((sba != NULL) && (System_line_s <= SYNCBUS_LINE_8) && (Dest_cage_arr_s != NULL)) {
	// Connect system syncbus line to destination cage syncbus line.
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if ((sba -> IsSba (Dest_sba_slot_no)) && (Dest_cage_arr_s [Cage_index] != -1)) {
		sba -> ReceiveSysSyncBusLine (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
		sba -> DriveBPSyncBusLine    (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
	    }
	}
	// Connect DUT sync to system syncbus line.
	int Src_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(DUT_sync_cage_s + 1));
	if (sba -> IsSba (Src_sba_slot_no))
	    sba -> DutSiteDriveSysSyncBusLine (Src_sba_slot_no, (SYNCBUS_LINE)System_line_s, SBA_DUT_TRIGGER_ONLY);
    }

    return true;
}

MSD_ETIC_API bool EVm_ConnSysTrigAsSrc (const int Sys_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s)
{
    StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA); 
    // Connect sys trig in to system syncbus line.
    if ((sba != NULL) && (System_line_s <= SYNCBUS_LINE_8) && (Dest_cage_arr_s != NULL)) {
	// Connect system syncbus line to destination cage syncbus line.
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if (sba -> IsSba (Dest_sba_slot_no) && (Dest_cage_arr_s [Cage_index] != -1)) {
		sba -> ReceiveSysSyncBusLine (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
		sba -> DriveBPSyncBusLine    (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
	    }
	}
    }

    return true;
}

MSD_ETIC_API bool EVm_ConnDUTSyncAsDest (const unsigned short System_line_s, const int *DUT_cage_arr_s)
{
    StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA); 
    if ((sba != NULL) && (System_line_s <= SYNCBUS_LINE_8) && (DUT_cage_arr_s != NULL)) {
	// Connect System syncbus line to DUT syncline.
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if (sba -> IsSba (Dest_sba_slot_no) && (DUT_cage_arr_s[Cage_index] != -1))
		sba -> DutSiteReceiveSysSyncBusLine (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
	}
    }

    return true;
}

MSD_ETIC_API bool EVm_ConnSysTrigAsDest (const unsigned short System_line_s, const int Sys_trig_s)
{
    if (Sys_trig_s != -1) { // SYS Trig in destination field
	StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA); 
	if ((sba != NULL) && (System_line_s <= SYNCBUS_LINE_8)) {
	    for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
		int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
		if (sba -> IsSba (Dest_sba_slot_no)) {
		    sba -> SsbiSysSyncBusSlaveEnable (Dest_sba_slot_no, (SYNCBUS_LINE)System_line_s);
		    break; // Only one SSBI.
		}
	    }
	}
    }

    return true;
}

MSD_ETIC_API bool EVm_ConnCTPatGen (const int Ct_pat_chan_s, const unsigned short Sync_line_s)
{
    if (Sync_line_s <= SYNCBUS_LINE_8) {
	EV_Pgid BoardId = EVm_ChannelToPgid (Ct_pat_chan_s);
	int slot = msd_GetPecPhysicalSlot (Ct_pat_chan_s / Num_MSD_Pins_per_PEC);

	StiIDriver* Pec_type = (StiIDriver*)GetIDriverPointer (StiGetBoardType (slot));
	if (Pec_type == NULL) return false;

	Pec_type -> SyncBusDrive (slot, Sync_line_s); // Connect Pec to local syncbus line

	// Update the shadow system.
	FXInstrumentShadow& shadow = fx_inst_shadow();
	shadow.System().SyncBus().SetMode (slot, Sync_line_s, true);
	SyncBusConnection (slot, Ct_pat_chan_s, TRUE, (SYNCBUS_LINE)Sync_line_s);
    }

    return true;
}

MSD_ETIC_API bool EVm_DiscCTPatGen (const int Ct_pat_chan_s, const unsigned short Sync_line_s)
{
    if (Sync_line_s <= SYNCBUS_LINE_8) {
	EV_Pgid BoardId = EVm_ChannelToPgid (Ct_pat_chan_s);
	int slot = msd_GetPecPhysicalSlot (Ct_pat_chan_s / Num_MSD_Pins_per_PEC);

	StiIDriver* Pec_type = (StiIDriver*)GetIDriverPointer (StiGetBoardType (slot));
	if (!Pec_type) return false;

	msd_write_int (FAFMTMDCTC, BoardId, CTC_CLOCK_OFF | CTC_TRIGGER_OFF); // Disconnect syncbus clock and trigger output
	Pec_type -> SyncBusReceive (slot, Sync_line_s); // Enable receive, assume 0 base
	StiSba::DisableBPSyncBusLine (slot, (SYNCBUS_LINE)Sync_line_s); // Disable SSBA bp syncbus trigger/clock

	// Update the shadow system
	FXInstrumentShadow& shadow = fx_inst_shadow();
	shadow.System().SyncBus().SetMode(slot, Sync_line_s, false);
	SyncBusConnection (slot, Ct_pat_chan_s, FALSE, (SYNCBUS_LINE)Sync_line_s);
    }

    return true;
}

MSD_ETIC_API bool EVm_DiscCageFromGlobalAndDestCage (const int Srccage_no_s, const unsigned short Local_sync_line_s, const unsigned short Global_sync_line_s, const int *Dest_cage_arr_s)
{
    StiSba* sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA); 
    if ((sba != NULL) && (Dest_cage_arr_s != NULL) && (Global_sync_line_s <= SYNCBUS_LINE_8) && (Local_sync_line_s <= SYNCBUS_LINE_8)) {
	// Disable the Source cage line from system syncbus.
	int Src_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Srccage_no_s + 1));
	if (sba -> IsSba (Src_sba_slot_no)) {
		sba -> DisableSysSyncBusLine (Src_sba_slot_no, (SYNCBUS_LINE)Local_sync_line_s);
	    sba -> DisableBPSyncBusLine  (Src_sba_slot_no, (SYNCBUS_LINE)Local_sync_line_s);
	}
	// Disable destination local syncbus line from global syncbus line.
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if ((sba -> IsSba (Dest_sba_slot_no)) && (Dest_cage_arr_s[Cage_index] != -1)) {
		sba -> DisableSysSyncBusLine (Dest_sba_slot_no, (SYNCBUS_LINE)Global_sync_line_s);
		sba -> DisableBPSyncBusLine  (Dest_sba_slot_no, (SYNCBUS_LINE)Global_sync_line_s);
	    }
	}
    }

    return true;
}

// Flush syncbus line that may generate the unwanted trigger signal that causes extra samples on 
// other instruments. The low speed writing to FAFMTMDCTC will generate the 6 clocks for flushing.
MSD_ETIC_API bool EVm_FlushSyncBusLine (const int Ct_pat_chan_s)
{
    for (int i = 0; i < NUM_FLUSH_CLOCKS; i++) {
	msd_write_int(FAFMTMDCTC, TCH(Ct_pat_chan_s), PRESET_CLOCK_L);
	msd_write_int(FAFMTMDCTC, TCH(Ct_pat_chan_s), PRESET_CLOCK_H);
    }
    return true;
}


MSD_ETIC_API bool EVm_DiscDUTSyncLine (const unsigned short Global_sync_line_s, const int *DUT_cage_arr_s)
{
    // Disconnect DUT Syncline from global syncbus line.
    if ((DUT_cage_arr_s != NULL) && (Global_sync_line_s <= SYNCBUS_LINE_8)) {
	StiSba *sba = (StiSba *)GetIDriverPointer(TH_SLOT_SSBA); 
	if (sba == NULL) return MSD_ERROR;

	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    unsigned int dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if ((sba -> IsSba (dest_sba_slot_no)) && (DUT_cage_arr_s[Cage_index] != -1)) {
		sba -> DutSiteDisableSysSyncBusLine (dest_sba_slot_no, (SYNCBUS_LINE)Global_sync_line_s);
	    }
	}
    }

    return true;
}

MSD_ETIC_API bool EVm_DiscSYSSyncLine (const unsigned short Global_sync_line_s, const int Sys_trig_s)
{
    StiSba *sba = (StiSba *)GetIDriverPointer (TH_SLOT_SSBA);
    if ((sba != NULL) && (Sys_trig_s != -1) && (Global_sync_line_s <= SYNCBUS_LINE_8)) {
	for (int Cage_index = 0; Cage_index < EV_MAX_CRATES; Cage_index++) {
	    int Dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(Cage_index + 1));
	    if (sba -> IsSba (Dest_sba_slot_no)) {
		sba -> SsbiSysSyncBusMasterDisable (Dest_sba_slot_no, (SYNCBUS_LINE)Global_sync_line_s);
		break; // Only one SSBI.
	    }
	}
    }    

    return true;
}


MSD_ETIC_API bool EVm_InitSyncBus ()
{
    // Clear all sync bus interfaces and set as default.

    bool status = false;
    StiSba* sba = (StiSba *)GetIDriverPointer(TH_SLOT_SSBA);

    if (sba != NULL) {
	for (int cage_index = 0; cage_index < EV_MAX_CRATES; cage_index++) {
	    int dest_sba_slot_no = SbaSlotFromCage ((SINGLE_CAGE)(cage_index + 1));
	    if (sba -> IsSba(dest_sba_slot_no)) {
		sba -> SyncBusInit(dest_sba_slot_no);
	    } 
	}
	status = true;
    }    

    return status;
}

//
//   1. Select the proper pati and program the stop path for SyncBus Clock
//   2. Select the proper pati start or intr_trg and connect it to SyncBus Trigger
//
MSD_ETIC_API MSD_STATUS SetupComparator (int channum,  MSD_SYNCBUS_SRC syncsrc, MSD_SYNCBUS_LINE line)
{
    evTestChAttr *tchAttr = EV_CURTP -> GetTesterChannelAttr (channum); // Find channel kind (FX1/FX2/FXHS...)

    // Program CT PATGEN for Instrument Trigger
    if (syncsrc == MSD_SYNCBUS_PAT) {
	msd_write_int(FAFMTMDCTC, TCH(channum), CTC_TRIGGER_ON);
	if (tchAttr != NULL) {
	    if ((tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true) || (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true)) { // FX2 FXHS
		msd_write_int(TMUSEL2, TCH(channum), TMU2_INST_TRIG); // Select INST_TRIG
	    }
	    else { // FX1 FXHV ...
		msd_write_int(TMUSEL, TCH(channum), TMU_INST_TRIG);   // Select INST_TRIG
	    }
	}
	return MSD_OK;
    }
    // Program Channel TMU Start Path for SyncBus Trigger
    else {
	if (channum < 1024) {
	    int PatGen = (channum < 512) ? ((channum % 16) / 4) : ((channum % 16) / 4 + 4);   // PatGen Number (0..7)
	    int ChanInPatGen = channum % 4;    // Channel Number in PatGen (0..3)
	    int Offset = ChanInPatGen * 4;     // 0, 4, 8, 12

	    if (line == MSD_SYNCBUS_TRIGGER) {
		if (tchAttr != NULL) {
		    if ((tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true) || (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true)) { // FX2 FXHS
			msd_write_int(TMUSEL2, TCH(channum), (0x81800000 | (PatGen << 16)));   // TMUST0 ~ TMUST7
		    }
		    else { // FX1 FXHV ...
			msd_write_int(TMUSEL, TCH(channum), (0x0B00 | ((4 * PatGen) << 4)));   // PatGen0 = 0xB00, PatGen1 = 0xB40, PatGen2 = 0xB80, PatGen3 = 0xBC0
		    }
		}
		if (syncsrc == MSD_SYNCBUS_VOH)      msd_write_int(PSTMUX, TCH(channum), (0x91 + Offset));
		else if (syncsrc == MSD_SYNCBUS_VOL) msd_write_int(PSTMUX, TCH(channum), (0x90 + Offset));
	    }
	    else if (line == MSD_SYNCBUS_CLOCK) {
		if (tchAttr != NULL) {
		    if ((tchAttr -> IsAttrFlagSet (evAttr_PECHD) == true) || (tchAttr -> IsAttrFlagSet (evAttr_PECHS) == true)) { // FX2.FXHS
			msd_write_int(TMUSEL2, TCH(channum), (0x0080 | PatGen));   // TMUSP0 ~ TMUSP7
		    }
		    else { // FX1 FXHV ...
			msd_write_int(TMUSEL,  TCH(channum), (0x0004 | PatGen));   // PatGen0 = 4, PatGen1=5, PatGen2 = 6, PatGen3 = 7
		    }
		}
		if (syncsrc == MSD_SYNCBUS_VOH)      msd_write_int(PSTMUX, TCH(channum), ((0x91 + Offset) << 8));
		else if (syncsrc == MSD_SYNCBUS_VOL) msd_write_int(PSTMUX, TCH(channum), ((0x90 + Offset) << 8));
	    }
	    return MSD_OK;
	}
    }
    return MSD_ERROR;
}

#define MAX_CAGE_NO 4
#define CAGE0_TMBD_SLOT 17
#define CAGE1_TMBD_SLOT 49
#define CAGE2_TMBD_SLOT 81
#define CAGE3_TMBD_SLOT 113
#define Num_MSD_Pins_per_CAGE 128
int FXTMBD_Boards[] = { CAGE0_TMBD_SLOT, CAGE1_TMBD_SLOT, CAGE2_TMBD_SLOT, CAGE3_TMBD_SLOT, CAGE0_TMBD_SLOT, CAGE1_TMBD_SLOT, CAGE2_TMBD_SLOT, CAGE3_TMBD_SLOT };

static const char* lineMode[MSD_SYNCBUS_TRIGGER + 1] = 
{
    "Clock",
    "Trigger"
};

static void SyncBusConnection (UINT slot, UINT channel, BOOL connect, MSD_SYNCBUS_SRC compch, MSD_SYNCBUS_SLOPE trgslope, MSD_SYNCBUS_FRONTEND trgfe, MSD_SYNCBUS_SYSCLK sysclk, MSD_SYNCBUS_LINE t_or_c, SYNCBUS_LINE line)
{
    char text[64];
    SyncBusConnectionState connection;
    connection.channel = channel;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_TMBDFX;
    sprintf (text, "DP%d, %s", channel, lineMode[t_or_c]);
    connection.master = TRUE;
    connection.slave  = FALSE;
    connection.usageMode = connect;
    connection.pinName[0] = '\0';
    strncpy (connection.pinName, text, PIN_NAME_LENGTH);

    // connect syncbus
    SyncBusConnectDriver (connect, slot, line, connection);
}

//
// Check whether partnumber is matched with TMBD part number that supports syncbus.
//
bool IsPartNumberMatch(const char * part_no)
{
    bool ret_value = false;

    if ((strcmp(part_no, "974-1107") == 0)
    ||  (strcmp(part_no, "974-1108") == 0)
    ||  (strcmp(part_no, "974-1109") == 0)
    ||  (strcmp(part_no, "974-1110") == 0))
	ret_value = true;

    return ret_value;
}

//
// Check whether TMBD supports syncbus or not.
//
bool IsTmbdSupportSyncbus(const EV_Pgid &pins)
{
    bool is_supported = false;  // Initialize as not supported first.

    // Get the driver pointer of TMBD.
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    if (!tmbdfx) return MSD_ERROR;

    // Use the first pin if pins is pin group:
    MsdPinIterator PIter(pins);
    EV_Pgid spin = PIter.Start();

    ev_SiteIterator sIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	int chan = spin.GetTCNum (site);
	int cage_no = (chan / Num_MSD_Pins_per_CAGE) % MAX_CAGE_NO; // cage0 = ch000..ch127, cage1 = ch128..ch255, cage2 = ch256..ch383, cage3 = ch384..ch511
	if ((cage_no >= 0) && (cage_no < MAX_CAGE_NO)) {            // cage0 = ch512..ch639, cage1 = ch640..ch767, cage2 = ch768..ch895, cage3 = ch896..ch1023
	    int slot_fxtmbd = FXTMBD_Boards[cage_no];
	    StiTmbdfxBoard* board = tmbdfx -> GetBoard(slot_fxtmbd);
	    if (board == NULL) return false;

	    const char *part_no = board -> GetEEProm().GetPartNumber();

	    if (IsPartNumberMatch(part_no) == true) is_supported = true;
	    else { return false; } // If any of tmbd does not support syncbus, return.
	}
    }

    return is_supported;
}

//
// Connect channel to sync trigger line
//
MSD_ETIC_API MSD_STATUS EVm_ConnectChanToSyncTrg (const EV_Pgid &pins, MSD_SYNCBUS_SRC compch, MSD_SYNCBUS_SLOPE trgslope, MSD_SYNCBUS_FRONTEND trgfe, const ev_multi_int &sync_line_trg)
{
    // Validate pins
    if (!pins.Valid() || pins.NumPins() < 1) {
	TraceError ("Invalid pin(s) passed (EVm_ConnectChanToSyncTrg).");
	return MSD_BAD_PARAM;
    }

    // Check whether TMBD supports syncbus.
    if (IsTmbdSupportSyncbus (pins) == false) {
	TraceError ("The installed TMBD does not support syncbus connection.");
	return MSD_UNSUPPORTED_HW;
    }

    // Get the driver pointer of TMBD.
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    if (!tmbdfx) return MSD_ERROR;

    // Use the first pin if pins is pin group:
    MsdPinIterator PIter(pins);
    EV_Pgid spin = PIter.Start();

    ev_SiteIterator sIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	int chan = spin.GetTCNum(site);
	int cage_no = chan / Num_MSD_Pins_per_CAGE;
	int slot_fxtmbd = FXTMBD_Boards[cage_no];

	// Check whether the sync trigger line is valid.
	int single_sync_trg = sync_line_trg.GetValue (site);
	if ((single_sync_trg > SYNCBUS_LINE_8) || (single_sync_trg < SYNCBUS_LINE_1)) {
	    TraceError ("Invalid syncbus trigger line (EVm_ConnectChanToSyncTrg).");
	    return MSD_BAD_PARAM;
	}

	// Disconnect previous master (set Sba into the slave mode)
	StiSba::ReceiveBPSyncBusLine(slot_fxtmbd, (SYNCBUS_LINE)single_sync_trg);

	// Connect comparator to tmbd syncbus trigger line
	SetupComparator(chan, compch, MSD_SYNCBUS_TRIGGER);

	// When VOL is used for SyncClk or SyncTrg, the slope has to be reversed to support VOL use model. VOH is o.k.
	if ((compch == MSD_SYNCBUS_VOL) && (trgslope == MSD_SYNCBUS_RISING))  trgslope = MSD_SYNCBUS_FALLING;
	if ((compch == MSD_SYNCBUS_VOL) && (trgslope == MSD_SYNCBUS_FALLING)) trgslope = MSD_SYNCBUS_RISING;

	// Setup the tmbd front end (PULSE, EDGE, LATCH mode) and connect it to syncbus trigger line
	tmbdfx -> ConnTmbdToSyncBus(slot_fxtmbd, chan, (SYNCBUS_LINE)single_sync_trg, trgslope, trgfe, MSD_SYNCBUS_NOCLK, MSD_SYNCBUS_TRIGGER);
	SyncBusConnection (slot_fxtmbd, chan, TRUE, compch, trgslope, trgfe, MSD_SYNCBUS_NOCLK, MSD_SYNCBUS_TRIGGER, (SYNCBUS_LINE)single_sync_trg);
    }

    return MSD_OK;
}

//
// Connect channel to sync clock line
//
MSD_ETIC_API MSD_STATUS EVm_ConnectChanToSyncClk (const EV_Pgid &pins, MSD_SYNCBUS_SRC compch, MSD_SYNCBUS_SLOPE trgslope, MSD_SYNCBUS_SYSCLK sysclk, const ev_multi_int &sync_line_clk)
{
    // Validate pins
    if (!pins.Valid() || pins.NumPins() < 1) {
        TraceError ("Invalid pin(s) passed (EVm_ConnectChanToSyncClk).");
        return MSD_BAD_PARAM;
    }

    // Check whether TMBD supports syncbus.
    if (IsTmbdSupportSyncbus (pins) == false) {
	TraceError ("The installed TMBD does not support syncbus connection.");
	return MSD_UNSUPPORTED_HW;
    }

    // Get the driver pointer of TMBD.
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    if (!tmbdfx) return MSD_ERROR;

    // Use the first pin if pins is pin group:
    MsdPinIterator PIter(pins);
    EV_Pgid spin = PIter.Start();

    ev_SiteIterator sIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	int chan = spin.GetTCNum(site);
	int cage_no = chan / Num_MSD_Pins_per_CAGE;
	int slot_fxtmbd = FXTMBD_Boards[cage_no];

	// Check whether the sync trigger line is valid.
	int single_sync_clk = sync_line_clk.GetValue (site);
	if ((single_sync_clk > SYNCBUS_LINE_8) || (single_sync_clk < SYNCBUS_LINE_1)) {
	    TraceError ("Invalid syncbus clock line (EVm_ConnectChanToSyncTrg).");
	    return MSD_BAD_PARAM;
	}

	// Disconnect previous master (set Sba into the slave mode)
	StiSba::ReceiveBPSyncBusLine(slot_fxtmbd, (SYNCBUS_LINE)single_sync_clk);

	// Setup TMBD internal sysclock 33MHz as SYNCBUS Clock source
	if (sysclk == MSD_SYNCBUS_YESCLK) {
	    tmbdfx -> ConnTmbdToSyncBus(slot_fxtmbd, chan, (SYNCBUS_LINE)single_sync_clk, trgslope, MSD_SYNCBUS_PULSE, sysclk, MSD_SYNCBUS_CLOCK);
	}
	// Setup Channel as SYNCBUS Clock source
	else {
	    // Setup PecFX and TMBD to route the signal(VOL or VOH) to TMBD and SYNCBUS Clock line
	    SetupComparator(chan, compch, MSD_SYNCBUS_CLOCK);

	    // When VOL is used for SyncClk or SyncTrg, the slope has to be reversed to support VOL use model. VOH is o.k.
	    if ((compch == MSD_SYNCBUS_VOL) && (trgslope == MSD_SYNCBUS_RISING))  trgslope = MSD_SYNCBUS_FALLING;
	    if ((compch == MSD_SYNCBUS_VOL) && (trgslope == MSD_SYNCBUS_FALLING)) trgslope = MSD_SYNCBUS_RISING;
	    tmbdfx -> ConnTmbdToSyncBus(slot_fxtmbd, chan, (SYNCBUS_LINE)single_sync_clk, trgslope, MSD_SYNCBUS_PULSE, sysclk, MSD_SYNCBUS_CLOCK);
	    SyncBusConnection (slot_fxtmbd, chan, TRUE, compch, trgslope, MSD_SYNCBUS_PULSE, sysclk, MSD_SYNCBUS_CLOCK, (SYNCBUS_LINE) single_sync_clk);
	}
    }

    return MSD_OK;
}

//
// Disconnect channel from sync bus
//
MSD_ETIC_API MSD_STATUS EVm_DisconnectChanFromSyncBus (const EV_Pgid& pins, const ev_multi_int &sync_line)
{
    if (!pins.Valid() || pins.NumPins() < 1) {
        TraceError ("Invalid pin(s) passed (EVm_DisconnectChanFromSyncBus).");
        return MSD_BAD_PARAM;
    }

    // Check whether TMBD supports syncbus.
    if (IsTmbdSupportSyncbus (pins) == false) {
	TraceError ("The installed TMBD does not support syncbus connection.");
	return MSD_UNSUPPORTED_HW;
    }

    // Get the driver pointer of TMBD.
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    if (!tmbdfx) return MSD_ERROR;

    // Use the first pin if pins is pin group:
    MsdPinIterator PIter(pins);
    EV_Pgid spin = PIter.Start();

    ev_SiteIterator sIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	int chan = spin.GetTCNum(site);
	int cage_no = chan / Num_MSD_Pins_per_CAGE;
	int slot_fxtmbd = FXTMBD_Boards[cage_no];

	// Check whether the sync trigger line is valid.
	int single_sync_line = sync_line.GetValue (site);
	if ((single_sync_line > SYNCBUS_LINE_8) || (single_sync_line < SYNCBUS_LINE_1)) {
	    TraceError ("Invalid syncbus line (EVm_DisconnectChanFromSyncBus).");
	    return MSD_BAD_PARAM;
	}

	// Disconnect tmbd from syncbus
	tmbdfx -> DisconnTmbdFromSyncBus(slot_fxtmbd, chan, (SYNCBUS_LINE)single_sync_line);
	SyncBusConnection (slot_fxtmbd, chan, FALSE, MSD_SYNCBUS_VOH, MSD_SYNCBUS_RISING, MSD_SYNCBUS_PULSE, MSD_SYNCBUS_NOCLK, MSD_SYNCBUS_CLOCK, (SYNCBUS_LINE)single_sync_line);

	// Disconnect pin comparator from TMU Start/Stop (Trigger and Clock)
	msd_write_int(PSTMUX, TCH(chan), 0x8080);
    }

    return MSD_OK;
}

//
// Setup TMBD latch circuit
//
MSD_ETIC_API MSD_STATUS EVm_SetupTmbdLatch (const EV_Pgid& pins, const ev_multi_int &sync_line)
{
    if (!pins.Valid() || pins.NumPins() < 1) {
        TraceError ("Invalid pin(s) passed (EVm_SetupTmbdLatch).");
        return MSD_BAD_PARAM;
    }

    // Check whether TMBD supports syncbus.
    if (IsTmbdSupportSyncbus (pins) == false) {
	TraceError ("The installed TMBD does not support syncbus connection.");
	return MSD_UNSUPPORTED_HW;
    }

    // Get the driver pointer of TMBD.
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    if (!tmbdfx) return MSD_ERROR;

    // Use the first pin if pins is pin group:
    MsdPinIterator PIter(pins);
    EV_Pgid spin = PIter.Start();

    ev_SiteIterator sIter(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    for (ev_SiteNumber site = sIter.Start(); sIter.Done() == FALSE; site = sIter.Next()) {
	int chan = spin.GetTCNum(site);
	int cage_no = chan / Num_MSD_Pins_per_CAGE;
	int slot_fxtmbd = FXTMBD_Boards[cage_no];

	// Check whether the sync trigger line is valid.
	int single_sync_line = sync_line.GetValue (site);
	if ((single_sync_line > SYNCBUS_LINE_8) || (single_sync_line < SYNCBUS_LINE_1)) {
	    TraceError ("Invalid syncbus line (EVm_ConnectChanToSyncTrg).");
	    return MSD_BAD_PARAM;
	}

	// Setup latch circuit on tmbd
	tmbdfx -> SetupSyncBusTrgLatch(slot_fxtmbd, single_sync_line);
    }

    return MSD_OK;
}
