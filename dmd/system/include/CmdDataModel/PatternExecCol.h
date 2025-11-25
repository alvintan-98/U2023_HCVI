#ifndef INCLUDE_CMD_DATA_MODEL_CSCPatternExecCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CMD_DATA_MODEL_CSCPatternExecCollection_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "PatternExec.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "PatternBurst.h"

// This is spec category collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

class CSCPatternExecCol : public CSCCmdResult
{
 public:


   CSCPatternExecCol &operator=(const CSCPatternExecCol &data);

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

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::PatternExecCol; }

   CSCPatternExecCol(); 

   bool addPatternExec(CSCPatternExec* patternExec); 

    
   const std::map<std::string, CSCPatternExec *> & getPatternExecs() const  { return m_patternExecs; }


   bool addPatternBurst(CSCPatternBurst* burst); 

    
   const std::map<std::string, CSCPatternBurst *> & getPatternBursts() const  { return m_patternBursts; }


   virtual ~CSCPatternExecCol();

	virtual std::string toSTILString()const;


  private: 
    void copyData(const CSCPatternExecCol &inData);
    void clear();
   // output result buffer.
  
    std::string m_buffer;
   
   std::map<std::string, CSCPatternExec *> m_patternExecs;
   std::map<std::string, CSCPatternBurst *> m_patternBursts;
};

#endif 
