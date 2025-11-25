/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

#include "PHX_VIS72.h"
#include "vis72_tmu_lb_hwreader.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"

namespace VIS72_TMU_LB
{

using namespace LTXC::PHX_VIS72::SEG1;

// return true is on simulator
bool HardwareReader::IsSim()
{
    return UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
}

void HardwareReader::RegWrite(const utl_IPinML& pins, const UTL::IntS& address, const UTL::IntS& data)
{
    LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
    RegWrite(res, address, data);
}

void HardwareReader::RegWrite(const LTXC::Core::Resource& resources, const UTL::IntS& address, const UTL::IntS& data)
{
    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Need to do one segment at a time in case MT is disabled:
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        reg.write(address, data.GetScalarValue());
    }
}

void HardwareReader::ReadDMA(const utl_IPinML& pins, unsigned int address, std::map<int,unsigned int>& resultmap)
{
    // Need to do one segment at a time in case MT is disabled:
    LTXC::Core::Resource res(pins.GetFilteredTesterBusResource());
    ReadDMA(res, address, resultmap);
}

void HardwareReader::ReadDMA(const LTXC::Core::Resource& resources, unsigned int address, std::map<int,unsigned int>& resultmap)
{
    // just to be sure...
    resultmap.clear();

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

    // DMA access buffer for the HW transaction, sized for the max number of resources.
    // The buffer can auto-resize if necessary.
    LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), resources.getNumResourceItems());
    
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        // Fix 167854
        // The first time through is redundant (since it is already clear) but harmless,
        // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
        // just that segment.
        dmabuff.clear();

        // Go through the individual resources and post a read in the DMA buffer:
        for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            // Select the RegisterBus object for the resource item
            dmabuff.setResource(*rsrciter);

            // Use absolute resource IDs for the map to not mix the segments.
            dmabuff.postRead (address, resultmap[rsrciter.getIterId()]);
        }

        // Process the buffer and wait for the DMA to finish.
        // Clear the buffer for the next segment after that.
        try 
        { 
            dmabuff.doDma();   
        } 
        catch (std::exception &e) 
        { 
            std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA processing dmabuff:" << std::endl; 
            std::cout << e.what() << std::endl; 
        } 
    }
}

void HardwareReader::ReadDMA_Hydrant(const utl_IPinML& pins, const unsigned int address, const unsigned int elements, std::map<int,LTXC::Cosmos::ArrayOfInt>& resultmap)
{
    // Need to do one segment at a time in case MT is disabled:
    LTXC::Core::Resource res = pins.GetFilteredTesterBusResource();
    ReadDMA_Hydrant(res, address, elements, resultmap);
}

void HardwareReader::ReadDMA_Hydrant(const LTXC::Core::Resource& resources, const unsigned int address, const unsigned int elements, std::map<int,LTXC::Cosmos::ArrayOfInt>& resultmap)
{
    // just to be sure...
    resultmap.clear();

    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

    // DMA access buffer for the HW transaction, sized for the max number of resources.
    // The buffer can auto-resize if necessary.
    LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), resources.getNumResourceItems() * elements);

    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        // Fix 167854
        // The first time through is redundant (since it is already clear) but harmless,
        // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
        // just that segment.
        dmabuff.clear();

        // set mem pointer to 0
        (*segiter).getRegisterBus().write(HAWK::TSU_LB_ADDR, 0x0);
        
        // Go through the individual resources and post a read in the DMA buffer:
        for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            // Select the RegisterBus object for the resource item:
            dmabuff.setResource(*rsrciter);
            // Use absolute resource IDs to not mix the segments:
            LTXC::Cosmos::ArrayOfInt& arr = resultmap[rsrciter.getIterId()];
            // Allocate space for the samples per resource:
            arr.alloc (elements);
            // Assuming each channel has its own FunctionADCMem hydrant
            // Register:
            dmabuff.postDmaRead (address, arr);
        }

        // Process the buffer and wait for the DMA to finish.
        // Clear the buffer for the next segment after that.
        try 
        {
            // only execute the dam if we actually have elements to read
            if(0 < elements)
            {
                dmabuff.doDma();   
            }
        } 
        catch (std::exception &e) 
        { 
            std::cout << "Err caught in HardwareReader::ReadDMA_Hydrant processing dmabuff:" << std::endl; 
            std::cout << e.what() << std::endl; 
        } 
    }    
}


