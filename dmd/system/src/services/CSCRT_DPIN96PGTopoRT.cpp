#include "CSCRT_DPIN96PGTopoRT.h"

using namespace std;
using namespace csc;

DPIN96PGTopoRT::DPIN96PGTopoRT( DPIN96ReaderWriterRT* pReaderWriter ) :
    m_pReaderWriter(pReaderWriter)
{

}

DPIN96PGTopoRT::~DPIN96PGTopoRT()
{
}

STATUS DPIN96PGTopoRT::loadAPGTopoRAM(CSCAPGTopoRamGroupBase& topoRam)
{
    vector<PG_TOPO_RAM_SET>::const_iterator iter;
    for( iter  = topoRam.m_sets.begin();
         iter != topoRam.m_sets.end();
         ++iter ) {
        if( rt_pg_set_topo_ram(OMNI, 
                           iter->topo, 
                           iter->startaddr, 
                           iter->endaddr, 
                           iter->b35_18, 
                           iter->b17_0) == ERROR ) {
            return ERROR;
        }
    }
    return OK;
}              

STATUS DPIN96PGTopoRT::rt_pg_set_topo_ram(unsigned int omni, 
                                          unsigned int topo, 
                                          unsigned int startaddr, 
                                          unsigned int endaddr, 
                                          unsigned int *b35_18, 
                                          unsigned int *b17_0)
{
	if (topo & RT_TOPO_M) {
        
        if( rt_pg_set_topo_ram(omni, startaddr, 
                               endaddr, b17_0, 
                               R_PG_TP_RAM0_M) == ERROR ) {
            return ERROR;
        }

        if( rt_pg_set_topo_ram(omni, startaddr, 
                               endaddr, b35_18, 
                               R_PG_TP_RAM1_M) == ERROR ) {
            return ERROR;
        }        
    }

    if (topo & RT_TOPO_N) {

        if( rt_pg_set_topo_ram(omni, startaddr, 
                               endaddr, b17_0, 
                               R_PG_TP_RAM0_N) == ERROR ) {
            return ERROR;
        }

        if( rt_pg_set_topo_ram(omni, startaddr, 
                               endaddr, b35_18, 
                               R_PG_TP_RAM1_N) == ERROR ) {
            return ERROR;
        }        
    }
	return OK;
}



STATUS DPIN96PGTopoRT::rt_pg_set_topo_ram(unsigned int omni, 
                                          unsigned int startaddr, 
                                          unsigned int endaddr, 
                                          unsigned int *datalist, 
                                          RtAddress rtAddr) 
{
    unsigned int nElem = endaddr - startaddr + 1;
    unsigned int *pData = (unsigned int *)datalist;
    m_pReaderWriter->K2burstwrite(omni, rtAddr, startaddr, nElem, pData);

    return OK;
}



