#ifndef _CSC_CMD_SIGNAL_COLLECTION_H_
#define _CSC_CMD_SIGNAL_COLLECTION_H_

#include <map>
#include <string>
#include <vector>
#include "CmdResult.h"
#include "CmdSignal.h"

class CSCCmdSignalCollection : public CSCCmdResult
{
 public:
   CSCCmdSignalCollection() {};

   virtual ~CSCCmdSignalCollection();

   virtual void marshal(DOMElement *parent);
   virtual void unmarshal(DOMElement *parent);
   virtual cscCmdData::eXMLObjectType getObjType() const {
      return cscCmdData::CmdSignalCollection;
   }

   void add(CSCCmdSignal *signal) {
      m_signals.push_back(signal);
      m_mappedSignals[signal->getName()] = signal;
   }
   std::vector<CSCCmdSignal*>getSignals() const { return m_signals; }
   CSCCmdSignal *findByName(const std::string name) const {
      CSCCmdSignal *signal = 0;
      std::map<std::string,CSCCmdSignal*>::const_iterator pos;
      if ((pos = m_mappedSignals.find(name)) != m_mappedSignals.end()) {
         signal = pos->second;
      }
      return signal;
   }
   void getElementals(const std::string& name,
     std::vector<CSCCmdSignal*>&elementals) const;

   virtual std::string toSTILString()const;

private:
   std::vector<CSCCmdSignal*>m_signals;
   std::map<std::string,CSCCmdSignal*>m_mappedSignals;
};


#endif //_CSC_CMD_SIGNAL_COLLECTION_H_
