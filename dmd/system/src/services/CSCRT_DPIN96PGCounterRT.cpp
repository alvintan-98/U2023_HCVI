#include "CSCRT_DPIN96PGCounterRT.h"
using namespace std;
using namespace csc;
DPIN96PGCounterRT::DPIN96PGCounterRT(DPIN96ReaderWriterRT* pReaderWriter ):
     m_pReaderWriter(pReaderWriter)
{

}

DPIN96PGCounterRT::~DPIN96PGCounterRT()
{
}

STATUS 
DPIN96PGCounterRT::loadAPGCounterGroups(CSCAPGCounterGroupBlockBase &apgCounterGrpBlk )
{
    if( apgCounterGrpBlk.isEmpty() ){
        return OK;
    }

    vector<CSCAPGCounterGroupSetBase>::iterator iter;
    for( iter =  apgCounterGrpBlk.m_CGSets.begin();
         iter != apgCounterGrpBlk.m_CGSets.end();
         ++iter ) {
        if( iter->isEmpty() ) {
            continue;
        }

        switch( iter->m_ID ) {
        case CSCAPGCounterGroupSetBase::CounterGroupA:
            loadAPGCounterGroupA(*iter);
            break;
        case CSCAPGCounterGroupSetBase::CounterGroupB:
            loadAPGCounterGroupB(*iter);
            break;
        case CSCAPGCounterGroupSetBase::CounterGroupC:
            loadAPGCounterGroupC(*iter);
            break;
		case CSCAPGCounterGroupSetBase::CounterGroupD:
            loadAPGCounterGroupD(*iter);
            break;
        case CSCAPGCounterGroupSetBase::CounterGroupE:
            loadAPGCounterGroupE(*iter);
            break;
        case CSCAPGCounterGroupSetBase::CounterGroupF:
            loadAPGCounterGroupF(*iter);
            break;

        }
    }
    return OK;
}

STATUS
DPIN96PGCounterRT::loadAPGCounterGroupA(const CSCAPGCounterGroupSetBase &grpASetBase){

    UINT32 data;
    data = grpASetBase.m_counter.m_x & M_PG_CG_AX;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AX, data );

    data = grpASetBase.m_counter.m_y & M_PG_CG_AY;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AY, data );

    data = grpASetBase.m_counter.m_z & M_PG_CG_AZ;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_AZ, data );

    data = grpASetBase.m_compare.m_x & M_PG_CG_CMP_AX;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_AX, data );

    data = grpASetBase.m_compare.m_y & M_PG_CG_CMP_AY;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_AY, data );

    data = grpASetBase.m_compare.m_z & M_PG_CG_CMP_AZ;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_AZ, data );

    data = grpASetBase.m_enable.m_x & M_PG_CG_EN_AX;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AX, data );

    data = grpASetBase.m_enable.m_y & M_PG_CG_EN_AY;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AY, data );

    data = grpASetBase.m_enable.m_z & M_PG_CG_EN_AZ;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_AZ, data );

    data = grpASetBase.m_index.m_x & M_PG_CG_IDX_AX;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_AX, data );

    data = grpASetBase.m_index.m_y & M_PG_CG_IDX_AY;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_AY, data );

    data = grpASetBase.m_index.m_z & M_PG_CG_IDX_AZ;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_AZ, data );

    data = grpASetBase.m_preset.m_x & M_PG_CG_PRE_AX;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_AX, data );

    data = grpASetBase.m_preset.m_y & M_PG_CG_PRE_AY;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_AY, data );

    data = grpASetBase.m_preset.m_z & M_PG_CG_PRE_AZ;
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_AZ, data );

    return OK;
}


STATUS
DPIN96PGCounterRT::loadAPGCounterGroupB(const CSCAPGCounterGroupSetBase &grpBSetBase){

    m_pReaderWriter->K2write(OMNI, R_PG_CG_BX, grpBSetBase.m_counter.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_BY, grpBSetBase.m_counter.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_BZ, grpBSetBase.m_counter.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_BX, grpBSetBase.m_compare.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_BY, grpBSetBase.m_compare.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_BZ, grpBSetBase.m_compare.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BX, grpBSetBase.m_enable.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BY, grpBSetBase.m_enable.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_BZ, grpBSetBase.m_enable.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_BX, grpBSetBase.m_index.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_BY, grpBSetBase.m_index.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_BZ, grpBSetBase.m_index.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_BX, grpBSetBase.m_preset.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_BY, grpBSetBase.m_preset.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_BZ, grpBSetBase.m_preset.m_z);

    return OK;
}


