/*************************************************************************\
* (c) Copyright 2012-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Waveform properties)                          *
* 2013-11-28 ADo                                                          *
\*************************************************************************/
#include "vis72_vi_wave.h"
#include "vis72_vi_config.h"
#include "vis72_vi_force.h"
#include "vis72_vi_measure.h"
#include "vis72_vi_connect.h"
#include "vis72_vi_support.h" // for support functions
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <math.h>

using namespace VIS72_VI;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace VIS72::VI;

extern UTL_PROPERTY_MANAGER*    propMgr;
///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Waveform Structured properties
VIS72_VI_WAVEFORM_LOAD::VIS72_VI_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags),
        m_CriteriaAddress(),
        m_CriteriaData(false),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceMode  (nullptr),
        PrNumSlaves  (nullptr),
        PrForceType  (nullptr),
        PrMeasureType(nullptr),
        PrVForceRange(nullptr),
        PrIForceRange(nullptr)
{
}

void VIS72_VI_WAVEFORM_LOAD::setPropertiesAndCriteria(UTL_PROPERTY*           prForceMode, 
                                                      VIS72_VI_PR_NUM_SLAVES* prNumSlaves, 
                                                      VIS72_VI_FORCE_TYPE*    prForceType, 
                                                      VIS72_VI_MEASURE_TYPE*  prMeasureType,
                                                      VIS72_VI_VFORCE_RANGE*  prVForceRange,
                                                      VIS72_VI_IFORCE_RANGE*  prIForceRange)
{
    PrForceMode   = prForceMode;
    PrNumSlaves   = prNumSlaves;
    PrForceType   = prForceType;
    PrMeasureType = prMeasureType;
    PrVForceRange = prVForceRange;
    PrIForceRange = prIForceRange;

    initCriteria();
};

void VIS72_VI_WAVEFORM_LOAD::initCriteria()
{
    assert (nullptr != PrForceMode);
    
    m_CriteriaAddress.AddInt((int)CRITERIA_ID_ADDRESS_ALLWAYS, UTL_CRITERION_CONSTANT, NULL);
    m_CriteriaData.AddInt((int)CRITERIA_ID_DATA_FORCE_MODE, UTL_CRITERION_SCALAR, PrForceMode);
}

VIS72_VI_ADMIN* VIS72_VI_WAVEFORM_LOAD::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

bool VIS72_VI_WAVEFORM_LOAD::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;

    switch(st.Task) 
    {
        case UTL_VI_WAVEFORM_LOAD_TASK: 
        {
            UTL_DSP_WAVEFORM const * waveform(st.Waveform);
            VIForceTypeS const waveformForceType(waveform->GetForceType());
            VI_FORCE_TYPE forceType(waveformForceType);
            IntM1D numSlaves;
            PrNumSlaves->GetScalar(pins, numSlaves);

            if(VI_FORCE_I == forceType)
            {
                // FI waveform not supported
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform force type VI_FORCE_I not supported.";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VIForceTypeS(waveformForceType),
                    __FILE__,
                    __LINE__);
                return false;
            }
            
            FloatM rangeMax;
            FloatM rangeMin;
            if (!checkWaveformDataAgainstRange(pins, st, rangeMax, rangeMin, numSlaves))
            {
                return false;
            }
            FloatM1D minM1D, maxM1D;

            FloatM1D const rangeM1D(pins.GetNumPins(), rangeMax);
            UnsignedM samplesM;
            getWaveformSamples(st, samplesM);
            UnsignedM1D const samplesM1D(pins.GetNumPins(), samplesM);
            if (!propMgr->ValidateProperty(VI_PR_WAVEFORM_RANGE, pins, rangeM1D) ||
                !propMgr->ValidateProperty(VI_PR_WAVEFORM_SAMPLES, pins, samplesM1D))
            {
                return false;
            }
            break;
        }
        default:
            break;
    }
    
    return true;
}

void VIS72_VI_WAVEFORM_LOAD::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;
    utl_IPinMLIter pinItr;

    switch(st.Task) 
    {
        case UTL_VI_WAVEFORM_LOAD_TASK: 
        {
            UTL_DSP_WAVEFORM * waveform(st.Waveform);
            std::string const &waveformName(waveform->GetName());
            const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
            UnsignedM samplesM;
            FloatM const rangeM(waveform->GetRange());
            VIForceTypeM1D forceTypes;
            bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
            VIMeasureTypeM1D measTypes;
            bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
            FloatM1D vForceRanges;
            bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
            FloatM1D iForceRanges;
            bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
            IntM1D numSlaves;
            bool const isSameNumSlaves(PrNumSlaves->GetScalar(pins, numSlaves));
            bool const isSameWaveformDataForAllSites(waveform->GetIsSameDataForAllSites());
            bool isDiffNumSamples(false);
            unsigned int firstNumSamples(0);

            if (isSameForceType      &&
                isSameMeasType       &&
                isSameVForceRange    &&
                isSameIForceRange    &&
                isSameNumSlaves      &&
                rangeM.GetDataConfig() == SV_SCALAR_S &&
                isSameWaveformDataForAllSites)
            {
                VI_FORCE_TYPE   forceType(forceTypes.GetScalarValue());
                VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
                double const vForceRange(vForceRanges.GetScalarValue());
                double const iForceRange(iForceRanges.GetScalarValue());
                double const actualForceRange((forceType == VI_FORCE_I) ?  iForceRange : vForceRange);
                unsigned int gangMultiplier(numSlaves.GetScalarValue()+1);
                double wfRange(rangeM.GetScalarValue());
                double waveformRangeMax(wfRange);
                double waveformRangeMin(wfRange);
                if (!VIS72_VI_SUPPORT::PromoteForceRange(forceType, wfRange, waveformRangeMax, waveformRangeMin, gangMultiplier))
                {
                    return;
                }

                SITE const site(UTL_SiteInfo::GetFirstActiveSite());
                if (site != NO_SITES) 
                {
                    FloatS1D const & dataS1D(st.Data[site]);
                    firstNumSamples = dataS1D.GetSize();
                    std::vector<double> sampleData;
                    for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) 
                    {
                        sampleData.push_back(*dataS1DItr);
                    }
                    try 
                    {
                        setLoadWaveform(
                                pins,
                                waveformName,
                                actualForceRange,
                                waveformRangeMax,
                                sampleData,
                                forceType,
                                gangMultiplier);

                        // Do not need to set site to DMD hardware here
                        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
                        {
                            SITE const site(*siteItr);
                            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) 
                            {
                                waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                            }
                        }
                    }
                    catch (LTXC::Cosmos::BaseException &err)
                    {
                        std::cout << "!!!Exception:" << err.name() << std::endl;
//                        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//                          propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
                    }
                } 
                else 
                {
                    std::stringstream s;
                    s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": No active site.";
                    UTL_ReportError(
                        UTL_ERR_INVALID_SITE,
                        s.str().c_str(),
                        *propMgr->GetCurrentPins(),
                        NO_SITES,
                        UTL_VOID,
                        __FILE__,
                        __LINE__);
                    return;
                }
            } 
            else 
            {
                // load in case channels are not scalar
                utl_IREnumM1DIter   forceTypeItr(forceTypes, pinItr);
                utl_IREnumM1DIter   measTypeItr(measTypes, pinItr);
                utl_IRFloatM1DIter  vForceRangeItr(vForceRanges, pinItr);
                utl_IRFloatM1DIter  iForceRangeItr(iForceRanges, pinItr);
                utl_IRIntM1DIter    numSlavesItr(numSlaves, pinItr);

                // loop through active sites
                int i(0);
                for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                {
                    FloatS1D const & dataS1D(st.Data[*site]);
                    double range(rangeM[*site]);
                    samplesM[*site] = dataS1D.GetSize();
                    if (!i) 
                    {
                        firstNumSamples = dataS1D.GetSize();
                    } 
                    else 
                    {
                        if (firstNumSamples != dataS1D.GetSize())
                        {
                            isDiffNumSamples = true;
                        }
                    }
                    std::vector<double> sampleData;
                    for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) 
                    {
                        sampleData.push_back(*dataS1DItr);
                    }

                    // update the waveform loaded status
                    for (pinItr = pins.Begin(*site); !pinItr.End(); ++pinItr) 
                    {
                        VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)(*forceTypeItr));
                        VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)(*measTypeItr));
                        double const vForceRange(*vForceRangeItr);
                        double const iForceRange(*iForceRangeItr);
                        double const actualForceRange((forceType == VI_FORCE_I) ?  iForceRange : vForceRange);
                        unsigned int const gangMultiplier((*numSlavesItr) + 1);

                        double waveformRangeMax(range);
                        double waveformRangeMin(range);
                        if (!VIS72_VI_SUPPORT::PromoteForceRange(forceType, range, waveformRangeMax, waveformRangeMin, gangMultiplier))
                        {
                            return;
                        }

                        try 
                        {
                            setLoadWaveform(
                                *pinItr,
                                waveformName,
                                actualForceRange,
                                waveformRangeMax,
                                sampleData,
                                forceType,
                                gangMultiplier);

                            waveform->SetStatus((*pinItr).GetPgid(), *site, UTL_WAVEFORM_STATUS_LOADED);
                        }
                        catch (LTXC::Cosmos::BaseException &err)
                        {
                            std::cout << "!!!Exception:" << err.name() << std::endl;
//                            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
//                              propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
                        }
                    }
                }
            }
            if (type == VI_WAVEFORM_ARBITRARY) 
            {
                if (isDiffNumSamples)
                {
                    waveform->SetPoints(samplesM);
                }
                else
                {
                    waveform->SetPoints(UnsignedM(firstNumSamples));
                }
            }
            break;
        }
        default:
            break;
    }
    
}