void HardwareReader::ReadCmpStatus(const utl_IPinML& pins, TMUCMPStateM1D& status)
{
    // Space where to DMA the raw results from the HW:
    std::map <int, unsigned int> resultmap;

    ReadDMA(pins,HAWK::TSU_LB_MODE,resultmap);

    // convert raw data into known format:
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter viter (status, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {        
        unsigned int rawresult = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        
        if(IsSim())
        {
            rawresult = (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL);
        }
        
        switch (rawresult & (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL))
        {
        case HAWK::TSU_LB_MODE_CPOL:
            // CPOL=1 and CPOH=0
            // In this case the input level is above the set CPOH and CPOL levels
            *viter =  UTL::TMU_CMP_STATE_HIGH;
            break;
        case HAWK::TSU_LB_MODE_CPOH:
            // CPOL=0 and CPOH=1
            // In this case the input level is below the set CPOH and CPOL levels
            *viter =  UTL::TMU_CMP_STATE_LOW;   
            break;
        default: /*FALL THROUGH*/
        case (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL):
            // CPOL=1 and CPOH=1
            // In this case the input level is between the set CPOH and CPOL levels
            // where CPOH set level > CPOL set level
            *viter =  UTL::TMU_CMP_STATE_FLOAT; 
            break;
        }
    }
}



void HardwareReader::ReadCmpStatus(const utl_IPinML& pins, UTL::TMU_CMP_STATE requiredState, TMResultM1D& result)
{
    // Space where to DMA the raw results from the HW:
    std::map <int, unsigned int> resultmap;
    UTL::TMU_CMP_STATE currentState;

    ReadDMA(pins,HAWK::TSU_LB_MODE,resultmap);

    // convert raw data into known format:
    utl_IPinMLIter piter;
    utl_IRWEnumM1DIter resultIter (result, piter);
    for (piter = pins.Begin(); !piter.End(); ++piter)
    {
        unsigned int rawresult = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        
        if(IsSim())
        {
            switch(requiredState)
            {
                case UTL::TMU_CMP_STATE_HIGH:
                    rawresult = HAWK::TSU_LB_MODE_CPOL;
                    break;
                case UTL::TMU_CMP_STATE_LOW:
                    rawresult = HAWK::TSU_LB_MODE_CPOH;
                    break;
                case UTL::TMU_CMP_STATE_FLOAT:
                default:
                    rawresult = (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL);
                    break;
            }            
        }
         
        switch (rawresult & (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL))
        {
        case HAWK::TSU_LB_MODE_CPOL:
            // CPOL=1 and CPOH=0
            // In this case the input level is above the set CPOH and CPOL levels
            currentState =  UTL::TMU_CMP_STATE_HIGH;
            break;
        case HAWK::TSU_LB_MODE_CPOH:
            // CPOL=0 and CPOH=1
            // In this case the input level is below the set CPOH and CPOL levels
            currentState =  UTL::TMU_CMP_STATE_LOW;   
            break;
        case (HAWK::TSU_LB_MODE_CPOH | HAWK::TSU_LB_MODE_CPOL):
            // CPOL=1 and CPOH=1
            // In this case the input level is between the set CPOH and CPOL levels
            // where CPOH set level > CPOL set level
            currentState =  UTL::TMU_CMP_STATE_FLOAT; 
            break;
        default: /*FALL THROUGH*/
        case 0: 
            // CPOL=0 and CPOH=0
            // In this case the input level is between the set CPOH and CPOL levels
            // where CPOL set level > CPOH set level
            // This is a not standard option since logically CPOH should be greater then CPOL
            // However, this is not an invalid configuration
            currentState =  UTL::TMU_CMP_STATE_FLOAT; 
            break;
        }
        
        *resultIter = (requiredState == currentState) ? TM_PASS : TM_FAIL;
    }
}

void HardwareReader::WaitAndClear(const LTXC::Core::Resource& resources, VIS72_TMU_PR_TIMEOUT_BOOL* PrVis72TmuTimeOutBool)
{
    // check for busy
    PrVis72TmuTimeOutBool->Read(resources);
    
    // stop the TSU counter
    HardwareReader::RegWrite(resources, 
            HAWK::TSU_LB_CSR, 
            0x0 << HAWK::TSU_LB_CSR_EN        |
            HAWK::TSU_LB_CSR_EN_WE            );
    // set samples to 0
    HardwareReader::RegWrite(resources, 
            HAWK::TSU_LB_REQ_SMPL, 0x0);
    
    // stop the FSU counter
    HardwareReader::RegWrite(resources, 
            HAWK::TMU_LB_FREQ_CSR, 
            0x0 << HAWK::TMU_LB_FREQ_CSR_EN   |
            HAWK::TMU_LB_FREQ_CSR_EN_WE       );
    // disable for capture
    HardwareReader::RegWrite(resources,
            HAWK::TMU_LB_GATE_DLY, 
            0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET    |
            HAWK::TMU_LB_GATE_DLY_EN_WE               );

    // set the read address to the start of the memory
    HardwareReader::RegWrite(resources, HAWK::TSU_LB_ADDR, 0x00000000);    
}
}
