//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: VISWaveformImpl.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
// Version: 1.0
//
// Date:	June 14, 2006
//
// Author: Raimund Baltin
//
// Description: VIS Waveform classes. Implementation of Sine, Ramp and
//              Arbitrary waveforms for VIS instruments.
//              These classes are propagated to rtom layer.
//
// Revision
//
//
//
//-------------------------------------------------------------------


#include "VISWaveformMgr.h"

using namespace CSC::DMD;
using namespace std;

/**
\brief Default constructor.

This constructor should be only used within subclasses that do now want to 
register with VISWaveformMgr.
******************************************************************************/
VISWaveformImpl::VISWaveformImpl(CSCVISWaveformType wt): VISWaveform(wt, ""), m_repeatCount(0), 
          m_singleStep(false), m_noUnreg(true)
{
}

VISWaveformImpl::VISWaveformImpl(CSCVISWaveformType wt, const std::string& name) :
            VISWaveform(wt, name), m_repeatCount(0), m_singleStep(false),
            m_noUnreg(true)
{
   VISWaveformMgr* mgr = VISWaveformMgr::getInstance();
   if(mgr != 0) {
      m_noUnreg = false;
      mgr->logOn(this);
   }
};


VISWaveformImpl::~VISWaveformImpl()
{
   if(!m_noUnreg) {
      VISWaveformMgr* mgr = VISWaveformMgr::getInstance();
      if(mgr != 0) {
         mgr->logOff(this);
      }
   }
}

void VISWaveformImpl::setWaveformRepeat(int count)
{
   m_repeatCount = count;
}


int VISWaveformImpl::getWaveformRepeat() const
{
   return m_repeatCount;
}

void VISWaveformImpl::setSingleStep(bool single)
{
   m_singleStep = single;
}


bool VISWaveformImpl::getSingleStep() const
{
   return m_singleStep;
}

void VISWaveformImpl::setFrequency(double frequ)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setFrequency() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setFrequency()");
   THROW_FORMAT(e);    
}


double VISWaveformImpl::getFrequency() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getFrequency() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getFrequency()");
   THROW_FORMAT(e);    
}


void VISWaveformImpl::setPhaseOffset(double phase)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setPhaseOffset() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setPhaseOffset()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getPhaseOffset() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getPhaseOffset() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getPhaseOffset()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setRange(double range)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setRange() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setRange()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getRange() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getRange() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getRange()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setAmplitude(double amp)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setAmplitude() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setAmplitude()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getAmplitude() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getAmplitude() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getAmplitude()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setMinValue(double value)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setMinValue() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setMinValue()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getMinValue() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getMinValue() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getMinValue()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setMaxValue(double value)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setMaxValue() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setMaxValue()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getMaxValue() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getMaxValue() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getMaxValue()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setSlewRate(double rate)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setSlewRate() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setSlewRate()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getSlewRate() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getSlewRate() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getSlewRate()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setSampleFrequency(double frequency)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setSampleFrequency() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setSampleFrequency()");
   THROW_FORMAT(e);
}


double VISWaveformImpl::getSampleFrequency() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getSampleFrequency() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getSampleFrequency()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setStartPos(unsigned int pos)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setStartPos() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setStartPos()");
   THROW_FORMAT(e);
}


unsigned int VISWaveformImpl::getStartPos() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setFrequency() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setFrequency()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setStopPos(unsigned int pos)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getStartPos() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getStartPos()");
   THROW_FORMAT(e);
}


unsigned int VISWaveformImpl::getStopPos() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getStopPos() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getStopPos()");
   THROW_FORMAT(e);
}


void VISWaveformImpl::setWaveformData(DspWaveform* w)
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::setWaveformData() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "setWaveformData()");
   THROW_FORMAT(e);
}


DspWaveform* VISWaveformImpl::getWaveformData() const
{
   CSCErrorServicesInstrTypeNotSupportAPIException e("VISWaveform::getWaveformData() - This API is not supported on specified waveform type.");
   e.setFormattedMessage(e.getFormat(), "getWaveformData()");
   THROW_FORMAT(e);
}



VISWaveformImpl& VISWaveformImpl::operator=(const VISWaveformImpl& wave)
{
   setName(wave.name());
   setModulationMode(wave.modulationMode());
   m_repeatCount = wave.m_repeatCount;
   m_singleStep = wave.m_singleStep;
   setType(wave.getType());
   return *this;
}


VISSineWaveImpl::VISSineWaveImpl() :
   VISWaveformImpl(WF_SINE),  m_frequency(1000.0), m_phaseOffset(0.0),
   m_range(0), m_amplitude(0.0), m_rangeSet(false)
{
}

VISSineWaveImpl::VISSineWaveImpl(const std::string& name) :
   VISWaveformImpl(WF_SINE, name),  m_frequency(1000.0), m_phaseOffset(0.0),
   m_range(0), m_amplitude(0.0), m_rangeSet(false)
{
}

void VISSineWaveImpl::setFrequency(double frequ) 
{
   m_frequency = frequ;
}


double VISSineWaveImpl::getFrequency() const
{
   return m_frequency;
}


void VISSineWaveImpl::setPhaseOffset(double phase) 
{
   m_phaseOffset = phase;
}


double VISSineWaveImpl::getPhaseOffset() const
{
   return m_phaseOffset;
}


void VISSineWaveImpl::setRange(double range) 
{
   m_range = range;
   m_rangeSet = true;
}


double VISSineWaveImpl::getRange() const
{
   return m_range;
}