bool VIS72_VI_WAVEFORM_LOAD::checkWaveformDataAgainstRange(
    const utl_IPinML& pins,
    UTL_VI_WAVEFORM_LOAD_STRUCT const & st,
    FloatM& rangeMax,
    FloatM& rangeMin,
    IntM1D numSlaves) const
{
    UTL_DSP_WAVEFORM * waveform(st.Waveform);
    VI_FORCE_TYPE WaveformForceType = waveform->GetForceType();
    
    // calculate the waveform range from the waveform data
    VIWaveformTypeS const type((VIWaveformTypeS)waveform->GetType());
    switch (type) {
        case VI_WAVEFORM_SINE: 
        {
            UTL_DSP_SINE_WAVEFORM const * sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *>(waveform));
            FloatM const amplitudeM(sineWaveform->GetAmplitude());
            FloatM const offsetM(sineWaveform->GetOffset());
            VIForceTypeS const forceTypeS(sineWaveform->GetForceType());
            VI_FORCE_TYPE forceType(forceTypeS);
            if (amplitudeM.GetDataConfig() == SV_SCALAR_S && 
                offsetM.GetDataConfig() == SV_SCALAR_S &&
                numSlaves.GetDataConfig() == SV_SCALAR_S) 
            {
                double const amplitude(amplitudeM.GetScalarValue());
                double const offset(offsetM.GetScalarValue());
                unsigned int const &gangMultiplier(numSlaves.GetScalarValue()+1);
                rangeMax = offset + fabs(amplitude);
                rangeMin = offset - fabs(amplitude);

                if (!checkMinMax(pins, forceType, offset + fabs(amplitude), offset - fabs(amplitude), gangMultiplier))
                {
                    return false;
                }
            } 
            else 
            {
                for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
                {
                    SITE const site(*siteItr);
                    double const amplitude(amplitudeM[site]);
                    double const offset(offsetM[site]);
                    rangeMax[site] = (offset + fabs(amplitude));
                    rangeMin[site] = (offset - fabs(amplitude));
                    for (int i=0; i<numSlaves.GetSize(); i++)
                    {
                        unsigned int gangMultiplier(numSlaves[site][i] + 1);
                        if (!checkMinMax(pins, forceType, offset + fabs(amplitude), offset - fabs(amplitude), gangMultiplier))
                        {
                            return false;
                        }
                    }
                }
            }
            break;
        }
        case VI_WAVEFORM_RAMP: 
        {
            UTL_DSP_RAMP_WAVEFORM const * rampWaveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *>(waveform));
            FloatM const startLevelM(rampWaveform->GetStartLevel());
            FloatM const stopLevelM(rampWaveform->GetStopLevel());
            VIForceTypeS const forceTypeS(rampWaveform->GetForceType());
            VI_FORCE_TYPE forceType(forceTypeS);
            if (startLevelM.GetDataConfig() == SV_SCALAR_S && stopLevelM.GetDataConfig() == SV_SCALAR_S) 
            {
                double const startLevel(fabs(startLevelM.GetScalarValue()));
                double const stopLevel(fabs(stopLevelM.GetScalarValue()));
                unsigned int const &gangMultiplier(numSlaves.GetScalarValue()+1);
                rangeMax = (startLevel > stopLevel) ? startLevel : stopLevel;
                rangeMin = (startLevel > stopLevel) ? stopLevel : startLevel;
                if (!checkMinMax(pins, forceType, startLevel, stopLevel, gangMultiplier))
                {
                    return false;
                }
            } 
            else 
            {
                for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
                {
                    SITE const site(*siteItr);
                    double const startLevel(fabs(startLevelM[site]));
                    double const stopLevel(fabs(stopLevelM[site]));
                    rangeMax[site] = (startLevel > stopLevel) ? startLevel : stopLevel;
                    rangeMin[site] = (startLevel > stopLevel) ? stopLevel : startLevel;
                    for (int i=0; i<numSlaves.GetSize(); i++)
                    {
                        unsigned int gangMultiplier(numSlaves[site][i] + 1);
                        if (!checkMinMax(pins, forceType, startLevel, stopLevel, gangMultiplier))
                        {
                            return false;
                        }
                    }
                }
            }
            break;
        }
        case VI_WAVEFORM_TRIANGLE: 
        {
            UTL_DSP_TRIANGLE_WAVEFORM const * triangleWaveform(
            dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *>(waveform));
            FloatM const startLevelM(triangleWaveform->GetStartLevel());
            FloatM const peakLevelM(triangleWaveform->GetPeakLevel());
            VIForceTypeS const forceTypeS(triangleWaveform->GetForceType());
            VI_FORCE_TYPE forceType(forceTypeS);
            if (startLevelM.GetDataConfig() == SV_SCALAR_S && peakLevelM.GetDataConfig() == SV_SCALAR_S) 
            {
                double const startLevel(fabs(startLevelM.GetScalarValue()));
                double const peakLevel(fabs(peakLevelM.GetScalarValue()));
                unsigned int const &gangMultiplier(numSlaves.GetScalarValue()+1);
                rangeMax = (startLevel > peakLevel) ? startLevel : peakLevel;
                rangeMin = (startLevel > peakLevel) ? peakLevel : startLevel;
                if (!checkMinMax(pins, forceType, startLevel, peakLevel, gangMultiplier))
                {
                    return false;
                }
            } 
            else 
            {
                for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
                {
                    SITE const site(*siteItr);
                    double const startLevel(fabs(startLevelM[site]));
                    double const peakLevel(fabs(peakLevelM[site]));
                    rangeMax[site] = (startLevel > peakLevel) ? startLevel : peakLevel;
                    rangeMin[site] = (startLevel > peakLevel) ? peakLevel : startLevel;
                    for (int i=0; i<numSlaves.GetSize(); i++)
                    {
                        unsigned int gangMultiplier(numSlaves[site][i] + 1);
                        if (!checkMinMax(pins, forceType, startLevel, peakLevel, gangMultiplier))
                        {
                            return false;
                        }
                    }
                }
            }
            break;
        }
        case VI_WAVEFORM_ARBITRARY: 
        {
            VIForceTypeS const forceTypeS(waveform->GetForceType());
            VI_FORCE_TYPE forceType(forceTypeS);
            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
            {
                SITE const site(*siteItr);
                FloatS1D const & dataS1D(st.Data[site]);
                unsigned int const dataSize(dataS1D.GetSize());
                double max(0.0);
                double min(0.0);
                for (int i = 0; i < dataSize; ++i) 
                {
                    double const data(dataS1D[i]);
                    if (i == 0) 
                    {
                        max = data;
                        min = data;
                    } 
                    else 
                    {
                        if (data > max)
                        {
                            max = data;
                        }
                        if (data < min)
                        {
                            min = data;
                        }
                    }
                }
                double const absMax(fabs(max));
                double const absMin(fabs(min));
                rangeMax[site] = max;
                rangeMin[site] = min;
                for (int i=0; i<numSlaves.GetSize(); i++)
                {
                    unsigned int gangMultiplier(numSlaves[site][i] + 1);
                    if (!checkMinMax(pins, forceType, max, min, gangMultiplier))
                    {
                        return false;
                    }
                }
            }
            break;
        }
        default:
          break;
    }
    if (waveform->GetIsRangeSetByUser()) 
    {
        // if user range is provided, need to validate data against it
        FloatM userRangeM(waveform->GetRange());
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
        {
            SITE const site(*siteItr);
            if (rangeMax[site] > userRangeM[site]) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform data is out of the user provided range";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    site,
                    UTL_VOID,
                    __FILE__,
                    __LINE__);
                return false;
            }
        }
        // waveform data is validated against the user provided range
        rangeMax = userRangeM;
    } 
    else 
    {
        // if user range is not provided, use the data range
        waveform->SetRange(rangeMax);
    }
    return true;
  }

