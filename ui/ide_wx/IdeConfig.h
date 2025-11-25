/*
** Copyright (C) Trillium A Division of LTX 2007
**               ALL RIGHTS RESERVED
** Author: Val  Greene
** Module: IdeConfig.h
** Created: Feb 26, 2007
*/

/** 
    This contains the persistant generic ide settings
*/

#ifndef IDECONFIG_H
#define IDECONFIG_H

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#ifndef TREELISTCTRL_H
#include "treelistctrl.h"
#endif


#ifndef _WX_CONFIG_H_BASE_
#include <wx/config.h> // (to let wxWidgets choose a wxConfig class for your platform)
#endif
#ifndef   _WX_CONFBASE_H_
#include <wx/confbase.h> // (base config class)
#endif
#ifndef   _FILECONF_H
#include <wx/fileconf.h> //(wxFileConfig class)
#endif
#include <wx/grid.h>
#include <wx/propgrid/propgrid.h>

#ifndef SHEET_WORKS_HXX
#include <Sheetworks.h>
#include "mtplib/expr_fundemental_type.hxx"
#include "mtplib/ev_ExprDisplayMode.hxx"
#include "include/expr.hxx"
#include "include/pointer_base.hxx"
#include "mtplib/ev_type.h"
#endif

/// make the wxArray work...
#include "wx/dynarray.h"

class IdeFrame;
class IdeSettings;
bool make_config_options_dialog( IdeFrame *parent ); // returns the return code from the dialog


class IdeConfigAccess : public  LTXConfigAccess
{
  IdeSettings * _parentSettings;
  
public:
  IdeConfigAccess() : _parentSettings(NULL) {}
  ~IdeConfigAccess(){}

  virtual void SetSettings(IdeSettings* settings) {_parentSettings = settings;}
  virtual IdeSettings* GetSettings() {return _parentSettings;}
  virtual wxColour GetColor(int number);
};



// things that are config-able, some items
// may migrate to the test program ?
 
// window placement (wxSize, wxPosition)
// history lists (file, project)
// aui layout (perspective)
// editors in notebooks
// notebook tab selected
// toolbars shown
// toolbar positions
// menu entry states
// key accelerators
// open file positions
// accessory program locations
// tag files
// editor type settings
// specific editor values
// grid column,row values?
// services used? 
// selection ?
// browser(s) view 
// dialog box inputs, settings ?
// focused window
// syntax hilighting settings


// entries can be string, boolean, int and float
// AND there is a sequence dependence for starting up the
// program and appling the config settings (this, of course,
// is an exercise left to the student.) 

 
// keys should be a triplet ? And dynamically expandable
// and should also be automatically pruneable by some means. 
// have volitle (session) settings?


// this is the live value database while the ide is running

 

// an individual setting
class IdeAtom 
{
 protected:
  wxString m_name;           ///< the name of the thing 
  int m_volitle;             ///< session specific?
  wxConfigBase::EntryType m_native_type;  ///< unknown,string,long,double,bool
  signed int m_native_long;        ///< native storage
  double m_native_double;    ///< native storage
  bool m_native_bool;        ///< native storage
  wxString m_native_string;  ///< native storage
  signed int m_edit_long;    // edit value in the config dialog box, so it can be canceled
  double m_edit_double; 
  bool m_edit_bool; 
  wxString m_edit_string;  

 public :
  IdeAtom ( const wxString &name, int voltl, const wxString &defvalue );
  IdeAtom ( const wxString &name, int voltl, signed int defvalue );
  IdeAtom ( const wxString &name, int voltl, double defvalue );
  IdeAtom ( const wxString &name, int voltl, bool defvalue );
  IdeAtom ( const wxString &name, int voltl, wxConfigBase::EntryType dtype );
  virtual ~IdeAtom();
  // API to be used in the ide
  void SetType ( wxConfigBase::EntryType dtype ) { m_native_type = dtype; }
  void SetVolitle( int isvol ) { m_volitle = isvol; }
  void SetName ( const wxString &str ) { m_name = str; }
  void SetString ( const wxString &str ) { m_native_string = str; }
  void SetLong (signed int lval) { m_native_long = lval; }
  void SetDouble ( double dval ) { m_native_double = dval; }
  void SetBool ( bool bval ) { m_native_bool = bval; }
  wxString GetString() { return m_native_string; }
  signed int GetLong() { return m_native_long; }
  double GetDouble() { return m_native_double; }
  bool GetBool() { return m_native_bool; }
  wxString GetName() { return m_name; }
  int GetVolitle() {  return m_volitle; }

  // API for use in the config dialog
  void SetEditString( const wxString &str ) { m_edit_string = str; }
  void SetEditLong (signed int lval) { m_edit_long = lval; }
  void SetEditDouble ( double dval ) { m_edit_double = dval; }
  void SetEditBool ( bool bval ) { m_edit_bool = bval; }
  wxString GetEditString() { return m_edit_string; }
  signed int GetEditLong() { return m_edit_long; }
  double GetEditDouble() { return m_edit_double; }
  bool GetEditBool() { return m_edit_bool; }
  
  void MapAction(); // copy real values into edit values
  void OkAction();  // move edit value into real value 

  wxConfigBase::EntryType GetType() {  return m_native_type; }
};

WX_DECLARE_OBJARRAY( IdeAtom,     // name of the element type in the array
		     appAtoms );  // name of the array type 
		    

class IdeSettings  
{
 protected :
  
