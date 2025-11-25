/*************************************************************************\
 * (c) Copyright 2018-2019, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 *                                                                         *
 * Vis72 VI Physical driver (Connect-Force-Measure properties)             *
 * 2018-11-02 tlamson                                                      *
\*************************************************************************/

#include "vi1_property.h"
#include <iomanip>

// #define GET_REGION_TIMES
using namespace VI1_PR;
namespace {

    UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();

#ifdef GET_REGION_TIMES
    class CFM_RegionTimer
    {
    private:
        LTXC::Cosmos::CpuTickTime StartTime;
        std::string Name;
        int Line;

    public:
        CFM_RegionTimer(const std::string &name, int line=-1) : Name(name), Line(line)
        {}

        ~CFM_RegionTimer()
        {
            std::stringstream ss;
            ss << " " << Name;
            if(Line > 0) ss << " Line " << Line;
            std::cout << "Elapsed time = " << std::fixed << std::setprecision(11) << LTXC::Cosmos::CpuTickTime().time(StartTime)
                      << ss.str() << std::endl;
            std::cout.unsetf(std::ios_base::floatfield);
        }
    };
#endif

};


//------------------------------------------------------------------------------
VI1_CFM::VI1_CFM (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), 
      Criteria_Connect(true),
      Criteria_Disconnect(true),
      Criteria_ForceV(true),
      Criteria_ClampV(true),
      Criteria_ForceI(true),
      Criteria_Gate(true),
      Criteria_SMVRange(true),
      Criteria_SMIRange(true),
      Criteria_StartMeasV(false), // clear redundancy flag
      Criteria_StartMeasI(false) // clear redundancy flag
{
}

