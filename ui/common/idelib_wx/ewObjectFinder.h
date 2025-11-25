/*
** Copyright (C) LTX 2007
**               ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: ewObjectFinder.h
** Created: May 10, 2007
*/

 
#ifndef EWOBJECTFINDER_H
#define EWOBJECTFINDER_H

#ifndef _WX_IMAGE_H_
#include <wx/image.h>
#endif
#ifndef _WX_ARTPROV_H_
#include <wx/artprov.h>
#endif
#ifndef _WX_UTILSH__
#include <wx/utils.h>
#endif
#ifndef _WX_LOG_H_
#include <wx/log.h>
#endif
#ifndef _WX_BUTTON_H_BASE_
#include <wx/button.h>
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
//! wxWidgets headers
#include <wx/wxprec.h>
#include <wx/config.h>   // configuration support
#include <wx/filedlg.h>  // file dialog support
#include <wx/string.h>   // strings support
#include <wx/treectrl.h>
#include <wx/textctrl.h>
#include <wx/combo.h>
#include <wx/combobox.h>
#include <wx/choicdlg.h>
#include <wx/dcmemory.h>
#include <wx/sizer.h>
#include <UNO_TestGroup.hxx>

#ifndef UTL_APPLICATIONLIBRARY_H
#include <UTL_ApplicationLibrary.h>
#endif
#ifndef EVO_EXTERNALREF_HXX
#include <EVO_ExternalRef.hxx>
#endif

#define AppLibConfigModeAll 0
#define AppLibConfigModeDebug AppLibConfigModeAll+1

//this file is needed to make the wxArray work
#include "wx/dynarray.h"
WX_DECLARE_OBJARRAY( BaseSymbol*, ewBaseSymbolArray ); // use Detach NOT Remove

/**
 * Given a string array of the type names, ewFindObjectName2 displays the object 
 * finder dialog for the user to choose an object. 
 * 
 * @param parent     suitable parent for the object finder dialog
 * @param types      string array of type names
 * @param objectlist The user's selection(s) go into this string array.
 * @param creationAllowed
 *                   tells the object finder whether to enable the New button
 * @param multiSelect
 *                   tells the object finder whether to allow multiple selection.
 * 
 * @return Number of selected items. -1 if user clicked cancel
 */

/////////////////////////////////////////////////////////////////////////////////////
//                            Generic Object support
/////////////////////////////////////////////////////////////////////////////////////

int ewFindObjectName2( wxWindow * parent, const wxArrayString& types, wxArrayString& objectlist, 
					   const wxString& seed, bool creationAllowed, bool multiSelect, bool forceTMResultRetVal = false); // in ewObjectFinder.cpp
BaseSymbol * ewObjectFactory(wxString& name, ev_type target_type, const wxString& subflow= wxEmptyString);
BaseSymbol* ewInheritTestGroup(wxString& name, const wxString& inheritFrom, const wxString& subflow= wxEmptyString);
int ewFindFilteredObjectName( wxWindow * parent, const wxString& arrytypes,wxArrayString& filteredList,
                              wxArrayString& objectlist, const wxString& seed);

#ifdef UNUSED_IDE_LIB_CODE
wxString ewObjectToTypeName (const wxString & ); //given an obj, get the ev type, then convert to string.
#endif // UNUSED_IDE_LIB_CODE
ev_type ewGetTypeFromString ( const wxString &name );
void ewGetArrayOfNames(ev_type obj_type, wxArrayString& objnamelist);
void ewGetInheritableChoices(UNO_TestGroup*tgroup, wxArrayString& objnamelist);
bool ewIsReadOnly(BaseSymbol*bs); // 147751 MEM 2013-04-22 

