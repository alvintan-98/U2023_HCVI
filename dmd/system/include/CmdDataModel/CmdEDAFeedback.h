#ifndef INCLUDE_CSC_DATA_EDA_FEEDBACK_
#define INCLUDE_CSC_DATA_EDA_FEEDBACK_
#include "CmdResult.h"
#include <string>
#include <vector>
#include <map>
#include "CscDmdApi.h"

class CSCCmdEDAFeedback : public CSCCmdResult
{
 public:

   virtual ~CSCCmdEDAFeedback();

   CSCCmdEDAFeedback();


   CSCCmdEDAFeedback &operator=(const CSCCmdEDAFeedback &inData);

   void marshal(DOMElement *root);

   void unmarshal(DOMElement *root);

   cscCmdData::eXMLObjectType getObjType() const  {return cscCmdData::CmdEDAFeedback; }

   void setXref(std::string &inXref ) { m_strXref = inXref; }
   void setChain( std::string inChain ) { m_strChain = inChain; }
   void setCell( unsigned int inCell ) { m_uiCell = inCell; }

   std::string getXref() { return m_strXref; }
   std::string getChain() { return m_strChain; }
   unsigned int getCell() { return m_uiCell; }

    
 private:
   void copyData(const CSCCmdEDAFeedback &inData);
   std::string      m_strXref;
   std::string      m_strChain;
   unsigned int    m_uiCell;

};

#endif /* INCLUDE_CSC_DATA_EDA_FEEDBACK_ */
