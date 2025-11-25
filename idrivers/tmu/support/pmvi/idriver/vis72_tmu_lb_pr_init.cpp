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

#include "vis72_tmu_lb_pr_init.h"
#include "vis72_tmu_lb_pr_misc.h"
#include "vis72_tmu_lb_pr_measure.h"
#include "vis72_tmu_lb_pr_levels.h"
#include "PHX_VIS72.h"

namespace VIS72_TMU_LB
{
    extern UTL_PROPERTY_MANAGER* ThePropertyManager;
}

using namespace LTXC::PHX_VIS72::SEG1;
using namespace VIS72_TMU_LB;

VIS72_TMU_PR_INITIALIZE::VIS72_TMU_PR_INITIALIZE ( TMU_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
        : UTL_PROPERTY_INT_PINML(propertyId, usageFlags), PrVis72TmuMeasureInvalid(nullptr), PrVis72TmuVLevelSetup(nullptr), PrVis72TmuVol(nullptr), PrVis72TmuVoh(nullptr), 
        PrVis72TmuILevelSetup(nullptr), PrVis72TmuIol(nullptr), PrVis72TmuIoh(nullptr), TheDriverInstance(nullptr)
{
}

void VIS72_TMU_PR_INITIALIZE::setProperties(VIS72_TMU_PR_INVALID_MEASURE_VALUE* prVis72TmuMeasureInvalid, VIS72_TMU_PR_VLEVELS_SETUP* prVis72TmuVLevelSetup, VIS72_TMU_PR_VOL* prVis72TmuVol,
                    VIS72_TMU_PR_VOH* prVis72TmuVoh, VIS72_TMU_PR_ILEVELS_SETUP* prVis72TmuILevelSetup, VIS72_TMU_PR_IOL* prVis72TmuIol, VIS72_TMU_PR_IOH* prVis72TmuIoh,
                    UTL_DRIVER* theDriverInstance, std::vector<UTL_PROPERTY*> internalPropertyPtrs)
{
    PrVis72TmuMeasureInvalid = prVis72TmuMeasureInvalid;
    PrVis72TmuVLevelSetup = prVis72TmuVLevelSetup;
    PrVis72TmuVol = prVis72TmuVol;
    PrVis72TmuVoh = prVis72TmuVoh;
    PrVis72TmuILevelSetup = prVis72TmuILevelSetup;
    PrVis72TmuIol = prVis72TmuIol;
    PrVis72TmuIoh = prVis72TmuIoh;
    TheDriverInstance = theDriverInstance;
    InternalPropertyPtrs = internalPropertyPtrs;
}

/**
 * Initializes cache of internal and registered properties, and writes
 * @param pins
 * @param value
 */
void VIS72_TMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
    // set invalid value to default
    FloatM1D invalidValue(pins.GetNumPins(), PrVis72TmuMeasureInvalid->GetInitValue());
    PrVis72TmuMeasureInvalid->SetCache(pins, invalidValue);

    const LTXC::Core::Resource &resources(pins.GetFilteredTesterBusResource());

    for (LTXC::Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr)
    {
        LTXC::Core::HWContext HWcontext;
        LTXC::Core::Register& HWregister = HWcontext.getRegister();
        HWregister.setResource(*segItr);
        if ((HWregister.read(HAWK::FPGA_STATUS) & HAWK::FPGA_STATUS_TMU_BSY) >> HAWK::FPGA_STATUS_TMU_BSY_OFFSET) {

            // stop the TSU counter
            HWregister.write(
                    HAWK::TSU_LB_CSR, 
                    0x0 << HAWK::TSU_LB_CSR_EN        |
                    HAWK::TSU_LB_CSR_EN_WE            );
            // set samples to 0
            HWregister.write(HAWK::TSU_LB_REQ_SMPL, 0x0);
            // stop the FSU counter
            HWregister.write(
                    HAWK::TMU_LB_FREQ_CSR, 
                    0x0 << HAWK::TMU_LB_FREQ_CSR_EN   |
                    HAWK::TMU_LB_FREQ_CSR_EN_WE       );
            // disable for capture
            HWregister.write(
                    HAWK::TMU_LB_GATE_DLY, 
                    0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET    |
                    HAWK::TMU_LB_GATE_DLY_EN_WE               );
        
            // set the read address to the start of the memory
            HWregister.write(HAWK::TSU_LB_ADDR, 0x00000000);  
        }                      
    }

    // set timeout to default
    ThePropertyManager->WriteProperty(TMU_PR_TIMEOUT, FloatS(VIS72::TMU_LB::TIMEOUT_DFLT));
    
    // all other documented TMU.Initialize values do not apply
}

void VIS72_TMU_PR_INITIALIZE::InitCache ()
{
    // initialize the caches
    for (int i = 0; i < TheDriverInstance->GetPropertiesNum(); ++i)
    {
        UTL_PROPERTY* propertyPtr = TheDriverInstance->GetProperty(i);
        if (propertyPtr)
        {
            propertyPtr->InitializeCache();
        }
    }

    for (std::vector<UTL_PROPERTY*>::iterator it = InternalPropertyPtrs.begin(); it != InternalPropertyPtrs.end(); it++)
    {
        (*it)->InitializeCache();
    }
    
    ThePropertyManager->WriteProperty(TMU_PR_TIMEOUT, FloatS(VIS72::TMU_LB::TIMEOUT_DFLT));
}

