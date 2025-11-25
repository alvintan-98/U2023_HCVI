//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeTranscript.cpp
// Created: Jan 11, 2007
// Description:
//  custom status bar for the ide  
/// @warn if the listctrl has display issues, like not drawing the row contents
/// completely and scrolling doesnt fix it, the reason is that there are '\n's in 
/// the string somewhere re:
///    is the list "failures" because of some strange chars at the end of the  lines from
///    the CompileProcess, or do they not really have a \0 at the end of them??? Doesnt
///    look like \0 is the problem, maybe its \n's then... YES thats it..
 
#ifndef  IDETRANSCRIPT_H 
#include "IdeTranscript.h"
#endif

#ifndef IDEIDS_H
#endif

#ifndef EWDOCVIEWH
#endif

#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#ifndef UNISON_FRAMEWORK_H
#endif

#include <wx/log.h>
#include <wx/tokenzr.h>
#include <wx/filename.h>
#include <wx/clipbrd.h>

#include <wx/regex.h>//AA.
#include <FindHelper.h>//AA.
#include <TestProg.hxx>

#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

using namespace std;

wxListItemAttr issue_attr (*wxBLACK, wxColour("#ffacac"), wxNullFont ); // Light red background
wxListItemAttr reg_attr   (*wxBLACK, *wxWHITE, wxNullFont );
wxListItemAttr error_attr (*wxRED,   *wxWHITE, wxNullFont );


BEGIN_EVENT_TABLE (IdeTranscript, wxListCtrl)
  EVT_LIST_ITEM_SELECTED( wxID_ANY, IdeTranscript::OnListSelected)
  EVT_LIST_ITEM_DESELECTED( wxID_ANY, IdeTranscript::OnListSelected)
  EVT_LIST_ITEM_ACTIVATED( wxID_ANY, IdeTranscript::OnListDClick) 
  EVT_CONTEXT_MENU( IdeTranscript::OnListContextMenu)
//  EVT_MENU (wxID_ANY, IdeTranscript::OnListGoto)
  //EVT_SET_FOCUS( IdeTranscript::OnFocusWindow)  // who has the ewDocView focus?
END_EVENT_TABLE ()
  
IMPLEMENT_CLASS(IdeTranscript, wxListCtrl)
  
IdeTranscript::IdeTranscript(wxWindow *parent,
			     const wxWindowID id,
			     const wxPoint& pos,
			     const wxSize& size,
			     signed int style, 
			      ewDocManager *dman )
  : wxListCtrl (parent, id, pos, size, style ),
    m_listdata (),
    m_docmgr(dman),
    m_imagelist(NULL),
    m_warn(0),
    m_error(0),
    m_only_source_files(true)  //125984 default to on
{
   InsertColumn(0, "problems" );
   SetColumnWidth(0, 5000);
   m_imagelist = new wxImageList(16, 16, true);
   m_imagelist->Add( wxArtProvider::GetBitmap( wxART_WARNING,wxART_OTHER, wxSize(16,16)) ); // 0 = warning
   m_imagelist->Add( wxArtProvider::GetBitmap( wxART_ERROR,wxART_OTHER, wxSize(16,16)) ); // 1 = error
   m_imagelist->Add( wxArtProvider::GetBitmap( wxART_QUESTION,wxART_OTHER, wxSize(16,16) ) ); // 2= question  
   m_imagelist->Add( wxArtProvider::GetBitmap( wxART_INFORMATION,wxART_OTHER, wxSize(16,16) ) ); // 3= information
   SetImageList(m_imagelist, wxIMAGE_LIST_SMALL);
   // "mono" font won't work here - must be a special StyledTextCtrl thing, so can't use user /TextEditor/FontName
   // but "monospace" is the same font from the looks and we really need to enforce a monospaced font for 
   // error-pointer positioning here
   wxFont newFont;
   newFont.SetFaceName("monospace"); 
   // old font looks in-between 10 & 11; most code uses 11 so...
   // 'default' by not setting size is 12!! (too big)
   newFont.SetPointSize(11); 
   issue_attr.SetFont(newFont);   
   reg_attr.SetFont(newFont);   
   error_attr.SetFont(newFont);   
}

IdeTranscript::~IdeTranscript()
{
  if (!m_listdata.IsEmpty()) 
    m_listdata.Clear();
  m_docmgr = NULL;
  delete m_imagelist;
}


int IdeTranscript::OnlySourceFlag()  //125984 
{
  return m_only_source_files; 
}

void IdeTranscript::SetOnlySourceFlag(int value ) //125984
{
  m_only_source_files = value;
}

