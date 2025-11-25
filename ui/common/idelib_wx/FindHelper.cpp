#include "FindHelper.h"
#include <wx/regex.h>//AA.
#include <ltxControls.h>//AA.
#include "tt_fdrepdlg.h"//AA.

bool FindHelper::ConstrRegex(wxRegEx& re, const wxString& pattern, bool csen, bool whole_word)
{
  int reFlags = wxRE_DEFAULT;
  if (!csen)
  {
    reFlags|=wxRE_ICASE;
  }

  wxString new_pattern=pattern;
  if (whole_word)
  {
    wxString delim = "(\\s|\\b)";

    new_pattern = delim + pattern + delim;
  }

  if (!re.Compile(new_pattern, reFlags))
  {
    return false;//illegal pattern
  }

  return true;
}

bool FindHelper::ReplaceMatched(UnisonSheet* sheet, const wxString &findString,
                             const wxString &replaceString,
                             int flags, bool bFindNext, wxString& info_str)
{
  if (findString.IsEmpty() || (findString == replaceString))
    return 0;

  bool regex = (flags & TT_FR_REGEXP) != 0;
  bool csen = (flags & TT_FR_MATCHCASE) != 0;
  bool whole_word = ( flags & TT_FR_WHOLEWORD) != 0 ;
  wxRegEx re;
  //if (regex)
  {
    bool bLegalRegex = FindHelper::ConstrRegex(re, findString, csen, whole_word);
    if(!bLegalRegex) {
      info_str = "Illegal RegEx pattern";
    return false;
    }
  }

  wxSheetCoords coords = sheet->GetGridCursorCell();
  bool bReplace = false;

  if (coords != wxNullSheetCoords)
  {
    if ( !sheet->GetAttrReadOnly(coords) )
    {
      wxString cell_value = sheet->GetCellValue(coords);

      bReplace= FindHelper::StrMatch ( cell_value, findString,
                                   whole_word, csen, regex?&re:NULL);
    }else      
      info_str = wxString::Format("(%d, %d) is read only field", coords.m_col, coords.m_row);
  }
  else
  {     
    sheet->seek_row=0;
    sheet->seek_col=0;

    if (!sheet->FindStringR(findString, (flags & wxFR_DOWN) == 0,
                            csen,
                            (flags & TT_FR_WRAP) != 0,
                            whole_word,
                            regex?&re:NULL ))
    {
      info_str= wxString::Format("There are no more instances of \\n\"%s\" to find.", findString.c_str());
	  return false;
    }

    return true;
  }

  if (bReplace)
  {
    wxString cell_value = ((UnisonSheet*)sheet)->GetCellValue(coords);
/*
    if (regex)
      re.ReplaceAll(&cell_value, replaceString);
    else
      cell_value.Replace(findString, replaceString, true);
*/
    re.ReplaceAll(&cell_value, replaceString);

    ((UnisonSheet*)sheet)->SetCellValue(coords, cell_value);
  }

  if( bFindNext ){
    sheet->seek_row = coords.m_row;
    sheet->seek_col = coords.m_col;
    int tempI=sheet->seek_row;
    int tempJ=sheet->seek_col;

    if (flags & wxFR_DOWN) 
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_END;
    else
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_BEGIN;

    if (!sheet->FindStringR(findString, (flags & wxFR_DOWN) == 0,
                            csen,
                            (flags & TT_FR_WRAP) != 0,
                            whole_word,
                            regex?&re:NULL ))
    {
      info_str = wxString::Format("There are no more instances of \"%s\" to find.", findString.c_str());      
      return false;
    }
  }

  return true;
}
//returns count
int FindHelper::ReplaceAllStrings(UnisonSheet * sheet, const wxString &findString,
                                  const wxString &replaceString,
                                  int flags, wxString& strInfo)
{
    if (findString.IsEmpty() || (findString == replaceString))
        return 0;	

    LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();

    int count = 0;    
	strInfo = "";
    
    flags = (flags | wxFR_DOWN) & (~TT_FR_WRAP); // do it in a single pass

    sheet->seek_row = 0;
    sheet->seek_col = 0;

    int row = sheet->seek_row;
    int col= sheet->seek_col;
    //wxSheetCoords coords = sheet->GetGridCursorCell();

    bool regex = (flags & TT_FR_REGEXP) != 0;
    bool csen = (flags & wxFR_MATCHCASE) != 0;
    bool whole_word = ( flags & TT_FR_WHOLEWORD) != 0 ;
    wxRegEx re;
    if(regex)
    {
      bool bLegalRegex = FindHelper::ConstrRegex(re, findString, csen, whole_word);
	  if(!bLegalRegex) {
		strInfo = "Illegal RegEx pattern";
		return 0;
		}
    }
        
    while (sheet->FindStringR(findString, (flags & wxFR_DOWN) == 0,//FindStringA
                              csen,
                              (flags & TT_FR_WRAP) != 0,
                              whole_word,
                              regex?&re:NULL  ))
    {
      wxSheetCoords findCords(sheet->seek_row, sheet->seek_col);
      if (sheet->GetAttrReadOnly(findCords))
      {
        continue;
      }

      //wxString value = sheet->GetCellValue(wxSheetCoords(sheet->seek_row, sheet->seek_col));
      wxString value = table->GetValue(findCords);
      
      if(regex)
      {
        count+=re.ReplaceAll(&value, replaceString);

      }else{
        count+=value.Replace(findString, replaceString, true);
      }

      ((UnisonSheet*)sheet)->SetCellValue(findCords, value);
      //table->SetValue(wxSheetCoords(sheet->seek_row, sheet->seek_col), value);
    }

    return count;
}

