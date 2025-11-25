/////////////////////////////////////////////////////////////////////////////
// Name:        findHtmlWindow.hxx
// Purpose:     wxHtmlWindow with find capability sample
// Author:      JimMarlowe_of_mars@yahoo.com
// Copyright:   (c) JimMarlowe_of_mars
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#ifndef findhtmlwindow_hxx
#define findhtmlwindow_hxx

#ifndef _WX_IMAGE_H_
#include "wx/image.h"
#endif
#ifndef _WX_SYSOPT_H_
#include "wx/sysopt.h"
#endif
#ifndef _WX_HTMLWIN_H_
#include "wx/html/htmlwin.h"
#endif
#ifndef _WX_HTMLPREP_H_
#include "wx/html/htmlproc.h"
#endif
#ifndef _WX_FS_INET_H_
#include "wx/fs_inet.h"
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
#ifndef _WX_UTILSH__
#include "wx/utils.h"
#endif
#ifndef _WX_FINDREPLACEDLG_H_
#include "wx/fdrepdlg.h" 
#endif

/** 
Class to provide lookup between a count and a wxHtmlCell.

This class contains a lookup from a count to a wxHtmlCell, 
the count is calculated from a complete walk of the wxHtmlWindow's
nested linked lists data structures. All wxHtmlCell 
pointers are const, as not to allow changes in the observed
wxHtmlWindow. This class is use by the SearchVisitor.
 */
class SearchProxy
{
 private :
  int m_handle;             ///< the count for the target wxHtmlCell
  const wxHtmlCell *m_cell; ///< the target wxHtmlCell
   
  /** hide these constructors, operators */
  SearchProxy& operator = (const SearchProxy& ) { return *this; }
  SearchProxy(const SearchProxy& ) { }
  
 public:
  /** Constructor, with defaulted arguments */
  SearchProxy ( int handle = -1, const wxHtmlCell *cell=NULL ) 
    : m_handle(handle),
      m_cell(cell)							 
  { 
  }
  
  /** SearchProxy destructor, dreferences contained pointer */
  virtual ~SearchProxy() 
  { 
    m_handle = -1;
    m_cell = NULL;
  }
  
  /** returns count */
  int get_handle() const { return m_handle; }
  /** returns const wxHtmlCell pointer */
  const wxHtmlCell *get_cell() const { return m_cell; }
  /** set the count  */
  void set_handle ( int handle ) { m_handle = handle; }
  /** sets the wxHtmlCell pointer */
  void set_cell ( const wxHtmlCell *cell ) { m_cell = cell; }
};

#ifdef UNUSED_IDE_LIB_CODE
/** 
Class to search for strings in a wxHtmlWindow.


representation of an operation to be performed on the elements of a 
    wxHtmlWindow. Operations work without changing the composition or
    elements of the wxHtmlWindow. */
class SearchVisitor
{
 private :
  const wxHtmlCell *m_head;  ///< start of the loaded wxhtmlwindow page
  SearchProxy m_whereami;    ///< search result
  /** hide these constructors, operators */
  SearchVisitor& operator = (const SearchVisitor& ) { return *this; }
  SearchVisitor(const SearchVisitor& ) { }

 public :
  /** Constructor, with the defaulted argument */
  SearchVisitor ( const wxHtmlCell *head = NULL );
  virtual ~SearchVisitor (); ///< destructor to dereference pointers.
  /** 
  Start of a searching session.
  @param head is the start of the currently loaded html document. This pointer is cached, and is used to restart the search if the document is changed while searching.
  */
  void SetSearchStart (const wxHtmlCell *head = NULL ); 
  /** 
  performs the searching action.
  @param str is the string to search for.
  @param casesens is a flag to indicate if the search is case sensitive.
  @return 0 for no match, 1 indicates a match has been found
  */
  int SearchHtml ( wxString str, int casesens ); 
  /**
  returns the resulting wxHtmlCell pointer of the latest search 
  @return the const wxHtmlCell pointer
  */
  const wxHtmlCell *GetSearchResult();
  /**
  Clears out the search operation. The next search will start at the
  beginnig of the document.
  */
  void ResetSearch();
  /**
  Determine if we are searching a specific document 
  @param head is the pointer to the head of a document.
  @return true if searching is being done on the passed in document
  */
  int IsSearching(const wxHtmlCell *head); // are we searching
};
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
/** 
Example derived wxHtmlWindow with searching.

This derived wxHtmlWindow class has a search
capability added to it. No other changes were
made to the class. 
There are some issues with the search technique
used, html tables can not be searched because
the data strucure used to implement them is does
not provide access to the contents once created.
Also custom wxHtmlCell may not be searchable if 
they do not implement the ConvertToText() interface.

It also will not search a document from loaded
from SetPage().
*/
class findHtmlWindow : public wxHtmlWindow
{
  DECLARE_EVENT_TABLE()
 public:
 
  /** constructor, which initilizes the new search object */
  findHtmlWindow(wxWindow *parent, 
		 wxWindowID id = -1, 
		 const wxPoint& pos = wxDefaultPosition, 
		 const wxSize& size = wxDefaultSize, 
		 long style = wxHW_DEFAULT_STYLE, 
		 const wxString& name = "findhtmlWindow");
   
  /**
  Public API to perform a search.
  
  This method will provive the Find and Find Again functionality.
  @param str is the string to search for.
  @param casesen is a flag to indicate if the search is case sensitive.
  @param action if set will scroll to and hilight the wxHtmlCell where
  the match was found. 
  @return 0 for no match, 1 indicates a match has been found
  */
  int FindString ( wxString str, int casesen, int action );
  /**
  Public API to reset a search.
  
  This method will clear all settings of the search, so the 
  next search will start at the beginning of the document.
  */
  void ResetSearch();
  /** 
     to fix jumping back to the beginning of the document
     when the control is resized - from bobmanc, wxForum
  */
  void OnSize(wxSizeEvent& event); 
  
 protected:
  
  /**
  Protected method to hilight a wxHtmlCell in a html document. 
  This function uses the internal selection mechanism, so any 
  previously selected text in the ductment will be unselected.
  @param cell is the wxHtmlCell to hilight
  */
  void Hilight ( const wxHtmlCell *cell );
 /**
  Protected method to scroll to a wxHtmlCell in a html document. 
  @param cell is the wxHtmlCell to scroll to. If the cell is not
  visible, the document will be scrolled to make it visible.
  */
  void ScrollTo ( const wxHtmlCell *cell );
  /**
  The search object that provides the search functionality. 
  It is protected because the host wxHtmlWindow needs some
  interaction with the search object outside of the public
  api 
  */
  SearchVisitor sv;
  
 private:
  
  DECLARE_NO_COPY_CLASS(findHtmlWindow)
};
#endif // UNUSED_IDE_LIB_CODE



#endif // findhtmlwindow_hxx