void IdeTranscript::OnListDClick(wxListEvent &event )
{ 
  bool show = true;

  auto index = event.m_itemIndex;
  wxString currentBuildPath;
  for(size_t it = 1; it < index; ++it)
  {
    wxString txt = GetItemText(index - it);
    auto pos = txt.find("Entering directory '");
    if (pos != wxNOT_FOUND)
    {
      currentBuildPath.clear();
      pos += 20;
      auto lastPos = txt.find('\'', pos);
      if (lastPos != wxNOT_FOUND)
      {
        currentBuildPath = txt(pos, lastPos-pos);
        break;
      }
    }
  }

  wxString mystr;
  int nn = decode_file_line ( GetItemText(index), mystr, currentBuildPath );
  //   wxLogMessage(wxT("IdeTranscript::OnListDClick string = %s line %d "), 
  // 	       mystr.c_str(), nn );
  if ( nn != wxNOT_FOUND && m_docmgr )
    {
      ewContext *context = NULL;
      wxAuiNotebook *farm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM);

      if ( farm )
      {
          int page = farm->GetPageIndex(this);
          if ( page >= 0 )
          {
              wxString title = farm->GetPageText(page);
              if(title.StartsWith("Immediate Failed"));
              {
                  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
                  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
                  {
                      title.Replace("Immediate Failed : ", "");
                      UTL_ImmediateMode * imo = (UTL_ImmediateMode *)TR_FindSymbol ( title.c_str(), EV_IMM_MODE );
                      if(imo != NULL)
                      {
                          context = new ewContext(imo, EV_IMM_MODE);
                      }
                  }
                  else
                  {
                      show = false;
                  }
              }
          }
      }

      if(show)
          m_docmgr->CreateDocument( mystr, context, wxDOC_SILENT, nn );   
    }
}

void IdeTranscript::OnListSelected(wxListEvent& )
{
}

void IdeTranscript::OnListContextMenu(wxContextMenuEvent& event )
{
  wxPoint point = event.GetPosition();
  if (point.x == -1 && point.y == -1)  // If from keyboard
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    } 
  else 
    {
      point = ScreenToClient(point);
    }
  
  wxMenu menu;
  
  menu.Append(IDE_POPUP_TEXT_1, _T( "LIST 1" ) ); 
  menu.Append(IDE_POPUP_TEXT_2, _T( "LIST 2" ) ); 
  menu.Append(IDE_POPUP_TEXT_3, _T( "LIST 3" ) ); 
  menu.Append(IDE_POPUP_TEXT_4, _T( "LIST 4" ) ); 
  menu.Append(IDE_POPUP_TEXT_5, _T( "LIST 5" ) ); 
  
  PopupMenu(&menu, point.x, point.y);
}


int IdeTranscript::GetNumWarn() { return m_warn; }
int IdeTranscript::GetNumError() {return m_error; }

/*
 * Highlight the compile errors 
 */
wxListItemAttr *IdeTranscript::OnGetItemAttr(long item ) const 
{
  if ( item < 0 ) return NULL;
  if ( m_listdata.IsEmpty())  return NULL;
  else if (( m_listdata[item].Find("Warning") != wxNOT_FOUND 
			|| m_listdata[item].Find("warning") != wxNOT_FOUND
			|| m_listdata[item].Find(" Error ") != wxNOT_FOUND 
			|| m_listdata[item].Find(" error ") != wxNOT_FOUND)
			&& m_listdata[item].Find("Completed") != wxNOT_FOUND) return &issue_attr;  
  // 140711  02-27-2012 MEM when a warning is found and promoted, we want to be able to see
  // it as such.
  else if (m_listdata[item].Find("error:") != wxNOT_FOUND  
           || m_listdata[item].Find("warnings being treated as errors") != wxNOT_FOUND) {
    return &error_attr;
  }
  return &reg_attr;
}
 
int IdeTranscript::OnGetItemImage(long item) const
{
  if ( item < 0 ) return -1;
  else if ( m_listdata.IsEmpty())  return -1;
  // 140711  02-27-2012 MEM need to flag warning: too!
  else if ( m_listdata[item].Find(" Warning ") != wxNOT_FOUND 
      || m_listdata[item].Find(" warning ") != wxNOT_FOUND
			|| m_listdata[item].Find(" warning: ") != wxNOT_FOUND) return 0;
  else if ( m_listdata[item].Find(" Error ") != wxNOT_FOUND 
			|| m_listdata[item].Find(" error ") != wxNOT_FOUND) return 1;  
  return -1;
}

int IdeTranscript::OnGetItemColumnImage(long item, long  ) const
{
   if ( item < 0 ) return -1;
  else if ( m_listdata.IsEmpty())  return -1;
  // 140711  02-27-2012 MEM need to flag warning: too!
  else if ( m_listdata[item].Find(" Warning ") != wxNOT_FOUND 
			|| m_listdata[item].Find(" warning ") != wxNOT_FOUND
      || m_listdata[item].Find(" warning: ") != wxNOT_FOUND) return 0;
  else if ( m_listdata[item].Find(" Error ") != wxNOT_FOUND 
			|| m_listdata[item].Find(" error ") != wxNOT_FOUND) return 1;  
  return -1;
}

