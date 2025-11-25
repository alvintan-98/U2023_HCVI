/*
** Copyright (C) LTXC 2012
**               ALL RIGHTS RESERVED
** Author: Mylene Marquez
** Module: GeneratedFinders.cpp
** Created: July 18, 2012
*/


 
#ifndef GEN_FINDERS_H
#define GEN_FINDERS_H

#include <ExprFinderMetaData.h>
#include "include/sm_chrptr.hxx"
#include "include/PrimitiveArrays.hxx"
#include "include/BaseSharedObject.hxx"
#include "include/array_typedefs.hxx"


#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif
//this file is needed to make the wxArray work
#include "wx/dynarray.h"
WX_DECLARE_OBJARRAY( wxListCtrl*, ListCtrlArray ); // use Detach NOT Remove

/**
 * Abstract class to provide access to the system by the UI
 */
class FinderContext
{

protected:
  BaseSymbol* _bs;    ///< Pertinent object
  int _which_finder;  ///<index of the associated finder
  ExprFinderMetaData* _finderMetaData;///< pointer the associated meta finder

public:

  /**
   * 
   * @param bs
   * @param which_finder
   */
  FinderContext(BaseSymbol* bs, int which_finder) 
  : _finderMetaData(NULL),_bs(bs),_which_finder(which_finder){}
  virtual ~FinderContext() {}

  // getters of the connections
  virtual ExprFinderMetaData* GetMetaData() { return _finderMetaData;}
  virtual BaseSymbol* GetBaseSymbol() {return _bs;}
  virtual int GetWhichFinder() {return _which_finder;}
  virtual Expr * GetCellExpr() = 0;  ///< gets the expression in question

  // setter of the connection
  virtual void SetMetaData(  ExprFinderMetaData* finderMetaData ) { _finderMetaData = finderMetaData;}

  // system getters - this data comes from the object
  virtual bool ShowsRequiresTestObject() = 0; ///< returns false either have a test object or finder doesn't need it.                                              
  virtual wxString GetTitle();    ///< title string for the dialog
  virtual wxString GetCaption();  ///< caption for the dialog (may be null)
  virtual int GetNumberOfLists();  ///< number of lists this finder has
  virtual ExprFinderListEntryArray* GetListEntries(int which, Expr *expr); ///< get the list's contents
  virtual wxString GetSelectedTitle(); ///< title for the selection text field
  virtual wxString GetSelectedString(); ///< gets the selected string from the object
  virtual wxString ConvertSelectedForSetValue(); ///< some entries need special handling. Let the object do the conversion
  virtual int GetAttributes(int which) const; ///< attributes for Multiple select ect.

  // this only sets the selected item in the list object 
  virtual void SetSelected(int which, wxArrayInt& selectedIndices);

  // check that we have been hooked up
  virtual bool IsValid() {return _finderMetaData != NULL;}
};


class GeneratedFinder : public wxDialog
{
  DECLARE_CLASS(GeneratedFinder)
  DECLARE_EVENT_TABLE()

protected:

  bool m_is_inited; ///< is false until the widgets are created

  bool bIgnoreFillRequest;

  // dialog widgets
  ListCtrlArray m_list_ctrl;   //< array of list control widgets
  wxStaticText * m_selection_title;  
  wxTextCtrl * m_selection_text;  
  wxStaticText * m_caption_text;  

  // connection to the finder
  FinderContext * _finderContext;


  virtual wxArrayInt getSelectedFromList(wxListCtrl * listCtrl); //< helper to get the selected from the widget
  virtual void resizeColumn(wxListCtrl *listCtrl); ///< helper to resize the column as needed
  virtual void debugEntries(int which_list); ///< 

public:
  GeneratedFinder(wxWindow *parent, int theId, FinderContext* finderContext);
  virtual  ~GeneratedFinder() {}

  // helper functions
  virtual void FillList(ExprFinderListEntryArray* list_data, int which_list, wxArrayInt& selectedEntries);
  virtual void HighlightSelectedItems(int which_list, wxArrayInt& selectedEntries);

  virtual wxString ConvertForInput(); ///< gets the converted string from the object and adds quotes as needed

  virtual bool IsValid() { return m_is_inited;} ///<check that we've got widgets
  virtual void DebugDump();

  // event handlers
  void OnListActivated(wxListEvent& event); // user double clicked
  void OnListSelect(wxListEvent& event);
  void OnListDeselect(wxListEvent& event);
  void OnSize(wxSizeEvent& event);  // user resized

};
















#endif //GEN_FINDERS_H