ev_type ewGetType(BaseSymbol *bs); // returns bs->GetType unless it's a EV_SHARED_FLOWNODE in which case, it must be a testgroup
#ifdef UNUSED_IDE_LIB_CODE
ev_type ewIsObject ( const wxString & ); // is name an existing enVision object
#endif // UNUSED_IDE_LIB_CODE
ev_type ewObjectType ( const wxString & ); // type of an existing enVision object
ev_type ewObjectType ( BaseSymbol * bs );
int ewObjectNames (wxArrayString& , ev_type ); // get the names of this type object 
UNO_TestGroup * ewGetTestGroupFromName(const wxString& name);
wxString ewObjectTypeName ( ev_type ); // ev_type name
wxString ewGenerateName ( ev_type ); // auto-generate a unique name for this ev_type
bool ewIsEvType(ev_type the_type); // 135783 2011-08-02 MEM is the_type in the ev_type range?
ev_type ewTemplateevType ( const wxString & ); // template description to ev_type
bool ewSafeDestructor (BaseSymbol *nunu); 
// 118487 object browser
int ewSystemEvtype ( ev_type which ); // object type the user doesnt need,want to see
bool ewRenameBasesymbol( BaseSymbol *bs, wxString& new_name ); // rename object returns new_name.IsSameAs(bs->GetName())
BaseSymbol * ewBaseStatusObjToBaseSymbol(BaseStatusObj* obj);
int ewBaseSymbolIndex(ewBaseSymbolArray& obj_list,BaseSymbol*bs);

// in order to clone something, you have to cast from the base symbol to its class
BaseSymbol * cloneFactory(wxString& name, BaseSymbol* clonee);

wxString ewConvertPath(wxString& fullname, wxString& fromPath, bool makeRelative);

/// there are a few problem objects that we don't support fully. This function lets
/// us manage them in one place.
bool ewIsEvtypeSupported(ev_type which);
#ifdef UNUSED_IDE_LIB_CODE
wxString ShowBooleanChoices(void);
#endif // UNUSED_IDE_LIB_CODE
/////////////////////////////////////////////////////////////////////////////////////
//                            TestGroup (any kind) support
/////////////////////////////////////////////////////////////////////////////////////
bool ewAllowsTestGroup(const wxArrayString& types, bool bIncludeCTestGroups = true); //144853  MEM 2012-09-27 updated so we know what's included
bool ewIsATestGroup(const wxArrayString& types);// true if either kind of testgroup
bool ewIsATestGroup(ev_type type);// true if either kind of testgroup
bool ewIsATestGroup(const BaseSymbol * bs); // true if either kind of testgroup
bool ewIsATestGroup(const wxString& type, bool bIncludeCTestGroups = true);
bool ewIsAConcurrentTestGroup(const BaseSymbol * bs);
wxString ewGetDisplayTypeName(ev_type type); // returns TestGroup, ConcurrentTestGroup or ewObjectTypeName
void ewConvertTypeStrings(wxArrayString& type_strings); // Convert Test/ConcurrentTest to TestGroup/ConcurrentTestGroup
wxString ewConvertTypeString(const wxString& type_value);
BaseSymbol* ewExtractTestGroup(BaseSymbol*bs); // MEM 2012-04-16 SPR 142201 Returns NULL if bs doesn't contain a TestGroup/ConcurrentTestGroup

/////////////////////////////////////////////////////////////////////////////////////
//                            external reference support
/////////////////////////////////////////////////////////////////////////////////////
/// present the external reference finder dialog
EVO_ExternalRef * ewFindExternalRef(wxWindow * parent,  bool creationAllowed);

/// Gets all of the external references currently loaded. Returns an allocated array of
/// base symbol objects if sucessful, otherwise returns NULL.
/// NOTE: Caller is responsible for delete[]ing the allocated array
BaseSymbol** ewGetExtRefObjects(int& num_allocated, int filter);
wxString ewGetExtRefName(EVO_ExternalRef * ext);
wxString ewGetExtRefFullName(EVO_ExternalRef * eref);
BaseSymbol *ewLookupExtRef ( const char *filename );
EVO_ExternalRef * NewExternalRefDialog(wxWindow *parent);
void ewGetExternalRefContents(EVO_ExternalRef* eref, ewBaseSymbolArray& obj_list, bool recursive = true);

