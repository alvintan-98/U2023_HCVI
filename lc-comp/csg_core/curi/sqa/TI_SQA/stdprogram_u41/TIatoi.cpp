/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIatoi.cpp                       ***/
/***                    Description:  TIatoi source file             ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

IntS TIatoi(StringS strval)
{
  if(strval.Valid())
    return(atoi(strval));
  else
    return 0;
}