bool VIS72_VI_WAVEFORM_LOAD::checkMinMax(
    const utl_IPinML& pins,
    VI_FORCE_TYPE forceType,
    double value1,
    double value2,
    unsigned int gangMultiplier) const
{
    double waveformMax;
    double waveformMin;
    double actRangeMax;
    double actRangeMin;
    
    if (value1 > value2)
    {
        waveformMax = value1;
        waveformMin = value2;
    }
    else
    {
        waveformMax = value2;
        waveformMin = value1;
    }
    double waveformSelectionRange = (fabs(waveformMax) > fabs(waveformMin)) ? waveformMax : waveformMin; 
                   
    if(!VIS72_VI_SUPPORT::PromoteForceRange(forceType, waveformSelectionRange, actRangeMax, actRangeMin, gangMultiplier))
    {
        return false;
    }

    if (waveformMax > actRangeMax)
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Max value of wave outside the allowed range.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            FloatS(waveformMax),
            __FILE__,
            __LINE__);
        return false;
    }
    if (waveformMin < (actRangeMin - VIS72::VI::NEAR_NULL_ERROR_VALUE))
    {
        std::stringstream s;
        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Min value of wave outside the allowed range.";
        UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            s.str().c_str(),
            *propMgr->GetCurrentPins(),
            NO_SITES,
            FloatS(waveformMin),
            __FILE__,
            __LINE__);
        return false;
    }
    
    return true;
}

void VIS72_VI_WAVEFORM_LOAD::getWaveformSamples(
    UTL_VI_WAVEFORM_LOAD_STRUCT const & st,
    UnsignedM & samplesM) const
{
    UTL_DSP_WAVEFORM const * waveform(st.Waveform);
    VIWaveformTypeS const type((VIWaveformTypeS)waveform->GetType());
    if (type != VI_WAVEFORM_ARBITRARY) 
    {
        // At this point, the samples has not been set for an arbitrary waveform yet.
        // We can only validate the number of samples for non-arbitrary waveform here.
        samplesM = waveform->GetPoints();
    } 
    else 
    {
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) 
        {
            SITE const site(*siteItr);
            FloatS1D const & dataS1D(st.Data[site]);
            samplesM[site] = dataS1D.GetSize();
        }
    }
}

void VIS72_VI_WAVEFORM_LOAD::setLoadWaveform(
    const utl_IPinML& pins,
    std::string const & waveformName,
    double const actualForceRange,
    double const waveformRange,
    std::vector<double> const & sampleData,
    VI_FORCE_TYPE forceType,
    unsigned int gangMultiplier)
{
    utl_IPinMLIter pinItr;
    const unsigned int wfSize = sampleData.size();
    IntM1D startAddressM1D(pins.GetNumPins());
    utl_IRWIntM1DIter startAddress_iter  (startAddressM1D, pinItr);
    UTL_SERIALIZER serializerAddress (pins, m_CriteriaAddress);
    UTL_SERIALIZER serializerData (pins, m_CriteriaData);

    int index=0;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr, ++index )
    {   
        VIS72_VI_ADMIN_WAVE::wfmemManagement::wfMemBlock* addedBlock;
        VIS72_VI_ADMIN_WAVE::wfmemManagement* waveformMemManager = GetAdmin()->Wave()->GetWaveformMemManager(*pinItr);
        addedBlock = waveformMemManager->findBlock(waveformName);
        
        if(addedBlock != NULL)
        {
            if(wfSize != addedBlock->m_size)
            {
                // if the size changed allocate a new block
                // otherwise reuse the same block
                waveformMemManager->removeBlock(addedBlock);
                addedBlock = waveformMemManager->addBlock(wfSize, waveformName);
            }
        }
        else
        {
            addedBlock = waveformMemManager->addBlock(wfSize, waveformName);
        }
        *startAddress_iter = addedBlock->m_startAddr;
    }
    serializerAddress.SetInt(CRITERIA_ID_ADDRESS_ALLWAYS, startAddressM1D);
    UTL_SERIALIZER_PHX_ITER iter(serializerAddress);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        // Get values from the serializer iterator. The New values are the input
        // parameters and the Old values are the previous settings from the
        // property cache.
        int startAddress = iter.GetNewIntValue(CRITERIA_ID_ADDRESS_ALLWAYS);

        LTXC::Core::Register& HWregister    = iter.GetRegister();  // Get a Register with the HWContext and Resource factored in

        HWregister.write (DDR_SOURCE_POINTER, startAddress);
    }
    
    UTL_SERIALIZER_PHX_ITER iterData(serializerData);
    for (iterData.Begin(); !iterData.End(); ++iterData)
    {
        LTXC::Core::Register& HWregister = iterData.GetRegister();  // Get a Register with the HWContext and Resource factored in
        for (unsigned int i=0; i<wfSize; ++i)
        {
            unsigned int hexValue;
            if (VI_FORCE_V == forceType)
            {
                hexValue = VIS72_VI_SUPPORT::FORCEV2HEX(sampleData[i]);
            }
            else
            {
                hexValue = VIS72_VI_SUPPORT::FORCEI2HEX(sampleData[i]);
            }
            HWregister.write (SOURCE_MEMORY_DATA, hexValue);
        }
    }
}


