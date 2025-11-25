#ifndef INCLUDE_SHMOOENGINE_CSCSHMOOSETUP_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSHMOOSETUP_H_HEADER_INCLUDED_C0009D2C
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include <string>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooParamData.h"
#include "ShmooParamMeasureGraph.h"
#include <vector>
#include "CscDmdApi.h"

// This is base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.
//##ModelId=40649D080366
class CSCShmooSetup : public CSCCmdResult
{
 public:
   // Description:
   // Generate the pure string format, and can direct output the stdOut.
   //##ModelId=40649D0B00B7
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=40649D0B00B9
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
   //##ModelId=40649D0B00C2
    virtual void unmarshal(DOMElement * rootElement);


    //##ModelId=40649D0B00EA
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooSetup; }


    //##ModelId=40649D0B0111
   CSCShmooSetup(); 


    //##ModelId=407C9A5802DF
   CSCShmooSetup & operator=(const CSCShmooSetup &setup);

    //##ModelId=40649D0B011B
   virtual ~CSCShmooSetup();

    //##ModelId=40649D0B0126
   void setSetupName(const std::string &name) { m_setupName = name; }
    //##ModelId=40649D0B0130
   std::string getSetupName() const { return m_setupName; }
    //##ModelId=40649D0B0139
   void addParam(CSCShmooParamData* param) { m_param.push_back(param); }


    //##ModelId=40649D0B0157
   std::vector <CSCShmooParamData *> getParam() const { return m_param; }
    //##ModelId=40649D0B0161
   void setAxis(cscCmdData::SHMOO_AXIS axis) { m_axis = axis; }
    //##ModelId=40649D0B016B
   cscCmdData::SHMOO_AXIS getAxis() const { return m_axis; }
    // set the min limit for pass condition.
    //##ModelId=40649D0B017F
    void setMinLimit(double min)
    {
	    m_min = min;
    }

 
    // return the min limit for pass condition.
    //##ModelId=40649D0B0189
    double getMinLimit() const
    {
	    return m_min;
    }

  
    // set the max limit for pass condition.
    //##ModelId=40649D0B0193
    void setMaxLimit(double max)
    {
	    m_max = max;
    }

  
    // return the max limit for pass condition.
    //##ModelId=40649D0B019D
    double getMaxLimit() const
    {
	    return m_max;
    }

  
    // set the first search point should be PASS or FAIL. If the first search
    // result fail,  it returns the UNUSED_VALUE.
    //##ModelId=40649D0B019E
    void setFirstPassFail(
        // the first search point expect condition.
        CSC::DMD::CSCControlFlags firstPassFail)
    {
	    m_firstPassFail = firstPassFail;
    }

  
    // return the first search point expecting condtion. Not the real result.
    //##ModelId=40649D0B01B1
    CSC::DMD::CSCControlFlags getFirstPassFail() const
    {
	    return m_firstPassFail;
    }

  
    // set the last search point should be PASS or FAIL. If the value set to:
    // PASS: if the firstPassFail set to PASS,  it returns the last pass point.
    // if the firstPassFail set to FAIL, it returns the first pass.
    // FAIL: if the firstPassFail set to FAIL,  it returns the last fail point.
    // if the firstPassFail set to PASS, it returns the first fail.
    //##ModelId=40649D0B01BB
    void setLastPassFail(
        // the last search point expect condition.
        CSC::DMD::CSCControlFlags lastPassFail)
    {
	    m_lastPassFail = lastPassFail;
    }

  
    // return the last search point expecting condtion. Not the real result.
    //##ModelId=40649D0B01CF
    CSC::DMD::CSCControlFlags getLastPassFail() const
    {
	    return m_lastPassFail;
    }
    //##ModelId=4075DB2C00D0
    void setStep(int count) { m_step = count; }

    //##ModelId=4075DB2C00F8
    int getStep() const { return m_step; }

    void removeAllParams();

    // set settling delay time.
    void setDelay(const double delay) { m_delay = delay; }

    // get the settle delay.
    double getDelay() const { return m_delay; }

  private:
    //##ModelId=407C9A5A0291
    void copyData(const CSCShmooSetup &inData);

   // output result buffer.
   //##ModelId=40649D0B005E
    std::string m_buffer;
    //##ModelId=40649D0B0067
   std::string m_setupName;
    //##ModelId=40649D0B0071
   std::vector <CSCShmooParamData *>m_param;
    //##ModelId=40649D0B0085
   cscCmdData::SHMOO_AXIS m_axis;
   // the number of steps for shmoo.
   //##ModelId=4075DB2C00B2
    int m_step;
    //##ModelId=407C9A5800C2
    double m_min;
    //##ModelId=407C9A580130
    double m_max;

    double m_delay;
    //##ModelId=407C9A5801A9
    CSC::DMD::CSCControlFlags m_lastPassFail;
    //##ModelId=407C9A5801C7
    CSC::DMD::CSCControlFlags m_firstPassFail;
};

#endif /* INCLUDE_SHMOOENGINE_CSCSHMOOSETUP_H_HEADER_INCLUDED_C0009D2C */
