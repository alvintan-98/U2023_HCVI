#ifndef INCLUDE_SHMOOENGINE_CSCSpecDependVar_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecDependVar_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCSpecTypes.h"
#include "CmdValueSiteMap.h"
#include "CscDmdApi.h"

// This is spec block collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCSpecDependVar : public CSCCmdResult
{
 public:


   CSCSpecDependVar &operator=(const CSCSpecDependVar &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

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


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecDependVar; }

   CSCSpecDependVar() :
      m_buffer(""),
      m_name(""),
      m_type(csc::CSC_SPEC_SYMTBL),
      m_selector(CSC::DMD::SPEC_TYP),
      m_specBlock(""),
      m_category(""),
      m_dcLevels(""),
	  m_hdvi(""),
      m_signal(""),
      m_timing(""),
      m_wft(""),
      m_wfc(""),
      m_patternExec(""),
      m_value(0)
   {
		initValSiteMap();
   }

   CSCSpecDependVar(const std::string &name): 
      m_buffer(""),
      m_name(name),
      m_type(csc::CSC_SPEC_SYMTBL),
      m_selector(CSC::DMD::SPEC_TYP),
      m_specBlock(""),
      m_category(""),
      m_dcLevels(""),
	  m_hdvi(""),
      m_signal(""),
      m_timing(""),
      m_wft(""),
      m_wfc(""),
      m_patternExec(""),
      m_value(0)
   {
		initValSiteMap();
   }
   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setValue(CSCCmdValueSiteMap * value) { m_value = value; }

   CSCCmdValueSiteMap * getValue() const { return m_value; }

   // the symbol table type. it shows the symbol is DCLevels/Timing/Spec.
   void setType(const csc::CSCSpecSymbolTableType type) { m_type = type; }

   csc::CSCSpecSymbolTableType getType() const { return m_type; }

   void setSelector(CSC::DMD::CSCSpecValueType type) { m_selector = type; }

   CSC::DMD::CSCSpecValueType getSelector() { return m_selector; }

   void setSpecBlock(const std::string &name) { m_specBlock = name; }

   std::string getSpecBlock() const { return m_specBlock; }

   void setCategory(const std::string &name) { m_category = name; }

   std::string getCategory() const { return m_category; }

   void setDCLevels(const std::string &name) { m_dcLevels = name; }

   std::string getDCLevels() const { return m_dcLevels; }

   void setHdvi(const std::string &name) { m_hdvi = name; }

   std::string getHdvi() const { return m_hdvi; }

   void setSignal(const std::string &signal) { m_signal = signal;
   }

   std::string getSignal() const { return m_signal;
   }
   void setTiming(const std::string &name) { m_timing = name; }

   std::string getTiming() const { return m_timing; }

   void setWFT(const std::string &wft) { m_wft = wft; }

   std::string getWFT() const { return m_wft; }

   void setWFC(const std::string &wfc) { m_wfc = wfc; }

   std::string getWFC() const { return m_wfc; }

   void setPatternExec(const std::string &name) { m_patternExec = name; }

   std::string getPatternExec() const { return m_patternExec; }

   void setCmdValueSiteMap(CSCCmdValueSiteMap *value) { m_value = value; }

   CSCCmdValueSiteMap *getCmdValueSiteMap() { return m_value; }

   void setValueSiteMapType() {
      if ( m_value ) {
         m_value->setValueType(m_valueTypeMap[m_name]);
      }
   }

   virtual ~CSCSpecDependVar();

  private: 
    void copyData(const CSCSpecDependVar &inData);
	void initValSiteMap();

   // output result buffer.
  
    std::string m_buffer;
   
   std::string  m_name;
   csc::CSCSpecSymbolTableType m_type;
   CSC::DMD::CSCSpecValueType m_selector;
   std::string m_specBlock;
   std::string m_category; 
   std::string m_dcLevels;
   std::string m_hdvi;
   std::string m_signal;
   std::string m_timing;
   std::string m_wft;
   std::string m_wfc;
   std::string m_patternExec;
   CSCCmdValueSiteMap *m_value;
   std::map<std::string, cscCmdData::eValueSiteMapType> m_valueTypeMap;
};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecDependVar_H_HEADER_INCLUDED_C0009D2C */