STATUS
DPIN96PGCounterRT::loadAPGCounterGroupC(const CSCAPGCounterGroupSetBase &grpCSetBase){

    m_pReaderWriter->K2write(OMNI, R_PG_CG_CX, grpCSetBase.m_counter.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CY, grpCSetBase.m_counter.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CZ, grpCSetBase.m_counter.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_CX, grpCSetBase.m_compare.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_CY, grpCSetBase.m_compare.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_CZ, grpCSetBase.m_compare.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CX, grpCSetBase.m_enable.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CY, grpCSetBase.m_enable.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_CZ, grpCSetBase.m_enable.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_CX, grpCSetBase.m_index.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_CY, grpCSetBase.m_index.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_CZ, grpCSetBase.m_index.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_CX, grpCSetBase.m_preset.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_CY, grpCSetBase.m_preset.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_CZ, grpCSetBase.m_preset.m_z);

    return OK;
}


STATUS
DPIN96PGCounterRT::loadAPGCounterGroupD(const CSCAPGCounterGroupSetBase &grpDSetBase){

    m_pReaderWriter->K2write(OMNI, R_PG_CG_DX, grpDSetBase.m_counter.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_DY, grpDSetBase.m_counter.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_DZ, grpDSetBase.m_counter.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_DX, grpDSetBase.m_compare.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_DY, grpDSetBase.m_compare.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_DZ, grpDSetBase.m_compare.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DX, grpDSetBase.m_enable.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DY, grpDSetBase.m_enable.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_DZ, grpDSetBase.m_enable.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_DX, grpDSetBase.m_index.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_DY, grpDSetBase.m_index.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_DZ, grpDSetBase.m_index.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_DX, grpDSetBase.m_preset.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_DY, grpDSetBase.m_preset.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_DZ, grpDSetBase.m_preset.m_z);

    return OK;
}


STATUS
DPIN96PGCounterRT::loadAPGCounterGroupE(const CSCAPGCounterGroupSetBase &grpESetBase){

    m_pReaderWriter->K2write(OMNI, R_PG_CG_EX, grpESetBase.m_counter.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EY, grpESetBase.m_counter.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EZ, grpESetBase.m_counter.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_EX, grpESetBase.m_compare.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_EY, grpESetBase.m_compare.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_EZ, grpESetBase.m_compare.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EX, grpESetBase.m_enable.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EY, grpESetBase.m_enable.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_EZ, grpESetBase.m_enable.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_EX, grpESetBase.m_index.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_EY, grpESetBase.m_index.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_EZ, grpESetBase.m_index.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_EX, grpESetBase.m_preset.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_EY, grpESetBase.m_preset.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_EZ, grpESetBase.m_preset.m_z);

    return OK;

}


STATUS
DPIN96PGCounterRT::loadAPGCounterGroupF(const CSCAPGCounterGroupSetBase &grpFSetBase){

    m_pReaderWriter->K2write(OMNI, R_PG_CG_FX, grpFSetBase.m_counter.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_FY, grpFSetBase.m_counter.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_FZ, grpFSetBase.m_counter.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_FX, grpFSetBase.m_compare.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_FY, grpFSetBase.m_compare.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_CMP_FZ, grpFSetBase.m_compare.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FX, grpFSetBase.m_enable.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FY, grpFSetBase.m_enable.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_EN_FZ, grpFSetBase.m_enable.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_FX, grpFSetBase.m_index.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_FY, grpFSetBase.m_index.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_IDX_FZ, grpFSetBase.m_index.m_z);


    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_FX, grpFSetBase.m_preset.m_x);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_FY, grpFSetBase.m_preset.m_y);
    m_pReaderWriter->K2write(OMNI, R_PG_CG_PRE_FZ, grpFSetBase.m_preset.m_z);

    return OK;
}

