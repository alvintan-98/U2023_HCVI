//*****************************************************************************
//
// $Workfile: CDiagUtil2.cpp $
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
//             the various diagnostics.
//             
//             
//_____________________________________________________________________________
//
// CSCDiagUtil2.cpp
//_____________________________________________________________________________
//
//
 
#include <iostream>
#include "CDiagUtil2.h"
#include "DPIN96CardImp.h"
   
using namespace std;


static char myToUpper(char c)
{
   // re-cast the type, and call the system
   // version of toupper().
   int n = toupper((int) c);
   return ((char ) n);
}

CSC::Diag::teUseCalValues CSCDiagUtil2::checkCalValues(CTaskBase *ptrDCInterface,
						       CSCDPIN96CardImp* p_srv) 
{
   CSC::Diag::teUseCalValues  useCalValues;

   // Changed this to diagGetValue2 to resolve undefined references
   // at link time in libSpeDiags_d.so.  Unfortunately, this will
   // break the functionality for all callers of this function.
   //             BJW, 2005-jul-29
   string useCalString;
   ptrDCInterface->GetStringParameter("USE_CAL_VALUES", useCalString);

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
      cout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
      cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;   
#     endif
      p_srv->getNvm()->setDefaults(); 
      break;

   case CSC::Diag::keUseCalYes:
#     if (0)
      cout<<" Using DC Calibrated Values. "<<endl;
#     endif
      break;

   case CSC::Diag::keUseCalAuto:
   default:
      if ((p_srv->getNvm()->isDefaultValues()==TRUE)) { //NOT-calibrated
         useCalValues = CSC::Diag::keUseCalNo;
#        if (0)
         cout<<" ** This board is not DC calibrated. ** "<<endl;
         cout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
         cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;   
#        endif
      }
      else {
         useCalValues = CSC::Diag::keUseCalYes; //set flag for future monitor
#        if (0)
         cout<<" Using DC Calibrated Values. "<<endl;
#        endif
      }
      break;

   }
   p_srv->loadCalDataToHW();  //update HW

   return(useCalValues);
}