// calling function MUST have semaphore before calling this.
bool ewIsExternalRefType(EVO_ExternalRef * eref, EVO_ExternalRef::ExternalRefType theType);
/////////////////////////////////////////////////////////////////////////////////////
//                            client message queue support
/////////////////////////////////////////////////////////////////////////////////////
#include <deque>

class ClientMessageRecord
{
  time_t time_stamp;
  BaseSymbol * objectPtr;
  int16 message1;
  int16 message2;
  int16 message3;
  int16 message4;
  int16 message5;

public:
  ClientMessageRecord(time_t tm, BaseSymbol*ptr, int16 m1, int16 m2, int16 m3, int16 m4, int16 m5)
  : time_stamp(tm), objectPtr(ptr), message1(m1), message2(m2), message3(m3), message4(m4), message5(m5) {}

  virtual ~ClientMessageRecord()
  {
   // fprintf(stderr, "~ClientMessageRecord\n");
  }

  BaseSymbol * GetData(int16& m1, int16& m2, int16& m3, int16& m4, int16& m5) 
  { m1 = GetMessage1(); m2 = GetMessage2(); m3 = GetMessage3(); m4 = GetMessage4(); m5 = GetMessage5(); return objectPtr;}
  time_t GetTimeStamp() {return time_stamp;}
  int16 GetMessage1() {return message1;}
  int16 GetMessage2() {return message2;}
  int16 GetMessage3() {return message3;}
  int16 GetMessage4() {return message4;}
  int16 GetMessage5() {return message5;}

  void SetMessage1(int16 msg1) {message1 = msg1;}// 135815 MEM 2012-07-20
  void SetMessage2(int16 msg2) {message2 = msg2;}// 135815 MEM 2012-07-20

  BaseSymbol * GetBaseOjbectPtr() {return objectPtr;}  // 131474
  bool Matches(ClientMessageRecord * other);

};


extern std::deque<ClientMessageRecord*> clientMessages;
extern std::deque<ClientMessageRecord*> destroyMessages;  // 131474
/////////////////////////////////////////////////////////////////////////////////////



enum {
  EVOBJ_NAME_COL = 0,
  EVOBJ_TYPE_COL
};

#define EVOBJ_NAME_WIDTH 120
#define EVOBJ_TYPE_WIDTH 100

class ObjectTypeFilter;

// ----------------------------------------------------------------------------
// evObjectDialog: a dialog with a master list and a slave list [ok] and [cancel] buttons
// ----------------------------------------------------------------------------
class evMultiListDialog : public wxDialog
{
 protected:

  wxImageList *m_imagelist;
  wxArrayInt  *m_sparseIconList; // sparsely populated list to match the imagelist
							  	 // it uses the mini enums as indices and returns the 
								 // index into m_imagelist where that icon is found

  wxListCtrl *m_objects; // list widget that tracks the object instances
  wxButton *m_new_button;
  wxListCtrl * m_filter;
  wxTextCtrl *m_searchFilterText;

  bool m_creation_allowed; // if true, then allow creation of new objects
  bool m_ignore_notify; // so we don't update during mapping... wx listctrl API sucks

  wxArrayString _allowed_types; // these are what the dialog is allowed to display

  // becareful using this array. When selections change, the listctrl fires off
  // the OnSelection message which modifies this array. You should turn on IgnoreNotify, 
  // make a copy of the array, use it, and then turn off IgnoreNotify when you're finished.
  wxArrayString _selected_types; // these are the filtered allowed

