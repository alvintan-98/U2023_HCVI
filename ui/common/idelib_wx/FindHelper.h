#ifndef  FIND_HELPER_H_
#define  FIND_HELPER_H_


#include <wx/wx.h>


class wxRegEx;
class UnisonSheet;
class WXDLLEXPORT wxFindDialogEvent;

namespace FindHelper {

    bool ConstrRegex(wxRegEx& re, const wxString& pattern, bool csen, bool whole_word);

    int ReplaceAllStrings(UnisonSheet* sheet, const wxString &findString,
                                  const wxString &replaceString,int flags,wxString& strInfo);

    bool ReplaceMatched(UnisonSheet* sheet, const wxString &findString,
                                  const wxString &replaceString,
                                  int flags, bool bFindNext, wxString& info_str);

    bool StrCmp ( bool whole_word, bool case_sen,
                             const char* cell_str_orig, int pos, int clen, const char* search_str, int slen );

    bool StrMatch ( const wxString& cell_str, const wxString& search_str,
                               bool whole_word, bool case_sen, wxRegEx* pRe);

    bool OnFindInSheet(wxFindDialogEvent& event, UnisonSheet* sheet, wxString& strInfo);
    bool OnFindReplaceInSheet(wxFindDialogEvent& event, UnisonSheet* sheet, wxString& strInfo );

  }



#endif //FIND_HELPER_H_

