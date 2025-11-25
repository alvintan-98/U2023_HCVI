#ifndef INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_H_HEADER_INCLUDED_BFA5C005
#define INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_H_HEADER_INCLUDED_BFA5C005
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include "CmdResult.h"

// The class saves the each cell test result. It can be SHMOO_PASS, SHMOO_FAIL,
// SHMOO_NOT_RUN,  SHMOO_MEAS.
//##ModelId=40649D09001E
class CSCShmooTestResult : public CSCCmdResult
{
  public:  
   // Description:
   // Generate the pure string format, and can direct output the stdOut.
   //##ModelId=40649D0C00A4
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=40649D0C00C3
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
   //##ModelId=40649D0C00CE
    virtual void unmarshal(DOMElement * rootElement);


    //##ModelId=40649D0C00F4
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooData; }
    // set the run status to member for later to retrive,
    //##ModelId=40649D0C00F6
    void setStatus(
        // it can be SHMOO_PASS, SHMOO_FAIL, SHMOO_NOT_RUN and SHMOO_VALUE.
        cscCmdData::SHMOO_RESULT status)
    {
	    m_status = status;
    }

    // return the current shmoo cell run status.
    //##ModelId=40649D0C00FF
    cscCmdData::SHMOO_RESULT getStatus() const
    {
	    return m_status;
    }

    // set X axis 
    //##ModelId=40649D0C0108
    void setX(int data)
    {
	    m_X = data;
    }

    // return X axis.
    //##ModelId=40649D0C0112
    int getX() const
    {
	    return m_X;
    }

    // set Y axis.
    //##ModelId=40649D0C0113
    void setY(int data)
    {
	    m_Y = data;
    }

    // return Y axis.
    //##ModelId=40649D0C011D
    int getY() const
    {
	    return m_Y;
    }

	void setXvalue(const double value) { m_Xvalue = value; }

	double getXvalue() const { return m_Xvalue; }

	void setYvalue(const double value) { m_Yvalue = value; }

	double getYvalue() const { return m_Yvalue; }

    // set the measure result
    //##ModelId=40649D0C0126
    void setMeasValue(
        // The measured value.
        double value)
    {
	    m_measValue = value;
    }

    // return the measure value.
    //##ModelId=40649D0C0128
    double getMeasValue() const
    {
	    return m_measValue;
    }

    // set fail pattern location.
    //##ModelId=40649D0C0130
    void setFailLoc(
        // the failed location.
        unsigned int loc)
    {
	    m_failLoc = loc;
    }

    // return the failed loc.
    //##ModelId=40649D0C0144
    unsigned int getFailLoc() const
    {
	    return m_failLoc;
    }

    // set the fail cycle number to member for later to retrive.
    //##ModelId=40649D0C0145
    void setFailCycle(unsigned int cycle)
    {
	    m_failCycle = cycle;
    }

    // return the fail cycle number.
    //##ModelId=40649D0C014E
    unsigned int getFailCycle() const
    {
	    return m_failCycle;
    }

    void setFailRptCnt(unsigned int count) { m_repeatCnt = count; }

    unsigned int getFailRptCnt() const { return m_repeatCnt; }

    void setFailVec(const std::string &loc) { m_failVec = loc; }

    std::string getFailVec() const { return m_failVec; }

	void setTransCell(bool value) { m_isTransCell = value; }

	bool isTransCell() const { return m_isTransCell; }

    //##ModelId=40649D0C014F
    CSCShmooTestResult();


    CSCShmooTestResult & operator=(const CSCShmooTestResult &inData);

    //##ModelId=40649D0C0158
    ~CSCShmooTestResult();

  private:
    void copyData(const CSCShmooTestResult &inData);

    // the failed pattern location.
    //##ModelId=40649D0C0023
    unsigned int m_failLoc;

    // the failed cycle.
    //##ModelId=40649D0C002C
    unsigned int m_failCycle;

    // X axis.
    //##ModelId=40649D0C0036
    int m_X;

    // the Y axis.
    //##ModelId=40649D0C0040
    int m_Y;

	double m_Xvalue;

	double m_Yvalue;

    // The measure value.
    //##ModelId=40649D0C004A
    double m_measValue;

    // shmoo individual cell run status. 
    //##ModelId=40649D0C0055
    cscCmdData::SHMOO_RESULT m_status;

    unsigned int m_repeatCnt;

    std::string m_failVec;

	bool m_isTransCell;

    //##ModelId=40649D0C0090
    std::string m_buffer;

};



#endif /* INCLUDE_CMDDATAMODEL_CSCSHMOOTESTRESULT_H_HEADER_INCLUDED_BFA5C005 */

