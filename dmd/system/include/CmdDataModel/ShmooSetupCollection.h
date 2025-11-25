#ifndef INCLUDE_SHMOOENGINE_CSCShmooSetupCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooSetupCollection_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "ShmooSetup.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "ShmooTestMethodData.h"
#include "ShmooMeasureRangeSetCollection.h"

// This is base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.
//##ModelId=40649D0803C0
class CSCShmooSetupCollection : public CSCCmdResult
{
 public:


    //##ModelId=408FEF200306
   CSCShmooSetupCollection &operator=(const CSCShmooSetupCollection &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
   //##ModelId=40649D0B02CA
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=40649D0B02CC
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
   //##ModelId=40649D0B02D5
    virtual void unmarshal(DOMElement * rootElement);


    //##ModelId=40649D0B02E8
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooSetupCol; }

    //##ModelId=408FEF210054
   CSCShmooSetupCollection(); 

    //##ModelId=40649D0B02FC
   void addSetup(CSCShmooSetup* setup) { m_setups.push_back(setup); }
    //##ModelId=40649D0B0306
   std::vector <CSCShmooSetup *> getSetup() const  { return m_setups; }


    //##ModelId=40649D0B031A
   virtual ~CSCShmooSetupCollection();
    // set the shmoo test method  name. It can be Func, Dps, PinPMU or user
    // defined routine.
    //##ModelId=40649D0B031C
    void setTestMethod(
        // the test method name. User customized methods have been added at
        // load job time.
        CSCShmooTestMethodData *test)
    {
	    m_testMethod = test;
    }

 
    // return the test method name for current test.
    //##ModelId=40649D0B034C
    CSCShmooTestMethodData * getTestMethod() const
    {
	    return m_testMethod;
    }

    // set the search algorithm.
    //##ModelId=40649D0B034D
    void setSrchMethod(
        // The search method binary or linear.
        CSC::DMD::CSCSearchMethod method)
    {
	    m_method = method;
    }

  
    // return the search method.
    //##ModelId=40649D0B0360
    CSC::DMD::CSCSearchMethod getSrchMethod() const 
    {
	    return m_method;
    }

  
    // set the search type to GROUP or INDIVIDUAL
    //##ModelId=40649D0B0361
    void setSrchType(
        // It can be GROUP or INDIVIDUAL.
        CSC::DMD::CSCSearchType type)
    {
	    m_type = type;
    }

  
    // return the current search type setting. It either is GROUP or
    // INDIVIDUAL.
    //##ModelId=40649D0B036A
    CSC::DMD::CSCSearchType getSrchType() const 
    {
	    return m_type;
    }

    // set X start point either LEFT or RIGHT.
    //##ModelId=40649D0B0374
    void setXstartEnd(
        // the x start end.
        cscCmdData::AXIS_START start)
    {
	    m_xStartEnd = start;
    }

	// set Pin Margin/Search X start end.
	void setPMXstartEnd(
		// the pin margin/search x start end.
		cscCmdData::AXIS_START start)
    {
        m_PMXStartEnd = start;
    }


	// return PinMargin/Search X start end.
	cscCmdData::AXIS_START getPMXStartEnd() const { return m_PMXStartEnd; }
  
    // return the X start setting.
    //##ModelId=40649D0B0388
    cscCmdData::AXIS_START getXstartEnd() const 
    {
	    return m_xStartEnd;
    }

  
    // set Y start end. It can either be TOP or BOTTOM.
    //##ModelId=40649D0B0389
    void setYstartEnd(
        // The Y start direction.
        cscCmdData::AXIS_START start)
    {
	    m_yStartEnd = start;
    }

  
    // return the Y start direction. It can TOP or BOTTOM.
    //##ModelId=40649D0B0393
    cscCmdData::AXIS_START getYstartEnd() const 
    {
	    return m_yStartEnd;
    }

  
    // set XFast_YSlow or YFast_XSlow. This means the way to start the loops.
    // XFast_YSlow means that Y is set, and scan X, then increment Y.
    // YFast_XSlow means that X is set, and scan Y, then increment X.
    //##ModelId=40649D0B039C
    void setFastMethod(
        // the control  X vs Y or Y vs  X.
        // Enum:
	//    XFAST - X vs Y. 
	//    YFAST - Y vs X.
        cscCmdData::SHMOO_FAST fast)
    {
	    m_fastMethod = fast;
    }

  
    // return the axis fast control.  It is either XFast_YSlow, XSlow_YFast.
    //##ModelId=40649D0B03B0
    cscCmdData::SHMOO_FAST getFastMethod() const
    {
	    return m_fastMethod;
    }
  