void VIS72_VI_WAVEFORM_LOAD::setLoadWaveform(
    const  utl_PinSRec& pin,
    std::string const & waveformName,
    double const actualForceRange,
    double const waveformRange,
    std::vector<double> const & sampleData,
    VI_FORCE_TYPE forceType,
    unsigned int gangMultiplier)
{
    const unsigned int wfSize = sampleData.size();
    int startAddress;
    
    VIS72_VI_ADMIN_WAVE::wfmemManagement::wfMemBlock* addedBlock;
    VIS72_VI_ADMIN_WAVE::wfmemManagement* waveformMemManager = GetAdmin()->Wave()->GetWaveformMemManager(pin);
    addedBlock = waveformMemManager->findBlock(waveformName);

    if(addedBlock != NULL)
    {
        if(wfSize != addedBlock->m_size)
        {
            // if the size changed allocate a new block
            // otherwise reuse the same block
            waveformMemManager->removeBlock(addedBlock);
            addedBlock = waveformMemManager->addBlock(wfSize, waveformName);
        }
    }
    else
    {
        addedBlock = waveformMemManager->addBlock(wfSize, waveformName);
    }
    startAddress = addedBlock->m_startAddr;

    VIS72_VI_SUPPORT::RegWrite(pin.GetTesterBusResourceItem(), DDR_SOURCE_POINTER, startAddress);
    
    for (unsigned int i=0; i<wfSize; ++i)
    {
        unsigned int hexValue;
        if (VI_FORCE_V == forceType)
        {
            hexValue = VIS72_VI_SUPPORT::FORCEV2HEX(sampleData[i]);
        }
        else
        {
            hexValue = VIS72_VI_SUPPORT::FORCEI2HEX(sampleData[i]);
        }
        VIS72_VI_SUPPORT::RegWrite(pin.GetTesterBusResourceItem(), SOURCE_MEMORY_DATA, hexValue);
    }
}


VIS72_VI_WAVEFORM_PREPARE::VIS72_VI_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags),
        m_pAdmin(pAdmin),        //pointer to admin
        PrForceType         (nullptr),
        PrVForceRange       (nullptr),
        PrIForceRange       (nullptr),
        PrNumSlaves         (nullptr),
        PrHSConnectMode     (nullptr),
        PrWaveformSampleRate(nullptr),
        PrWaveformStartPos  (nullptr)
{
}

void VIS72_VI_WAVEFORM_PREPARE::setProperties(VIS72_VI_FORCE_TYPE*             prForceType,
                                              VIS72_VI_VFORCE_RANGE*           prVForceRange,
                                              VIS72_VI_IFORCE_RANGE*           prIForceRange,
                                              VIS72_VI_PR_NUM_SLAVES*          prNumSlaves,
                                              VIS72_VI_HS_CONNECT_MODE*        prHSConnectMode,
                                              VIS72_VI_WAVEFORM_SAMPLE_RATE*   prWaveformSampleRate,
                                              VIS72_VI_WAVEFORM_START_POS*     prWaveformStartPos)
{
    PrForceType          = prForceType;
    PrVForceRange        = prVForceRange;
    PrIForceRange        = prIForceRange;
    PrNumSlaves          = prNumSlaves;
    PrHSConnectMode      = prHSConnectMode;
    PrWaveformSampleRate = prWaveformSampleRate;
    PrWaveformStartPos   = prWaveformStartPos;
};

VIS72_VI_ADMIN* VIS72_VI_WAVEFORM_PREPARE::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

bool VIS72_VI_WAVEFORM_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
    // Iterate through selected waveforms
    utl_IPinMLIter pinItr;
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    bool isWaveformPass = true;
    UTL_WAVEFORM_MANAGER* waveformMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
    while (waveform) 
    {
        // validate only waveforms with VIS72 pins
        // get pins, filtered by hardware type VIS72
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.SetFilter(pins.GetHWTypes());
        if (!VIS72_VI_SUPPORT::isAnyFilteredPin(wpins)) 
        { 
            // no VIS72 pins for this waveform
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
            continue;
        }
        // validate waveform type
        UTL_WAVEFORM_TYPE waveType = waveform->GetType();
        if ((UTL_WAVEFORM_TYPE_ARBITRARY != waveType &&
                  UTL_WAVEFORM_TYPE_SINE != waveType &&
                  UTL_WAVEFORM_TYPE_RAMP != waveType &&
              UTL_WAVEFORM_TYPE_TRIANGLE != waveType) ||
            (UTL_WAVEFORM_TYPE_ARBITRARY == waveType && static_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform)->IsComplex())) 
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform not supported. Supported waveform types are DSP_WAVEFORM_REAL, DSP_WAVEFORM_SINEWAVE, DSP_WAVEFORM_RAMP and DSP_WAVEFORM_TRIANGLE";
            UTL_ReportError(
              UTL_ERR_INVALID_SETUP,
              s.str().c_str(),
              *propMgr->GetCurrentPins(), NO_SITES,
              "Waveform Name", StringS(waveform->GetName()),
              "Waveform Type", VIS72_VI_SUPPORT::UTL2DSPWaveformType(waveType),
              __FILE__, __LINE__);
            isWaveformPass =  false;
        }
        UnsignedM const loopCountM(waveform->GetLoopCount());
        UnsignedM1D const loopCountM1D(wpins.GetNumPins(), loopCountM);
        if (!propMgr->ValidateProperty(VI_PR_WAVEFORM_LOOP_COUNT, wpins, loopCountM1D)) 
        {
            isWaveformPass =  false;
        }
        FloatM const sampleRateM(waveform->GetSampleRate());
        FloatM1D const sampleRateM1D(wpins.GetNumPins(), sampleRateM);
        if (!propMgr->ValidateProperty(VI_PR_WAVEFORM_SAMPLE_RATE, wpins, sampleRateM1D)) 
        {
            isWaveformPass = false;
        }

        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }
    return isWaveformPass;
}