  bool DoRegexFilter(const wxString& objectName);
 public:
  evMultiListDialog (wxWindow* parent, 
			wxWindowID id, 
			const wxString& title, 
			bool creationAllowed = true,
			bool multiSelect = true,
            const wxPoint& pos = wxDefaultPosition, 
			const wxSize& size = wxDefaultSize, 
			signed int style = wxDEFAULT_DIALOG_STYLE, 
			const wxString& name = "evMultiListDialog");

  virtual ~evMultiListDialog() {}
  void OnResize(wxSizeEvent& event);
  
  void OnDClick(wxListEvent& event); // select object name, close dialog

  virtual void SetIgnoreNotify(bool ignore) { m_ignore_notify = ignore;}
  virtual bool IsNotifyIgnored() { return m_ignore_notify;}
  
  virtual wxListCtrl * GetObjectsPtr ( ){return m_objects;}
  virtual wxListCtrl * GetFilterPtr ( ){return m_filter;}
  virtual wxButton* GetNewButton( ) { return m_new_button;}

  virtual int GetSelectedObjectNames(wxArrayString& arry);

  // accessors for the allowed object types
  virtual void SetAllowedTypeString(const wxArrayString& arrytypes);
  virtual wxArrayString & GetAllowedTypeString() {return _allowed_types;}

  // accessors for the selected object types
  virtual wxArrayString & GetSelectedTypeStrings() {return _selected_types;}
  virtual void SetSelectedTypeStrings(const wxArrayString& selection);

  virtual void FinalizeColumns();

  DECLARE_CLASS(evMultiListDialog)
  DECLARE_EVENT_TABLE()

};

class evFilteredObjectDialog : public evMultiListDialog
{
 protected:

   wxArrayString _filterObjectList; // list passed in by caller.

   void init(const wxArrayString& arrytypes);

 public:

  evFilteredObjectDialog (wxWindow* parent, 
      wxWindowID id, 
      const wxString& title, 
      const wxString& arrytypes,
      const wxArrayString& filterObjectList,
      const wxPoint& position = wxDefaultPosition,
      const wxSize& size = wxDefaultSize, 
      signed int style = wxDEFAULT_DIALOG_STYLE, 
      const wxString& name = "FilteredObjectFinder");

  void OnSelection(wxListEvent& event); // select object name

  virtual void MapDialog(const wxString& seed = wxEmptyString);

  void OnTextUpdate(wxCommandEvent& event);

  DECLARE_CLASS(evFilteredObjectDialog)
  DECLARE_EVENT_TABLE()
};

class evObjectDialog : public evMultiListDialog
{
 protected:

  bool forceTMResultRetVal;

  void updateAllowedSelections();
  void init(const wxArrayString& arrytypes, const wxArrayString& selectedtypes);

 public:
  evObjectDialog (wxWindow* parent, 
			wxWindowID id, 
			const wxString& title, 
			const wxArrayString& arrytypes,
			const wxArrayString& selectedtypes,
			bool creationAllowed = true,
			bool multiSelect = true,
            const wxPoint& pos = wxDefaultPosition, 
			const wxSize& size = wxDefaultSize, 
			signed int style = wxDEFAULT_DIALOG_STYLE, 
			const wxString& name = "ObjectFinder");


  void OnSelection(wxListEvent& event); // select object name
  void OnButtonClick(wxCommandEvent& event);
  virtual void DoNewButton(); // so derived classes can enjoy the event system

  void OnTextUpdate(wxCommandEvent& event);

  virtual void MapDialog(const wxString& seed = wxEmptyString);

  bool GetForceTMResultRetVal()
  {
    return forceTMResultRetVal;
  }
  void SetForceTMResultRetRval(bool inputVal)
  {
      forceTMResultRetVal = inputVal;
  }

  DECLARE_CLASS(evObjectDialog)
  DECLARE_EVENT_TABLE()

};

