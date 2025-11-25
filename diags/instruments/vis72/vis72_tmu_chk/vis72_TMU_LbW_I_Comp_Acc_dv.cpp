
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
/// \file     vis72_TMU_LbW_I_Comp_Acc_dv.cpp
/// \brief
///
///
/////////////////////////////////////////////////////////////////////////////////////

#include "vis72_TMU_LbW_I_Comp_Acc_dv.h"
#include "sstream"

#include <iostream>
#include <fstream>
#include "stdio.h"



using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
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
LTXC::DCVAPI::DiagStatus vis72_TMU_LbW_I_Comp_Acc_dv::RunTask()
{
    /* Variable, which is return value for RunTask, default true, false when test failed */
    bool dlogPassed(true);
    UTL::PinML mypins;
    UTL::PinML oldpins = UTL_VOID;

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
    
    DLOG::DLogTestTitle("TMU Current Level Vrf", XMLPARAM_tnStart, XMLPARAM_tnEnd );
    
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

    std::vector<VIS72_RESISTORS_IRANGES> IRanges;
    getIRangesandAveraging( IRanges );
    
    /* Parallel Efficiency 72 */
    DCVSelectMode(SELECT_PER_CALSEGMENT);

    int resistorIndex = 0;
    for( std::vector<VIS72_RESISTORS_IRANGES>::iterator it = IRanges.begin(); it != IRanges.end(); ++it, ++resistorIndex)
    {
        while ( DCVSelectNextPins(mypins) )
        {
            UTL::IntM1D regread_result;
            FloatM2D vmeas(mypins.GetNumPins());
            FloatM2D imeas(mypins.GetNumPins());

            VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);
            VI.Connect(mypins, VI_TO_DUT, VI_MODE_REMOTE );
            VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            VI.Gate(mypins, VI_GATE_ON);
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);

            TMU.SetMeasureMode( mypins, TMU_MEASURE_CURRENT );

            connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI ); 
            TIME.Wait( 0.01 );
        
        
            FloatM1D resistorValueRealM1D( mypins.GetNumPins() );
            FloatM1D resistorValueIdealM1D( mypins.GetNumPins() );
            
            GetResistorValues( 
                mypins, 
                static_cast<VIS72_RESINDEX>( resistorIndex ), 
                VIS72_RES_IDEAL, 
                resistorValueIdealM1D );
            
            GetResistorValues( 
                mypins, 
                static_cast<VIS72_RESINDEX>( resistorIndex ), 
                VIS72_RES_CAL, 
                resistorValueRealM1D );

            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins, (*it).VOLTAGE_HIGH);
            VI.SetSamplesAverageCount(mypins, 1024);
            VI.SetMeasureIRange(mypins, (*it).currentHigh);
            VI.SetClampsI(mypins, (*it).currentHigh, (*it).currentLow);

            // connect the load
            connectCalResistor( mypins, static_cast<VIS72_RESINDEX>( resistorIndex ) );

            double vmin = 0.8 * ((*it).currentLow * resistorValueIdealM1D[SITE_1][0]);
            double vmax = 0.8 * ((*it).currentHigh * resistorValueIdealM1D[SITE_1][0]);
            
            /* calculate voltage step on the fly, depending on FVRange and number of steps */
            double voltageStep = ( vmax - vmin ) / ( XMLPARAM_nrSteps - 1);
    
            TMU.SetIohIol(mypins, (*it).currentHigh, (*it).currentLow);

            int testIdDefault = calculateDefaultTestIdOffset( DCVMETER_3458A, XMLPARAM_diagType);
            
            for(int side = 0; side < 2; ++side)
            {
                for(int testIdStepCounter = 0; testIdStepCounter < XMLPARAM_nrSteps; ++testIdStepCounter)
                {
                    const double limit = 0.0001;
                    const double vForce = (voltageStep * testIdStepCounter) + vmin;

                    VI.ForceV(mypins, vForce * 1.01, (*it).VOLTAGE_HIGH);

                    FloatM1D cpoi = vForce / resistorValueIdealM1D;

                    if(0 == side)
                    {
                        TMU.SetIoh(mypins, cpoi);
                    }
                    else
                    {
                        TMU.SetIol(mypins, cpoi);
                    }

                    TIME.Wait(0.1);
                    regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);

                    std::vector<CPO_STATUS> searchstatus(mypins.GetNumPins());
                    std::vector<CPO_STATUS>::iterator it_searchstatus;

                    int pinindex = 0;
                    for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                    {
                        it_searchstatus->level      = vForce * 1.01;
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
                                it_searchstatus->step *= 0.5;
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

                            VI.ForceV(*piniter, it_searchstatus->level, (*it).VOLTAGE_HIGH);
                        }

                        TIME.Wait(0.01);
                        regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);
                        TIME.Wait(0.01);
                        
//                        VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
//                        VI.Wait(mypins);
//                        VI.ReadMeasureSamples(mypins, vmeas, vForce);
//                        VI.ClearMeasurements(mypins);
//                        VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
//                        VI.Wait(mypins);
//                        VI.ReadMeasureSamples(mypins, imeas, vForce);
//                        VI.ClearMeasurements(mypins);
//                        
//                        std::cout << vmeas << "V - " << imeas << "A" << std::endl;
                        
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

                    TIME.Wait(0.01);
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

                    VI.Wait(mypins);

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
                        
                        double norm = (vForce + (it_searchstatus->level - (*i2)[0])) / resistorValueRealM1D[SITE_1][pinindex];
                        double expected = cpoi[SITE_1][pinindex];
                        double limits = ((*it).currentHigh * 0.02) * XMLPARAM_guardBand;

                        cmd.str("");
                        
                        if(0 == side)
                        {
                            cmd << "CPOI Ioh Range " << (*it).currentHigh << "A";
                            DLOG::DLog(
                                    testId + (resistorIndex * 1000), 
                                    slotnr, 
                                    channr, 
                                    norm, 
                                    expected,
                                    expected - limits,
                                    expected + limits,
                                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, cmd.str().c_str());
                        }
                        else
                        {
                            cmd << "CPOI Iol Range " << (*it).currentHigh << "A";
                            DLOG::DLog(
                                    testId + 500 + (resistorIndex * 1000), 
                                    slotnr, 
                                    channr, 
                                    norm,
                                    expected,
                                    expected - limits,
                                    expected + limits,
                                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, cmd.str().c_str());
                        }
                    }
                    
                    VI.ClearMeasurements(mypins);
                }
            }
            
            VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);        
            TIME.Wait( 0.01 );

            VI.Gate(mypins, VI_GATE_OFF_HIZ);
            VI.Disconnect(mypins);

            oldpins = mypins;
        }
    }
    
    /* clean up the board relays, so the next loop we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );
    
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