//------------------------------------------------------------------------------
void VI1_CFM::InitCriteria()
{
    Criteria_Connect.AddInt   ((int)CRITERIA_ID_CONNECT_PATH, UTL_CRITERION_SCALAR,  PRconnectPath );
    Criteria_Connect.AddInt   ((int)CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PRconnectModeHs );

    Criteria_Disconnect.AddInt((int)CRITERIA_ID_CONNECT_PATH, UTL_CRITERION_SCALAR, PRconnectPath );

    Criteria_Gate.AddInt      ((int)CRITERIA_ID_GATE_STATE,                      UTL_CRITERION_SCALAR,   PRGateState);

    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_ICLAMP_MAX,          UTL_CRITERION_SCALAR,   PRforceIclampMax);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_ICLAMP_MIN,          UTL_CRITERION_SCALAR,   PRforceIclampMin);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_IRANGE,              UTL_CRITERION_SCALAR,   PRMeasIRange);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_IRANGE_CACHE,        UTL_CRITERION_SCALAR,   PRMeasIRange);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_VFORCE,              UTL_CRITERION_SCALAR,   PRforceV);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_VFORCE_CACHE,        UTL_CRITERION_SCALAR,   PRforceV);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_VRANGE,              UTL_CRITERION_SCALAR,   PRforceVrange);
    Criteria_ForceV.AddInt    ((int)CRITERIA_ID_FORCEV_FORCE_TYPE,          UTL_CRITERION_CONSTANT, PRforceType, (int)VI_FORCE_V);
    Criteria_ForceV.AddDouble ((int)CRITERIA_ID_FORCEV_ICONFIG,             UTL_CRITERION_SCALAR,   PRConfigI);

    Criteria_ClampV.AddDouble ((int)CRITERIA_ID_FORCEV_ICLAMP_MAX,          UTL_CRITERION_SCALAR,   PRforceIclampMax);
    Criteria_ClampV.AddDouble ((int)CRITERIA_ID_FORCEV_ICLAMP_MIN,          UTL_CRITERION_SCALAR,   PRforceIclampMin);
    Criteria_ClampV.AddDouble ((int)CRITERIA_ID_FORCEV_IRANGE,              UTL_CRITERION_SCALAR,   PRMeasIRange);

    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MAX, UTL_CRITERION_SCALAR, PRforceVclampMax );
    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MIN, UTL_CRITERION_SCALAR, PRforceVclampMin );
    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_IFORCE, UTL_CRITERION_SCALAR, PRforceI );
    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_IFORCE_CACHE, UTL_CRITERION_SCALAR, PRforceI );
    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_IRANGE, UTL_CRITERION_SCALAR, PRforceIrange );
    Criteria_ForceI.AddDouble( CRITERIA_ID_FORCEI_ICONFIG, UTL_CRITERION_SCALAR, PRConfigI );
    Criteria_ForceI.AddInt( CRITERIA_ID_FORCEI_FORCE_TYPE, UTL_CRITERION_CONSTANT, PRforceType, VI_FORCE_I );

    Criteria_SMVRange.AddInt   ((int)CRITERIA_ID_SMR_FORCE_TYPE,             UTL_CRITERION_SCALAR,   PRforceType);
    Criteria_SMVRange.AddInt   ((int)CRITERIA_ID_SMR_MEAS_TYPE,              UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_V);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_MEAS_RANGE,             UTL_CRITERION_SCALAR,   PRMeasVRange);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_MEAS_RANGE_CACHE,       UTL_CRITERION_SCALAR,   PRMeasVRange);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_VMAX,             UTL_CRITERION_SCALAR,   PRforceVclampMax);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_VMIN,             UTL_CRITERION_SCALAR,   PRforceVclampMin);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_IMAX,             UTL_CRITERION_SCALAR,   PRforceIclampMax);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_IMIN,             UTL_CRITERION_SCALAR,   PRforceIclampMin);
    Criteria_SMVRange.AddDouble((int)CRITERIA_ID_SMR_FORCE_I,                UTL_CRITERION_SCALAR,   PRforceI);

    Criteria_SMIRange.AddInt   ((int)CRITERIA_ID_SMR_FORCE_TYPE,             UTL_CRITERION_SCALAR,   PRforceType);
    Criteria_SMIRange.AddInt   ((int)CRITERIA_ID_SMR_MEAS_TYPE,              UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_I);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_MEAS_RANGE,             UTL_CRITERION_SCALAR,   PRMeasIRange);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_MEAS_RANGE_CACHE,       UTL_CRITERION_SCALAR,   PRMeasIRange);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_VMAX,             UTL_CRITERION_SCALAR,   PRforceVclampMax);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_VMIN,             UTL_CRITERION_SCALAR,   PRforceVclampMin);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_IMAX,             UTL_CRITERION_SCALAR,   PRforceIclampMax);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_CLAMP_IMIN,             UTL_CRITERION_SCALAR,   PRforceIclampMin);
    Criteria_SMIRange.AddDouble((int)CRITERIA_ID_SMR_FORCE_I,                UTL_CRITERION_SCALAR,   PRforceI);

    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_TRIG_START_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStart );
    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_TRIG_STEP_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStep );
    Criteria_StartMeasI.AddUnsigned( CRITERIA_ID_STARTM_SAMPLAVCOUNT, UTL_CRITERION_SCALAR, PRMeasureSamplesAverageCount );
    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_I );
    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_MEAS_MODE, UTL_CRITERION_SCALAR, PRMeasMode );
    Criteria_StartMeasI.AddInt( CRITERIA_ID_STARTM_MEAS_MODE_CACHE, UTL_CRITERION_SCALAR, PRMeasMode );
    Criteria_StartMeasI.AddUnsigned( CRITERIA_ID_STARTM_SAMPLES, UTL_CRITERION_SCALAR, PRMeasSamples );
    Criteria_StartMeasI.AddDouble( CRITERIA_ID_STARTM_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
    Criteria_StartMeasI.AddDouble( CRITERIA_ID_STARTM_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceIrange );

    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_TRIG_START_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStart );
    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_TRIG_STEP_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStep );
    Criteria_StartMeasV.AddUnsigned( CRITERIA_ID_STARTM_SAMPLAVCOUNT, UTL_CRITERION_SCALAR, PRMeasureSamplesAverageCount );
    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_V );
    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_MEAS_MODE, UTL_CRITERION_SCALAR, PRMeasMode );
    Criteria_StartMeasV.AddInt( CRITERIA_ID_STARTM_MEAS_MODE_CACHE, UTL_CRITERION_SCALAR, PRMeasMode );
    Criteria_StartMeasV.AddUnsigned( CRITERIA_ID_STARTM_SAMPLES, UTL_CRITERION_SCALAR, PRMeasSamples );
    Criteria_StartMeasV.AddDouble( CRITERIA_ID_STARTM_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasVRange );
    Criteria_StartMeasV.AddDouble( CRITERIA_ID_STARTM_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceVrange );


}

