/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       myNewCFile.cc
\par        Project:
               Project description
\brief      brief file description
\author     Author
\par        $Date: 2006-10-06 13:38:30 +0200 (Fri, 06 Oct 2006) $
\version    1.0
\par        $Revision: 679 $
\par        $URL: http://lux.sz-testsys.de/repos/rd40/trunk/dmd/system/src/services/UT_CSimpleDiagDatalog.cpp $
\par        $Id: UT_CSimpleDiagDatalog.cpp 679 2006-10-06 11:38:30Z bheibler $
 

Detailed file description


******************************************************************************
*/
 
/**
\defgroup   myModule   Module Name
\brief      brief module description

The group defined here can be referenced in any part of this
project and should be used to group things together which are
located in different files but logically belong together. 
It can be also used to describe the user interface and to 
leave out internal stuff.

*/ 

 
/*****************************************************************************
 **  Includes
 ****************************************************************************/

#include <UT_CSimpleDiagDatalog.h>
//#include <CSCDatalog.h>
//#include <CSCStdfWriter.h>
#include <iostream>

/*****************************************************************************
 ****************************************************************************/
 

  // NOTE NOTE NOTE NOTE NOTE NOTE NOTE NOTE NOTE NOTE NOTE NOTE
  // marten i have removed all code, because in carmel there is no CSCDatalog.h ...
  
  
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 
 
using namespace CSC::STDF;
//using namespace CSC::Datalog;

 
/*****************************************************************************
 **  Global Variables
 ****************************************************************************/
 

 
/*****************************************************************************
 ****************************************************************************/ 

 
 
 
/*****************************************************************************
 ** Public Methods
 ****************************************************************************/  


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
UTDatalog::UTDatalog()
{
	/*mWriter =  new Writer();*/
}

/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
UTDatalog::~UTDatalog()
{
    /*delete mWriter;*/
}


/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
bool UTDatalog::startDatalog(const std::string & filename)
{
   /* mWriter->setFileName(filename);
    if(mWriter->openFile())
    {
       LotInformationRecord mir;
        
       mWriter->writeFAR();
       mWriter->writeMIR(mir);
       
       std::cout << "STDFNAME=" << filename << std::endl;
      
       return true;
    }
    else
      return false;
	 */
		   
		   return true;
}

/** 
******************************************************************************

\brief  nothing
\ingroup myModule  this tag is only required if the method belongs to a group
 
\param  a  no comment

\return    no comment
\retval    return value 1
\retval    return value 2

detailed function description


*****************************************************************************/
bool UTDatalog::storeResult(const std::string & name, int testNum, double value, double lowLimit, double highLimit)
{
	/*ParametricResult result(AC);
    CSC::Datalog::ParametricTestRecord pmr;
      
    result.setValue(value);
	result.setLowLimit(lowLimit);
	result.setHighLimit(highLimit);
    
    pmr.setTestText(name);
    pmr.setResult(result);
    pmr.setTestNumber(testNum);
    
    
    return mWriter->writePTR(pmr);*/
		  
   return true;
   
}



/*****************************************************************************
 ****************************************************************************/


/*****************************************************************************
 ** Protected Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/




/*****************************************************************************
 ** Private Methods
 ****************************************************************************/  


/*****************************************************************************
 ****************************************************************************/