bool FindHelper::StrCmp ( bool whole_word, bool case_sen,
                           const char* cell_str_org, int pos, int clen, const char* search_str, int slen )
{
  const char* cell_str=cell_str_org+pos;
  bool search_result = false;

  if ( case_sen )
  {
    search_result = (strncmp( cell_str, search_str, slen )==0);
  }
  else
  {
    search_result = (strncasecmp( cell_str, search_str, slen )==0);
  }

  if (whole_word && search_result)
  {
    int pos_end=pos+slen;
    search_result= ((pos==0||cell_str_org[pos-1]==' '||cell_str_org[pos-1]=='\t'||cell_str_org[pos-1]=='\n')&&
        (pos_end==clen||cell_str_org[pos_end]==' '||cell_str_org[pos_end]=='\t'||cell_str_org[pos_end]=='\n'));
  }

  return search_result;
}

//cell_str - string in which search is performed
//search_str - string or pattern to match, if pRe is given, this string ignored
// whole_word - search as whole word
// case_sen - search case sensitive
//pRe must be constructed regular expression or NULL
bool FindHelper::StrMatch ( const wxString& cell_str, const wxString& search_str,
                             bool whole_word, bool case_sen, wxRegEx* pRe)
{
  bool search_result = false;
  bool regex = pRe!=NULL;

  if (regex)
  {
    search_result = pRe->Matches(cell_str);
  }
  else
  {
    int clen = cell_str.Length();
    int slen = search_str.Length();

    if ( clen >= slen )
    {
      int start_index = wxNOT_FOUND;
      if ( case_sen )
      {
        start_index = cell_str.Find(search_str.c_str());
      }
      else
      {
        wxString low_cell_str = cell_str.Lower();
        wxString low_search_str = search_str.Lower();
        start_index = low_cell_str.Find(low_search_str.c_str());
      }
      search_result = start_index != wxNOT_FOUND;

      if (whole_word && search_result)
      {
        int end_index = start_index + slen;

        char prevCh = 0, nextCh = 0;
        if ( start_index != 0 )
        {
          prevCh = cell_str[start_index - 1];
        }
        
        if(end_index != clen)
        {
          nextCh = end_index;
        }

        search_result = ((start_index==0 || prevCh==' '|| prevCh=='\t' || prevCh=='\n')&&
                         (end_index==clen || nextCh==' '|| nextCh=='\t' || nextCh=='\n'));

      }
    }
  }

  return search_result;
}

