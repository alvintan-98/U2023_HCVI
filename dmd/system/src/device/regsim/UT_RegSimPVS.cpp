#include "rt_common.h"
#include "dmd_addr.h"
#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"
#include "CSCRegSimPVS.h"
#include "CSCRegSimDPIN96Memory.h"
//last include:
#include "CSCRegSimTest.h"

using namespace std;
using namespace csc;

UT_RegSimPVS::UT_RegSimPVS()
    :m_regSimDRAMs( RegSimDRAMs::getInstance() )
{
	SKIP_DATAMAP_NOTUSED_WARNING;
}

void UT_RegSimPVS::doTest()
{

    RegSimPVSVector* pPVSVector = 0;
    m_regSimDRAMs.getBoardPVSVector( 0, ChipId_IC0, pPVSVector );

    pPVSVector->addData( 0xc5c00114);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x10000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x6a5f0007);
    pPVSVector->addData( 0x5);
    pPVSVector->addData( 0x4a1bbb00);
/*
    pPVSVector->addData( 0xc5c01514);
    pPVSVector->addData( 0xf);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x10000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x6a5f0007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x10000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x6a5f0007); 
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x10000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x6a5f0007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x4010016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x6a050007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0xc010016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xb94b0007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xbf20007);
    pPVSVector->addData( 0x1010016);
    pPVSVector->addData( 0x8);
    pPVSVector->addData( 0x20000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0x49b30007);
    pPVSVector->addData( 0x10016);
    pPVSVector->addData( 0x0);
    pPVSVector->addData( 0x30000);
    pPVSVector->addData( 0xbfc00);
    pPVSVector->addData( 0x300000);
    pPVSVector->addData( 0x3403ff);
    pPVSVector->addData( 0xd4960007);
    pPVSVector->addData( 0x5);
    pPVSVector->addData( 0x4a1bbb00);
*/
   //>>check, if vector data is not completed, return
    if( false == pPVSVector->isComplete() )
    {
        return; //temporary
    }
    //<<

    //>>if vector data is completed, write PVS vector data into DRAM
    //>>get vector load address: VMC_VLD_PTR value
    csc::UINT32 currentLoadVectorIndex;
    bool isValid;

    isValid = m_regSimMgr.actionRegisterSingle( 
        true,
        0, 
        ChipType_MC, 
        ChipId_IC0, 
        A_VMC_VLD_PTR,
        currentLoadVectorIndex 
    );

    if( false == isValid )
    {
        return;
    }
    //<<get vector load address: VMC_VLD_PTR value


    RegSimDRAM* pDRAM = 0;
    RegSimDRAMs::getInstance().getDRAM( 0, pDRAM );

    csc::UINT32* pVectorData = 0;
    while( true == pPVSVector->getVector( pVectorData ) )
    {
        std::cout << " vectorIndex=" << currentLoadVectorIndex
            << " vector=" 
            << std::hex
            << " " << *(pVectorData+0)
            << " " << *(pVectorData+1)
            << " " << *(pVectorData+2)
            << " " << *(pVectorData+3)
            << " " << *(pVectorData+4)
            << " " << *(pVectorData+5)
            << " " << *(pVectorData+6)
            << std::dec
            << std::endl;

        //>>write vector data into DRAM
        pDRAM->write( 
                ChipId_IC0, 
                currentLoadVectorIndex, 
                pVectorData
            );
        //<<

        //>>increment vector load address
        ++currentLoadVectorIndex;
        //review: write the incremented value into RegSim
        //<<
    }
    //<<if vector data is completed, write PVS vector data into DRAM

    //>>reset PVS vector
    pPVSVector->reset();
    //<<

    m_regSimMgr.setBoardParams( 0, 0 );
    m_regSimMgr.setPage( Page_MemCtrl_0 );
    m_regSimMgr.dumpRawDRAM( 0, 0x1F );

    m_regSimMgr.setBoardParams( 0, 0 );
    m_regSimMgr.setPage( Page_MemCtrl_1 );
    m_regSimMgr.dumpRawDRAM( 0, 0x1F );
}

int main()
{
    UT_RegSimPVS utRegSimPVS;

    utRegSimPVS.doTest();    
    return 0;
}

