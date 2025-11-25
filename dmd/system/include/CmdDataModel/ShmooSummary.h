#ifndef INCLUDE_CMDDATAMODEL_CSCShmooSummary_H_HEADER_INCLUDED_BFA5C005
#define INCLUDE_CMDDATAMODEL_CSCShmooSummary_H_HEADER_INCLUDED_BFA5C005
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include "CmdResult.h"
#include "ShmooTestResultCollection.h"

// The class saves the summary of shmoo results. It includes each Pass/Fail
// transition and signal information.
//##ModelId=40BE776802FD
class CSCShmooSummary : public CSCCmdResult
{
  public:  
   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=40BE776D021D
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
    //##ModelId=40BE776D0228
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
    //##ModelId=40BE776D0232
    virtual void unmarshal(DOMElement * rootElement);

    //##ModelId=40BE776D023C
	void setShmooTestResultCol(CSCShmooTestResultCollection *col) { delete m_resultCol; m_resultCol = col; }

    //##ModelId=40BE776D0246
	CSCShmooTestResultCollection *getShmooTestResultCol() const { return m_resultCol; }


    //##ModelId=40BE776D0259
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooSummary; }

    //##ModelId=40BE776D025B
   void setSignalName(const std::string &name) { m_signalName = name; }

    //##ModelId=40BE776D0264
   std::string getSignalName() const { return m_signalName; }

    //##ModelId=40BE776D026E
   void setXprogVal(const double value) { m_XprogVal = value; }

    //##ModelId=40BE776D0277
   void setYprogVal(const double value) { m_YprogVal = value; }

    //##ModelId=40BE776D0281
   double getXprogVal() const { return m_XprogVal; }

    //##ModelId=40BE776D028B
   double getYprogVal() const { return m_YprogVal; }

   // set the run status, OK - true, otherwise false.
   // This is for search, in warning/error case.
   //##ModelId=40BE776D028D
    void setRunStatus(const bool status) { m_runStatus = status; }

    //##ModelId=40BE776D0296
   bool getRunStatus() const { return m_runStatus; }

    //##ModelId=40BE776D02A0
    CSCShmooSummary();


    //##ModelId=40BE776D02A9
    CSCShmooSummary & operator=(const CSCShmooSummary &inData);

    //##ModelId=40BE776D02B3
    ~CSCShmooSummary();

  private:
    //##ModelId=40BE776D02B4
    void copyData(const CSCShmooSummary &inData);

    //##ModelId=40BE776D01CD
    std::string m_buffer;

    //##ModelId=40BE776D01D8
	CSCShmooTestResultCollection *m_resultCol;

    //##ModelId=40BE776D01EB
	std::string m_signalName;

    //##ModelId=40BE776D01FF
	double m_XprogVal;

    //##ModelId=40BE776D0209
	double m_YprogVal;

    //##ModelId=40BE776D0213
	bool m_runStatus;

};

#endif /* INCLUDE_CMDDATAMODEL_CSCShmooSummary_H_HEADER_INCLUDED_BFA5C005 */

