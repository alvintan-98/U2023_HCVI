/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetSubString.cpp               ***/
/***                    Description:  TIGetSubString source file     ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>


StringM TIGetSubString(StringM InString, IntM StartIndex, IntM StopIndex)
{
    StringM OutString = InString.Substring(StartIndex,StopIndex);
    return OutString;
}
