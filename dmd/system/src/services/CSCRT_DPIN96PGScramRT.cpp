#include "CSCRT_DPIN96PGScramRT.h"
#include "system/include/common/CSCAPGCmnConstants.h"

using namespace std;
using namespace csc;


DPIN96PGScramRT::DPIN96PGScramRT( DPIN96ReaderWriterRT* pReaderWriter ) :
    m_pReaderWriter(pReaderWriter)
{

}

DPIN96PGScramRT::~DPIN96PGScramRT()
{
}

STATUS DPIN96PGScramRT::loadAPGScramTopoInMuxes(CSCAPGScramTopoInMuxGroupBase& scramTopoMuxes)
{
    vector<PG_SCRAM_TOPO_INMUX_SET>::const_iterator iter;
    for( iter =  scramTopoMuxes.m_sets.begin();
         iter != scramTopoMuxes.m_sets.end();
         ++iter ) {
        unsigned int *bitlist = iter->bitlist;
        unsigned int *datalist= iter->datalist;
        unsigned int uiTopoOff   = 0;
        unsigned int uiTopoOff_A_M = 0;
        unsigned int uiTopoOff_B_M = 0;
	unsigned int uiTopoOff_A_N = 0;
	unsigned int uiTopoOff_B_N = 0;
         switch( iter->resource ) {
         case TOPO_M:
             uiTopoOff = iter->topoOff;
             if( uiTopoOff & OFFA ) {
                 uiTopoOff_A_M = 0x1;
             }
             if (uiTopoOff & OFFB) {
                 uiTopoOff_B_M = 0x1;
             }
             if( rt_pg_set_topo_off(OMNI,RT_TOPO_M, uiTopoOff_A_M,uiTopoOff_B_M) != OK ) {
                 return ERROR;
             }

	     if( (!uiTopoOff_A_M ) || (!uiTopoOff_B_M) ) { 
             if( rt_pg_set_topo_in_mux(OMNI,RT_TOPO_M, bitlist, datalist) != OK ) {
                 return ERROR;
             }
	     }

             break;
         case TOPO_N:
             uiTopoOff = iter->topoOff;
             if( uiTopoOff & OFFA ) {
                 uiTopoOff_A_N = 0x1;
             }
             if (uiTopoOff & OFFB) {
                 uiTopoOff_B_N = 0x1;
             }
             if( rt_pg_set_topo_off(OMNI, RT_TOPO_N, uiTopoOff_A_N, uiTopoOff_B_N) != OK ) {
                 return ERROR;
             }

	     if( (!uiTopoOff_A_N ) || (!uiTopoOff_B_N) ) { 
             if( rt_pg_set_topo_in_mux(OMNI, RT_TOPO_N, bitlist, datalist) != OK ) {
                 return ERROR;
             }
	     }
             break;
         case AG1_SCRAMA:
             if( rt_pg_set_scram_inA_mux(OMNI, CSCAPGCmnConstants::RT_SCR_M, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         case AG1_SCRAMB:
             if( rt_pg_set_scram_inB_mux(OMNI, CSCAPGCmnConstants::RT_SCR_M, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         case AG1_SCRAMC:
             if( rt_pg_set_scram_inC_mux(OMNI, CSCAPGCmnConstants::RT_SCR_M, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         case AG2_SCRAMA:
             if( rt_pg_set_scram_inA_mux(OMNI, CSCAPGCmnConstants::RT_SCR_N, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         case AG2_SCRAMB:
             if( rt_pg_set_scram_inB_mux(OMNI, CSCAPGCmnConstants::RT_SCR_N, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         case AG2_SCRAMC:
             if( rt_pg_set_scram_inC_mux(OMNI, CSCAPGCmnConstants::RT_SCR_N, bitlist, 
                                         datalist) != OK ){             
                 return ERROR;
             }
             break;
         default:
             return ERROR;
             break;
         }        
    }

    return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_scram_inA_mux(unsigned int omni, unsigned int scr, 
                                                unsigned int *bitlist, 
                                                unsigned int *datalist)
{
    unsigned int i;
	for (i = 0; i < bitlist[0]; i++) {
		if (scr & CSCAPGCmnConstants::RT_SCR_M)
			m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_MA, bitlist[i + 1], datalist[i]);
		if (scr & CSCAPGCmnConstants::RT_SCR_N)
			m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_NA, bitlist[i + 1], datalist[i]);
	}

	return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_scram_inB_mux(unsigned int omni, unsigned int scr, 
                                                unsigned int *bitlist, 
                                                unsigned int *datalist)
{
    unsigned int i;
    for (i = 0; i < bitlist[0]; i++) {
        if (scr & CSCAPGCmnConstants::RT_SCR_M)
            m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_MB, bitlist[i + 1], datalist[i]);
        if (scr & CSCAPGCmnConstants::RT_SCR_N)
            m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_NB, bitlist[i + 1], datalist[i]);
    }

    return OK;
}

STATUS DPIN96PGScramRT::rt_pg_set_scram_inC_mux(unsigned int omni, unsigned int scr, 
                                                unsigned int *bitlist, 
                                                unsigned int *datalist)
{
    unsigned int i;
    for (i = 0; i < bitlist[0]; i++) {
        if (scr & CSCAPGCmnConstants::RT_SCR_M)
            m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_MC, bitlist[i + 1], datalist[i]);
        if (scr & CSCAPGCmnConstants::RT_SCR_N)
            m_pReaderWriter->K2writeOffset(omni, R_PG_SCR_MX_NC, bitlist[i + 1], datalist[i]);
    }

    return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_topo_off(unsigned int omni, unsigned int topo, 
                                           unsigned int offA, unsigned int offB)
{

	if (topo & RT_TOPO_M)
  {
		m_pReaderWriter->K2write(omni, R_PG_TP_SW_M, (offA ? 1 : 0));
		m_pReaderWriter->K2write(omni, R_PG_TP_SW_O, (offB ? 1 : 0));
  }
	if (topo & RT_TOPO_N)
  {
		m_pReaderWriter->K2write(omni, R_PG_TP_SW_N, (offA ? 1 : 0));
		m_pReaderWriter->K2write(omni, R_PG_TP_SW_P, (offB ? 1 : 0));
  }

	return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_topo_in_mux(unsigned int omni, unsigned int topo, 
                                              unsigned int *bitlist, 
                                              unsigned int *datalist)
{
	unsigned int i;

	for (i = 0; i < bitlist[0]; i++) {
		if (topo & RT_TOPO_M)
			m_pReaderWriter->K2writeOffset(omni, R_PG_TP_MX_M, bitlist[i + 1], datalist[i]);
		if (topo & RT_TOPO_N)
			m_pReaderWriter->K2writeOffset(omni, R_PG_TP_MX_N, bitlist[i + 1], datalist[i]);
	}

	return OK;
}


STATUS DPIN96PGScramRT::loadAPGScrambleRam(CSCAPGScrambleRamGroupBase& scramRam)
{
    /* wait for implementation

    if( scramRam.isEmpty() ) {
        return OK;
    }
    */

    vector<PG_SCRAMBLE_RAM_SET>::const_iterator iter;
    for( iter =  scramRam.m_sets.begin();
         iter != scramRam.m_sets.end();
         ++iter ) {
        if( iter->scrambleRAM & SCRAMBLE_RAM_A ) {
            if( rt_pg_set_scram_ramA( OMNI, iter->scr,
                                      iter->startaddr,
                                      iter->endaddr,
                                      iter->datalist )== ERROR ){
                return ERROR;
            }
        }
        if( iter->scrambleRAM & SCRAMBLE_RAM_B ) {
            if( rt_pg_set_scram_ramB( OMNI, iter->scr,
                                      iter->startaddr,
                                      iter->endaddr,
                                      iter->datalist )== ERROR ){
                return ERROR;
            }
        }
        if( iter->scrambleRAM & SCRAMBLE_RAM_C ) {
            if( rt_pg_set_scram_ramC( OMNI, iter->scr,
                                      iter->startaddr,
                                      iter->endaddr,
                                      iter->datalist )== ERROR ){
                return ERROR;
            }
        }
    }
	return OK;
}

STATUS DPIN96PGScramRT::rt_pg_set_scram_ramA(unsigned int omni, 
                                             unsigned int scr, 
                                             unsigned int startaddr, 
                                             unsigned int endaddr, 
                                             unsigned int *datalist)
{
    if (scr & RT_SCR_M) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_MA ) == ERROR ) {
            return ERROR;
        }
    }

    if (scr & RT_SCR_N) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_NA ) == ERROR ) {
            return ERROR;
        }
    }
    return OK;

}


STATUS DPIN96PGScramRT::rt_pg_set_scram_ramB(unsigned int omni, 
                                             unsigned int scr, 
                                             unsigned int startaddr, 
                                             unsigned int endaddr, 
                                             unsigned int *datalist)
{
    if (scr & RT_SCR_M) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_MB ) == ERROR ) {
            return ERROR;
        }
    }

    if (scr & RT_SCR_N) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_NB ) == ERROR ) {
            return ERROR;
        }
    }
	return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_scram_ramC(unsigned int omni, 
                                             unsigned int scr, 
                                             unsigned int startaddr, 
                                             unsigned int endaddr, 
                                             unsigned int *datalist)
{
    if (scr & RT_SCR_M) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_MC ) == ERROR ) {
            return ERROR;
        }
    }

    if (scr & RT_SCR_N) {
        if( rt_pg_set_scram_ram(omni, startaddr, 
                               endaddr, datalist,
                               R_PG_SCR_RAM_NC ) == ERROR ) {
            return ERROR;
        }
    }
	return OK;
}


STATUS DPIN96PGScramRT::rt_pg_set_scram_ram(unsigned int omni, 
                                            unsigned int startaddr, 
                                            unsigned int endaddr, 
                                            unsigned int *datalist, 
                                            RtAddress rtAddr) 
{
    unsigned int nElem = endaddr - startaddr + 1;
    csc::UINT32 *pData = (csc::UINT32 *)datalist;
    m_pReaderWriter->K2burstwrite(omni, rtAddr, startaddr, nElem, pData);

    if( nElem > UI_BI_FF_BUF_DPTH ) {
        // this is a dummy read.
        // Wait for DPIN96 FIFO to be empty
        m_pReaderWriter->K2read(omni, rtAddr);
    }
    return OK;
}