    // set skip mode and pass in how many steps like to skip.
    //##ModelId=40649D0C0004
    void setXSkip( int skipStep) { m_XSkip = skipStep; }
    void setYSkip( int skipStep) { m_YSkip = skipStep; }


    // return the skip step number.
    //##ModelId=40649D0C000E
    int getXSkip() const { return m_XSkip; }
    int getYSkip() const { return m_YSkip; }

	void setPMSkip(
		// The number of step to skip for each cell.
		int skipStep) 
	{
		m_PMSkip = skipStep;
	}

	int getPMSkip() const
	{
		return m_PMSkip;
	}

    void setWidth(int width) { m_width = width; }

    int getWidth() const { return m_width; }

    void setHeight(int height) { m_height = height; }

    int getHeight() const { return m_height; }

    //##ModelId=4075DB2C01FD
    void setShowFail(bool status ) { m_showFail = status; }

    //##ModelId=4075DB2C022F
    bool getShowFail() const { return m_showFail; }

    void setProgressive(bool status ) { m_progressive = status; }
    bool getProgressive() const { return m_progressive; }


    //##ModelId=408FEF210144
    void setXsetupName(const std::string &name) { m_XsetupName = name; }
    //##ModelId=408FEF210285
    std::string getXsetupName() const { return m_XsetupName; }

    //##ModelId=408FEF210311
    void setYsetupName(const std::string &name) { m_YsetupName = name; }
    //##ModelId=408FEF22007E
    std::string getYsetupName() const { return m_YsetupName; }

	void setMeasRangeSetCol(CSCShmooMeasureRangeSetCollection *setCol) {
		delete m_measRangeSetCol;
		m_measRangeSetCol = setCol;
	}
	CSCShmooMeasureRangeSetCollection *getMeasRangeSetCol() const {
		return m_measRangeSetCol;
	}
    void setMeasRangeSetName(const std::string &name) {
		m_measRangeSetName = name;
	}
    std::string getMeasRangeSetName() const { return m_measRangeSetName; }

	void setSetToHw( const bool data ) { m_setToHw = data; }
	bool getSetToHw() const { return m_setToHw; }
	void setSetToHwX(const int x) { m_setToHwX = x; }
	int getSetToHwX() const { return m_setToHwX; }
	void setSetToHwY(const int y) { m_setToHwY = y; }
	int getSetToHwY() const { return m_setToHwY; }

  private:
    //##ModelId=408FEF22011E
    void copyData(const CSCShmooSetupCollection &inData);
   // output result buffer.
   //##ModelId=40649D0B01F7
    std::string m_buffer;
    //##ModelId=40649D0B0201
   std::vector <CSCShmooSetup *> m_setups;

   // Binary, Linear.
   //##ModelId=40649D0B020B
   CSC::DMD::CSCSearchMethod m_method; 
   // Group or Individual.
   //##ModelId=40649D0B0215
   CSC::DMD::CSCSearchType m_type;
   //Left or Right.
   //##ModelId=4075DB7B01F2
   cscCmdData::AXIS_START m_xStartEnd; 

   cscCmdData::AXIS_START m_PMXStartEnd;

   // Top or Bottom.
   //##ModelId=4075DB7B0210
   cscCmdData::AXIS_START m_yStartEnd; 
   // XFast_YSlow or XSlow_YFast.
   //##ModelId=40649D0B0270
   cscCmdData::SHMOO_FAST m_fastMethod; 

    //##ModelId=40649D0B0297
    int m_width;

    //##ModelId=40649D0B02AB
    int m_height;

    //##ModelId=40649D0B02C0
    int m_XSkip;
    int m_YSkip;

	// skip count for Pin Margin.
	int m_PMSkip;

    // the flag to show fail information or not.
    //##ModelId=4075DB2C018E
    bool m_showFail; 
    bool m_progressive; 

    //##ModelId=408FEF20005E
    CSCShmooTestMethodData *m_testMethod;

    //##ModelId=408FEF200085
    std::string m_XsetupName;
    //##ModelId=408FEF200139
    std::string m_YsetupName;

	CSCShmooMeasureRangeSetCollection *m_measRangeSetCol;
    std::string m_measRangeSetName;

	bool m_setToHw; // set to HW for one cell.
	int m_setToHwX;  // update HW x Axis.
	int m_setToHwY;  // update HW y Axis.

};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooSetupCollection_H_HEADER_INCLUDED_C0009D2C */
