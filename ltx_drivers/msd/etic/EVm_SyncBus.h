#ifndef EVM_SYNCBUS_H
#define EVM_SYNCBUS_H
// Module: EVm_SyncBus.h
// Created: May, 2005
// Description: SyncBus clocks
//


#include <Pgid.hxx>
#include <EVm_Include.h>

MSD_FX1_ETIC_API(MSD_STATUS EVm_DisablePatternGlobalFlagOnSync ());
MSD_FX1_ETIC_API(MSD_STATUS EVm_GlobalSyncBusLineToGlobalFlag (const ev_multi_int32 &global_line, const bool conn_gf, const ev_SiteInfo &ActiveSites));

MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectChanToSyncTrg(const EV_Pgid&, MSD_SYNCBUS_SRC, MSD_SYNCBUS_SLOPE, MSD_SYNCBUS_FRONTEND, const ev_multi_int&));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectChanToSyncClk(const EV_Pgid&, MSD_SYNCBUS_SRC, MSD_SYNCBUS_SLOPE, MSD_SYNCBUS_SYSCLK, const ev_multi_int&));
MSD_FX1_ETIC_API(MSD_STATUS EVm_DisconnectChanFromSyncBus(const EV_Pgid&, const ev_multi_int&));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetupTmbdLatch(const EV_Pgid&, const ev_multi_int&));

// Syncbus function headers for EXEC_LIB
MSD_FX1_ETIC_API(bool EVm_ConnCTPatGen (const int Ct_pat_chan_s, const unsigned short Sync_line_s));
MSD_FX1_ETIC_API(bool EVm_DiscCTPatGen (const int Ct_pat_chan_s, const unsigned short Sync_line_s));
MSD_FX1_ETIC_API(bool EVm_ConnCageToDestSync (const int Src_cage_s, const unsigned short Cage_line_s, const unsigned short System_line_s, const int *Dest_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_DiscCageFromGlobalAndDestCage (const int Srccage_no_s, const unsigned short Local_sync_line_s, const unsigned short Global_sync_line_s, const int *Dest_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_FlushSyncBusLine (const int Ct_pat_chan_s));

// Connect Source DUT sync1 ~ 4 to destination syncbus line through system syncbus line.
// The system syncbus can have only one input from DUT sync or cage syncbus line(1 ~ 8).
MSD_FX1_ETIC_API(bool EVm_ConnDUTSyncAsSrc (const int DUT_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_ConnSysTrigAsSrc (const int Sys_sync_cage_s, const unsigned short System_line_s, const int *Dest_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_InitSyncBus ());

// Connect/disconnect system syncbus line to or from DUT sync.
// System syncbus can send out the signal to DUT sync and cage syncbus line (1 ~ 8) 
// at the same time if both of them are selected.
MSD_FX1_ETIC_API(bool EVm_ConnDUTSyncAsDest (const unsigned short System_line_s, const int *DUT_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_DiscDUTSyncLine (const unsigned short Global_sync_line_s, const int *DUT_cage_arr_s));
MSD_FX1_ETIC_API(bool EVm_ConnSysTrigAsDest (const unsigned short System_line_s, const int Sys_trig_s));
MSD_FX1_ETIC_API(bool EVm_DiscSYSSyncLine (const unsigned short Global_sync_line_s, const int Sys_trig_s));


#endif // EVM_SYNCBUS_H
