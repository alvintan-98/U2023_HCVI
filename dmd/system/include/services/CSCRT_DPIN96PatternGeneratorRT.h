/**
 *  Copyright(C) Credence Systems Corporation 2004
 *  All rights reserved.
 *  
 *  DPIN96PatternGeneratorRT - low level RT library functions.
 *
 *  @author Gary L. Schaps
 *  @version 29Nov04
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   8/10/04	0.1		gschaps		created	
 *
 *  **********************************************************************
 */
//##ModelId=418ACA39016B
#ifndef DPIN96_PATTERNGENERATORRT_H
#define DPIN96_PATTERNGENERATORRT_H

#include "CSCRT_DPIN96HistoryRamRT.h"
#include "CSCRT_DPIN96PGCommRamRT.h"
#include <iostream>

#define MAX_LVM_M                       3
#define MAX_LVM_N                       3
#define MAX_LVM_O                       3
#define MAX_LVM_P                       3

class DPIN96PatternGeneratorRT : public DPIN96MiscServicesRT {

    public:
   //##ModelId=418ACA3B015A
        DPIN96PatternGeneratorRT(
            DPIN96ReaderWriterRT* pReaderWriter,
            DPIN96HistoryRamRT* pHistoryRam,
            DPIN96VirtualPinmapRT* pVPRT,
            DPIN96PGCommRamRT* pCommRam); 
   //##ModelId=418ACA3B016F
        ~DPIN96PatternGeneratorRT();
           
   //##ModelId=418ACA3B0170
        STATUS pg_init();
   //##ModelId=418ACA3B0178
  //moved to DPIN96PGCommRamRT
  //STATUS pg_clear_comm_ram(unsigned int omni);
   //##ModelId=418ACA3B017A
        STATUS uram_init();

   //##ModelId=418ACA3B0182
        STATUS pg_set_lvm_addr_min(unsigned int omni, unsigned int val);
   //##ModelId=418ACA3B018C
        STATUS pg_set_lvm_addr_max(unsigned int omni, unsigned int val);
   //##ModelId=418ACA3B0196
        STATUS pg_set_ecr_addr_max(unsigned int omni, unsigned int val);
   //##ModelId=418ACA3B01A1
        STATUS pg_set_ecr_addr_min(unsigned int omni, unsigned int val);
   //##ModelId=418ACA3B01AB
        STATUS pg_set_emu_addr_main_mod(unsigned int omni, RtEmuMod mod);
   //##ModelId=418ACA3B01B5
        STATUS pg_set_emu_data_main_mod(unsigned int omni, RtEmu emu, RtEmuMod mod);
   //##ModelId=418ACA3B01C8
        STATUS pg_set_emu_addr_alt_mod(unsigned int omni, RtEmuMod mod);
   //##ModelId=418ACA3B01D2
        STATUS pg_set_emu_data_alt_mod(unsigned int omni, RtEmu emu, RtEmuMod mod);
   //##ModelId=418ACA3B01DD
        STATUS pg_set_emu_xae_en(unsigned int omni, bool xae_en);
   //##ModelId=418ACA3B01E8
        STATUS pg_set_emu_ftset_sel(unsigned int omni, unsigned int cfg, bool emu1);
   //##ModelId=418ACA3B01FA
        STATUS pg_set_emu_data_mux_lvm(unsigned int omni, unsigned int cfg, RtEmuDataMuxLvm sel);


    private:
   //##ModelId=418ACA3B0133
        DPIN96ReaderWriterRT* m_pReaderWriter;
   //##ModelId=418ACA3B0146
        DPIN96HistoryRamRT* m_pHistoryRam;
   //##ModelId=418ACA3B0151
        DPIN96VirtualPinmapRT* m_pVPRT;

        DPIN96PGCommRamRT* m_pPGCommRam;
};

#endif
