#ifndef INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_COLLECTION_H_HEADER_INCLUDED_BFA5C005
#define INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_COLLECTION_H_HEADER_INCLUDED_BFA5C005
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include "CmdResult.h"
#include "ShmooTestResult.h"
#include "CSCDynamicArray2D.h"

// The class saves the each cell test result. It can be SHMOO_PASS, SHMOO_FAIL,
// SHMOO_NOT_RUN,  SHMOO_MEAS.
//##ModelId=40649D09006E
class CSCShmooTestResultCollection : public CSCCmdResult
{
  public:  
   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=40649D0C0180
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
   //##ModelId=40649D0C018A
    virtual void unmarshal(DOMElement * rootElement);

    //##ModelId=40649D0C018D
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooTestResults; }


    //##ModelId=40649D0C01A9
   CSCDynamicArray2D <CSCShmooTestResult *> getShmooTestResults() const { return m_results; }


    //##ModelId=407CA1A3021C
   int getWidth() const { return m_width; }
    //##ModelId=407CA1A30226
   int getHeight() const { return m_height; }

   // reserve number of the test results.
   //##ModelId=407CA1A30231
    void reserve(int height, int width );

	void setSignalName(const std::string &name) { m_signalName = name; }

	std::string getSignalName() const { return m_signalName; }

    //##ModelId=40649D0C01B3
    CSCShmooTestResultCollection();

    CSCShmooTestResultCollection & operator=(const CSCShmooTestResultCollection &inData);


    //##ModelId=40649D0C01B4
    ~CSCShmooTestResultCollection();

  private:

    void copyData(const CSCShmooTestResultCollection &inData);
    //##ModelId=40649D0C016C
    CSCDynamicArray2D <CSCShmooTestResult *> m_results;
    //##ModelId=407CA1A301E0
    int m_width;
    //##ModelId=407CA1A301F4
    int m_height;

	std::string m_signalName;
};



#endif /* INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_H_HEADER_INCLUDED_BFA5C005 */