//------------------------------------------------------------------------------
void VI1_CFM::Connect(const utl_IPinML& pins)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }

    Core::SitelessHwResource mtxFrcRsrcs; // Accumulation of mtx force Rsrcs (siteless), PinSRec loop handles selected site(s).
    Core::SitelessHwResource mtxSnsRsrcs; //  and matrix SenseRsrcs
    Core::SitelessHwResource mtxDconRsrcs; // mtx Rsrcs to disconnect (force/sense)
    Core::SitelessHwResource tmpRsrc;
    Core::SitelessHwResource tmpRsrcSlave;
    typedef Core::SitelessResourceMemory<int> MatrixRelayData;
    MatrixRelayData mtxRelayData; // Organize data by unique values.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.

    // connect the Smart Mux matrix
    bool InstrToMatrixOnly = false;
    PRConnectSetup->getMatrixDataInternal(pins, InstrToMatrixOnly, false, VI_MODE_REMOTE, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);
    PRConnectSetup->connectMatrix(hwc, mtxRelayData, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs);

    // User has no control over connect mode VI_MODE_REMOTE or path VI_TO_DUT.
    // If a different connection is desired then make the connection/disconnection via VI APIs 
    // and call DCTEST.Measure with VI_NO_CONNECT
    VI_CONNECT_MODE new_connect_mode(VI_MODE_REMOTE);
    VI_CONNECT_PATH new_connect_path(VI_TO_DUT);

    UTL_SERIALIZER_SCALAR serializer(pins, Criteria_Connect, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_CONNECT_PATH,    new_connect_path);
    serializer.SetInt(CRITERIA_ID_CONNECT_MODE, new_connect_mode);
 
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    iter.CacheUpdate(false);
    for (iter.Begin(); !iter.End(); ++iter) {
        PRConnectSetup->ConnectInternal(iter, instrument);
    }
}


//------------------------------------------------------------------------------
bool VI1_CFM::SetForceVWithIClamps(const utl_IPinML& pins, 
                                      const double vForce, 
                                      const double vRange, 
                                      const double iClampMin, 
                                      const double iClampMax)

{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }    
    const bool isSeqRecording(false);
    double accumulated_time = 0.0;
    double vRangeCorrect = PRForceVSetup->getRange(vRange);
    
    // User ranges transformed to the HW ranges,
    utl_IPinMLIter pinItr(pins.Begin());
    int instance = (*pinItr).GetInstance();           
    if (PRMeasType->GetCache(instance) != VI_MEASURE_VDIFF)
        PRMeasVRange->SetCache(pins, FloatM1D(pins.GetNumPins(), fabs(vRangeCorrect)));
    double iRange = PRMeasIRange->GetCache(instance);        
    PRforceIrange->SetCache(pins, FloatM1D(pins.GetNumPins(), vForce < 0 ? -iRange : iRange));
        
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user values:
    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_ForceV, false); // false = Disallow temp pins groups
            
    serializer.SetDouble(CRITERIA_ID_FORCEV_VFORCE, vForce);
    serializer.SetDouble(CRITERIA_ID_FORCEV_IRANGE, iRange);
    serializer.SetDouble(CRITERIA_ID_FORCEV_VRANGE, vRangeCorrect);
    serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MAX, iClampMax);
    serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MIN, iClampMin);
    
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter) {
        PRForceVSetup->SetForceVWithIClampsInternal(iter, instrument, isSeqRecording, accumulated_time);
    }

    if (accumulated_time > 1e-9)
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(accumulated_time);

    return true;
}



