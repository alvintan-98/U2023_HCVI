/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIitoa.cpp                       ***/
/***                    Description:TIitoa source file               ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>
#include "numtoa.hxx"

static char rtnstr[10];

//------------------------------------------------------------------------------
StringS TIitoa(IntS intvall)
{
   numtoa*      IntToAscii;
   IntToAscii = new numtoa;
   strcpy(rtnstr, IntToAscii->itoa(intvall));
   delete (IntToAscii);
   return rtnstr;            
} 
