//================================================================
// BlockServant - this is the base class for object adapter class.
// though we prefer the term "gates of hell"... VG
//================================================================
#pragma once

#include <string>
#include <vector>
#include <deque>
#include <UIInterchange.h>

class BlockNotify;
class UnisonBlockBase;

// pick your clearing abilities
enum bsclear
{
  BSClearAll,
  BSClearAttr,
  BSClearChoices,
  BSClearGeometry,
  BSClearCells,
  BSClearCellStrings,
  BSClearWarnings
};


//================================================================
// BlockServant - base class for the servant class.
//================================================================
class BlockServant  // servant base class
{
 protected:
  UnisonBlockBase *m_parent;      // pointer to parent container
  std::string m_name;             // data token to handle as a name
  int m_handle;                   // unique handle for servant view
  std::vector <UIAttr*> m_attrs;   // persistant attribute dictionary
  std::vector <UIChoice*> m_choices; // persistant choices dictionary
  std::string m_response;         // accumulated response string
  std::string m_onchange;         // what to update when the servants data changes 149542

  virtual void generate_response ( const std::string & ) { } 
  void clear_attrs();  // clears vector and deletes objects
  void clear_choices();

 public:
  BlockServant( UnisonBlockBase *, const std::string &name );
  virtual ~BlockServant();  
  UnisonBlockBase *GetParent() const;
  void SetHandle ( int val ) { m_handle = val; }
  int GetHandle() const; 
  const std::string &GetName() const; // return token
  void SetOnChange( const std::string & ); // string of change directives 149542
  const std::string &GetOnChange() const; // return change directives string 149542
  
  virtual void Create( const std::string &name ); // create and preset
  virtual void Clear(bsclear clr = BSClearAll ); // clear presets
  
  // attribute and choices dictionary
  virtual int NumAttrs() const; // number of attrs in dictionary 
  virtual int AddAttr ( UIAttr * );   // adds an attr to dictionary
  virtual UIAttr *GetAttr ( int indx );  // returns attr from index
  virtual UIAttr *GetAttrByHandle ( int handle );  // returns attr from handle
  virtual int NumChoices() const; // number of choices in dictionary 
  virtual int AddChoice ( UIChoice * );   // adds an choice to dictionary
  virtual UIChoice *GetChoice ( int handle );  // returns choice from handle
  
  // string access into servants
  virtual int SetAdapterString ( const std::string & );  // send string into servant
  virtual int GetAdapterString(std::string & ); // get string from servant
  virtual void CommandInit() { } // got initialize command
  virtual void CommandRead( int r1, int c1, int r2, int c2 ) { } // got read command
  virtual void CommandUpdate(){ } // got update command

  //report contents
  virtual void DebugDump( const std::string & );  // report
  
};



//================================================================
// BlockItemServant - base class for a single item servant class.
//================================================================
class BlockItemServant : public BlockServant  // servant for a single item
{
 protected:
  int m_item_attr;  // attr for item
  int m_selected;   // what index is selected
  int m_enabled;    // enabled
  int m_warn;       // warning
  std::string m_string; // string
  std::string m_expr;   // expr/commandline string
  std::string m_tip;    // tooltip string

 public:
  BlockItemServant( UnisonBlockBase *, const std::string &datatoken);
  ~BlockItemServant();  
  
  virtual void Create( const std::string &datatoken ); // create and preset  
  virtual void Clear(bsclear clr = BSClearAll ); // clear presets
  
  // attribute mapping
  virtual void SetItemAttr( int attr_handle );
  virtual int GetItemAttr();
  
  // string access
  virtual int SetItemString( const std::string & ); // set string
  virtual int SetItemExpr( const std::string & ); // set expr string
  virtual int SetItemTip( const std::string & ); // set tooltip string
  virtual int SetItemString( const char * ); // set string pointer
  virtual int SetItemExpr( const char * ); // set expr string pointer
  virtual int SetItemTip( const char * ); // set tooltip string pointer

  virtual int GetItemString( std::string & ); // get string
  virtual int GetItemExpr( std::string & ); // get expr string
  virtual int GetItemTip( std::string & ); // get tooltip string
  