void VIS72_TMU_PR_INITIALIZE::Unload()
{
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Resource resources(hwc.getResource()); 

    for (LTXC::Core::SegmentRsrcIter segItr(resources); !segItr.atEnd(); ++segItr)
    {
        LTXC::Core::HWContext HWcontext;
        LTXC::Core::Register& HWregister = HWcontext.getRegister();
        HWregister.setResource(*segItr);

        // stop the TSU counter
        HWregister.write(
                HAWK::TSU_LB_CSR, 
                0x0 << HAWK::TSU_LB_CSR_EN        |
                HAWK::TSU_LB_CSR_EN_WE            );
        // set samples to 0
        HWregister.write(
                HAWK::TSU_LB_REQ_SMPL, 0x0);

        // stop the FSU counter
        HWregister.write(
                HAWK::TMU_LB_FREQ_CSR, 
                0x0 << HAWK::TMU_LB_FREQ_CSR_EN   |
                HAWK::TMU_LB_FREQ_CSR_EN_WE       );
        // disable for capture
        HWregister.write(
                HAWK::TMU_LB_GATE_DLY, 
                0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET    |
                HAWK::TMU_LB_GATE_DLY_EN_WE               );

        // set the read address to the start of the memory
        HWregister.write(HAWK::TSU_LB_ADDR, 0x00000000);  

        // Frequency counter control
        HWregister.write(
                HAWK::TMU_LB_FREQ_CSR,
                0x3 << HAWK::TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET   |   // NOP, no trigger at all
                0x0 << HAWK::TMU_LB_FREQ_CSR_EN_OFFSET              |   // EN = 0, gate closed
                HAWK::TMU_LB_FREQ_CSR_RESOURCE_TYPE_WE              |
                HAWK::TMU_LB_FREQ_CSR_EN_WE
                );

        // Frequency gate control
        HWregister.write(
                HAWK::TMU_LB_FREQ_GATE,
                0x0                                                     // No gate time
                );

        // Gate delay control
        HWregister.write(
                HAWK::TMU_LB_GATE_DLY,
                0x0 << HAWK::TMU_LB_GATE_DLY_EN_OFFSET              |   // No gate
                0x0 << HAWK::TMU_LB_GATE_DLY_CMP_OFFSET             |   // default to falling output
                0x0 << HAWK::TMU_LB_GATE_DLY_DLY_OFFSET             |   // No delay
                HAWK::TMU_LB_GATE_DLY_CMP_WE                        |
                HAWK::TMU_LB_GATE_DLY_CMP_WE                        |
                HAWK::TMU_LB_GATE_DLY_DLY_WE
                );

        // TSU control
        HWregister.write(
                HAWK::TSU_LB_CSR,
                0x3 << HAWK::TSU_LB_CSR_RSRC_TYPE_OFFSET            |   // NOP, no trigger at all
                0x0 << HAWK::TSU_LB_CSR_EN_OFFSET                   |   // EN = 0, gate closed
                HAWK::TSU_LB_CSR_RSRC_TYPE_WE                       |
                HAWK::TSU_LB_CSR_EN_WE
                );

        // TSU Memory access
        HWregister.write(
                HAWK::TSU_LB_ADDR,
                0x0                                                     // reset memory read/write pointer to 0
                );

        // TSU Sample size
        HWregister.write(
                HAWK::TSU_LB_REQ_SMPL,
                VIS72::TMU_LB::SAMPLES_HARDWARE_DFLT                    // default to 0 samples (disabled)
                );

        // TSU mode configuration
        HWregister.write(
                // disable all events by default
                // these will be set on Start
                HAWK::TSU_LB_MODE,
                HAWK::TSU_LB_MODE_REC_RESET 
                    << HAWK::TSU_LB_MODE_REC_OFFSET                 |   // start recording on any event
                HAWK::TSU_LB_MODE_CHR_WE                            |
                HAWK::TSU_LB_MODE_CHF_WE                            |
                HAWK::TSU_LB_MODE_CLF_WE                            |
                HAWK::TSU_LB_MODE_CLR_WE                            |
                HAWK::TSU_LB_MODE_REC_WE
                );
        
        unsigned int vol_regval = PrVis72TmuVLevelSetup->LevelToReg(PrVis72TmuVol->GetInitValue());
        unsigned int voh_regval = PrVis72TmuVLevelSetup->LevelToReg(PrVis72TmuVoh->GetInitValue());
        HWregister.write(HAWK::AD5560_CPL_DAC_X1, vol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1, voh_regval);
        
        unsigned int iol_regval = PrVis72TmuILevelSetup->LevelToReg(PrVis72TmuIol->GetInitValue(), 4); // base on the 25mA (4th) range
        unsigned int ioh_regval = PrVis72TmuILevelSetup->LevelToReg(PrVis72TmuIoh->GetInitValue(), 4); // base on the 25mA (4th) range
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_5UA, iol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_5UA, ioh_regval);
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_25UA, iol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_25UA, ioh_regval);
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_250UA, iol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_250UA, ioh_regval);
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_2_5MA, iol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_2_5MA, ioh_regval);
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_25MA, iol_regval);
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_25MA, ioh_regval);
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_EXT_R1, iol_regval); //500mA
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_EXT_R1, ioh_regval); //500mA
        HWregister.write(HAWK::AD5560_CPL_DAC_X1_EXT_R2, iol_regval); //1A
        HWregister.write(HAWK::AD5560_CPH_DAC_X1_EXT_R2, ioh_regval); //1A
    }
}