void VISSineWaveImpl::setAmplitude(double amp) 
{
   m_amplitude = amp;
}


double VISSineWaveImpl::getAmplitude() const
{
   return m_amplitude;
}

VISSineWaveImpl& VISSineWaveImpl::operator=(const VISSineWaveImpl& wave)
{
   VISWaveformImpl::operator=(wave);
   m_frequency = wave.m_frequency;
   m_phaseOffset = wave.m_phaseOffset;
   m_range = wave.m_range; 
   m_amplitude = wave.m_amplitude;
   m_rangeSet = wave.m_rangeSet;
   return *this;
}


VISRampWaveImpl::VISRampWaveImpl() :
   VISWaveformImpl(WF_RAMP),  m_range(0.0), m_minValue(0.0),
   m_maxValue(0.0), m_slewRate(0.0), m_rangeSet(false)
{
}

VISRampWaveImpl::VISRampWaveImpl(const std::string& name) :
   VISWaveformImpl(WF_RAMP, name),  m_range(0.0), m_minValue(0.0),
   m_maxValue(0.0), m_slewRate(0.0), m_rangeSet(false)
{
}


void VISRampWaveImpl::setRange(double range) 
{
   m_range = range;
   m_rangeSet = true;
}


double VISRampWaveImpl::getRange() const
{
   return m_range;
}


void VISRampWaveImpl::setMinValue(double value) 
{
   m_minValue = value;
}


double VISRampWaveImpl::getMinValue() const
{
   return m_minValue;
} 


void VISRampWaveImpl::setMaxValue(double value) 
{
   m_maxValue = value;
}


double VISRampWaveImpl::getMaxValue() const
{
   return m_maxValue;
}


void VISRampWaveImpl::setSlewRate(double rate) 
{
   m_slewRate = rate;
}


double VISRampWaveImpl::getSlewRate() const
{
   return m_slewRate;
}

VISRampWaveImpl& VISRampWaveImpl::operator=(const VISRampWaveImpl& wave)
{
   VISWaveformImpl::operator=(wave);
   m_range = wave.m_range; 
   m_rangeSet = wave.m_rangeSet;
   m_minValue = wave.m_minValue;
   m_maxValue = wave.m_maxValue;
   m_slewRate = wave.m_slewRate;
   return *this;
}


VISArbitraryWaveImpl::VISArbitraryWaveImpl() :
    VISWaveformImpl(WF_ARBITRARY), m_range(0), m_frequ(10000.0), m_amplitude(0.0), m_startPos(0),
    m_stopPos(0), m_rangeSet(false), m_amplitudeSet(false)
{
}


VISArbitraryWaveImpl::VISArbitraryWaveImpl(const std::string& name) :
    VISWaveformImpl(WF_ARBITRARY, name), m_range(0), m_frequ(10000.0), m_amplitude(0.0), m_offset(0), 
    m_startPos(0), m_stopPos(0), m_rangeSet(false), m_amplitudeSet(false)
{
}

void VISArbitraryWaveImpl::setRange(double range)
{
   m_range = range;
   m_rangeSet = true;
}


double VISArbitraryWaveImpl::getRange() const
{
   return m_range;
}


void VISArbitraryWaveImpl::setSampleFrequency(double frequency)
{
   m_frequ = frequency;
}


double VISArbitraryWaveImpl::getSampleFrequency() const
{
   return m_frequ;
}


void VISArbitraryWaveImpl::setOffset(unsigned int offset)
{
  // FIXME range check required
   m_offset = offset;
}


unsigned int VISArbitraryWaveImpl::getOffset() const
{
   return m_offset;
}


void VISArbitraryWaveImpl::setStartPos(unsigned int pos)
{
   // FIXME range check required
   m_startPos = pos;
}


unsigned int VISArbitraryWaveImpl::getStartPos() const
{
   return m_startPos;
}


void VISArbitraryWaveImpl::setStopPos(unsigned int pos)
{
   // FIXME range check required
   m_stopPos = pos; 
}


unsigned int VISArbitraryWaveImpl::getStopPos() const
{
   return m_stopPos;
}


void VISArbitraryWaveImpl::setAmplitude(double amp)
{
   m_amplitude = amp;
   if(amp != 0.0) {
      m_amplitudeSet = true;
   } else {
      m_amplitudeSet = false;
   }
}


double VISArbitraryWaveImpl::getAmplitude() const
{
   return m_amplitude;
}


void VISArbitraryWaveImpl::setWaveformData(DspWaveform* w)
{
   m_waveform = w;
   if(w != 0) {
      m_startPos = 0;
      if(w->getPointCount() == 0) {
         m_stopPos = 0;
      } else {
         m_stopPos = w->getPointCount() -1;
      }
   } else {
       m_startPos = 0;
       m_stopPos = 0;
   }
}


DspWaveform* VISArbitraryWaveImpl::getWaveformData() const
{
   return m_waveform;
}


VISArbitraryWaveImpl& VISArbitraryWaveImpl::operator=(const VISArbitraryWaveImpl& wave)
{
   VISWaveformImpl::operator=(wave);
   m_range = wave.m_range; 
   m_rangeSet = wave.m_rangeSet;
   m_frequ = wave.m_frequ;
   m_amplitude = wave.m_amplitude;
   m_offset = wave.m_offset;
   m_startPos = wave.m_startPos;
   m_stopPos = wave.m_stopPos;
   m_amplitudeSet = wave.m_amplitudeSet;
   m_waveform = m_waveform;
   return *this;
}
