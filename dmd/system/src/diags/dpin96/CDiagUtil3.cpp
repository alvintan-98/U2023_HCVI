//*****************************************************************************
//
// $Workfile: CDiagUtil3.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Apr 14, 2005
//
// Author:        B. White
//
// Description:   This module contains reuseable utility functions which support
//             the various diagnostics in the SPE Controller rev 2 (spedc).
//             
//             
//_____________________________________________________________________________
//
//
 
#include <iostream>
#include <sstream>
#include "CDiagUtil3.h"
#include "DPIN96CardImp.h"
#include "BpmSetupInterface.h"

using namespace std;
using CSC::Services::Dibu::DIBUType;
using CSC::Services::BpmSetupInterface;


static char myToUpper(char c)
{
   // re-cast the type, and call the system
   // version of toupper().
   int n = toupper((int) c);
   return ((char ) n);
}


// This flavor for use with SPE controller rev 2.
CSC::Diag::teUseCalValues
CSCDiagUtil3::checkCalValues(CSCDPIN96CardImp* p_srv,
   CTaskBase *task) 
{
   CSC::Diag::teUseCalValues  useCalValues;
#  if (0)
   stringstream    sout;
#  endif

   string useCalString;
   task->GetStringParameter("USE_CAL_VALUES", useCalString);

   // Convert string value to upper case letters.
   transform(useCalString.begin(), useCalString.end(), useCalString.begin(),
      &myToUpper);
#if 0
   std::string::iterator i;
   for (i = useCalString.begin(); i != useCalString.end(); i++)  {
      *i = myToUpper(*i);
   }
#endif

   if (useCalString == "NO")  {
      useCalValues = CSC::Diag::keUseCalNo;
   }
   else if (useCalString == "YES")  {
      useCalValues = CSC::Diag::keUseCalYes;
   }
   else if (useCalString == "AUTO")  {
      useCalValues = CSC::Diag::keUseCalAuto;
   }
   else  {
      useCalValues = CSC::Diag::keUseCalAuto;
   }

   switch (useCalValues)  {
   case CSC::Diag::keUseCalNo:
#     if (0)
      sout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
      sout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;   
#     endif
      p_srv->getNvm()->setDefaults(); 
      break;

   case CSC::Diag::keUseCalYes:
      //sout<<" Using DC Calibrated Values. "<<endl;
      break;

   case CSC::Diag::keUseCalAuto:
   default:
      if ((p_srv->getNvm()->isDefaultValues()==TRUE)) { //NOT-calibrated
         useCalValues = CSC::Diag::keUseCalNo;
#        if (0)
         sout<<" ** This board is not DC calibrated. ** "<<endl;
         sout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
         sout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;   
#        endif
      }
      else {
         useCalValues = CSC::Diag::keUseCalYes; //set flag for future monitor
         //sout<<" Using DC Calibrated Values. "<<endl;
      }
      break;

   }
#  if (0)
   task->m_dlog->DLogTestMessage(1,sout.str().c_str());
   sout.str("");
#  endif
   p_srv->loadCalDataToHW();  //update HW

   return(useCalValues);
}


