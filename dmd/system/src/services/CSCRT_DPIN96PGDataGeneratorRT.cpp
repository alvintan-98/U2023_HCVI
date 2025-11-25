#include "CSCRT_DPIN96PGDataGeneratorRT.h"
#include "system/include/common/CSCAPGCmnConstants.h"

#include <vector>
using namespace std;
DPIN96PGDataGeneratorRT::DPIN96PGDataGeneratorRT(DPIN96ReaderWriterRT* pReaderWriter ):
    m_pReaderWriter(pReaderWriter)

{


}

DPIN96PGDataGeneratorRT::~DPIN96PGDataGeneratorRT()
{
}

STATUS DPIN96PGDataGeneratorRT::loadAPGDataGenInMuxes( CSCAPGDataGenInMuxGroupBase &apgInMuxGroupBase )
{
    vector<PG_DGINMUX_SET>::const_iterator iter;
    csc::UINT32 omni_id     = apgInMuxGroupBase.m_block.omni;
    csc::UINT32 dg_id       = apgInMuxGroupBase.m_block.dg;
    csc::UINT32 flexGateData;
    STATUS status;

    for( iter =  apgInMuxGroupBase.m_sets.begin();
         iter != apgInMuxGroupBase.m_sets.end();
         ++iter ) {
        switch( iter->mux ) {
        case CSCAPGCmnConstants::DGInMuxInJ:
            status= set_DG_inJ_mux( omni_id, dg_id, 
                                    iter->bitlist, iter->datalist );
            break;
        case CSCAPGCmnConstants::DGInMuxInK:
            status = set_DG_inK_mux( omni_id, dg_id, 
                                     iter->bitlist, iter->datalist );
            break;
		case CSCAPGCmnConstants::DGInMuxCoinX:
            status = set_DG_incoinX_mux( omni_id, dg_id, 
                                         iter->bitlist, iter->datalist );
            break;
		case CSCAPGCmnConstants::DGInMuxCoinY:
            status = set_DG_incoinY_mux( omni_id, dg_id, 
                                         iter->bitlist, iter->datalist );
            break;
		case CSCAPGCmnConstants::DGInMuxFlexGate:
            flexGateData = iter->flexGate;
            status = set_dg_mixA_mux( omni_id, dg_id, flexGateData);

            break;
        default:
            return ERROR;
            break;
        }
        if( status != OK ) {
            return status;
        }
    }
    return status;
}


STATUS DPIN96PGDataGeneratorRT::set_DG_inJ_mux(csc::UINT32 omni_id, 
                                               csc::UINT32 dg_id, 
                                               csc::UINT *bitlist, 
                                               csc::UINT *datalist){
    if( (bitlist == 0 ) || (datalist== 0 ) ){
        return ERROR;
    }

    unsigned int i;
    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_M ) {
        if( bitlist[0] > S_PG_DG_MX_IN_J_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_J_M, bitlist[i+1], datalist[i]); 
        }
        return OK;

    } else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_N ) {
        if( bitlist[0] > S_PG_DG_MX_IN_J_N ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_J_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    } else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_ALL ) {

        if( bitlist[0] > S_PG_DG_MX_IN_J_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_J_M, bitlist[i+1], datalist[i]); 
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_J_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }

    return ERROR;
}


STATUS DPIN96PGDataGeneratorRT::set_DG_inK_mux(csc::UINT32 omni_id, 
                                               csc::UINT32 dg_id, 
                                               csc::UINT *bitlist, 
                                               csc::UINT *datalist){
    if( (bitlist == 0 ) || (datalist== 0 ) ){
        return ERROR;
    }

    unsigned int i;
    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_M ) {
        if( bitlist[0] > S_PG_DG_MX_IN_K_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_K_M, bitlist[i+1], datalist[i]); 
        }
        return OK;

    } else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_N ) {
        if( bitlist[0] > S_PG_DG_MX_IN_K_N ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_K_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_ALL ) {

        if( bitlist[0] > S_PG_DG_MX_IN_K_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_K_M, bitlist[i+1], datalist[i]); 
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_IN_K_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }
    return ERROR;
}


STATUS DPIN96PGDataGeneratorRT::set_DG_incoinX_mux( csc::UINT32 omni_id, 
                                                    csc::UINT32 dg_id, 
                                                    csc::UINT *bitlist, 
                                                    csc::UINT *datalist)
{
    if( (bitlist == 0 ) || (datalist== 0 ) ){
        return ERROR;
    }

    unsigned int i;
    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_M ) {
        if( bitlist[0] > S_PG_DG_MX_COIN_IN_X_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_X_M, bitlist[i+1], datalist[i]); 
        }
        return OK;

    } else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_N ) {
        if( bitlist[0] > S_PG_DG_MX_IN_K_N ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_X_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_ALL ) {

        if( bitlist[0] > S_PG_DG_MX_IN_K_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_X_M, bitlist[i+1], datalist[i]); 
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_X_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }
    return ERROR;
}


STATUS DPIN96PGDataGeneratorRT::set_DG_incoinY_mux( csc::UINT32 omni_id, 
                                                    csc::UINT32 dg_id, 
                                                    csc::UINT *bitlist, 
                                                    csc::UINT *datalist)
{
    if( (bitlist == 0 ) || (datalist== 0 ) ){
        return ERROR;
    }

    unsigned int i;
    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_M ) {
        if( bitlist[0] > S_PG_DG_MX_COIN_IN_Y_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_Y_M, bitlist[i+1], datalist[i]); 
        }
        return OK;

    } else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_N ) {
        if( bitlist[0] > S_PG_DG_MX_IN_K_N ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_Y_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }else if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_ALL ) {

        if( bitlist[0] > S_PG_DG_MX_IN_K_M ) {
            return ERROR;
        }
        for( i = 0; i < bitlist[0]; i++ ) {        
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_Y_M, bitlist[i+1], datalist[i]); 
            m_pReaderWriter->K2writeOffset(omni_id, R_PG_DG_MX_COIN_IN_Y_N, bitlist[i+1], datalist[i]); 
        }
        return OK;
    }
    return ERROR;
}


