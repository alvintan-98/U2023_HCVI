#ifndef INCLUDE_CMD_DATA_MODEL_CSCTimingPatternExecCollection_H_HEADER_INCLUDED
#define INCLUDE_CMD_DATA_MODEL_CSCTimingPatternExecCollection_H_HEADER_INCLUDED
#include <map>
#include "PatternExec.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "PatternBurst.h"

// This is timing block + pattern exec collection. 
// It is used to distinquish the same timing block is used in different pattern exec with different spec values.
// In this case, we need to store this information at the compiler time, which will be used at the run time
// to check if we need to re-apply timing block spec values to hardware
// 
class CSCTimingPatternExecCol : public CSCCmdResult
{
 public:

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


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::TimingPatternExecCol; }

   CSCTimingPatternExecCol(); 


   virtual ~CSCTimingPatternExecCol();


   const std::map<std::string, CSCPatternExec *> & getTimingPatternExecMap() const  { return m_patternExecs; }

  private: 
    void clear();
   // output result buffer.
  
    std::string m_buffer;
   
   std::map<std::string, CSCPatternExec *> m_patternExecs; // using timing name as the key

   std::map<std::string, std::string> m_duplicateTimingName; // to store the duplicate timing block name
};

#endif 