//------------------------------------------------------------------------------
bool VI1_CFM::SetForceIWithVClamps(const utl_IPinML& pins, const double iforce, const double irange, const double vClampMin, const double vClampMax)
{ 
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }

    utl_IPinMLIter piter = pins.Begin();
    double accumulated_time = 0.0;
    int instance = (*piter).GetInstance();
    unsigned int const gangMultiplier(getGangMultiplier(*piter));    
    double correctedIRange(PRForceISetup->getRange((irange / gangMultiplier) * gangMultiplier));
    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_ForceI, false); // false = Disallow temp pins groups
    serializer.SetDouble(CRITERIA_ID_FORCEI_IFORCE, iforce);
    serializer.SetDouble(CRITERIA_ID_FORCEI_IRANGE, correctedIRange);
    serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MAX, vClampMax);
    serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MIN, vClampMin);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
 
    for (iter.Begin(); !iter.End(); ++iter) {
        PRForceISetup->SetForceIWithVClampsInternal(iter, instrument, false /*isCalledFromMclExecutive*/, accumulated_time);
    }
    if (accumulated_time > 1e-9)
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(accumulated_time);
    return true;
}

//------------------------------------------------------------------------------
bool VI1_CFM::WriteGateState(const utl_IPinML& pins, const VI_GATE_STATE gateState)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }
    double accumulated_time = 0.0;
    VIGateStateM1D value(pins.GetNumPins(), gateState);
    UTL_SERIALIZER_SCALAR serializer(pins, Criteria_Gate, false); // false = Disallow temp pins groups
    serializer.SetInt(CRITERIA_ID_GATE_STATE, gateState);
 
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter) {         
        PRGateState->WriteGateStateInternal(iter, instrument, value, accumulated_time);
    } // for( iter.Begin(); !iter.End(); ++iter )
    if (accumulated_time > 1e-9)
        UTL_DELAY_MANAGER::GetDelayManager()->QueueSystemDelay(accumulated_time);
    return true;
}

//------------------------------------------------------------------------------
bool VI1_CFM::SetMeasureVRange(const utl_IPinML& pins, const double range)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    // look at the first pin only, all pins have the same range
    utl_IPinMLIter pinItr = pins.Begin();     
    int instance = (*pinItr).GetInstance();
    unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
    double new_vrange = promoteMeasRange(UTL::VI_MEASURE_V, range);
    
    if (PRforceType->GetCache(instance) == VI_FORCE_V // FVMV
        || fabs(PRforceI->GetCache(instance) < 0 ? PRforceVclampMin->GetCache(instance) : PRforceVclampMax->GetCache(instance)) > fabs(new_vrange))
        new_vrange = fabs(PRforceVrange->GetCache(instance)); // measure V range equal force V range

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }
    

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_SMVRange, false); // false = Disallow temp pins groups
    serializer.SetDouble(CRITERIA_ID_SMR_MEAS_RANGE, new_vrange);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter) 
        PRMeasureSetup->SetMeasureVRangeInternal(iter, instrument);

    return true;
}

//------------------------------------------------------------------------------
bool VI1_CFM::SetMeasureIRange(const utl_IPinML& pins, const double range)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }
    
    // Correct MeasureRange value before processing it through serializer
    utl_IPinMLIter piter = pins.Begin();
    int instance = (*piter).GetInstance();
    unsigned int const gangMultiplier(getGangMultiplier(*piter));        
    double new_irange  = promoteMeasRange(UTL::VI_MEASURE_I, range / gangMultiplier) * gangMultiplier;
    if (PRforceType->GetCache(instance) == VI_FORCE_V) { // FVMI
        PRforceIrange->SetCache(pins, FloatM1D(pins.GetNumPins(), PRforceV->GetCache(instance) < 0 ? -new_irange : new_irange));        
    }

    UTL_SERIALIZER_SCALAR serializer (pins, Criteria_SMIRange, false); // false = Disallow temp pins groups
    serializer.SetDouble(CRITERIA_ID_SMR_MEAS_RANGE, new_irange);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    bool needToWait(false);
    for (iter.Begin(); !iter.End(); ++iter) 
        PRMeasureSetup->SetMeasureIRangeInternal(iter, instrument, needToWait);

    // if current measure range changes and delay was queued, need to wait here to settle the hardware setup
    if (needToWait) 
        DelayManager->Wait(0.0); // flush out queued delay

    return true;
}