void VIS72_VI_WAVEFORM_PREPARE::Write(utl_IPinML const &pins, int const &value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    UTL_WAVEFORM_MANAGER* waveformMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
    while (waveform) 
    {
        // write only waveforms with VIS72 pins
        // get pins, filtered by hardware type VIS72
        std::string const &waveformName(waveform->GetName());
        UnsignedM const totalSamplesM(waveform->GetPoints());
        VIForceTypeS const waveformForceType(waveform->GetForceType());
        FloatM const sampleRateM(waveform->GetSampleRate());
        UnsignedM const loopCountM(waveform->GetLoopCount());
        FloatM const rangeM(waveform->GetRange());
        BoolS const isOffsetUsed(waveform->GetIsSelectionUsed());
        UnsignedM offsetM;
        UnsignedM samplesM;
        utl_IPinMLIter pinItr;
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.SetFilter(pins.GetHWTypes());
        
        // Make sure we only access the pins that are valid for this thread        
        // This only shrinks the current selection, it never grows it.
	    wpins.FilterToTesterBusRsrc(pins.GetFilteredTesterBusResource());  

        UTL_WAVEFORM_TYPE waveType = waveform->GetType();
        if (!VIS72_VI_SUPPORT::isAnyFilteredPin(wpins) || UTL_WAVEFORM_TYPE_NULL_SINE == waveType ||
            (UTL_WAVEFORM_TYPE_ARBITRARY == waveType && static_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform)->IsComplex())) 
        {
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
            continue;
        }
        // Check the waveform status to make sure it has been loaded before prepare
        // Do not need to set site to DMD hardware here
        IntM1D memStartAddressM1D(pins.GetNumPins());
        utl_IRWIntM1DIter memStartAddress_iter  (memStartAddressM1D, pinItr);
        int memStartAddress = -1;
        bool isSameMemStartAddress= true; 
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) 
        {
            if (waveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) < UTL_WAVEFORM_STATUS_LOADED) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": To prepare a waveform, it must be loaded first.";
                UTL_ReportError(
                  UTL_ERR_INVALID_CONTEXT,
                  s.str().c_str(),
                  *pinItr,
                  UTL_VOID,
                  __FILE__,
                  __LINE__);
                return;
            }
            // Maybe check in a pin loop the start adress
            VIS72_VI_ADMIN_WAVE::wfmemManagement::wfMemBlock* addedBlock;
            VIS72_VI_ADMIN_WAVE::wfmemManagement* waveformMemManager = GetAdmin()->Wave()->GetWaveformMemManager(*pinItr);
            addedBlock = waveformMemManager->findBlock(waveformName);
            
            *memStartAddress_iter = addedBlock->m_startAddr;
            
            if (-1 == memStartAddress)
            {
                memStartAddress = *memStartAddress_iter;
            }
            else
            {
                if (memStartAddress != *memStartAddress_iter)
                {
                    isSameMemStartAddress = false;
                }
            }
        }
        if (isOffsetUsed) 
        {
            offsetM = waveform->GetSelectionStartOffset();
            samplesM = waveform->GetSelectionCount();
        }

        VIForceTypeM1D forceTypes;
        bool const isSameForceType(PrForceType->GetScalar(wpins, forceTypes));
        FloatM1D vRanges;
        bool const isSameVRange(PrVForceRange->GetScalar(wpins, vRanges));
        FloatM1D iRanges;
        bool const isSameIRange(PrIForceRange->GetScalar(wpins, iRanges));
        IntM1D numSlaves;
        bool const isSameNumSlaves(PrNumSlaves->GetScalar(pins, numSlaves));

        VIConnectModeM1D connectModes;
        bool const isSameConnectMode(PrHSConnectMode->GetScalar(wpins, connectModes));

        if (isSameForceType            &&
            isSameVRange               &&
            isSameIRange               &&
            isSameNumSlaves            &&
            isSameConnectMode          &&
            isSameMemStartAddress      &&
            totalSamplesM.GetDataConfig() == SV_SCALAR_S &&
            sampleRateM.GetDataConfig()   == SV_SCALAR_S &&
            loopCountM.GetDataConfig()    == SV_SCALAR_S &&
            rangeM.GetDataConfig()        == SV_SCALAR_S &&
            (!isOffsetUsed ||
             (isOffsetUsed && offsetM.GetDataConfig() == SV_SCALAR_S && samplesM.GetDataConfig() == SV_SCALAR_S)))
        {
            VI_FORCE_TYPE         forceType(forceTypes.GetScalarValue());
            VI_CONNECT_MODE const connectMode(connectModes.GetScalarValue());
            unsigned int const    totalSamples(totalSamplesM.GetScalarValue());
            double const          sampleRate(sampleRateM.GetScalarValue());
            unsigned int const    loopCount(loopCountM.GetScalarValue());
            unsigned int gangMultiplier(numSlaves.GetScalarValue()+1);
            if (connectMode == VI_MODE_VM) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform prepare is not supported if connect mode is in measured voltage (PMVI/WAVEFORM_PREPARE)";
                UTL_ReportError(
                    UTL_ERR_INVALID_CONTEXT,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VIConnectModeS(connectMode),
                    __FILE__,
                    __LINE__);
                return;
            }
            double wfRange(rangeM.GetScalarValue());
            double waveformRangeMax(wfRange);
            double waveformRangeMin(wfRange);
            if (!VIS72_VI_SUPPORT::PromoteForceRange(forceType, wfRange, waveformRangeMax, waveformRangeMin, gangMultiplier))
            {
                return;
            }
            double const vRange(vRanges.GetScalarValue());
            double const iRange(iRanges.GetScalarValue());
            double const actualForceRange(forceType == VI_FORCE_V ? vRange : iRange);

            if (waveformForceType != forceType) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform force type is different from the force type.";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    VIForceTypeS(waveformForceType),
                    __FILE__,
                    __LINE__);
                return;
            }
            if (waveformRangeMax != actualForceRange) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform force range is different from the force range.";
                UTL_ReportError(
                    UTL_ERR_INVALID_PARAMETER,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    FloatS(waveformRangeMax),
                    __FILE__,
                    __LINE__);
                return;
            }

            unsigned int startAddress(0);
            unsigned int stopAddress(0);
            if (isOffsetUsed) 
            {
                startAddress = memStartAddress + offsetM.GetScalarValue();
                stopAddress = startAddress + samplesM.GetScalarValue() - 1;
            }
            else
            {
                startAddress = memStartAddress;
                stopAddress = memStartAddress + totalSamples -1;
            }
            if (loopCount >= WAVE_CONFIG_LOOPCOUNT) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The loopcount is too high.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UnsignedS(loopCount),
                    __FILE__,
                    __LINE__);
                return;
            }
            unsigned int maxMemorySize(VIS72::VI::MAX_WAVEFORM_SIZE);
            if (startAddress >= maxMemorySize) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Start waveform address is bigger than the available memory size.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UnsignedS(startAddress),
                    __FILE__,
                    __LINE__);
                return;
            }
            if (stopAddress >= maxMemorySize) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Stop waveform address is bigger than the available memory size.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    NO_SITES,
                    UnsignedS(stopAddress),
                    __FILE__,
                    __LINE__);
                return;
            }
            if (startAddress > stopAddress) 
            {
                std::stringstream s;
                s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Start waveform address is bigger than the Stop waveform address.";
                UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    s.str().c_str(),
                    *propMgr->GetCurrentPins(),
                    NO_SITES,
                    UnsignedS(startAddress),
                    __FILE__,
                    __LINE__);
                return;
            }

            try 
            {
                setPrepareWaveform(
                                   wpins,
                                   sampleRate,
                                   loopCount,
                                   startAddress,
                                   stopAddress);

                // update the waveform status to prepared state
                for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) 
                {
                    int const inst((*pinItr).GetInstance());
                    waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
                    GetAdmin()->Wave()->RegisterWaveform(inst, waveformName);
                }
            }
            catch (LTXC::Cosmos::BaseException &err)
            {
                std::cout << "!!!Exception:" << err.name() << std::endl;
//                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//                    propMgr->GetPropertyName(VI_PR_WAVEFORM_PREPARE), UTL_VOID)
            }

        } 
        else 
        {
            //values are not the same
            utl_IREnumM1DIter   forceTypeItr(forceTypes, pinItr);
            utl_IRFloatM1DIter  vRangeItr(vRanges, pinItr);
            utl_IRFloatM1DIter  iRangeItr(iRanges, pinItr);
            utl_IREnumM1DIter   connectModeItr(connectModes, pinItr);
            utl_IRIntM1DIter    numSlavesItr(numSlaves, pinItr);

            // loop through active sites and set DMD HW sites
            for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
            {
                unsigned int const  totalSamples(totalSamplesM[*site]);
                double const        sampleRate(sampleRateM[*site]);
                unsigned int const  loopCount(loopCountM[*site]);
                double              range(rangeM[*site]);
                unsigned int        startAddressSite(0);
                unsigned int        stopAddressSite(0);

                // iterate pins for a site
                for (pinItr = wpins.Begin(*site); !pinItr.End(); ++pinItr) 
                {
                    unsigned int       startAddress(0);
                    unsigned int       stopAddress(0);
                    int const inst((*pinItr).GetInstance());
                    VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)  (*forceTypeItr));
                    VI_CONNECT_MODE const connectMode((VI_CONNECT_MODE) *connectModeItr);
                    
                    unsigned int const gangMultiplier((*numSlavesItr) + 1);
                    if (connectMode == VI_MODE_VM) 
                    {
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform start is not supported if connect mode is in measured voltage (PMVI/WAVEFORM_PREPARE)";
                        UTL_ReportError(
                            UTL_ERR_INVALID_CONTEXT,
                            s.str().c_str(),
                            *pinItr,
                            VIConnectModeS(connectMode),
                            __FILE__,
                            __LINE__);
                        return;
                    }
                    double waveformRangeMax(range);
                    double waveformRangeMin(range);
                    if (!VIS72_VI_SUPPORT::PromoteForceRange(forceType, range, waveformRangeMax, waveformRangeMin, gangMultiplier))
                    {
                        return;
                    }
                    double const vRange(*vRangeItr);
                    double const iRange(*iRangeItr);
                    double const actualForceRange(forceType == VI_FORCE_V ? vRange : iRange);

                    if (waveformForceType != forceType) 
                    {
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform force type is different from the force type.";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            *pinItr,
                            VIForceTypeS(waveformForceType),
                            __FILE__,
                            __LINE__);
                        return;
                    }
                    if (waveformRangeMax != actualForceRange) 
                    {
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": Waveform force range is different from the force range.";
                        UTL_ReportError(
                            UTL_ERR_INVALID_PARAMETER,
                            s.str().c_str(),
                            *pinItr,
                            FloatS(waveformRangeMax),
                            __FILE__,
                            __LINE__);
                        return;
                    }
                    if (isOffsetUsed) 
                    {
                        startAddress = *memStartAddress_iter + offsetM[*site];
                        stopAddress = startAddress + samplesM[*site] - 1;
                    }
                    else
                    {
                        startAddress = *memStartAddress_iter;
                        stopAddress = startAddress + totalSamples -1;
                    }
                    if (loopCount >= WAVE_CONFIG_LOOPCOUNT) 
                    {
                        std::stringstream s;
                        s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The loopcount is too high.";
                        UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            s.str().c_str(),
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            UnsignedS(loopCount),
                            __FILE__,
                            __LINE__);
                        return;
                    }
                    
                    if (isOffsetUsed) 
                    {
                        unsigned int maxMemorySize(VIS72::VI::MAX_WAVEFORM_SIZE);
                        if (startAddress >= maxMemorySize) 
                        {
                            std::stringstream s;
                            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Start waveform address is bigger than the available memory size.";
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                s.str().c_str(),
                                *pinItr,
                                UnsignedS(startAddress),
                                __FILE__,
                                __LINE__);
                            return;
                        }
                        if (stopAddress >= maxMemorySize) 
                        {
                            std::stringstream s;
                            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Stop waveform address is bigger than the available memory size.";
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                s.str().c_str(),
                                *pinItr,
                                UnsignedS(stopAddress),
                                __FILE__,
                                __LINE__);
                            return;
                        }
                        if (startAddress > stopAddress) 
                        {
                            std::stringstream s;
                            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": The Start waveform address is bigger than the Stop waveform address.";
                            UTL_ReportError(
                                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                s.str().c_str(),
                                *pinItr,
                                UnsignedS(startAddress),
                                __FILE__,
                                __LINE__);
                            return;
                        }
                    }
                    try 
                    {
                        setPrepareWaveform(
                                           wpins,
                                           sampleRate,
                                           loopCount,
                                           startAddress,
                                           stopAddress);

                        // update the waveform status to the prepared state
                        waveform->SetStatus((*pinItr).GetPgid(), *site, UTL_WAVEFORM_STATUS_PREPARED);
                        GetAdmin()->Wave()->RegisterWaveform(inst, waveformName);
                    }
                    catch (LTXC::Cosmos::BaseException &err)
                    {
                        std::cout << "!!!Exception:" << err.name() << std::endl;
                    }
                }
            }
        }

        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }
}