wxString IdeTranscript::OnGetItemText(long item, long ) const 
{
   // wxLogMessage( wxT("IdeTranscript::OnGetItemText (%d,%d)"), item, col  );
  if ( item < 0 ) return wxEmptyString;
  if ( m_listdata.IsEmpty()) return wxEmptyString;
  return m_listdata[item];
}
 
int IdeTranscript::OnAppendItemText(const wxString &incoming, bool checkForErrors, bool ensureVisible) 
{
  int num = m_listdata.Add (incoming);
  //  wxLogMessage( wxT("IdeTranscript::OnAppendItemText(%s) added at %d "), incoming.c_str(), num );
  if ( checkForErrors && !incoming.IsEmpty()) 
  {
      if ( incoming.Find(" Warning:") != wxNOT_FOUND 
				|| incoming.Find(" warning:") != wxNOT_FOUND) return m_warn++;
      // 140711  02-27-2012 MEM make sure we count the library not loading as an error!
      else if  ( incoming.Find(" Error:") != wxNOT_FOUND 
        || incoming.Find(" Fail to load library") != wxNOT_FOUND 
        || incoming.Find(" error:") != wxNOT_FOUND)  return m_error++;
      else if(incoming.Find(" Error 1") != wxNOT_FOUND)
      {
        // 140711  02-27-2012 MEM a little more complicated. We need to count Error 1 
        // if we only had warnings as the warnings get promoted to errors and we get an Error 1
        // this way users will see that there is an Error they need to deal with.
        m_error = m_error > 0 ? m_error : 1;
        return m_error;
      }
	}
  SetItemCount(num+1);
  if(ensureVisible)
  {
    EnsureVisible(num);
  }
  RefreshItem(num);

  return num;
}

void IdeTranscript::ClearList() 
{
  if (!m_listdata.IsEmpty()) 
    {
      m_listdata.Clear();
      SetItemCount(0);
       m_warn = 0;
       m_error = 0;
    }
}


/** decode_file_line take a string and checks it to see if there
    is a file.ext or file.ext:line: embeded in it.
    @param  str string to check
    @param  filename is the returned file name
    @return 0-N if there is a filename embedded, wxNOT_FOUND if 
    it can not detect any filenames in the string.
*/
int IdeTranscript::decode_file_line ( const wxString &str, wxString& filename, const wxString & buildPathStr ) 
{
  int linenumber = 0;

  // cheap and easy test, take the 1st token in the line and determine
  // if its a file.ext or file.ext:line: 
  wxStringTokenizer tkz(str, wxT(" ")); 
  while ( tkz.HasMoreTokens() ) 
    { 
      wxString token = tkz.GetNextToken();  // process token here 
      int num_dots = token.Find ( '.' ); // are there any '.'s in the token 
      if ( num_dots != wxNOT_FOUND ) // may have an .ext ...
	{
	  // whatever is before it maybe a base filename
	  wxString maybe_filename = token.BeforeLast('.'); 
	  wxString maybe_ext = token.AfterLast('.');
	  int num_colon = maybe_ext.Find ( ':' ); // are there any ':'s in the token
	  if ( num_colon != wxNOT_FOUND ) // it may have a line number ...
	    {
	      wxString maybe_line = maybe_ext.AfterFirst(':');
        //    maybe_line.Replace( ":", "", true ); // replaced this with the BeforeFirst below MEM 127109
        maybe_line = maybe_line.BeforeFirst(':'); // and chop off any trailing :
	      linenumber = atoi( maybe_line.c_str() ); // no brain conversion 
	      maybe_ext = maybe_ext.BeforeFirst(':'); // and chop off :number:
 	    }
	  filename = maybe_filename + "." + maybe_ext;
	  wxFileName guess = filename; // see if this file is valid ...
	  
	  // For a diagnostic, we only get a relative path, so we
	  // need to set full file path such that double-clicking on errors
	  // will navigate to the correct file and line number  164350 RM
	  if (EV_CURTP->IsBoardDiagnostic())
	  {
          std::string dirPath = EV_CURTP->GetDir();
          int pos = dirPath.find(".una");
          if (pos != string::npos)
          {
              // EV_CURTP->GetDir() returns more than just the directory for some reason
              // it also includes the <name>.una at the end.
              // Find last '/' so we can remove the <name.una> portion
              int slashPos = dirPath.find_last_of('/');
              dirPath.erase(slashPos+1, string::npos);
              guess.Clear();
              guess.Assign(dirPath + filename);
              filename = guess.GetFullPath();             
          }
	  }
    else if (!buildPathStr.IsEmpty())
    {
      try
      {
        fs::path buildPath = static_cast<const char *>(buildPathStr);
        fs::path path = static_cast<const char *>(filename);
        fs::path newPath = fs::canonical(path, buildPath);
        if (fs::exists(newPath))
          guess = filename = newPath.string();
      }
      catch(std::exception&) {}
    }
	  
	  if (guess.IsOk() && guess.IsFileReadable() )
	    {
	      if ( !OnlySourceFlag() ) 
		return linenumber;
	      else if ( OnlySourceFlag() && evm_is_source_file(filename) ) // 125984
		return linenumber;
	    }
 	}
    } 

  filename = str;
  return wxNOT_FOUND;
}

