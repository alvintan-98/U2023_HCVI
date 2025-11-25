
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_TMU_LbW_Vcomp_Acc_dv.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////


#include "vis72_TMU_LbW_Vcomp_Acc_dv.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72::SEG1;
using namespace UTL;

struct CPO_STATUS
{
    double  level;
    double  step;
    int     status;
    bool    toggled;
};

/**
 * RunTask is the "meat" of the vis72 diagnostic task.  This is where measurements are made,
 * and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus vis72_TMU_LbW_Vcomp_Acc_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    UTL::PinML mypins;

    /* Parameters which are retrieved from the XML file */
    int     XMLPARAM_tnStart;
    int     XMLPARAM_tnEnd;
    int     XMLPARAM_nrSteps;
    double  XMLPARAM_guardBand;
    int     XMLPARAM_diagType; //0=Customer Verification, 1=Factory Verification, 2=Characterization
    int     XMLPARAM_maxNrSteps;

    //necessary for variable STD_Log comment
    std::ostringstream cmd;

    DCVSelectMode( SELECT_PARALLEL );
    DCVSelectFirstPins( mypins );

    if  (
        ( false == DiagSupportAPI::GetCharParameter("TN_START",XMLPARAM_tnStart))        ||
        ( false == DiagSupportAPI::GetCharParameter("TN_END",XMLPARAM_tnEnd))            ||
        ( false == DiagSupportAPI::GetCharParameter("NR_STEPS",XMLPARAM_nrSteps))        ||
        ( false == DiagSupportAPI::GetCharParameter("GUARD_BAND",XMLPARAM_guardBand))    ||
        ( false == DiagSupportAPI::GetCharParameter("DIAG_TYPE",XMLPARAM_diagType))      ||
        ( false == DiagSupportAPI::GetCharParameter("MAX_NR_STEPS",XMLPARAM_maxNrSteps)) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Error while retrieving parameters from XML", "");
    }
    
    DLOG::DLogTestTitle("TMU Voltage Level Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
    /* check if one of the valid numbers of test steps is selected,  */
    if  (
        ( 5     !=  XMLPARAM_nrSteps ) &&
        ( 17    !=  XMLPARAM_nrSteps ) &&
        ( 65    !=  XMLPARAM_nrSteps ) &&
        ( 129   !=  XMLPARAM_nrSteps )
        )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of test steps was not valid", "");
    }
    /* check if one of the valid numbers of max steps is selected,  */
    if( 129 != XMLPARAM_maxNrSteps )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Number of maximum test steps was not valid", "");
    }
    if( ( 0.0 > XMLPARAM_guardBand ) ||  ( 2.0 < XMLPARAM_guardBand ) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "GuardBand value was out of range { 0.0 - 2.0 }", "");
    }
    if( ( 0 > XMLPARAM_diagType) ||  ( 10 < XMLPARAM_diagType ) )
    {
        dlogPassed = false;
        DLOG::DLogFailMessage( (*mypins.Begin()).GetSlotNumber()[ SITE_1 ], 0, 0, "Diagtype is out of range { 0.0 - 10.0 } ", "");
    }
    /* terminate the test immediately because one or more XML parameters were incorrect */
    if( false == dlogPassed )
    {
        return DCVAPI::DIAGSTATUS_FAIL;
    }

    int testIdStepSize = ( XMLPARAM_maxNrSteps - 1 ) / ( XMLPARAM_nrSteps - 1 );
    const double vmin = VIS72::VI::MIN_V_FV  + 0.5;
    const double vmax = VIS72::VI::MAX_V_FV2 - 0.5;

    /* calculate voltage step on the fly, depending on FVRange and number of steps */
    const double voltageStep = ( vmax - vmin ) / ( XMLPARAM_nrSteps - 1);
    
    /* Parallel Efficiency 72 */
    DCVSelectMode(SELECT_PARALLEL);

    while ( DCVSelectNextPins(mypins) )
    {
        UTL::IntM1D regread_result;
        FloatM2D vmeas(mypins.GetNumPins());
        
        VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);
        VI.Connect(mypins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(mypins, VI_GATE_ON);
        
        VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
        VI.SetMeasureVRange(mypins, VIS72::VI::MAX_V_FV2);
        VI.SetSamplesAverageCount(mypins, 128);
        TMU.SetMeasureMode( mypins, TMU_MEASURE_VOLTAGE );
        // TODO
        VI_DIAGS().RegWrite(mypins, HAWK::AD5560_DPS_REG1, HAWK::AD5560_DPS_REG1_CMP_WE | (0x3 << HAWK::AD5560_DPS_REG1_CMP_OFFSET));
                
        TMU.SetVohVol(mypins, VIS72::VI::MAX_V_FV2, VIS72::VI::MIN_V_FV);
        
        int testIdDefault = calculateDefaultTestIdOffset( DCVMETER_3458A, XMLPARAM_diagType);
        
        for(int side = 0; side < 2; ++side)
        {
            for(int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps; ++testIdStepCounter)
            {
                const double limit = 0.0001;
                const double vForce = (voltageStep * testIdStepCounter) + vmin;

                VI.ForceV(mypins, vForce, VIS72::VI::MAX_V_FV2);
                if(0 == side)
                {
                    TMU.SetVoh(mypins, vForce);
                }
                else
                {
                    TMU.SetVol(mypins, vForce);
                }

                TIME.Wait(0.010);

                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);

                std::vector<CPO_STATUS> searchstatus(mypins.GetNumPins());
                std::vector<CPO_STATUS>::iterator it_searchstatus;

                int pinindex = 0;
                for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                {
                    it_searchstatus->level      = vForce;
                    it_searchstatus->step       = 0.010;
                    it_searchstatus->toggled    = false;
                    
                    if(0 == side)
                    {
                        it_searchstatus->status = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOH) >> HAWK::TSU_LB_MODE_CPOH_OFFSET;
                    }
                    else
                    {
                        it_searchstatus->status = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOL) >> HAWK::TSU_LB_MODE_CPOL_OFFSET;
                    }
                }

                bool stop_loop = false;
                for(int loops = 0; (25 > loops) && !stop_loop && !using_sim; ++loops)
                {
                    stop_loop = true;
                    it_searchstatus = searchstatus.begin();
                    for(PinMLIter piniter = mypins.Begin(); !piniter.End(); ++piniter, ++it_searchstatus)
                    {
                        if(it_searchstatus->step > limit)
                        {
                            stop_loop = false;
                        }
                        else
                        {
                            continue;
                        }

                        if(searchstatus.end() == it_searchstatus)
                        {
                            COSMOS_THROW(Cosmos::RuntimeError, "VIS72 TMU CPO", "vector error?! reached the end unexpectedly of the vector while looping");
                        }

                        if((0 != loops) && (it_searchstatus->toggled))
                        {
                            it_searchstatus->step /= 2.0;
                            //it_searchstatus->step *= 0.75;
                        }

                        if(0 == side)
                        {
                            if(1 == it_searchstatus->status)
                            {
                                it_searchstatus->level += it_searchstatus->step;
                            }
                            else
                            {
                                it_searchstatus->level -= it_searchstatus->step;
                            }
                        }
                        else
                        {
                            if(0 == it_searchstatus->status)
                            {
                                it_searchstatus->level += it_searchstatus->step;
                            }
                            else
                            {
                                it_searchstatus->level -= it_searchstatus->step;
                            }                            
                        }

                        VI.ForceV(*piniter, it_searchstatus->level, VIS72::VI::MAX_V_FV2);
                    }

                    TIME.Wait(0.01);
                    VI.Wait(mypins);
                    regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);

                    pinindex = 0;
                    for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                    {
                        int last = it_searchstatus->status;
                        if(0 == side)
                        {
                            it_searchstatus->status = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOH) >> HAWK::TSU_LB_MODE_CPOH_OFFSET;
                        }
                        else
                        {
                            it_searchstatus->status = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOL) >> HAWK::TSU_LB_MODE_CPOL_OFFSET;
                        }
                        it_searchstatus->toggled |= (last != it_searchstatus->status);
                    }
                }

                VI.ClearMeasurements(mypins);
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

                VI.ReadMeasureSamples(mypins, vmeas, vForce);

                pinindex = 0;
                it_searchstatus = searchstatus.begin();
                int testId = calculateTestIdDps( testIdDefault, testIdStepSize, testIdStepCounter );
                utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                utl_IPinMLIter pinIter = ipins.Begin();
                for (RWFloatS2DIter i2 = vmeas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex, ++it_searchstatus)
                {
                    const int slotnr = (*pinIter).GetBoardSlot();
                    const int channr = (*pinIter).GetBoardChannel();

                    double norm = vForce + (it_searchstatus->level - (*i2)[0]);

                    if(0 == side)
                    {
                        DLOG::DLog(
                                testId, 
                                slotnr, 
                                channr, 
                                norm, 
                                vForce,
                                vForce - 0.05 ,
                                vForce + 0.05,
                                DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, "CPOV Voh");
                    }
                    else
                    {
                        DLOG::DLog(
                                testId + 1000, 
                                slotnr, 
                                channr, 
                                norm,
                                vForce,
                                vForce - 0.05 ,
                                vForce + 0.05,
                                DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, "CPOV Vol");
                    }
                }
                VI.ClearMeasurements(mypins);
            }
        }
        
        VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);        
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
    }
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