STATUS DPIN96PGDataGeneratorRT::set_dg_mixA_mux(csc::UINT32 omni_id, 
                                                csc::UINT32 dg_id, 
                                                csc::UINT32 data)
{                                                   

    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_M ) {
		m_pReaderWriter->K2write(omni_id, R_PG_TP_MIX_MA, data);
    }
    if( dg_id == CSCAPGDataGenRamBlockBase::RT_DG_N ) {
  		m_pReaderWriter->K2write(omni_id, R_PG_TP_MIX_NA, data);
    }
	return OK;
}


STATUS DPIN96PGDataGeneratorRT::loadAPGDataSetRAM(CSCAPGDataGenRamBlockBase &apgGenRamBlockBase)
{
    unsigned int *datalist;

    datalist = apgGenRamBlockBase.m_transpose[0];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM0, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[1];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM1, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[2];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM2, datalist ) == ERROR ) {
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[3];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM3, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[4];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM4, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[5];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM5, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[6];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM6, datalist ) == ERROR ){
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[7];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM7, datalist ) == ERROR ) {
        return ERROR;
    }


    datalist = apgGenRamBlockBase.m_transpose[8];
    if( rt_pg_set_dgram( OMNI, apgGenRamBlockBase.m_dataGen,
                         0,  apgGenRamBlockBase.m_lengthTransRow-1,
                         RT_DGRAM8, datalist ) == ERROR ) {
        return ERROR;
    }

    return OK;

}

STATUS DPIN96PGDataGeneratorRT::rt_pg_set_dgram(unsigned int omni, 
                                                unsigned int dg, 
                                                unsigned int startaddr, 
                                                unsigned int endaddr, 
                                                unsigned int word, 
                                                unsigned int *datalist) 
{   
	if (dg & RT_DG_M){
		rt_pg_set_dgram_oneDg(omni, 1, 
                              startaddr, 
                              endaddr, 
                              word, 
                              datalist);
    }
	if (dg & RT_DG_N){
        rt_pg_set_dgram_oneDg(omni, 0, 
                              startaddr, 
                              endaddr, 
                              word, 
                              datalist);

    }
	return OK;
}

STATUS DPIN96PGDataGeneratorRT::rt_pg_get_dgram(unsigned int omni, 
                                                unsigned int dg, 
                                                unsigned int startaddr, 
                                                unsigned int endaddr, 
                                                unsigned int word, 
                                                unsigned int *datalist) 
{
	if (dg == RT_DG_M){
		rt_pg_get_dgram_oneDg(omni, 1, 
                              startaddr, 
                              endaddr, 
                              word, 
                              datalist);
    }else {	
		rt_pg_get_dgram_oneDg(omni, 0, 
                              startaddr, 
                              endaddr, 
                              word, 
                              datalist);
    }  
	return OK;
}

void DPIN96PGDataGeneratorRT::rt_pg_set_dgram_oneDg(unsigned int omni,
                                                    unsigned int isDgM,
                                                    unsigned int startaddr, 
                                                    unsigned int endaddr, 
                                                    unsigned int word, 
                                                    unsigned int *datalistIn)
{
	unsigned int nElem = endaddr - startaddr + 1;
    csc::UINT32 *datalist = (csc::UINT32 *)datalistIn;

	if (word & RT_DGRAM0) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM0_M : R_PG_DG_RAM0_N), 
                                    startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM1) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM1_M : R_PG_DG_RAM1_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM2) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM2_M : R_PG_DG_RAM2_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM3) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM3_M : R_PG_DG_RAM3_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM4) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM4_M : R_PG_DG_RAM4_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM5) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM5_M : R_PG_DG_RAM5_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM6) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM6_M : R_PG_DG_RAM6_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM7) {
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM7_M : R_PG_DG_RAM7_N), 
                                      startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM8)
		m_pReaderWriter->K2burstwrite(omni, (isDgM ? R_PG_DG_RAM8_M : R_PG_DG_RAM8_N), 
                                      startaddr, nElem, datalist);
}

void DPIN96PGDataGeneratorRT::rt_pg_get_dgram_oneDg(unsigned int omni, 
                                                    unsigned int isDgM,
                                                    unsigned int startaddr, 
                                                    unsigned int endaddr, 
                                                    unsigned int word, 
                                                    unsigned int *datalistIn)
{

	unsigned int nElem = endaddr - startaddr + 1;
    csc::UINT32 *datalist = (csc::UINT32 *)datalistIn;

	if (word & RT_DGRAM0) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM0_M : R_PG_DG_RAM0_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM1) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM1_M : R_PG_DG_RAM1_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM2) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM2_M : R_PG_DG_RAM2_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM3) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM3_M : R_PG_DG_RAM3_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM4) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM4_M : R_PG_DG_RAM4_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM5) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM5_M : R_PG_DG_RAM5_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM6) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM6_M : R_PG_DG_RAM6_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM7) {
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM7_M : R_PG_DG_RAM7_N), 
                                     startaddr, nElem, datalist);
		datalist += nElem;
	}
	if (word & RT_DGRAM8)
		m_pReaderWriter->K2burstread(omni, (isDgM ? R_PG_DG_RAM8_M : R_PG_DG_RAM8_N), 
                                     startaddr, nElem, datalist);
}