void VIS72_VI_WAVEFORM_PREPARE::setPrepareWaveform(
    const utl_IPinML& pins,
    double const sampleRate,
    unsigned int loopCount,
    unsigned int startAddress,
    unsigned int stopAddress)
{
    // Since we want to write always a serializer would only add overhead
    
    // Get the resources
    LTXC::Core::Resource resources(pins.GetFilteredTesterBusResource());
    
    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Determine the wave config value
    unsigned int hexValWaveConfig = (WAVE_CONFIG_START_WAVE_WE | ((loopCount & WAVE_CONFIG_LOOPCOUNT) | WAVE_CONFIG_LOOPCOUNT_WE));
    
    // Write to segments
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        // clear the START_WAVE bit
        reg.write(WAVE_CONFIG, hexValWaveConfig);
        reg.write(WAVE_BUF_START, startAddress);
        reg.write(WAVE_BUF_END, stopAddress);
    }
    
    // update the cache
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        int instance = piter->GetInstance();
        PrWaveformSampleRate->SetCache(instance, sampleRate);
        PrWaveformStartPos->SetCache(instance, startAddress);
    }
}



VIS72_VI_WAVEFORM_START::VIS72_VI_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags ),
        m_CriteriaWaveformStart(false),
        m_pAdmin(pAdmin),        //pointer to admin
        PrSourceTrigStatusStart(nullptr),
        PrSourceTrigStatusStep (nullptr),
        PrWaveformSampleRate   (nullptr),
        PrWaveformStartPos     (nullptr)
{
}

