#ifndef INCLUDE_EXEUTIL_CMD_TimingPerSignal_H_HEADER_INCLUDED_C000D80B
#define INCLUDE_EXEUTIL_CMD_TimingPerSignal_H_HEADER_INCLUDED_C000D80B
#include "CmdResult.h"
#include <string>
#include <vector>
#include "CmdSignal.h"
#include "CscDmdApi.h"
#include "CmdWaveform.h"

class CSCCmdTimingPerSignal : public CSCCmdResult
{
  public:
   CSCCmdTimingPerSignal(): m_signal(0) { m_waveforms.clear(); }
   CSCCmdTimingPerSignal(const CSCCmdTimingPerSignal &source) { copyData(source);}
   CSCCmdTimingPerSignal& operator=(const CSCCmdTimingPerSignal& source) { 
      if (this != &source) { 
         copyData(source); 
      } 
      return *this; 
   }
   void marshal(DOMElement *root);
   void unmarshal(DOMElement *root);
   cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdTimingPerSignal;}
   virtual ~CSCCmdTimingPerSignal() {
      delete m_signal;
      for (std::vector<CSCCmdWaveform*>::iterator pos = m_waveforms.begin(); pos != m_waveforms.end(); ++pos) { 
         delete *pos; 
      } 
      m_waveforms.clear();
   }
   void setSignal(CSCCmdSignal *signal) {m_signal = signal; }
   CSCCmdSignal  *getSignal() const {return m_signal; }
   void addWaveform(CSCCmdWaveform *waveform) { 
      m_waveforms.push_back(waveform);
   }
   size_t getNumWaveforms() const { return m_waveforms.size(); }
   std::vector<CSCCmdWaveform*>getWaveforms() const { return m_waveforms; }

 
	// get waveform by wfc
	CSCCmdWaveform *findByWFC(const char wfc) const {
		std::vector<CSCCmdWaveform*>::const_iterator pos;
		for (pos = m_waveforms.begin(); pos != m_waveforms.end(); ++pos) {
			CSCCmdWaveform *wform = (*pos);
			char tmpWFC = wform->getWfc();
			if(tmpWFC == wfc) {
				return wform;
			}
		}		
		return 0;
    }


	virtual std::string toSTILString()const;

 private:
   void copyData(const CSCCmdTimingPerSignal &source) {
      if ( source.m_signal ) {
         m_signal = new CSCCmdSignal;
         *m_signal =  *(source.m_signal);
      }
      for (std::vector<CSCCmdWaveform *>::const_iterator pos = source.m_waveforms.begin(); pos != source.m_waveforms.end(); ++pos) { 
         addWaveform(new CSCCmdWaveform(*(*pos))); 
      }
   }
   CSCCmdSignal *m_signal;
   // it should be enum type. use int for now.
   // the data should be VIHH, HIZ.
   std::vector<CSCCmdWaveform*>m_waveforms;
};

#endif /* INCLUDE_EXEUTIL_CMDRESULTDCLEVEL_H_HEADER_INCLUDED_C000D80B */