//------------------------------------------------------------------------------
void VI1_CFM::StartAtomicMeasure(const utl_IPinML& pins, VI_MEASURE_TYPE meas_type, const unsigned numSamples)
{
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt(__PRETTY_FUNCTION__);
#endif

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }       
    // set the number of samples.
    PRMeasureSetup->setMeasureSamplesInternal(pins, numSamples);

    bool bMemCfgChanged = false; 
    utl_IPinMLIter pinItr = pins.Begin();
    const int inst((*pinItr).GetInstance());   
    if (!VI1MemCfg->setSamplesCfg(inst, numSamples, 1, CONNECT_OFF, bMemCfgChanged))
        return;
    
    if (bMemCfgChanged) {   
        const int inst((*pinItr).GetInstance());   
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        instrument->setMemoryConfiguration(sigrefID,
                                           VI1MemCfg->GetWaveMemSize(inst) >> 10,
                                           VI1MemCfg->GetMeasMemSize(inst) >> 10,
                                           VI1MemCfg->GetSampMemSize(inst) >> 10,
                                           0);
    }

    UTL_SERIALIZER_SCALAR serializer ( pins, (meas_type == VI_MEASURE_V) ? Criteria_StartMeasV : Criteria_StartMeasI, false);
    serializer.SetInt( CRITERIA_ID_STARTM_MEAS_MODE, VI_MEASURE_AVERAGE);
    serializer.SetInt( CRITERIA_ID_STARTM_SAMPLAVCOUNT, 1);
	UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
    for ( iter.Begin(); !iter.End(); ++iter ) {
        PRMeasureSetup->startAtomicMeasureInternal(iter, instrument, meas_type, false);
    }  // for( iter.Begin(); !iter.End(); ++iter )


    // manually update cache for all pins for:
    // CRITERIA_ID_STARTM_CONFIG, and CRITERIA_ID_STARTM_MODE
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    {
        PRMeasType->SetCache(pinItr->GetInstance(), meas_type);
        PRMeasMode->SetCache(pinItr->GetInstance(), VI_MEASURE_AVERAGE);
    }

}

bool VI1_CFM::IsScalarConfigI(const utl_IPinML &pins) const
{
    bool isSameConfigI = true;
    bool firstTime = true;
    double scalarConfigI;
    utl_IPinMLIter pinItr = pins.Begin();    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if (firstTime) {
            scalarConfigI = PRConfigI->GetCache(instance);
            firstTime = false;
        } else {
            if (scalarConfigI != PRConfigI->GetCache(instance)) {
                isSameConfigI = false;
                break;
            }
        }
    }
    return (isSameConfigI);
}


//------------------------------------------------------------------------------
bool VI1_CFM::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // This is the normal (typical) validation; there is no extended validation.
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;

    if (st.Task == UTL_VI_CFM_DISCONNECT_TASK)
        return true; // there is nothing to validate for this task

    //------------------------------------------------------------------
    // Validate UTL_VI_CFM_SETUP_AND_START_TASK
    //------------------------------------------------------------------
#ifdef GET_REGION_TIMES
    CFM_RegionTimer rt("VI1_CFM::Validate UTL_VI_CFM_SETUP_AND_START_TASK", __LINE__);