bool IdeTranscript::SearchString(wxFindDialogEvent& event)//AA.
{
  int evFlags = event.GetFlags();

  int dir = (evFlags & TT_FR_DOWN) == 0 ;
  bool whole_word = ( evFlags & TT_FR_WHOLEWORD) != 0 ;
  bool csen = (evFlags & wxFR_MATCHCASE) != 0;
  bool wrap = (evFlags & TT_FR_WRAP) != 0;
  bool regex = (evFlags & TT_FR_REGEXP) != 0;
  bool sel_lines = (evFlags & TT_FR_SELECTEDLINES) != 0;

  int firstSelItem = 0;

  if (sel_lines)
  {
    if (m_bFirstTime)
    {
      m_bFirstTime = false;
      firstSelItem = -1;
      if(sel_lines){
        m_selItem.clear();
        int count = GetItemCount();
        for(int i = 0; i<count;++i)
        {
          if((GetItemState(i, wxLIST_STATE_SELECTED) & wxLIST_STATE_SELECTED)!=0)
            m_selItem.push_back(i);
        }
        if(m_selItem.empty())
          return false;
        
      }
    }
  }else{
    m_selItem.clear();
  }


  wxString findString =  event.GetFindString();

  if(firstSelItem == 0) {//firstSelItem == -1 only at first search in selection
    firstSelItem = GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
  }  

  int beginItem=wxNOT_FOUND;
  
  if ( firstSelItem != wxNOT_FOUND) {
    beginItem = firstSelItem;
  }
  else {
    if (sel_lines){
      if(m_selItem.empty())
          return false;
    }else{
      beginItem = GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_FOCUSED);
      if ( beginItem == wxNOT_FOUND)
        return false;
    }
  }

  int foundItem;
  if (sel_lines)
  {
    if(m_selItem.empty())
      foundItem = wxNOT_FOUND;
    else
    foundItem = FindInSelection(beginItem, findString, 
                                      dir, whole_word, csen, wrap, sel_lines, regex);
  }
  else{
    foundItem = FindItemR(beginItem, findString, 
                                      dir, whole_word, csen, wrap, sel_lines, regex);
  }

  if( foundItem == wxNOT_FOUND)
  {
    wxBell();
    TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();
    wxString strInfo = "There are no more matches.";
    dlg->SetInfoString(strInfo);
  }
  else
  {
    EnsureVisible(foundItem);

    //deselect all
    int n = GetItemCount();
    for (int i = 0; i < n; i++)
        SetItemState(i,0,wxLIST_STATE_SELECTED);
    //select found item
    SetItemState(foundItem,wxLIST_STATE_SELECTED,wxLIST_STATE_SELECTED);//Select(foundItem);
    SetItemState(foundItem,wxLIST_STATE_FOCUSED,wxLIST_STATE_FOCUSED);
  }
  return(true);
}

int IdeTranscript::FindInSelection(signed int start, const wxString& str, int dir, 
                             bool whole_word, bool csen, bool wrap, bool sel_lines, bool regex )
{
  if (str.empty())
      return wxNOT_FOUND;

  wxString findString = str;
  wxRegEx re;
  if (regex)
  {
    FindHelper::ConstrRegex(re, findString, csen, whole_word);
  }

  if(!csen)    
    findString = str.Upper();

  vector<int>::iterator it;
  for( it = m_selItem.begin(); it != m_selItem.end();++it)
    if(start <= *it)
    {
      break;
    }

  if(start == -1) {//first time look in selection block
    wxString itemText = GetItemText(*it);

    if(!csen)
      itemText = itemText.Upper();

    bool bFind = FindHelper::StrMatch ( itemText, findString,
                                     whole_word, csen, regex?&re:NULL);
    if(bFind)
       return *it;
  }

  vector<int>::iterator itStart = it;
  while ( GetNextFindItemInSel(it, dir, wrap) )
  {        
    if(it == itStart)
      return wxNOT_FOUND;

    wxString itemText = GetItemText(*it);

    if(!csen)
      itemText = itemText.Upper();

    bool bFind = FindHelper::StrMatch ( itemText, findString,
                                     whole_word, csen, regex?&re:NULL);
    if(bFind)
       return *it;
  }

  return wxNOT_FOUND;
}