STATUS 
DPIN96PGCounterRT::loadAPGMiscCounters( CSCAPGMiscCountersGroupBase &miscCounter ){

    setRepeatCount( OMNI, miscCounter.m_set.rpt_cnt );
    setLoopCount0(  OMNI, miscCounter.m_set.lc0_cnt );
    setLoopCount1(  OMNI, miscCounter.m_set.lc1_cnt );
    setLoopCount2(  OMNI, miscCounter.m_set.lc2_cnt );
    setLoopCount3(  OMNI, miscCounter.m_set.lc3_cnt );
    setCycMode(     OMNI, miscCounter.m_set.cyc_boc );
    setCycCmp(      OMNI, miscCounter.m_set.cyc_cmp );
    setCycCmpStopEn(OMNI, miscCounter.m_set.cyc_stop);
    setCycCntr(     OMNI, miscCounter.m_set.cyc_cnt );

    setRefreshCountMode( OMNI, miscCounter.m_set.ref_boc );
    setRefreshCountAdd(  OMNI, miscCounter.m_set.ref_addr);
    setRefreshCountPre(  OMNI, miscCounter.m_set.ref_cnt );

    // miscCounter.m_set.switchMux has been set during init time.
    // Diamond's software is not using this mux

	return OK;
}



STATUS 
DPIN96PGCounterRT::setRepeatCount(csc::UINT32 omni_num, csc::UINT32 repValue){

    repValue = repValue & M_PG_RPT;
    m_pReaderWriter->K2write(omni_num, R_PG_RPT, repValue );
    return OK;
}


STATUS 
DPIN96PGCounterRT::setLoopCount0(csc::UINT32 omni_num, csc::UINT32 lpCountVal){
    lpCountVal = lpCountVal & M_PG_LC0;
    m_pReaderWriter->K2write(omni_num, R_PG_LC0, lpCountVal );
    return OK;
}

STATUS 
DPIN96PGCounterRT::setLoopCount1(csc::UINT32 omni_num, csc::UINT32 lpCountVal){
    lpCountVal = lpCountVal & M_PG_LC1;
    m_pReaderWriter->K2write(omni_num, R_PG_LC1, lpCountVal );
    return OK;
}

STATUS 
DPIN96PGCounterRT::setLoopCount2(csc::UINT32 omni_num, csc::UINT32 lpCountVal){
    lpCountVal = lpCountVal & M_PG_LC2;
    m_pReaderWriter->K2write(omni_num, R_PG_LC2, lpCountVal );
    return OK;
}

STATUS 
DPIN96PGCounterRT::setLoopCount3(csc::UINT32 omni_num, csc::UINT32 lpCountVal){
    lpCountVal = lpCountVal & M_PG_LC3;
    m_pReaderWriter->K2write(omni_num, R_PG_LC3, lpCountVal );
    return OK;
}

STATUS 
DPIN96PGCounterRT::setCycMode(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_CYC_MOD;
    m_pReaderWriter->K2write(omni_num, R_PG_CYC_MOD, countVal);
    return OK;
}


STATUS 
DPIN96PGCounterRT::setCycCmp(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_CYC_CMP;
    m_pReaderWriter->K2write(omni_num, R_PG_CYC_CMP, countVal);
    return OK;
}

STATUS 
DPIN96PGCounterRT::setCycCmpStopEn(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_CYC_CMP_STOP_EN;
    m_pReaderWriter->K2write(omni_num, R_PG_CYC_CMP_STOP_EN, countVal);
    return OK;
}


STATUS 
DPIN96PGCounterRT::setCycCntr(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_CYC_CNTR;
    m_pReaderWriter->K2write(omni_num, R_PG_CYC_CNTR, countVal);
    return OK;
}

STATUS 
DPIN96PGCounterRT::getCycCntr(csc::UINT32 omni_num, csc::UINT32 &countVal ){
    countVal = m_pReaderWriter->K2read(omni_num, R_PG_CYC_CNTR);
    return OK;
}