#endif
 
    //------------------------------------------------------------------
    // Validate the unsupported values
    //------------------------------------------------------------------

    if ( (VI_FORCE_V != st.ForceType) && (VI_FORCE_I != st.ForceType) ) {
        std::ostringstream err;
        err << "Unsupported Force Type " << st.ForceType;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err.str().c_str());
        return false;
    }

    if ( (VI_MEASURE_V != st.MeasType) && (VI_MEASURE_I != st.MeasType) ) {
        std::ostringstream err;
        err << "Unsupported Measure Type " << st.MeasType;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err.str().c_str());
        return false;
    }

    switch ( st.ConnectSequence ) {
    case VI_CONNECT_BEFORE :
    case VI_DISCONNECT_AFTER :
    case VI_CONNECT_AND_DISCONNECT :
    case VI_NO_CONNECT :
        break;
    default :
        std::ostringstream err;
        err << "Unsupported Connect Sequence " << st.ConnectSequence;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err.str().c_str());
        return false;
    }

    //------------------------------------------------------------------
    // Validate the values that have simple constraints
    //------------------------------------------------------------------

    // Figure out if the current config is scalar
    bool isScalarConfigI = IsScalarConfigI(pins);
    utl_IPinMLIter pinItr = pins.Begin();
  
    unsigned int min_uint(0), max_uint(0);
    double min_double(0), max_double(0);

    PRMeasSamples->GetConstraints(min_uint, max_uint);
    if((st.Samples < min_uint) || (max_uint < st.Samples)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Measure Samples value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), FloatS(st.Samples),
                        "Min constraint", FloatS(min_uint),
                        "Max constraint", FloatS(max_uint),
                        __FILE__, __LINE__);
        
        return false;
    }

    PRMeasDelay->GetConstraints(min_double, max_double);
    if((st.SettlingTime < min_double) || (max_double < st.SettlingTime)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Measure Delay value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_MEASURE_DELAY), FloatS(st.SettlingTime),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
        return false;
    }

    if (st.ForceType == VI_FORCE_V) {

        PRforceV->GetConstraints(min_double, max_double);
        if((st.ForceValue < min_double) || (max_double < st.ForceValue)) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(st.ForceValue),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
            return false;
        }

        PRforceVrange->GetConstraints(min_double, max_double);
        if((st.ForceRange < min_double) || (max_double < st.ForceRange)) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage range value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(st.ForceRange),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
            return false;
        }
    } else {
        PRforceVclampMax->GetConstraints(min_double, max_double);    
        if (st.ClampMax < min_double || st.ClampMax > max_double) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "VClampMax value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(st.ClampMax),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
            return false;                        
        } 
        PRforceVclampMin->GetConstraints(min_double, max_double);                
        if (st.ClampMin < min_double || st.ClampMin > max_double) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "VClampMin value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(st.ClampMin),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
            return false;                        
        }     
    }

    if(st.MeasType == VI_MEASURE_V) {
        PRMeasVRange->GetConstraints(min_double, max_double);
        if((st.MeasRange < min_double) || (max_double < st.MeasRange)) {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Measure voltage range value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_MEASURE_VRANGE), FloatS(st.MeasRange),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
            return false;
        }
    }


    //------------------------------------------------------------------
    // Validate the values that have per-pin constraints
    //------------------------------------------------------------------
    int numPins = pins.GetNumPins();
    OUTPUT_CURRENT_MODE outCurrentMode;
    if ( (st.ForceType == VI_FORCE_V && st.ForceRange > VI1_MAX_VOLTAGE_300mA) ||
         (st.ForceType == VI_FORCE_I && ((st.ForceValue >= 0 && st.ClampMax > VI1_MAX_VOLTAGE_300mA) || (st.ForceValue < 0 && st.ClampMin < VI1_MIN_VOLTAGE_300mA))))
        outCurrentMode = OUTPUT_CURRENT_MODE_100mA;
    else
        outCurrentMode = OUTPUT_CURRENT_MODE_300mA;                                       
                                           
    if (st.ForceType == VI_FORCE_V) {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {        
            const unsigned int gangMultiplier(getGangMultiplier(*pinItr));
            max_double = gangMultiplier * ((outCurrentMode == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
            if (st.ClampMax < 0.0 || st.ClampMax > max_double) {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "IClampMax value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS(st.ClampMax),
                        "Min constraint", FloatS(0.0),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
                return false;                        
            }     
            min_double = gangMultiplier * ((outCurrentMode == OUTPUT_CURRENT_MODE_300mA) ? VI1_MIN_CURRENT : VI1_MIN_CURRENT_60V);
            if (st.ClampMin < min_double || st.ClampMin > 0.0) {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "IClampMin value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS(st.ClampMin),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(0.0),
                        __FILE__, __LINE__);
                return false;                        
            }     
            if (!PRForceVSetup->ValidateForceVWithRange(pinItr, st.ForceValue, st.ForceRange, st.MeasRange, gangMultiplier, false))
                return false;
            if (!PRForceVSetup->ValidateForceVWithClamps(pinItr, st.ClampMin, st.ClampMax, st.ForceRange, gangMultiplier, false))
                return false;
            if (isScalarConfigI) break;
        }
    } else {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const unsigned int gangMultiplier(getGangMultiplier(*pinItr));
            max_double = gangMultiplier * ((outCurrentMode == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
            min_double = -max_double;
            if (st.ForceValue < min_double || st.ForceValue > max_double) {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force current value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(st.ForceValue),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
                return false;                        
            }     
            if (st.ForceRange < min_double || st.ForceRange > max_double) {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force current range value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(st.ForceRange),
                        "Min constraint", FloatS(min_double),
                        "Max constraint", FloatS(max_double),
                        __FILE__, __LINE__);
                return false;                        
            }                              
            if (!PRForceISetup->ValidateForceIWithClamps(pinItr, st.ForceValue, st.ForceRange, st.ClampMax, st.ClampMin, gangMultiplier, false))
                return false;
            if (isScalarConfigI) break;
        }          
    }
    if (st.MeasType == VI_MEASURE_I) 
        return (PRMeasIRange->Validate(pins, FloatM1D(numPins, st.MeasRange)));
     
    return true;
}