signed int IdeTranscript::FindItemR(signed int start, const wxString& str, int dir, 
                             bool whole_word, bool csen, bool wrap, bool sel_lines, bool regex )
{
    if (str.empty())
        return wxNOT_FOUND;

    wxString findString = str;
    wxRegEx re;
    if (regex)
    {
      FindHelper::ConstrRegex(re, findString, csen, whole_word);
    }

    
    if(!csen)    
      findString = str.Upper();
    
    int pos = (int)start;
    if (pos < 0)
        pos = 0;

    int count = GetItemCount();

    int i = pos;
    int start_item = pos;
    while ( GetNextFindItem(i, dir, wrap, count) )
    {        
      if(i == start_item)
        return wxNOT_FOUND;

      wxString itemText = GetItemText(i);
        
      if(!csen)
        itemText = itemText.Upper();

      bool bFind = FindHelper::StrMatch ( itemText, findString,
                                     whole_word, csen, regex?&re:NULL);
      if(bFind)
         return i;

    }

    return wxNOT_FOUND;
}

bool IdeTranscript::GetNextFindItem(int& pos, int dir, bool wrap, int count)
{
  if (dir==0)
  {
    pos++;
    if (pos >= count)
    {
      if (wrap)
        pos = 0;
      else
        return false;
    }
  }
  else
    if (dir==1)
  {
    pos--;
    if (pos < 0)
    {
      if (wrap)
        pos = count - 1;
      else
        return false;
    }
  }

  return true;
}

bool IdeTranscript::GetNextFindItemInSel(vector<int>::iterator& itSel, 
                                         int dir, bool wrap)
{
  if (dir==0)
  {
    ++itSel;
    if (itSel == m_selItem.end())
    {
      if (wrap)
        itSel = m_selItem.begin();
      else
        return false;
    }
  }
  else
    if (dir==1)
  {
    if ( itSel == m_selItem.begin())
    {
      if (wrap)
        itSel = m_selItem.end()--;
      else
        return false;
    }
    else --itSel;
  }

  return true;
}

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically. Use it or get vtable
    issues linking.
 */
IMPLEMENT_DYNAMIC_CLASS(FindInFilesDocument, ewDocument)
IMPLEMENT_DYNAMIC_CLASS(FindInFilesView, ewView)

 
FindInFilesDocument::FindInFilesDocument() :
  ewDocument(),
  m_frame(NULL)   ///< frame
{ 
}

size_t FindInFilesDocument::Traverse(wxDir& theDir, wxDirTraverser& sink, wxDialog* cancelDialog, int flags) 
{
   ::wxSafeYield(cancelDialog);

    // the total number of files found
    size_t nFiles = 0;

    if(!cancelDialog->IsShown())
    {
      return 0;
    }
    // the name of this dir with path delimiter at the end
    wxString prefix = theDir.GetName();
    wxString message = wxString::Format(wxT("Checking files in %s"), prefix.IsEmpty()?wxT("unknown"):prefix.c_str());
    UnisonSetStatusText(message, 0);

    prefix += wxFILE_SEP_PATH;

    // first, recurse into subdirs
    if ( flags & wxDIR_DIRS )
    {
        wxString dirname;
        for ( bool cont = theDir.GetFirst(&dirname, wxEmptyString, wxDIR_DIRS | (flags & wxDIR_HIDDEN) );
              cont;
              cont = cont && theDir.GetNext(&dirname) )
        {
            const wxString fulldirname = prefix + dirname;

            switch ( sink.OnDir(fulldirname) )
            {
                default:
                    wxLogMessage(wxT("unexpected OnDir() return value") );
                    // fall through

                case wxDIR_STOP:
                    cont = false;
                    break;

                case wxDIR_CONTINUE:
                    {
                        wxDir subdir;

                        // don't give the error messages for the directories
                        // which we can't open: there can be all sorts of good
                        // reason for this (e.g. insufficient privileges) and
                        // this shouldn't be treated as an error -- instead
                        // let the user code decide what to do
                        bool ok;
                        do
                        {
                            wxLogNull noLog;
                            ok = subdir.Open(fulldirname);
                            if ( !ok )
                            {
                                // ask the user code what to do
                                bool tryagain;
                                switch ( sink.OnOpenError(fulldirname) )
                                {
                                    default:
                                        wxLogMessage(wxT("unexpected OnOpenError() return value") );
                                        // fall through

                                    case wxDIR_STOP:
                                        cont = false;
                                        // fall through

                                    case wxDIR_IGNORE:
                                        tryagain = false;
                                        break;

                                    case wxDIR_CONTINUE:
                                        tryagain = true;
                                }

                                if ( !tryagain )
                                    break;
                            }
                        }
                        while ( !ok );

                        if ( ok )
                        {
                            nFiles += Traverse(subdir, sink, cancelDialog, flags);
                            if(!cancelDialog->IsShown())
                            {
                              return 0;
                            }
                        }
                    }
                    break;

                case wxDIR_IGNORE:
                    // nothing to do
                    ;
            }
        }
    }

    // now enum our own files
    if ( flags & wxDIR_FILES )
    {
        flags &= ~wxDIR_DIRS;

        wxString filename;
        bool cont = theDir.GetFirst(&filename, wxEmptyString, flags);
        while ( cont )
        {
            wxDirTraverseResult res = sink.OnFile(prefix + filename);
            if ( res == wxDIR_STOP )
                break;
            nFiles++;

            cont = theDir.GetNext(&filename);
        }
    }

    return nFiles;
}