bool FindHelper::OnFindInSheet(wxFindDialogEvent& event, UnisonSheet* sheet, wxString& strInfo )
{
  strInfo="";

  wxString findString = event.GetFindString();
  int flags = event.GetFlags();

  if (findString.IsEmpty())
  {
    strInfo = "No search string provided.";
    return false;
  }
  int rowsCount = sheet->GetNumberRows();
  if (rowsCount == 0)
  {
    strInfo = "";//"Sheet is empty.";
    return true;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    wxSheetCoords coords = sheet->GetGridCursorCell();
    sheet->seek_row=coords.GetRow();    // current locus
    sheet->seek_col=coords.GetCol();    // current locus

    if (event.GetFlags() & wxFR_DOWN)
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
    else
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_BEGIN;    // current locus

    bool regex = (flags & TT_FR_REGEXP) != 0;
    bool csen = (flags & wxFR_MATCHCASE) != 0;
    bool whole_word = ( flags & TT_FR_WHOLEWORD) != 0 ;

    wxRegEx re;
    if (regex)
    {
      bool bLegalRegex = FindHelper::ConstrRegex(re, findString, csen, whole_word);
      if (!bLegalRegex)
      {
        strInfo = "Illegal RegEx pattern";
        return false;
      }
    }

    if (!sheet->FindStringR(findString, (flags & wxFR_DOWN) == 0,
                            csen,
                            (flags & TT_FR_WRAP) != 0,
                            whole_word,
                            regex?(&re):NULL ))
    {
      strInfo = wxString::Format("There are no more instances of \"%s\" to find.", findString.c_str());
      return false;
    }
    else
    {
      strInfo = wxString::Format("Found \"%s\".", findString.c_str());
      return true;
    }
  }
  return false;
}

bool FindHelper::OnFindReplaceInSheet(wxFindDialogEvent& event, UnisonSheet* sheet, wxString& strInfo )
{
  strInfo="";
  if (sheet == NULL)
  {
    strInfo = "Sheet is empty.";
    return false;
  }

  wxString findString = event.GetFindString();

  if (findString.IsEmpty())
  {
    strInfo = "No search string provided.";
    return false;
  }
  int rowsCount = sheet->GetNumberRows();
  if (rowsCount == 0)
  {
    strInfo = "";//"Sheet is empty.";//And where to search for ?
    return true;
  }

  int flags = event.GetFlags();  
  wxEventType type = event.GetEventType();

  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    wxSheetCoords coords = sheet->GetGridCursorCell();
    sheet->seek_row=coords.GetRow();    // current locus
    sheet->seek_col=coords.GetCol();    // current locus

    if (event.GetFlags() & wxFR_DOWN)
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
    else
      sheet->seek_pos=UnisonSheet::SEARCH_CELL_BEGIN;    // current locus

    bool regex = (flags & TT_FR_REGEXP) != 0;
    bool csen = (flags & wxFR_MATCHCASE) != 0;
    bool whole_word = ( flags & TT_FR_WHOLEWORD) != 0 ;

    wxRegEx re;
    if (regex)
    {
      bool bLegalRegex = FindHelper::ConstrRegex(re, findString, csen, whole_word);
      if (!bLegalRegex)
      {
        strInfo = "Illegal RegEx pattern";
        return false;
      }
    }

    if (!sheet->FindStringR(findString, (flags & wxFR_DOWN) == 0,
                            csen,
                            (flags & TT_FR_WRAP) != 0,
                            whole_word,
                            regex?(&re):NULL ))
    {
      strInfo = wxString::Format("There are no more instances of \"%s\" to find.", findString.c_str());
      return false;
    }
    else
    {
      strInfo = wxString::Format("Found \"%s\".", findString.c_str());
      return true;
    }
  }
  else
    if (type == wxEVT_COMMAND_FIND_REPLACE)
  {
    wxString replaceString = event.GetReplaceString();
    if (findString == replaceString)
      return true;

    return FindHelper::ReplaceMatched(sheet, findString, replaceString, flags, false, strInfo);

  }
  else
    if (type == wxEVT_COMMAND_FIND_REPLACE_FIND)
  {
    wxString replaceString = event.GetReplaceString();
    if (findString == replaceString)
      return true;

    return FindHelper::ReplaceMatched(sheet, findString, replaceString, flags, true, strInfo);

  }
  else
    if (type == wxEVT_COMMAND_FIND_REPLACE_ALL)
  {
    wxString replaceString = event.GetReplaceString();
    if (findString == replaceString)
      return true;

    int count = 0;
    {
      wxBusyCursor busy;
      count = FindHelper::ReplaceAllStrings(sheet, findString, replaceString, flags, strInfo);
    }

    if (strInfo!="")
    {
      strInfo = wxString::Format(_("Replaced %d occurances of\n'%s' with '%s'."),
                                 count, findString.c_str(), replaceString.c_str());
    }

    return true;
  }

  return false;

}