STATUS 
DPIN96PGCounterRT::setRefreshCountMode(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_REF_MOD;
    m_pReaderWriter->K2write(omni_num, R_PG_REF_MOD, countVal);
    return OK;
}


STATUS 
DPIN96PGCounterRT::setRefreshCountAdd(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_REF_ADD;
    m_pReaderWriter->K2write(omni_num, R_PG_REF_ADD, countVal);
    return OK;
}


STATUS 
DPIN96PGCounterRT::setRefreshCountPre(csc::UINT32 omni_num, csc::UINT32 countVal ){
    countVal = countVal & M_PG_REF_PRE;
    m_pReaderWriter->K2write(omni_num, R_PG_REF_PRE, countVal);
    return OK;
}


STATUS DPIN96PGCounterRT::getLoopCount0(csc::UINT32 omni, csc::UINT32 &val)
{

   val = m_pReaderWriter->K2read(omni, R_PG_LC0);
   val &= M_PG_LC0;

   return OK;
}

STATUS DPIN96PGCounterRT::getLoopCount1(csc::UINT32 omni, csc::UINT32 &val)
{

   val = m_pReaderWriter->K2read(omni, R_PG_LC1);
   val &= M_PG_LC1;
   return OK;
}

STATUS DPIN96PGCounterRT::getLoopCount2(csc::UINT32 omni, csc::UINT32 &val)
{

   val = m_pReaderWriter->K2read(omni, R_PG_LC2);
   val &= M_PG_LC2;
   return OK;
}