  // selection
  virtual void SetSelection ( int ); // sets selection state
  virtual int GetSelection () const;  // returns selection state

  // string access into adapter
  virtual int SetAdapterString ( const std::string & );  // send string into adapter
  virtual int GetAdapterString( std::string & ); // get string from adapter

  virtual void SetEnable ( int val );
  virtual int GetEnable() const;

  virtual void SetWarn ( int val );
  virtual int GetWarn() const;
 
  //report contents
  virtual void DebugDump( const std::string & );  // report
};



//================================================================
// BlockListServant - base class for a list servant class.
//================================================================
class BlockListServant : public BlockServant  // servant for a table view 
{
 protected :
  int m_list_rows, m_list_cols;      // how big the list should appear
  std::vector <int> m_col_widths;      // persistant col widths for multicolumn lists
  std::vector <int> m_row_heights;     // persistant row heights
  int m_list_attr;                     // base attr for the entire list
  std::vector <int> m_row_attrs;       // row attr handles, if required 
  std::vector <int> m_selected;        // what indexes are selected
  std::vector <int> m_warn;            // what indexes have warnings
  std::vector <uiRcString> m_strings;  // what indexes have strings
  std::vector <uiRcString> m_exprs;    // what indexes have expr/commandline strings
  std::vector <uiRcString> m_tips;     // what indexes hand tooltip strings

  int IndexRCString ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCExpr ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCTip ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist

 public:
  BlockListServant(UnisonBlockBase *, const std::string &datatoken);
  ~BlockListServant();  
  virtual void Create( const std::string &datatoken ); // create and preset
  virtual void Clear(bsclear clr = BSClearAll ); // clear presets
 
  // model extents
  virtual int GetNumberRows() const;
  virtual int GetNumberCols() const;

  // row and column sizing
  virtual void SetColWidth ( int, int );
  virtual void SetRowHeight ( int, int );
  virtual int GetColWidth ( int );
  virtual int GetRowHeight ( int );

  // row and column mapping conversions 
  virtual int ListRow(int list_row); // list to object row index conversion
  virtual int ListCol(int list_col); // list to object col index conversion 
  virtual int ObjectRow(int obj_row); // object to list row index conversion
  virtual int ObjectCol(int obj_col ); // object to list col index conversion 
  virtual bool List2ObjectCoords(int list_row, int list_col, int& obj_row, int& obj_col);
  
  // attribute mapping
  virtual void SetListAttr( int attr_handle );
  virtual void SetListRowAttr( int list_row, int attr_handle );
  virtual void SetListCellAttr( int list_row, int list_col, int attr_handle );
  virtual int GetListAttr();
  virtual int GetListRowAttr( int list_row);
  virtual int GetListCellAttr( int list_row, int list_col=0 );
 
  // string access
  virtual int SetListCellString( int list_row, int list_col, const std::string & ); // set string
  virtual int SetListCellExpr( int list_row, int list_col, const std::string & ); // set expr string
  virtual int SetListCellTip( int list_row, int list_col, const std::string & ); // set tooltip string
  virtual int GetListCellString( int list_row, int list_col, std::string & ); // get string
  virtual int GetListCellExpr( int list_row, int list_col, std::string & ); // get expr string
  virtual int GetListCellTip( int list_row, int list_col, std::string & ); // get tooltip string

  // selection
  virtual void SetSelection ( int list_row, int val=1 ); // sets selection to row, all else cleared 
  virtual int GetSelection ( std::vector <int> & );  // returns vector of selections
  
  //warned
  virtual void SetWarn ( int list_row, int val=1 ); // sets selection to row, all else cleared 
  virtual int GetWarn ( std::vector <int> & );  // returns vector of selections

  // string access into adapter
  virtual int SetAdapterString ( const std::string & );  // send string into adapter
  virtual int GetAdapterString( std::string & ); // get string from adapter