size_t FindInFilesDocument::CheckDirectory(wxDir& theDir, wxDirTraverser& sink, wxDialog* cancelDialog, int flags)
{
 ::wxSafeYield(cancelDialog);

  // the total number of files found
  size_t nFiles = 0;

  if(!cancelDialog->IsShown())
  {
    return 0;
  }
  // the name of this dir with path delimiter at the end
  wxString prefix = theDir.GetName();
  wxString message = wxString::Format(wxT("Checking files %s"), prefix.IsEmpty()?wxT("unknown"):prefix.c_str());
  UnisonSetStatusText(message, 0);

  prefix += wxFILE_SEP_PATH;

  // now enum our own files
  if ( flags & wxDIR_FILES )
  {
      flags &= ~wxDIR_DIRS;

      wxString filename;
      bool cont = theDir.GetFirst(&filename, wxEmptyString, flags);
      while ( cont )
      {
          wxDirTraverseResult res = sink.OnFile(prefix + filename);
          if ( res == wxDIR_STOP )
              break;
          nFiles++;

          cont = theDir.GetNext(&filename);
      }
  }
  return nFiles;
}

FindInFilesView::FindInFilesView()
  : ewView(),
    m_frame(NULL),
    m_editor(NULL)
{ 
  // wxLogMessage( wxT("FindInFilesView ctor") ); 
 
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  m_frame = (wxAuiNotebook *) wxWindow::FindWindowById (IDE_CONSOLEFARM );
  if (m_frame && frame)
    {
      m_editor = new IdeFileResults ( m_frame, IDE_FIFOUTPUT, wxDefaultPosition, wxDefaultSize,  
                                    wxLC_REPORT | wxLC_NO_HEADER | wxLC_VIRTUAL,frame->GetDocManager()  );

      m_editor->Connect( -1, wxEVT_CONTEXT_MENU, wxContextMenuEventHandler( FindInFilesView::OnContextMenu), NULL, this );
      m_editor->Connect( -1, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( FindInFilesView::OnCommand), NULL, this ); // 125984
      SetWindow(m_editor);
      if (m_editor) 
			m_frame->AddPage ( m_editor, "Searching in Files...", true ); //, m_settings.GetBool("/Aui/AddPageSelect") );
      // 134144 03-17-2011 MEM 
      if(frame){frame->MakeConsoleVisible();}

    }

  m_frame->Refresh();
 
  if (frame && frame->GetAui()) 
    frame->GetAui()->Update(); // and make sure its all done.

  m_frame->Update();

} 

FindInFilesView::~FindInFilesView() 
{ 
  m_frame = NULL; 
  m_editor= NULL; 
} 

// edit event handlers
void FindInFilesView::OnCommand (wxCommandEvent &event )
{
  if ( event.GetId() == wxID_COPY )
    {
      // make an array string of the list control contents
      wxString mycontents;
      IdeFileResults *mylist = GetEditor();
      if (mylist)
    	{
    	  int nn =0, num = mylist->GetItemCount();
    	  for ( nn=0; nn<num; nn++)
    	    {
    	      mycontents.Append ( mylist->GetItemText(nn) );
    	      mycontents.Append ( "\n" );
    	    }
    	}
      
      // now stuff this into the paste buffer
      if(wxTheClipboard->Open())
    	{ 
    	  // This data objects are held by the clipboard,  
    	  // so do not delete them in the app. 
    	  wxTheClipboard->SetData( new wxTextDataObject( mycontents ) ); 
    	  wxTheClipboard->Close(); 
    	}     
    }  
  event.Skip(); // let the docmanager handle this event
}

bool FindInFilesView::OnCreate(ewDocument *, signed int )
{
  return true;
}
 
bool FindInFilesView::OnClose(bool )
{
  return true;
} 
 
void FindInFilesView::ChangeAuiTitle( const wxString &str )  ///< for aui gui changes
{   // lookup just wtf this things is...
  // wxAuiNotebook* ctrl = (wxAuiNotebook*)m_editor->GetParent();
  if ( m_frame ) // && GetWindow() != NULL )
    {
      int page = m_frame->GetPageIndex(m_editor);
      if ( page >= 0 )
	{
	  m_frame->SetPageText ( page, str );
	}
    }
}

void FindInFilesView::ShowContextMenu(const wxPoint &pos ) // 125984
{
  wxMenu menu;
  menu.SetTitle (_T("FindInFiles"));
  menu.Append( wxID_COPY, _T("Copy"));
  m_editor->PopupMenu(&menu, pos.x, pos.y);
}