class evExtRefDialog : public evObjectDialog
{
private:
  BaseSymbol ** m_objnamelist;

public:
  evExtRefDialog (wxWindow* parent, 
			const wxArrayString& arrytypes,
			const wxArrayString& selectedtypes,
			bool creationAllowed = true,
      const wxPoint& pos = wxDefaultPosition, 
			const wxSize& size = wxDefaultSize, 
			signed int style = wxDEFAULT_DIALOG_STYLE, 
			const wxString& name = "ExtRefFinder");

  ~evExtRefDialog();
  virtual void MapDialog(BaseSymbol * base_seed = NULL);
  virtual void FinalizeColumns();
  // returns text in column 1 (i.e, Path)
  virtual int GetSelectedObjectNames(wxArrayString& arry);
  virtual EVO_ExternalRef * GetSelectedExternalRef();
  virtual void DoNewButton(); // so derived classes can enjoy the event system

  void OnTextUpdate(wxCommandEvent& event);


  DECLARE_CLASS(evExtRefDialog)
  DECLARE_EVENT_TABLE()
};


class NewObjectDialog : public wxDialog
{
protected:
  BaseSymbol* _selected_bs; // if user creates an object, this will be the pointer to it
  BaseSymbol* objectFactory(wxString& name, wxString& typeStr, const wxString& subflow = wxEmptyString);
  void updateSubFlowControls();

public:
    NewObjectDialog(wxWindow *parent,
                      const wxString& message,
                      const wxString& caption,
					  const wxArrayString& types,  
					  const wxString& type_value = wxEmptyString,					  
                      const wxPoint& pos = wxDefaultPosition);

    void SetValue(const wxString& val);
    wxString GetValue() const { return m_type_value; }

    void SetTypeSelection(int sel);
    int GetTypeSelection() const { return m_type_selection; }
	wxString GetTypeStringSelection() {return  m_object_type->GetStringSelection();}

	void SetTemplateSelection(int sel);
	int GetTemplateSelection() const { return m_temp_selection; }
	const wxString GetTemplateStringSelection() {return (m_template)? m_template->GetStringSelection() : wxT("");}

  virtual void SetCreatedBaseSymbol(BaseSymbol*bs){_selected_bs = bs;}
  virtual BaseSymbol * GetCreateBaseSymbol() {return _selected_bs;}

  // SubFlowName setter and getter (used if the new object is a TestGroup or a ConcurrentTestGroup otherwise m_subflow_textctrl is NULL)
  virtual wxString GetSubFlowName() { return m_subflow_value;}
  virtual void SetSubFlowName(const wxString& name) { if (m_subflow_textctrl){ m_subflow_textctrl->ChangeValue(name);}}

    // implementation only
  void OnOK(wxCommandEvent& event);
  void OnButtonClick(wxCommandEvent& event);
  void OnCombo(wxCommandEvent& event);
  void TextUpdated(wxCommandEvent& event);


protected:
    static wxString m_lastUsed;

    wxButton * m_ok_button; // needed to grey out when we can't create something.
    wxTextCtrl *m_textctrl;
    wxString    m_type_value;
	wxString    m_temp_value;

	wxButton   *m_preview;
    wxButton   *m_advanced;

    wxComboBox *m_object_type;
    wxComboBox *m_template;

    int         m_type_selection;
	wxString	m_type_StringSelection;

	int         m_temp_selection;
	wxString	m_temp_StringSelection;

  // Not always initialized!
  wxString m_subflow_value;
  wxTextCtrl * m_subflow_textctrl;
  wxButton *m_findSubflowButton;

  // 144853  MEM 2012-09-27 TestGroup inheritance
  wxString m_inherit_value;
  wxTextCtrl * m_inherit_textctrl;
  wxButton *m_findInheritButton;

    virtual wxComboBox *createCombo(const wxArrayString& choices, const wxString& seed = wxEmptyString);
    void DoChoice();

private:
    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(NewObjectDialog)
    DECLARE_NO_COPY_CLASS(NewObjectDialog)
};


/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/
#endif