void VIS72_VI_WAVEFORM_START::setProperties(UTL_PROPERTY* prSourceTrigStatusStart, 
                                            UTL_PROPERTY* prSourceTrigStatusStep, 
                                            UTL_PROPERTY* prWaveformSampleRate, 
                                            UTL_PROPERTY* prWaveformStartPos)
{
    PrSourceTrigStatusStart = prSourceTrigStatusStart;
    PrSourceTrigStatusStep  = prSourceTrigStatusStep;
    PrWaveformSampleRate    = prWaveformSampleRate;
    PrWaveformStartPos      = prWaveformStartPos;

    initCriteria();
};

void VIS72_VI_WAVEFORM_START::initCriteria()
{    
    assert (nullptr != PrSourceTrigStatusStart );
    assert (nullptr != PrSourceTrigStatusStep );
    assert (nullptr != PrWaveformSampleRate );
    assert (nullptr != PrWaveformStartPos );
    
    m_CriteriaWaveformStart.AddInt ((int)CRITERIA_ID_WAVEFORM_START_STATUS_START,  UTL_CRITERION_SCALAR, PrSourceTrigStatusStart);
    m_CriteriaWaveformStart.AddInt ((int)CRITERIA_ID_WAVEFORM_START_STATUS_STEP,   UTL_CRITERION_SCALAR, PrSourceTrigStatusStep);
    m_CriteriaWaveformStart.AddDouble ((int)CRITERIA_ID_WAVEFORM_START_SAMPLE_RATE,   UTL_CRITERION_SCALAR, PrWaveformSampleRate);
    m_CriteriaWaveformStart.AddUnsigned((int)CRITERIA_ID_WAVEFORM_START_START_POS, UTL_CRITERION_SCALAR, PrWaveformStartPos);
}

VIS72_VI_ADMIN* VIS72_VI_WAVEFORM_START::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

bool VIS72_VI_WAVEFORM_START::Validate(utl_IPinML const &pins, int const &value) const
{
    return true;
}
  
void VIS72_VI_WAVEFORM_START::Write (const utl_IPinML& pins, const int& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    utl_IPinMLIter pinItr;

    // Check the waveform status to make sure it has been loaded before prepare
    // Do not need to set site to DMD hardware here
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) 
    {
        int const inst((*pinItr).GetInstance());
        std::string returnWaveformName("");
        if(!GetAdmin()->Wave()->GetWaveformName(inst, returnWaveformName))
        {
            std::stringstream s;
            s << VIS72_VI_SUPPORT::GetHardwareTypeName(pins) << ": To start a waveform, it must be prepared first.";
            UTL_ReportError(
                UTL_ERR_INVALID_CONTEXT,
                s.str().c_str(),
                *pinItr,
                UTL_VOID,
                __FILE__,
                __LINE__);
            return;
        }
    }

    UTL_SERIALIZER serializer(pins, m_CriteriaWaveformStart);

    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(); !iter.End(); ++iter)
    {
        int trigStartStatus(iter.GetOldIntValue(CRITERIA_ID_WAVEFORM_START_STATUS_START));
        int trigStepStatus(iter.GetOldIntValue(CRITERIA_ID_WAVEFORM_START_STATUS_STEP));
        float sampleRate(iter.GetOldDoubleValue(CRITERIA_ID_WAVEFORM_START_SAMPLE_RATE));
        unsigned int startPos(iter.GetOldUnsignedValue(CRITERIA_ID_WAVEFORM_START_START_POS));

        LTXC::Core::Register& HWregister = iter.GetRegister();

        if (CONNECT_ON == trigStartStatus)
        {
            if((1.0 / EVENT_TIMER_MAX_VAL) > sampleRate)
            {
                sampleRate = (1.0 / EVENT_TIMER_MAX_VAL);
            }
            HWregister.write(EVENT_TIMER, static_cast<unsigned int>(static_cast<int>(round((1.0/sampleRate)/EVENT_TIMER_LSB))));
            HWregister.write(FORCE_EVENTS_CONFIG, 
                    FORCE_EVENTS_CONFIG_EVNT1_EN | FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                    FORCE_EVENTS_CONFIG_EVNT_EN  | FORCE_EVENTS_CONFIG_EVNT_EN_WE );
            // clear the START_WAVE bit, wait for trigger to set START_WAVE bit on
            HWregister.write(WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE );
            // reset the WAVE_BUF_START offset
            HWregister.write(WAVE_BUF_START, startPos);                    
        }
        else if (CONNECT_ON == trigStepStatus)
        {
            HWregister.write(FORCE_EVENTS_CONFIG, 
                    FORCE_EVENTS_CONFIG_EVNT_EN | FORCE_EVENTS_CONFIG_EVNT_EN_WE);
            HWregister.write(WAVE_BUF_START, startPos);
            HWregister.write(WAVE_CONFIG, WAVE_CONFIG_START_WAVE | WAVE_CONFIG_START_WAVE_WE );
        }
        else
        {
            if((1.0 / EVENT_TIMER_MAX_VAL) > sampleRate)
            {
                sampleRate = (1.0 / EVENT_TIMER_MAX_VAL);
            }
            HWregister.write(EVENT_TIMER, static_cast<unsigned int>(static_cast<int>(round((1.0/sampleRate)/EVENT_TIMER_LSB))));
            HWregister.write(FORCE_EVENTS_CONFIG, 
                    FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                    FORCE_EVENTS_CONFIG_INTERNAL_TIMER | FORCE_EVENTS_CONFIG_EVNT_NO_WE |
                    FORCE_EVENTS_CONFIG_EVNT_EN  | FORCE_EVENTS_CONFIG_EVNT_EN_WE );
            HWregister.write(WAVE_BUF_START, startPos);
            HWregister.write(WAVE_CONFIG, WAVE_CONFIG_START_WAVE | WAVE_CONFIG_START_WAVE_WE );
        }
    }
}

VIS72_VI_WAVEFORM_DELETE::VIS72_VI_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
: UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags) ,
        m_pAdmin(pAdmin)        //pointer to admin
{
}

VIS72_VI_ADMIN* VIS72_VI_WAVEFORM_DELETE::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_WAVEFORM_DELETE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }

    const UTL_VI_WAVEFORM_DELETE_STRUCT& st = (const UTL_VI_WAVEFORM_DELETE_STRUCT&) value;
    std::string waveformName;
    bool isSingleWaveform(false);
    
    switch(st.Task) 
    {
        case UTL_VI_WAVEFORM_DELETE_TASK:
            waveformName = st.Waveform->GetName();
            isSingleWaveform = true;
            // no break here to fall to the common code
        case UTL_VI_WAVEFORM_DELETE_ALL_TASK: 
        {
            // GCOV: This task is never given by generic driver. So no coverage.
            utl_IPinMLIter pinItr;

            try 
            {
                if (isSingleWaveform)
                {
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) 
                    {
                        // remove wave from waveform prepared map
                        int const inst((*pinItr).GetInstance());
                        GetAdmin()->Wave()->RemoveWaveform(inst, waveformName);
                        // remove wave from waveform memory manager
                        VIS72_VI_ADMIN_WAVE::wfmemManagement* waveformMemManager = GetAdmin()->Wave()->GetWaveformMemManager(*pinItr);
                        waveformMemManager->removeBlock(waveformName);
                    }
                }
                else
                {
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) 
                    {
                        // remove wave from waveform prepared map
                        int const inst((*pinItr).GetInstance());
                        GetAdmin()->Wave()->RemoveWaveform(inst);
                        // remove wave from waveform memory manager
                        VIS72_VI_ADMIN_WAVE::wfmemManagement* waveformMemManager = GetAdmin()->Wave()->GetWaveformMemManager(*pinItr);
                        VIS72_VI_ADMIN_WAVE::wfmemManagement::wfMemBlock* memBlock = waveformMemManager->m_startBlock;
                        while (NULL != memBlock)
                        {
                            bool notEmpty(memBlock->m_size > 0);
                            VIS72_VI_ADMIN_WAVE::wfmemManagement::wfMemBlock* removeMemBlock = memBlock;
                            memBlock = memBlock->m_next;
                            if (notEmpty)
                            {
                                waveformMemManager->removeBlock(removeMemBlock);
                            }
                        }
                    }
                }
            }
            catch (LTXC::Cosmos::BaseException &err)
            {
                std::cout << "!!!Exception:" << err.name() << std::endl;
//                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
//                  propMgr->GetPropertyName(VI_PR_WAVEFORM_DELETE), UTL_VOID)
            }
            break;
        }
        default:
          break;
    }
}

