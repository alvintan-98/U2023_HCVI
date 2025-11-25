//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: VISWaveformImpl.h $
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
// Description: VIS Waveform classes. Definition of Sine, Ramp and
//              Arbitrary waveforms for VIS instruments.
//              These classes are propagated to rtom layer.
//
// Revision
//
//
//
//-------------------------------------------------------------------

#ifndef __VIS_WAVEFORM_IMPL_H__
#define __VIS_WAVEFORM_IMPL_H__


#include <CInstrumentType.h>
#include <VISWaveform.h>
#include <string>

class VISWaveformMgr;

class VISWaveformImpl : public CSC::DMD::VISWaveform
{
   public:
      virtual ~VISWaveformImpl();
      virtual void setWaveformRepeat(int count);
      virtual int getWaveformRepeat() const;
      virtual void setSingleStep(bool single);
      virtual bool getSingleStep() const;
      virtual void setFrequency(double frequ);
      virtual double getFrequency() const;
      virtual void setPhaseOffset(double phase);
      virtual double getPhaseOffset() const;
      virtual void setRange(double range);
      virtual double getRange() const;
      virtual void setAmplitude(double amp);
      virtual double getAmplitude() const;
      virtual void setMinValue(double value);
      virtual double getMinValue() const;
      virtual void setMaxValue(double value);
      virtual double getMaxValue() const;
      virtual void setSlewRate(double rate);
      virtual double getSlewRate() const;
      virtual void setSampleFrequency(double frequency);
      virtual double getSampleFrequency() const;
      virtual void setStartPos(unsigned int pos);
      virtual unsigned int getStartPos() const;
      virtual void setStopPos(unsigned int pos);
      virtual unsigned int getStopPos() const;
      virtual void setWaveformData(DspWaveform* w);
      virtual DspWaveform* getWaveformData() const;
      virtual VISWaveformImpl& operator=(const VISWaveformImpl& wave);
      
   protected:
      VISWaveformImpl(CSC::DMD::CSCVISWaveformType wt, const std::string& name);
      VISWaveformImpl(CSC::DMD::CSCVISWaveformType wt);
      
   private:
      int m_repeatCount;
      bool m_singleStep;
      bool m_noUnreg;
};


class VISSineWaveImpl : public VISWaveformImpl
{
   friend class VISWaveformMgr;
   protected:
      VISSineWaveImpl(const std::string& name);
      VISSineWaveImpl();
   public:
      void setFrequency(double frequ) ;
      double getFrequency() const;
      void setPhaseOffset(double phase) ;
      double getPhaseOffset() const;
      void setRange(double range) ;
      double getRange() const;
      void setAmplitude(double amp) ;
      double getAmplitude() const;
      virtual VISSineWaveImpl& operator=(const VISSineWaveImpl& wave);
      bool rangeSet() const {return m_rangeSet;};

   private:
      double m_frequency;
      double m_phaseOffset;
      double m_range;
      double m_amplitude;
      bool m_rangeSet;
};

class VISRampWaveImpl : public VISWaveformImpl
{
   friend class VISWaveformMgr;
   protected:
      VISRampWaveImpl(const std::string& name);
      VISRampWaveImpl();
   public:
      void setRange(double range) ;
      double getRange() const;
      void setMinValue(double value) ;
      double getMinValue() const;
      void setMaxValue(double value) ;
      double getMaxValue() const;
      void setSlewRate(double rate) ;
      double getSlewRate() const;
      virtual VISRampWaveImpl& operator=(const VISRampWaveImpl& wave);
      bool rangeSet() const {return m_rangeSet;};

   private:
      double m_range;
      double m_minValue;
      double m_maxValue;
      double m_slewRate;
      bool m_rangeSet;
};

class VISArbitraryWaveImpl : public VISWaveformImpl
{
   friend class VISWaveformMgr;
   protected:
      VISArbitraryWaveImpl(const std::string& name);
      VISArbitraryWaveImpl();
   public:
      void setRange(double range);
      double getRange() const;
      void setSampleFrequency(double frequency);
      double getSampleFrequency() const;
      void setOffset(unsigned int offset);
      unsigned int getOffset() const;
      void setStartPos(unsigned int pos);
      unsigned int getStartPos() const;
      void setStopPos(unsigned int pos);
      unsigned int getStopPos() const;
      void setAmplitude(double amp) ;
      double getAmplitude() const;
      void setWaveformData(DspWaveform* w);
      DspWaveform* getWaveformData() const;
      virtual VISArbitraryWaveImpl& operator=(const VISArbitraryWaveImpl& wave);
      bool rangeSet() const {return m_rangeSet;};
      bool amplitudeSet() const {return m_amplitudeSet;};
      
   private:
      double m_range;
      double m_frequ;
      double m_amplitude;
      unsigned int m_offset;
      unsigned int m_startPos;
      unsigned int m_stopPos;
      bool m_rangeSet;
      bool m_amplitudeSet;
      DspWaveform* m_waveform;
};

#endif