void FindInFilesView::OnContextMenu(wxContextMenuEvent& event) // 125984
{
  wxPoint point = event.GetPosition();
  
  // If from keyboard
  if(point.x == -1 && point.y == -1)
    {
      wxSize size = GetEditor()->GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else
    {
      point = GetEditor()->ScreenToClient(point);
    }
  
  ShowContextMenu(point);
}


FindInFilesDocument::~FindInFilesDocument() 
{
  // make sure the process is shut down
  m_frame = NULL;
}

 
// wxSTD ostream& FindInFilesDocument::SaveObject(wxSTD ostream& stream)
// wxSTD istream& FindInFilesDocument::LoadObject(wxSTD istream& stream)

bool FindInFilesDocument::OnSaveDocument(const wxString& )
{
  return false;
}

bool FindInFilesDocument::OnOpenDocument(const wxString& )
{
  UpdateAllViews();
  return true;
}

bool FindInFilesDocument::OnCreate(const wxString& WXUNUSED(path), signed int userflags)
{
  if (GetDocumentTemplate()->CreateView(this, userflags))
    return true;
  else
    return false;
}

bool FindInFilesDocument::OnUserFlags( signed int )
{
  return true;
}

bool FindInFilesDocument::IsModified(void) const
{
  return false;
}

void FindInFilesDocument::Modify(bool mod )
{
  ewDocument::Modify(mod);
}

void FindInFilesDocument::SetFrame ( IdeFrame *frame )
{
  m_frame = frame;
}


BEGIN_EVENT_TABLE (IdeFileResults, wxListCtrl)
  EVT_LIST_ITEM_ACTIVATED( wxID_ANY, IdeFileResults::OnListDClick) 
  EVT_SET_FOCUS( IdeFileResults::OnFocusWindow)  // who has the ewDocView focus?
END_EVENT_TABLE ()
  
IMPLEMENT_CLASS(IdeFileResults, wxListCtrl)
  
IdeFileResults::IdeFileResults(wxWindow *parent,
			     const wxWindowID id,
			     const wxPoint& pos,
			     const wxSize& size,
			     signed int style, 
			      ewDocManager *dman )
  : wxListCtrl (parent, id, pos, size, style ),
    m_listdata (),
    m_docmgr(dman),
  m_view (NULL)
{
   InsertColumn(0, "File Results" );
   SetColumnWidth(0, 1024);
}

IdeFileResults::~IdeFileResults()
{
  if (!m_listdata.IsEmpty()) 
    m_listdata.Clear();
  m_docmgr = NULL;
}



void IdeFileResults::OnListDClick(wxListEvent &event )
{
  wxString mystr;
  int nn = decode_file_line ( GetItemText(event.m_itemIndex), mystr );
  if ( nn != wxNOT_FOUND && m_docmgr )
    {
      m_docmgr->CreateDocument( mystr, NULL, wxDOC_SILENT, nn );   
    }
}
 
 
wxListItemAttr *IdeFileResults::OnGetItemAttr(long) const 
{
  return NULL;
}
 
int IdeFileResults::OnGetItemImage(long) const
{
   return -1;
}

int IdeFileResults::OnGetItemColumnImage(long , long  ) const
{
  return -1;
}


wxString IdeFileResults::OnGetItemText(long item, long ) const 
{
   // wxLogMessage( wxT("IdeFileResults::OnGetItemText (%d,%d)"), item, col  );
  if ( item < 0 ) return wxEmptyString;
  if ( m_listdata.IsEmpty()) return wxEmptyString;
  return m_listdata[item];
}
 
int IdeFileResults::OnAppendItemText(const wxString &incoming ) 
{
  wxString outgoing = incoming;  
  outgoing.Replace(  "\n", "", true );
  outgoing.Replace(  "\r", "", true );
  int num = m_listdata.Add (outgoing  );
  //  wxLogMessage( wxT("IdeFileResults::OnAppendItemText(%s) added at %d "), incoming.c_str(), num );
  SetItemCount(num+1);

  //tasatrya, SPR153866, 24/09/2014
  wxClientDC dc(this);
  int iNewLength = outgoing.Length() * dc.GetCharWidth();
  if (GetColumnWidth(0) < iNewLength)
  {
    SetColumnWidth(0, iNewLength);
  }

  return num;
}

void IdeFileResults::ClearList() 
{
  if (!m_listdata.IsEmpty()) 
    {
      m_listdata.Clear();
      SetItemCount(0);
    }

  //tasatrya, SPR153866, 24/09/2014
  SetColumnWidth(0, 1024);
}

void IdeFileResults::OnFocusWindow( wxFocusEvent & ) 
{ 
  //   wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  //   wxLogMessage( wxT("IdeFileResults::OnFocusWindow(%s) %s (%s)"),
  // 		(event.GetEventType() == wxEVT_SET_FOCUS ) ? "SET_FOCUS" : "KILL_FOCUS",
  // 		eventobject ? (eventobject->GetName().IsEmpty() ?
  // 			       "None" : eventobject->GetName().c_str()) : "nix",
  // 		eventobject ? eventobject->GetClassInfo()->GetClassName(): "None"
  // 		);
}

/** decode_file_line take a string and checks it to see if there
    is a file.ext or file.ext:line: embeded in it.
    @param  str string to check
    @param  filename is the returned file name
    @return 0-N if there is a filename embedded, wxNOT_FOUND if 
    it can not detect any filenames in the string.
*/
int IdeFileResults::decode_file_line ( const wxString &str, wxString& filename ) 
{
  int linenumber = 0;
  
  // cheap and easy test, take the 1st token in the line and determine
  // if its a file.ext or file.ext:line: 
  wxStringTokenizer tkz(str, wxT(" ")); 
  while ( tkz.HasMoreTokens() ) 
    { 
      wxString token = tkz.GetNextToken();  // process token here 
      int num_dots = token.Find ( '.' ); // are there any '.'s in the token 
      if ( num_dots != wxNOT_FOUND ) // may have an .ext ...
	{
	  // whatever is before it maybe a base filename
	  wxString maybe_filename = token.BeforeLast('.'); 
	  wxString maybe_ext = token.AfterLast('.');
	  int num_colon = maybe_ext.Find ( ':' ); // are there any ':'s in the token
	  if ( num_colon != wxNOT_FOUND ) // it may have a line number ...
	    {
	      wxString maybe_line = maybe_ext.AfterFirst(':');
        //    maybe_line.Replace( ":", "", true ); // replaced this with the BeforeFirst below MEM 127109
        maybe_line = maybe_line.BeforeFirst(':'); // and chop off any trailing :
	      linenumber = atoi( maybe_line.c_str() ); // no brain conversion 
	      maybe_ext = maybe_ext.BeforeFirst(':'); // and chop off :number:
 	    }
	  filename = maybe_filename + "." + maybe_ext;
	  wxFileName guess = filename; // see if this file is valid ...
	  if (guess.IsOk() && guess.IsFileReadable() )
	    return linenumber;
 	}
    } 
  filename = str;
  return wxNOT_FOUND;
}



BEGIN_EVENT_TABLE ( IdePsList, wxListCtrl)
  EVT_LIST_ITEM_SELECTED( wxID_ANY,    IdePsList::OnListSelected)
  EVT_LIST_ITEM_DESELECTED( wxID_ANY,  IdePsList::OnListSelected)
  EVT_LIST_ITEM_ACTIVATED( wxID_ANY,   IdePsList::OnListDClick) 
END_EVENT_TABLE ()

IMPLEMENT_CLASS( IdePsList, wxListCtrl )

IdePsList::IdePsList (wxWindow *parent,
		      const wxWindowID id,
		      const wxPoint& pos,
		      const wxSize& size,
		      signed int style )
  : wxListCtrl (parent, id, pos, size, style ),
    m_listdata () 
{
  InsertColumn(0, "ps" );
  SetColumnWidth(0, 2048);
}

IdePsList::~IdePsList()
{
  if (!m_listdata.IsEmpty()) 
    m_listdata.Clear();
}

void IdePsList::OnListSelected(wxListEvent& )
{
}

void IdePsList::OnListDClick(wxListEvent &event )
{ 
  wxListItem xinfo;
  
  xinfo.SetId( event.m_itemIndex ); // set the index
  xinfo.SetColumn(0); // set the duration column
  xinfo.SetMask( wxLIST_MASK_TEXT ); // enable GetText()
  GetItem(xinfo); // get the item from the list 

  //  int nn = decode_pid_line ( xinfo.GetText() );
  //  wxLogMessage(wxT(" IdePsList::OnListDClick string = %s line %d "), 
  // 	        xinfo.GetText().c_str(), nn ); 
  //  if ( nn != wxNOT_FOUND && m_docmgr )
  //  {
  //     m_docmgr->CreateDocument( mystr, wxDOC_SILENT, nn );   
  //  }
  
}

wxString IdePsList::OnGetItemText(long item, long ) const 
{
  if ( item < 0 ) return wxEmptyString;
  if ( m_listdata.IsEmpty()) return wxEmptyString;
  return m_listdata[item];
}

int IdePsList::OnAppendItemText(const wxString &incoming ) 
{
  int num = m_listdata.Add (incoming);
    SetItemCount(num+1);
  return num;
}

wxListItemAttr * IdePsList::OnGetItemAttr(long ) const 
{
  return NULL;
}

void IdePsList::ClearList() 
{
  if (!m_listdata.IsEmpty()) 
    {
      m_listdata.Clear();
      SetItemCount(0);
    }
}

int IdePsList::decode_pid_line ( const wxString &str ) 
{
  int pidnumber = 0;
  
  // cheap and easy test, take the 1st token in the line and determine
  // if its a file.ext or file.ext:line: 
  wxStringTokenizer tkz(str, wxT(" ")); 
  while ( tkz.HasMoreTokens() ) 
    { 
      wxString token = tkz.GetNextToken();  // process token here 
      pidnumber = atoi( token.c_str() ); // no brain conversion 
      return pidnumber;
    }
  return 0;
}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
