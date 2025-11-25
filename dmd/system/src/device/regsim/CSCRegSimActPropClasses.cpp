#ifdef DEBUG
    #include "dmd_addr_impl.h"
#endif
#include "CSCRegSimActPropClasses.h"
#include "dmd_addr.h"


Propagate_VMC_PVL_STREAM::Propagate_VMC_PVL_STREAM()
    :IPropagate( A_VMC_PVL_STREAM )
{
}

bool Propagate_VMC_PVL_STREAM::propagate( csc::UINT32 addr, PropagationArguments* pArgs )
{
    RegSimPVSVector* pPVSVector = 0;

    RegSimDRAMs::getInstance().getBoardPVSVector( 
        pArgs->m_boardID,
        pArgs->m_chipId,
        pPVSVector
    );

    //Input(m_pData) is in BigEndian format
    if( false == pPVSVector->addData( *(pArgs->m_pData) ) )
    {
        return false;
    }

    //>>check, if vector data is not completed, return
    if( false == pPVSVector->isComplete() )
    {
        return true;
    }
    //<<

    //>>if vector data is completed, write PVS vector data into DRAM
    //>>get vector load address: VMC_VLD_PTR value
    csc::UINT32 currentLoadVectorIndex;
    bool isValid;

    isValid = RegSimManager::getInstance().actionRegisterSingle( 
        true,
        pArgs->m_boardID, 
        ChipType_MC, 
        pArgs->m_chipId, 
        A_VMC_VLD_PTR,
        currentLoadVectorIndex 
    );

    if( false == isValid )
    {
        return false;
    }
    //<<get vector load address: VMC_VLD_PTR value


    RegSimDRAM* pDRAM = 0;
    RegSimDRAMs::getInstance().getDRAM( pArgs->m_boardID, pDRAM );

    csc::UINT32* pVectorData = 0;
    while( true == pPVSVector->getVector( pVectorData ) )
    {
        std::cout << "Propagate_VMC_PVL_STREAM::propagate()"
            << " vectorIndex=" << currentLoadVectorIndex
            << " vector=" 
            << std::hex
            << " " << *(pVectorData)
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
                pArgs->m_chipId, 
                currentLoadVectorIndex, 
                pVectorData
            );
        //<<

//#ifdef DEBUG
        pDRAM->dump( pArgs->m_chipId, currentLoadVectorIndex, 1, std::cout );
//#endif

        //>>increment vector load address
        ++currentLoadVectorIndex;
        //review: write the incremented value into RegSim
        //<<
    }
    //<<if vector data is completed, write PVS vector data into DRAM

    //>>reset PVS vector
    pPVSVector->reset();
    //<<
    return true;
}