//------------------------------------------------------------------------------
void VI1_CFM::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;

    if(st.Task == UTL_VI_CFM_DISCONNECT_TASK) {  
        PRConnectSetup->DisconnectInternal(pins);  // Disconnect without hot switching
        return;
    }
    
    //------------------------------------------------------------------
    // UTL_VI_CFM_SETUP_AND_START_TASK
    //------------------------------------------------------------------


    bool doConnect((VI_CONNECT_BEFORE == st.ConnectSequence) || (VI_CONNECT_AND_DISCONNECT == st.ConnectSequence));

    //-----------------------------------------------------
    // Logic similar to VI.Gate(Pins, VI_GATE_OFF_LOZ);
    //-----------------------------------------------------
    if(doConnect)
        if(!WriteGateState(pins, VI_GATE_OFF_LOZ))
            return;

    //-----------------------------------------------------
    // Logic similar to VI.Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue);
    //-----------------------------------------------------
    if(st.ForceType == VI_FORCE_V) {
        if(!SetForceVWithIClamps(pins, st.ForceValue, st.ForceRange, st.ClampMin, st.ClampMax))
            return;
    }
    else { // VI_FORCE_I
        if(!SetForceIWithVClamps(pins, st.ForceValue, st.ForceRange, st.ClampMin, st.ClampMax))
            return;
    }

    //-----------------------------------------------------
    // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
    // - just the setup part
    //-----------------------------------------------------

    // Set the measure range.
    if (st.MeasType == VI_MEASURE_V) {
        if(!SetMeasureVRange(pins, st.MeasRange)) // FVMV and FIMV
            return;
    }
    else {
        if(!SetMeasureIRange(pins, st.MeasRange)) // FVMI, FIMI
            return;
    }

    //-----------------------------------------------------
    // Logic similar to  VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
    //-----------------------------------------------------
    if(doConnect)
        Connect(pins);

    //-----------------------------------------------------
    // Clear the measurements
    //-----------------------------------------------------
    {
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("PRMeasClear->Write(pins, value)");
#endif
        int value(0);
        PRMeasClear->Write(pins, value);
    }

    //-----------------------------------------------------
    // Make certain hot switching will not occur; 
    // e.g. in a scenario where the connect was performed prior to the CFM call
    // but its settling time has not yet expired before we start forcing (GATE_ON)
    //-----------------------------------------------------
    {
        UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();    
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("DelayManager->WaitForSystem()");
#endif
        DelayManager->WaitForSystem();
    }

    //-----------------------------------------------------
    // Logic similar to VI.Gate(Pins, VI_GATE_ON);
    //-----------------------------------------------------
    if(!WriteGateState(pins, VI_GATE_ON))
        return;

    //-----------------------------------------------------
    // Wait the user requested amount of time
    //-----------------------------------------------------
    {
#ifdef GET_REGION_TIMES
        CFM_RegionTimer rt("MicroSecDelay::wait(st.SettlingTime*1e6)");
#endif
        LTXC::Cosmos::MicroSecDelay::wait(st.SettlingTime*1e6);
    }

//    //-----------------------------------------------------
//    // Logic similar to VI.Measure*Average(Pins, M1DResults, SimulatedValueM) 
//    // - just Start measure part. 
//    //-----------------------------------------------------
    StartAtomicMeasure(pins, st.MeasType, st.Samples);
}
