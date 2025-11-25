#ifndef INCLUDE_CSC_DATA_GATE_TIMER_
#define INCLUDE_CSC_DATA_GATE_TIMER_
#include "CmdResult.h"
#include <string>
#include <vector>
#include <map>
#include "CscDmdApi.h"

class CSCCmdGateTimer : public CSCCmdResult
{
 public:
   CSCCmdGateTimer();


   CSCCmdGateTimer &operator=(const CSCCmdGateTimer &inData);

   void marshal(DOMElement *root);

   void unmarshal(DOMElement *root);

   cscCmdData::eXMLObjectType getObjType() const  {return cscCmdData::CmdGateTimer; }

   void setDelay(const double delay) { m_delay = delay;}
   void setDuration(const double duration) { m_duration = duration; }
   void setTrgSrc(CSC::DMD::CSCTimerTrigger trgSrc) { m_trgSrc = trgSrc;}
   void setInvert(bool invert) { m_invert = invert;}

   double getDelay() const { return m_delay;}
   double getDuration() const { return m_duration;}
   CSC::DMD::CSCTimerTrigger getTrgSrc() const {return m_trgSrc; }
   bool getInvert() const {return m_invert;}
   virtual ~CSCCmdGateTimer();

 private:
   void copyData(const CSCCmdGateTimer &inData);
   double m_delay;
   double m_duration;
   CSC::DMD::CSCTimerTrigger m_trgSrc;
   bool m_invert;
};

#endif /* INCLUDE_CSC_DATA_GATE_TIMER_ */