STATUS DPIN96PGCounterRT::getLoopCount3(csc::UINT32 omni, csc::UINT32 &val)
{

   val = m_pReaderWriter->K2read(omni, R_PG_LC3);
   val &=M_PG_LC3;
   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   switch (cg) {
   case CSC::DMD::APG_CGA: //index group A
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_AZ)& M_PG_CG_IDX_AZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_AY)& M_PG_CG_IDX_AY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_AX)& M_PG_CG_IDX_AX);
       break;                                     
   case CSC::DMD::APG_CGB: // index group B       
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_BZ)& M_PG_CG_IDX_BZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_BY)& M_PG_CG_IDX_BY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_BX)& M_PG_CG_IDX_BX);
       break;                                     
   case CSC::DMD::APG_CGC: // index group C       
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_CZ)& M_PG_CG_IDX_CZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_CY)& M_PG_CG_IDX_CY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_CX)& M_PG_CG_IDX_CX);
       break;                                     
   case CSC::DMD::APG_CGD:                        
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_DZ)& M_PG_CG_IDX_DZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_DY)& M_PG_CG_IDX_DY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_DX)& M_PG_CG_IDX_DX); 
       break;                                     
   case CSC::DMD::APG_CGE:                        
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_EZ)& M_PG_CG_IDX_EZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_EY)& M_PG_CG_IDX_EY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_EX)& M_PG_CG_IDX_EX); 
       break;                                     
                                                  
   case CSC::DMD::APG_CGF:                        
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_FZ)& M_PG_CG_IDX_FZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_FY)& M_PG_CG_IDX_FY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_IDX_FX)& M_PG_CG_IDX_FX); 
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::setCounterGroupIdx(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_AZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_AY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_AX, x);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_BZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_BY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_BX, x);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_CZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_CY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_CX, x);
       break;
   case CSC::DMD::APG_CGD:
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_DZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_DY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_DX, x);
       break;
   case CSC::DMD::APG_CGE:
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_EZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_EY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_EX, x);
       break;

   case CSC::DMD::APG_CGF:
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_FZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_FY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_IDX_FX, x);
       break;
   default:
       return ERROR;

   }
   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_AZ)& M_PG_CG_CMP_AZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_AY)& M_PG_CG_CMP_AY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_AX)& M_PG_CG_CMP_AX);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_BZ)& M_PG_CG_CMP_BZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_BY)& M_PG_CG_CMP_BY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_BX)& M_PG_CG_CMP_BX);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_CZ)& M_PG_CG_CMP_CZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_CY)& M_PG_CG_CMP_CY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_CX)& M_PG_CG_CMP_CX);
       break;
   case CSC::DMD::APG_CGD:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_DZ)& M_PG_CG_CMP_DZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_DY)& M_PG_CG_CMP_DY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_DX)& M_PG_CG_CMP_DX); 
       break;
   case CSC::DMD::APG_CGE:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_EZ)& M_PG_CG_CMP_EZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_EY)& M_PG_CG_CMP_EY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_EX)& M_PG_CG_CMP_EX); 
       break;

   case CSC::DMD::APG_CGF:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_FZ)& M_PG_CG_CMP_FZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_FY)& M_PG_CG_CMP_FY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_CMP_FX)& M_PG_CG_CMP_FX); 
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::setCounterGroupCmp(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_AZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_AY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_AX, x);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_BZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_BY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_BX, x);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_CZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_CY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_CX, x);
       break;
   case CSC::DMD::APG_CGD:
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_DZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_DY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_DX, x);
       break;
   case CSC::DMD::APG_CGE:
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_EZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_EY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_EX, x);
       break;

   case CSC::DMD::APG_CGF:
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_FZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_FY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CMP_FX, x);
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::getCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
 
   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_AZ)&M_PG_CG_EN_AZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_AY)&M_PG_CG_EN_AY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_AX)&M_PG_CG_EN_AX);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_BZ)&M_PG_CG_EN_BZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_BY)&M_PG_CG_EN_BY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_BX)&M_PG_CG_EN_BX);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_CZ)&M_PG_CG_EN_CZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_CY)&M_PG_CG_EN_CY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_CX)&M_PG_CG_EN_CX);
       break;
   case CSC::DMD::APG_CGD:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_DZ)&M_PG_CG_EN_DZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_DY)&M_PG_CG_EN_DY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_DX)&M_PG_CG_EN_DX);
       break;
   case CSC::DMD::APG_CGE:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_EZ)&M_PG_CG_EN_EZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_EY)&M_PG_CG_EN_EY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_EX)&M_PG_CG_EN_EX);
       break;

   case CSC::DMD::APG_CGF:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_FZ)&M_PG_CG_EN_FZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_FY)&M_PG_CG_EN_FY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_EN_FX)&M_PG_CG_EN_FX);
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::setCounterGroupMsk(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{
   //if (!is_valid_omni(FALSE, omni, "getCounterGroupA"))
    //   return ERROR;

   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_AZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_AY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_AX, x);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_BZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_BY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_BX, x);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_CZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_CY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_CX, x);
       break;
   case CSC::DMD::APG_CGD:
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_DZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_DY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_DX, x);
       break;
   case CSC::DMD::APG_CGE:
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_EZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_EY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_EX, x);
       break;

   case CSC::DMD::APG_CGF:
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_FZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_FY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EN_FX, x);
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::getCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{

   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_AZ)&M_PG_CG_PRE_AZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_AY)&M_PG_CG_PRE_AY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_AX)&M_PG_CG_PRE_AX);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_BZ)&M_PG_CG_PRE_BZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_BY)&M_PG_CG_PRE_BZ);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_BX)&M_PG_CG_PRE_BX);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_CZ)&M_PG_CG_PRE_CZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_CY)&M_PG_CG_PRE_CY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_CX)&M_PG_CG_PRE_CX);
       break;
   case CSC::DMD::APG_CGD:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_DZ)&M_PG_CG_PRE_DZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_DY)&M_PG_CG_PRE_DY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_DX)&M_PG_CG_PRE_DX);
       break;
   case CSC::DMD::APG_CGE:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_EZ)&M_PG_CG_PRE_EZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_EY)&M_PG_CG_PRE_EY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_EX)&M_PG_CG_PRE_EX);
       break;

   case CSC::DMD::APG_CGF:
       z = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_FZ)&M_PG_CG_PRE_FZ);
       y = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_FY)&M_PG_CG_PRE_FY);
       x = (m_pReaderWriter->K2read(omni, R_PG_CG_PRE_FX)&M_PG_CG_PRE_FX);
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::setCounterGroupPre(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

   switch (cg) {
   case CSC::DMD::APG_CGA: //counter group A
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_AZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_AY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_AX, x);
       break;
   case CSC::DMD::APG_CGB: // counter group B
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_BZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_BY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_BX, x);
       break;
   case CSC::DMD::APG_CGC: // counter group C
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_CZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_CY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_CX, x);
       break;
   case CSC::DMD::APG_CGD:
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_DZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_DY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_DX, x);
       break;
   case CSC::DMD::APG_CGE:
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_EZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_EY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_EX, x);
       break;

   case CSC::DMD::APG_CGF:
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_FZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_FY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_PRE_FX, x);
       break;
   default:
       return ERROR;

   }
   return OK;
}
STATUS DPIN96PGCounterRT::getCounterGroupA(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{

   z = (m_pReaderWriter->K2read(omni, R_PG_CG_AZ)&M_PG_CG_AZ);
   y = (m_pReaderWriter->K2read(omni, R_PG_CG_AY)&M_PG_CG_AY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_AX)&M_PG_CG_AX);
   //cout << "PG counter group A read back X:" << x<<endl;

   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupB(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
 

   z = (m_pReaderWriter->K2read(omni, R_PG_CG_BZ)&M_PG_CG_BZ);
   y = (m_pReaderWriter->K2read(omni, R_PG_CG_BY)&M_PG_CG_BY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_BX)&M_PG_CG_BZ);

   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupC(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{

   
   z = (m_pReaderWriter->K2read(omni, R_PG_CG_CZ)&M_PG_CG_CZ);
   y = (m_pReaderWriter->K2read(omni, R_PG_CG_CY)&M_PG_CG_CY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_CX)&M_PG_CG_CX);

   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupD(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{

   z = (m_pReaderWriter->K2read(omni, R_PG_CG_DZ) & M_PG_CG_DZ);
   y = (m_pReaderWriter->K2read(omni, R_PG_CG_DY) & M_PG_CG_DY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_DX) & M_PG_CG_DX);

   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupE(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{
 

   z = (m_pReaderWriter->K2read(omni, R_PG_CG_EZ)&M_PG_CG_EZ);
   y = (m_pReaderWriter->K2read(omni, R_PG_CG_EY)&M_PG_CG_EY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_EX)&M_PG_CG_EX);

   return OK;
}

STATUS DPIN96PGCounterRT::getCounterGroupF(csc::UINT32 omni, csc::UINT32 &z, csc::UINT32 &y, csc::UINT32 &x)
{


   z = (m_pReaderWriter->K2read(omni, R_PG_CG_FZ)&M_PG_CG_FZ);
   y =( m_pReaderWriter->K2read(omni, R_PG_CG_FY)&M_PG_CG_FY);
   x = (m_pReaderWriter->K2read(omni, R_PG_CG_FX)&M_PG_CG_FX);

   return OK;
}
STATUS DPIN96PGCounterRT::setCounterGroupCounter(csc::UINT32 omni, CSC::DMD::CSCAPGCounterGroup cg, csc::UINT32 z, csc::UINT32 y, csc::UINT32 x)
{

   switch (cg) {
   case 0: //counter group A
       //cout << "PG counter group A setting x: "<<x <<endl;
       m_pReaderWriter->K2write(omni, R_PG_CG_AZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_AY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_AX, x);
       break;
   case 1: // counter group B
       m_pReaderWriter->K2write(omni, R_PG_CG_BZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_BY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_BX, x);
       break;
   case 2: // counter group C
       m_pReaderWriter->K2write(omni, R_PG_CG_CZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_CY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_CX, x);
       break;
   case 3:
       m_pReaderWriter->K2write(omni, R_PG_CG_DZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_DY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_DX, x);
       break;
   case 4:
       m_pReaderWriter->K2write(omni, R_PG_CG_EZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_EY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_EX, x);
       break;

   case 5:
       m_pReaderWriter->K2write(omni, R_PG_CG_FZ, z);
       m_pReaderWriter->K2write(omni, R_PG_CG_FY, y);
       m_pReaderWriter->K2write(omni, R_PG_CG_FX, x);
       break;
   default:
       return ERROR;

   }
   return OK;
}
