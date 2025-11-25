

#ifndef __VIS_WAVEFORM_H__
#define __VIS_WAVEFORM_H__


#include <DspWaveform.h>
#include <string>
#include "CscDmdApi.h"

namespace CSC {
namespace DMD {

class VISWaveform
{
   public:
      // enum VISWaveformType {Undefined, Sine, Ramp, Arbitrary};
      VISWaveform(CSC::DMD::CSCVISWaveformType t, const std::string& sname = ""):m_name(sname), m_mode(CSC::DMD::MODULATION_VOLTAGE), 
                                                                    m_type(t) {};
      virtual ~VISWaveform() {};
      CSC::DMD::CSCModulationMode modulationMode() const {return m_mode;};
      std::string name() const {return m_name;};
      virtual void setWaveformRepeat(int count) = 0;
      virtual int getWaveformRepeat() const = 0;
      virtual void setSingleStep(bool single) = 0;
      virtual bool getSingleStep() const = 0;
      virtual void setFrequency(double frequ) = 0;
      virtual double getFrequency() const = 0;
      virtual void setPhaseOffset(double phase) = 0;
      virtual double getPhaseOffset() const = 0;
      virtual void setRange(double range) = 0;
      virtual double getRange() const = 0;
      virtual void setAmplitude(double amp) = 0;
      virtual double getAmplitude() const = 0;
      virtual void setMinValue(double value) = 0;
      virtual double getMinValue() const = 0;
      virtual void setMaxValue(double value) = 0;
      virtual double getMaxValue() const = 0;
      virtual void setSlewRate(double rate)  = 0;
      virtual double getSlewRate() const = 0;
      virtual void setSampleFrequency(double frequency) = 0;
      virtual double getSampleFrequency() const = 0;
      virtual void setStartPos(unsigned int pos) = 0;
      virtual unsigned int getStartPos() const = 0;
      virtual void setStopPos(unsigned int pos) = 0;
      virtual unsigned int getStopPos() const = 0;
      virtual void setWaveformData(DspWaveform* w) = 0;
      virtual DspWaveform* getWaveformData() const = 0;
      //virtual void applySettings(csc::SignalID sigGroupID)  = 0;
      void setModulationMode(CSC::DMD::CSCModulationMode mode) {m_mode = mode;};
      CSC::DMD::CSCVISWaveformType getType() const {return m_type;};
      
   protected:
      void setName(const std::string& sname) {m_name = sname;};
      void setType(CSC::DMD::CSCVISWaveformType t) {m_type = t;};
      
   private:
      std::string m_name;
      CSC::DMD::CSCModulationMode  m_mode;
      CSC::DMD::CSCVISWaveformType m_type;
};


}}

#endif