  //report contents
  virtual void DebugDump( const std::string & );  // report
};

 
//================================================================
// BlockTableServant - base class for a table servant class.
//================================================================
class BlockTableServant : public BlockServant // servant for a table view 
{
 protected :
  std::vector <int> m_col_widths;     // persistant col widths
  std::vector <int> m_row_heights;    // persistant row heights
  int m_table_attr;                   // base attr for the entire table
  std::vector <int> m_col_attrs;      // col attr handles, if required
  std::vector <int> m_row_attrs;      // row attr handles , if required 
  int m_model_rows, m_model_cols;     // how big the table should appear
  std::vector <uiRcInt> m_cell_attrs; // define individual cell attrs
  std::vector <uiRcInt> m_selected;   // what indexes are selected
  std::vector <uiRcInt> m_enabled;    // what indexes are enabled
  std::vector <uiRcInt> m_warn;       // what indexes have warnings
  std::vector <uiRcString> m_strings; // what indexes have strings
  std::vector <uiRcString> m_exprs;   // what indexes have expr/commandline strings
  std::vector <uiRcString> m_tips;    // what indexes hand tooltip strings
  int m_table_combo;                   // base combo for the entire table
  std::vector <int> m_col_combos;      // col combo handles, if required
  std::vector <int> m_row_combos;      // row combo handles , if required 
  std::vector <uiRcInt> m_cell_combos; // define individual cell combos


  // string access into adapter
  virtual int SetAdapterString ( const std::string & );  // send JSON formatted string into adapter
  virtual int GetAdapterString( std::string & ); // get JSON formatted string from adapter
  
  // vector flatteners
  int IndexRCAttr ( int rr, int cc );  // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCSelection ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCEnable ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCWarn ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCString ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCExpr ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCTip ( int rr, int cc ); // returns the index to the target r,c, -1 if it doesnt exist
  int IndexRCCombo ( int rr, int cc );  // returns the index to the target r,c, -1 if it doesnt exist

 public:
  BlockTableServant(UnisonBlockBase *, const std::string &datatoken);
  ~BlockTableServant();  
  virtual void Create( const std::string &datatoken ); // create and preset
  virtual void Clear(bsclear clr = BSClearAll ); // clear presets
  
  // model extents
  virtual int GetNumberRows() const;
  virtual int GetNumberCols() const;
  
  //  row and column sizing
  virtual void SetColWidth ( int, int );
  virtual void SetRowHeight ( int, int );
  virtual int GetColWidth ( int );
  virtual int GetRowHeight ( int );
  
  // row and column mapping conversions 
  virtual int TableRow(int table_row); // table to object row index conversion
  virtual int TableCol(int table_col); // table to object col index conversion 
  virtual int ObjectRow(int obj_row); // object to table row index conversion
  virtual int ObjectCol(int obj_col ); // object to table col index conversion 
  virtual bool Table2ObjectCoords(int table_row, int table_col, int& obj_row, int& obj_col);
  
  // attribute mapping
  virtual void SetTableAttr( int attr_handle );
  virtual void SetTableRowAttr( int table_row, int attr_handle );
  virtual void SetTableColAttr( int table_col, int attr_handle );
  virtual void SetTableCellAttr( int table_row, int table_col, int attr_handle );
  virtual int GetTableAttr();
  virtual int GetTableRowAttr( int table_row);
  virtual int GetTableColAttr( int table_col );
  virtual int GetTableCellAttr( int table_row, int table_col );

  // combo mapping
  virtual void SetTableCombo( int combo_handle );
  virtual void SetTableRowCombo( int table_row, int combo_handle );
  virtual void SetTableColCombo( int table_col, int combo_handle );
  virtual void SetTableCellCombo( int table_row, int table_col, int combo_handle );
  virtual int GetTableCombo();
  virtual int GetTableRowCombo( int table_row);
  virtual int GetTableColCombo( int table_col );
  virtual int GetTableCellCombo( int table_row, int table_col );
  
  // string access
  virtual int SetTableCellString( int table_row, int table_col, const std::string & ); // set string
  virtual int SetTableCellExpr( int table_row, int table_col, const std::string & ); // set expr string
  virtual int SetTableCellTip( int table_row, int table_col, const std::string & ); // set tooltip string
  virtual int SetTableCellString( int table_row, int table_col, const char * ); // set string pointer
  virtual int SetTableCellExpr( int table_row, int table_col, const char * ); // set expr string pointer
  virtual int SetTableCellTip( int table_row, int table_col, const char * ); // set tooltip string pointer
  virtual int GetTableCellString( int table_row, int table_col, std::string & ); // get string
  virtual int GetTableCellExpr( int table_row, int table_col, std::string & ); // get expr string
  virtual int GetTableCellTip( int table_row, int table_col, std::string & ); // get tooltip string
  