  wxFileConfig *pfConfig;
  IdeConfigAccess _configAccess;
  wxArrayString m_color_strings; // used by LookupColorName to get a map into config access
  wxArrayInt m_color_index; // used by LookupColorName to get the index of the color string
  appAtoms m_atoms;
  int m_transaction_count;
  int NameToIndex ( const wxString& atomName );

  // moved the default setup here so that it can be called from either constructors
  void init();
  
 public :
  IdeSettings ( const wxString& appName, 
		const wxString& vendorName = wxEmptyString,
		const wxString& localFilename = wxEmptyString, 
		const wxString& globalFilename = wxEmptyString );

  IdeSettings(); // used for the reset to factory defaults, does not create/reat pfConfig
  ~IdeSettings ();
  int GetTransactionCount() {return m_transaction_count;}
  void IncrementTransactionCount() {m_transaction_count++;}

  wxFileConfig *GetConfig() { return pfConfig; }
  wxString LookupColorName(int number);

  IdeConfigAccess * GetConfigAccess() {return &_configAccess;}
  void UpdateFile();
  int Num();

  int ObtainString ( const wxString &, int, const wxString & );
  int ObtainLong ( const wxString &, int, signed int );
  int ObtainDouble ( const wxString &, int, double );
  int ObtainBool ( const wxString &, int, bool );

  wxConfigBase::EntryType IsOk (const wxString & ); ///< does this setting exist, and what is its type
  wxConfigBase::EntryType IsOk ( int ); ///< does this index exist, and what is its type
  wxString GetName ( int ); ///< return name at this index
  void WriteAtom( wxFileConfig *, int );  ///< write element to config file
  
  void SetString ( const wxString &, const wxString & ); ///< change setting value
  void SetLong ( const wxString &, signed int );  ///< change setting value
  void SetDouble ( const wxString &, double ); ///< change setting value
  void SetBool ( const wxString &, bool ); ///< change setting value
  void SetChoice ( const wxString &, const wxString & ); ///< change combobox value, Case-Sensitive!
  
  wxString GetString ( const wxString & ); ///< returns a string setting
  signed int GetLong ( const wxString & ); ///< returns a long setting
  double GetDouble ( const wxString & ); ///< returns a double setting
  bool GetBool ( const wxString & ); ///< returns a bool setting
  wxString GetAnyString ( const wxString & ); ///< returns any type setting as a string
  wxString GetChoiceString( const wxString &); ///< returns combo box value
  wxString GetColorString( const wxString &); ///< returns wxColor suitable string

  // config dialog API
  void ChangeString ( const wxString &, const wxString & ); ///< change setting value
  void ChangeLong ( const wxString &, signed int );  ///< change setting value
  void ChangeDouble ( const wxString &, double ); ///< change setting value
  void ChangeBool ( const wxString &, bool ); ///< change setting value
  void MapAction();  // open config dialog
  void OkAction();   // ok in config dialog

  // copies the settings from the input settings to the current settings.
  void operator=(IdeSettings&);

  // 129372 post process colors from xdefaults 
  void postProcessXColors ( Display *dpy );
};


                                                                                       
class LTXTreeCtrl : public wxTreeCtrl
{
  DECLARE_EVENT_TABLE()

public:
  LTXTreeCtrl(wxWindow *parent, wxWindowID id = wxID_ANY,
               const wxPoint& pos = wxDefaultPosition,
               const wxSize& size = wxDefaultSize,
               signed int style = wxTR_HAS_BUTTONS | wxTR_LINES_AT_ROOT,
               const wxValidator& validator = wxDefaultValidator,
               const wxString& name = "LTXTreeCtrl");

  virtual void OnSelection(wxTreeEvent& event);

};

// Unison preferences wrapper for the property grid
class UnisonPref : public wxPropertyGrid
{
public:
  // constants
  UnisonPref(wxWindow *parent, wxWindowID id = wxID_ANY,
               	    const wxPoint& pos = wxDefaultPosition,
               	    const wxSize& size = wxDefaultSize,
               	    signed int style = wxPG_DEFAULT_STYLE,
               	    const wxChar* name = wxPropertyGridNameStr )
  : wxPropertyGrid(parent, id, pos, size, style, name)
  {
  }
  /// creates the properties based upon the contents of the settings parameter
  void FillPreferences(IdeSettings * settings);

  /// updates any existing properties to the contents of the settings parameter
  void ResyncPreferences(IdeSettings * settings);

};

/// Unison Preferences dialog
class UnisonPreferences : public wxDialog
{
  DECLARE_EVENT_TABLE()

private:

  UnisonPref *m_propGrid;

public:
  UnisonPreferences(IdeFrame *parent, wxWindowID id, 
	     const wxString& title, const wxPoint& pos = wxDefaultPosition, 
	     const wxSize& size = wxDefaultSize, 
	     signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
	     const wxString& name = "preferencesDlog");

  /// update the edit values in the ide settings
  void OnPropertyGridChange(wxPropertyGridEvent& event);
  /// meant to allow us to validate. This isn't really doing anything since
  /// we have not yet agreed on the contents of the settings.
  void OnPropertyGridChanging(wxPropertyGridEvent& event);

  /// user hit the reset button so grab all 
  void OnReset(wxCommandEvent& event);
  void OnApply(wxCommandEvent& event);
  void OnOk(wxCommandEvent& event);
};

/*
** Local Variables:
** c-file-style: "Ellemtel"
** mode: c
** End:
*/

#endif
