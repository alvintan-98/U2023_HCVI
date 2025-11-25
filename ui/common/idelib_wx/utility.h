////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef IDE_UTILITY_H
#define IDE_UTILITY_H


#include <wx/log.h>
#include <wx/string.h>   // strings support
#include <string>

#ifdef UNUSED_IDE_LIB_CODE
extern wxString& GetEvaluated(const char * input_path);
#endif // UNUSED_IDE_LIB_CODE
extern wxWindow* evFindSuitableParent();
#ifdef UNUSED_IDE_LIB_CODE
extern wxString GetResolvedPath(const wxString& path, const wxString& sourceString);
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
extern wxString GetResolvedFile(const wxString& path, const wxString& sourceString);
#endif // UNUSED_IDE_LIB_CODE


inline std::string GetSureTestString()
{
    static const std::string rval = "SureTest";
    return rval;
}

#endif 