  // selection
  virtual void SetSelection ( int table_row, int table_col ); // sets selection to rc, all else cleared 
  virtual void AddSelection ( int table_row, int table_col ); // adds rc to selection, if multiple select, otherwise does set.
  virtual int GetSelection ( std::vector <uiRcInt> & );  // returns vector of selections

  // enable
  virtual void SetEnable ( int table_row, int table_col, bool ena ); // sets rc enable 
  virtual void AddEnable ( int table_row, int table_col ); // adds enable 
  virtual int GetEnable ( std::vector <uiRcInt> & );  // returns vector of enables
  
  virtual void SetWarn ( int table_row, int table_col, int war ); // sets rc warning 
  virtual int GetWarn ( std::vector <uiRcInt> & );  // returns vector of warnings

  //report contents
  virtual void DebugDump( const std::string & );  // report
};


//================================================================
// BlockNotify - servant to tool notification class.
//================================================================
#define BLOCK_SENDER_ID     2012
#define BLOCK_MESSAGE_START 2012

class BlockNotify
{
 protected :
  UnisonBlockBase *m_parent;  // who holds and forwards the notifications
  virtual int SendEvent( const block_notify_data_field & );

 public :
  BlockNotify( UnisonBlockBase * );
  ~BlockNotify();
  int Notify ( short int p1, short int p2= -1, short int p3 = -1, short int p4 = -1 );
  int NotifyCustom ( short int p1, short int p2, short int p3, short int p4,
		      short int p5, short int p6, short int p7, short int p8 );
  int NotifyString ( short int p1, short int p2, short int p3, short int p4, const std::string & );
  int NotifyStringCustom ( short int p1, short int p2, short int p3, short int p4, 
              short int p5, short int p6, short int p7, short int p8, const std::string & );
};


//================================================================
// UnisonBlockBase - base class for the servant container class.
//================================================================
class UnisonBlockBase 
{
 protected :
  std::string m_name; 
  std::vector <BlockServant*> m_servants;  // vector of servant pointers
  BlockNotify *m_notify;
  deque <std::string> m_notification; // cache of notification strings 
  long m_appid; // notify appid (windowid)
  void *m_appdpy; // notify appid (Display *)

  void ClearServants(); // removes vector and objects

 public:

  /** Constructor. **/
  UnisonBlockBase ( const std::string &name ); 

  /** Destructor **/
  virtual ~UnisonBlockBase ();  
  const std::string &GetName() const { return m_name; }

  // forward token to adapter that will handle it.
  virtual int SetServantS ( std::string name, const std::string & ); 
  virtual int GetServantS ( std::string name, std::string & ); 
  
  virtual void AddServant ( BlockServant * );
  virtual BlockServant *GetServantNumber ( int num );
  virtual BlockServant *GetServantName ( const std::string &name );

  virtual BlockNotify *ObtainNotify(); // may create a notify object
  virtual void SetNotify ( BlockNotify * );
  virtual BlockNotify *GetNotify(); 
  virtual void PushNotifyString ( const std::string & );
  virtual void GetNotifyString ( std::string & );
  virtual int NumNotifyString ();
  virtual void SetAppId ( long );
  virtual long GetAppId () const;
  virtual void SetAppDpy ( void * );
  virtual void *GetAppDpy() const;
  virtual void RegNotify ( long, void * );

  // generic object control
  virtual int NewObject( const std::string & ); 
  virtual int LoadObject( const std::string & );
  virtual int CloneObject( const std::string & ); // sbadalya 151312 03-20-2015
  virtual int UnloadObject();
  virtual int DeleteObject();
  virtual int RenameObject( const std::string & );
  virtual int GetObjectName( std::string & );
  virtual int CommentObject( const std::string & );
  virtual int GetObjectComment( std::string & );
  virtual int RevertObject(); // sbadalya 151322 03-20-2015

  //report contents
  virtual void DebugDump( const std::string & );  // report
};

 
