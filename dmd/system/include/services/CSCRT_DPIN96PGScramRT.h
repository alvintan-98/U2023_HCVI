/**
 *  Copyright(C) Credence Systems Corporation 2006
 *  All rights reserved.
 *  
 *  DPIN96PGScramRT- low level RT library functions.
 *
 *  @author Charles Ko
 *  @version 
 *
 *  **********************************************************************
 *   Revision History
 *
 *   Date       Revision	Author		Description
 *   --------------------------------------------------------------------
 *   5/15/2006	0.1		    cko		    created	
 *
 *  **********************************************************************
 */

#ifndef CSCRT_PG_SCRAM_DPIN96_H
#define CSCRT_PG_SCRAM_DPIN96_H

#include "CSCBasicTypes.h"
#include "CSCRT_DPIN96ReaderWriterRT.h"
#include "CSCAPGScrambleRamBase.h"
#include "CSCAPGScramTopoInMuxBase.h"

#include <iostream>

class DPIN96PGScramRT : public DPIN96MiscServicesRT {

public:                 

    DPIN96PGScramRT( DPIN96ReaderWriterRT* pReaderWriter );
                        

    ~DPIN96PGScramRT();  

    STATUS loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes);

    STATUS loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam);

    STATUS rt_pg_set_scram_inA_mux(unsigned int omni, unsigned int scr, 
                                   unsigned int *bitlist, 
                                   unsigned int *datalist);

    STATUS rt_pg_set_scram_inB_mux(unsigned int omni, unsigned int scr, 
                                   unsigned int *bitlist, 
                                   unsigned int *datalist);

    STATUS rt_pg_set_scram_inC_mux(unsigned int omni, unsigned int scr, 
                                   unsigned int *bitlist, 
                                   unsigned int *datalist);


    STATUS rt_pg_set_topo_off(unsigned int omni, unsigned int topo, 
                              unsigned int offA, unsigned int offB);


    STATUS rt_pg_set_topo_in_mux(unsigned int omni, unsigned int topo, 
                                 unsigned int *bitlist, 
                                 unsigned int *datalist);


    STATUS rt_pg_set_scram_ramA(unsigned int omni, 
                                unsigned int scr, 
                                unsigned int startaddr, 
                                unsigned int endaddr, 
                                unsigned int *datalist);


    STATUS rt_pg_set_scram_ramB(unsigned int omni, 
                                unsigned int scr, 
                                unsigned int startaddr, 
                                unsigned int endaddr, 
                                unsigned int *datalist);


    STATUS rt_pg_set_scram_ramC(unsigned int omni, 
                                unsigned int scr, 
                                unsigned int startaddr, 
                                unsigned int endaddr, 
                                unsigned int *datalist);


private:
    static const csc::UINT32 TOPO_M     = 0x1;
    static const csc::UINT32 TOPO_N     = 0x2;
    static const csc::UINT32 AG1_SCRAMA = 0x4;
    static const csc::UINT32 AG1_SCRAMB = 0x8;
    static const csc::UINT32 AG1_SCRAMC = 0x10;
    static const csc::UINT32 AG2_SCRAMA = 0x20;
    static const csc::UINT32 AG2_SCRAMB = 0x40;
    static const csc::UINT32 AG2_SCRAMC = 0x80;

    static const csc::UINT32 OFFA = 1;
    static const csc::UINT32 OFFB = 2;

    static const csc::UINT32 SCRAMBLE_RAM_A = 0x1;
    static const csc::UINT32 SCRAMBLE_RAM_B = 0x2;
    static const csc::UINT32 SCRAMBLE_RAM_C = 0x4;

    static const csc::UINT32 UI_BI_FF_BUF_DPTH = 512;

    STATUS rt_pg_set_scram_ram(unsigned int omni, 
                               unsigned int startaddr, 
                               unsigned int endaddr, 
                               unsigned int *datalist, 
                               RtAddress rtAddr);




    // cpy constructor
    DPIN96PGScramRT( DPIN96PGScramRT & src);

    // assignment operator
    DPIN96PGScramRT& operator = (DPIN96PGScramRT & src);

    DPIN96ReaderWriterRT* m_pReaderWriter;   

};

#endif

