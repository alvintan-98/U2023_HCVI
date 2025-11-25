/******************************************************************************
 *
 *  Copyright: Credence Systems GmbH, Wasserburger-Str. 44, 83123 Amerang, Germany
 *
 *****************************************************************************/
/**
******************************************************************************
\file       myNewHeader.h
\par        Project:
               Project description
\brief      brief file description
\author     Author
\par        $Date: 2006-10-06 13:26:29 +0200 (Fri, 06 Oct 2006) $
\version    1.0
\par        $Revision: 678 $
\par        $URL: http://lux.sz-testsys.de/repos/rd40/trunk/dmd/system/src/services/UT_CSimpleDiagDatalog.h $
\par        $Id: UT_CSimpleDiagDatalog.h 678 2006-10-06 11:26:29Z bheibler $
 

Detailed file description


******************************************************************************
*/
 

 
#ifndef UT_CSIMPLE_DATALOG_H
#define UT_CSIMPLE_DATALOG_H
 
/*****************************************************************************
 **  Includes
 ****************************************************************************/

#include <string> 
 
/*****************************************************************************
 ****************************************************************************/
 

 
/*****************************************************************************
 **  Referenced Classes
 ****************************************************************************/


namespace CSC 
{
   namespace STDF 
   {
      class Writer;
   }
}

 
/*****************************************************************************
 ****************************************************************************/ 

 
 
 
 
/*****************************************************************************
 **
 **  Class Definition
 **
 ****************************************************************************/
 
/**
\brief Brief class description
\ingroup module  this tag is only required if this class is part of a module

Detailed description of the type

*/   

class UTDatalog
{
   public:
      UTDatalog();
      ~UTDatalog();
      bool startDatalog(const std::string & filename);
      bool storeResult(const std::string & name, int testNum, double value, double lowLimit, double upLimit);
   private:
         
     CSC::STDF::Writer   *mWriter;
};
 


/*****************************************************************************
 ****************************************************************************/   



/*****************************************************************************
 **  Inline Functions
 ****************************************************************************/
 
/*****************************************************************************
 ****************************************************************************/ 
#endif