VIS72_VI_WAVEFORM_SETUP_READ::VIS72_VI_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_STRUCT_PINML((int)propertyId, usageFlags) 
{
}

void VIS72_VI_WAVEFORM_SETUP_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
    utl_IPinMLIter pinItr;

    switch (st.Task) 
    {
        case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: 
        {
            // get sample rate from waveform
            FloatM const sampleRateM((st.Waveform)->GetSampleRate());

            // loop pins and data
            utl_IRWFloatM1DIter sampleRateItr(st.SampleRate, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                *sampleRateItr = sampleRateM[(*pinItr).GetSite()];
            }
            break;
        }
        case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK: 
        {
            // get sample rate from waveform
            FloatM const rangeM((st.Waveform)->GetRange());

            // loop pins and data
            utl_IRWFloatM1DIter rangeItr(st.Range, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
            {
                *rangeItr = rangeM[(*pinItr).GetSite()];
            }
            break;
        }
        default:
            break;
    }
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
// Waveform Individual properties

VIS72_VI_WAVEFORM_SAMPLES::VIS72_VI_WAVEFORM_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D((int)propertyId, usageFlags, maxChannels, VIS72::VI::MIN_WAVEFORM_SIZE) 
{

}

void VIS72_VI_WAVEFORM_SAMPLES::GetConstraints(unsigned int& min, unsigned int& max) const
{
    min = VIS72::VI::MIN_WAVEFORM_SIZE;
    max = VIS72::VI::MAX_WAVEFORM_SIZE;
}

VIS72_VI_WAVEFORM_RANGE::VIS72_VI_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, VIS72::VI::MAX_V_FV),
        PrForceType(nullptr),
        PrNumSlaves(nullptr)
{
}

void VIS72_VI_WAVEFORM_RANGE::setProperties(VIS72_VI_FORCE_TYPE* prForceType, 
                   VIS72_VI_PR_NUM_SLAVES* prNumSlaves)
{
    PrForceType = prForceType;
    PrNumSlaves = prNumSlaves;
}
  
void VIS72_VI_WAVEFORM_RANGE::GetConstraints(FloatM1D& min, FloatM1D& max) const
{
    min = -0.01;
    max =  0.01;
}

void VIS72_VI_WAVEFORM_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D & _min, FloatM1D & _max) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(_min, pinItr);
    utl_IRWFloatM1DIter maxItr(_max, pinItr);

    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) 
    {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)PrForceType->GetCache(inst));
        if (forceType == VI_FORCE_V) 
        {
            *minItr = VIS72::VI::MIN_V_FV;
            *maxItr = VIS72::VI::MAX_V_FV;
        } 
        else 
        {
            unsigned int const gangMultiplier(VIS72_VI_SUPPORT::GetPclGangMultiplier(PrNumSlaves->GetCache(inst)+1));
            *minItr = VIS72::VI::MIN_I_FI * gangMultiplier;
            *maxItr = VIS72::VI::MAX_I_FI * gangMultiplier;
        }
    }
}

VIS72_VI_WAVEFORM_SAMPLE_RATE::VIS72_VI_WAVEFORM_SAMPLE_RATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
: UTL_PROPERTY_FLOAT_PM1D((int)propertyId, usageFlags, maxChannels, VIS72::VI::MIN_SAMPLE_RATE) 
{
}

void VIS72_VI_WAVEFORM_SAMPLE_RATE::GetConstraints(double & _min, double & _max) const
{
    _min = VIS72::VI::MIN_SAMPLE_RATE;
    _max = VIS72::VI::MAX_SAMPLE_RATE;
}

VIS72_VI_WAVEFORM_LOOP_COUNT::VIS72_VI_WAVEFORM_LOOP_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D((int)propertyId, usageFlags, maxChannels, VIS72::VI::MIN_WAVEFORM_LOOP_COUNT)
{
}
  
void VIS72_VI_WAVEFORM_LOOP_COUNT::GetConstraints(unsigned int& _min, unsigned int& _max) const
{
    _min = VIS72::VI::MIN_WAVEFORM_LOOP_COUNT;
    _max = VIS72::VI::MAX_WAVEFORM_LOOP_COUNT;
}

VIS72_VI_WAVEFORM_STOP::VIS72_VI_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels, VIS72_VI_ADMIN* pAdmin )
    : UTL_PROPERTY_INT_PINML((int)propertyId, usageFlags ),
        m_pAdmin(pAdmin),        //pointer to admin
        PrVForce(nullptr)
{
}

void VIS72_VI_WAVEFORM_STOP::setProperties(VIS72_VI_VFORCE* prVForce)
{
    PrVForce = prVForce;
}

VIS72_VI_ADMIN* VIS72_VI_WAVEFORM_STOP::GetAdmin()
{
    assert (NULL !=m_pAdmin);
    return m_pAdmin;
}

void VIS72_VI_WAVEFORM_STOP::Write (const utl_IPinML& pins, const int& value)
{
    if (!GetAdmin()->Gang()->CheckSlaves(pins))
    {
        return;
    }
    
    // Get the resources
    LTXC::Core::Resource resources(pins.GetFilteredTesterBusResource());
    
    // Get the hardware context:
    LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    
    // Write to segments
    for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
    {
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*segiter); // Assure HWC references our instrument. 
        
        // Stop the waveform
        reg.write(WAVE_CONFIG, WAVE_CONFIG_START_WAVE_WE );
        // Disable wave events regardless if they are external or internal triggered
        reg.write(FORCE_EVENTS_CONFIG, 
                    FORCE_EVENTS_CONFIG_EVNT1_EN_WE |
                    FORCE_EVENTS_CONFIG_EVNT_EN_WE );
    }

    // ForceV is no longer valid, mark dirty
    PrVForce->SetCacheDirty(pins);
}

VIS72_VI_WAVEFORM_START_POS::VIS72_VI_WAVEFORM_START_POS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
    : UTL_PROPERTY_UNSIGNED_PM1D ((int)propertyId , usageFlags , maxChannels, 0)
{
}
