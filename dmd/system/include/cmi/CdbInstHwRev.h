#ifndef INCLUDE_CDB_CSCInstHwRev_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCInstHwRev_H_HEADER_INCLUDED
#include <string>
#include <vector>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CdbInstFwRev.h"

// This is base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCCdbInstHwRev : public CSCCmdResult
{
 public:

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);

   CSCCdbInstHwRev();


   CSCCdbInstHwRev & operator=(const CSCCdbInstHwRev &inData);

   virtual ~CSCCdbInstHwRev() {
       std::vector <CSCCdbInstFwRev *>::iterator itr;
       for (itr =  m_instrumentFwRev.begin(); itr != m_instrumentFwRev.end(); ++itr) {
            if (*itr) {
               delete *itr;
            }
       }	
       
   };

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbInstrumentHwRev; }

   void addFwRev(CSCCdbInstFwRev* fwRev) { m_instrumentFwRev.push_back(fwRev); }
   std::vector <CSCCdbInstFwRev *> getFwRevs() const { return m_instrumentFwRev; }

   void setStartHwRev(const std::string hwRev) { m_start_hw_rev = hwRev; }
   void setEndHwRev(const std::string hwRev) { m_end_hw_rev = hwRev; }
   void setActualHwRev(const std::string hwRev) { m_actual_hw_rev = hwRev; }
   std::string getStartHwRev() { return m_start_hw_rev; }
   std::string getEndHwRev() { return m_end_hw_rev; }
   std::string getActualHwRev() { return m_actual_hw_rev; }
   
  private:
    void copyData(const CSCCdbInstHwRev &inData);

   // output result buffer.
    std::string m_buffer;
    std::string m_start_hw_rev;
    std::string m_end_hw_rev;
    std::string m_actual_hw_rev;
    
   std::vector <CSCCdbInstFwRev *> m_instrumentFwRev;	

};

#endif /* INCLUDE_CDB_CSCInstHwRev_H_HEADER_INCLUDED */
