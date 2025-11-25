#ifndef _SUPPORT_DIALOGS_HXX_
#define _SUPPORT_DIALOGS_HXX_

// This file is for support dialogs used in the Pattern Tool

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <Xm/Xm.h>
#include <X11/Intrinsic.h>
#include <Xm/List.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <char_list_xt.hxx>
#include <CacheTable.hxx>
#include <ev_object_finder.hxx>
#include <ev_motif_common.hxx>
#include <evm_multimenu.hxx>
#include <UIInterchange.h>
#ifndef _headerData_hxx_
#include "cajun_json.h"
#endif

#include <Xm/PanedW.h>
#include <Xm/PanedWP.h>

// callbacks to induce an update for a change in these editors
void modifiedDefault(int vector, int nVectorsInserted, int nVectorsDeleted,
		     int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
		     int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg);
void modifiedBackground(int vector, int nVectorsInserted, int nVectorsDeleted,
		     int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
		     int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg);
void validateDefault( const void *cbArg );
void validateBackground ( const void *cbArg );


/** @var SS_CHOICE_STRING, a struct to hold motif combobox definitions */
struct SS_CHOICE_STRING
{
  char **strings;  ///< the array of combo strings
  int num_strings; ///< the number of string
};

// to encode vector cell popup information in non-derived sheets
struct SS_CELL_POPUP  // UDIG
{
  int row;     // cell row origin
  int col;     // cell column origin
  int row1;    // cell row end
  int col1;    // cell column end
  int popup1;  // primary popup index
  int popup2;  // secondary popup index
};



/** MotifChoice is a derivation of the UIChoice
    with includes motif specific encodings fo text
    for the LTXSpreadsheet */
class MotifChoice : public UIChoice
{
public:
  MotifChoice() :  UIChoice(), sheetstrs(NULL) { }
  MotifChoice( const std::string &str  ) :
    UIChoice(str), sheetstrs(NULL) { }
  MotifChoice( const std::string &str, std::vector<std::string> &arr ) :
    UIChoice(str, arr), sheetstrs(NULL) { }
  virtual ~MotifChoice() { delete sheetstrs; sheetstrs = NULL; }

  SS_CHOICE_STRING *sheetstrs;  ///< boondoggle it.
};



#if 0
=======================================
json schemas for know transport objects
=======================================
Note that single characters are used for most
elemental data to keep the size of the string
form of the object to a minimum size.


json attr  ( for item, list, table cells)
{
 "h" = int, handle
 "t" = int, attr type
 "a" = int, text alignment
 "j" = int, text justification
 "o" = int, text orientation
 "m" = int, marker type
 "g" = int, typearg
 "f" = int, fgcolor (text)
 "b" = int, cell bgcolor
 "c" = int, marker color
 "s" = int, span
}

json cell (for both tables and signalheaders )
{
 "a" = int, attr handle       | sh pin (pgid?)
 "c" = int, combo index       | sh bus index/handle
 "d" = string, display string | sh signal name
 "e" = int, enable            | sh hidden
 "s" = int, select            | sh hasSep
 "t" = string, tooltip string
 "v" = string, cmd value string
 "x" = int, row               | sh signal index?
 "y" = int, column            | sh nchars
 "z" = int, another dimension | sh scan chain len
 "w" = int, warning! in non-sh
 "r" = int, sh displayinfo radix information, 149475
}

json header
{
 "d" = string, display string for header name
 "a" = int, header id/handle
 "b" = int, num busses
 "c" = int, num columns
 "f" = string, format err string
 "h" = string, hidden chars
 "n" = int, num signals
 "s" = int, is scan header
 "v" = int, visible cols
 "cells" = [ (array of cell) ], signals list
 "busses" = [ (array of bus) ], bus list
 "dsp" = [ (array of string) ], dspref names
 "sync" = [ (array of string) ], syncref names
}

json bus
{
 "a" = int, signal number?
 "w" = int, workspace start column? --- shouldnt need it
 "d" = int, data start column ?     --- not programmed
 "f" = int, from radix              --- not used anymore
 "t" = int, to radix                --- not used anymore
 "r" = int, radix information, 149475
 "n" = int number of pins in the bus
 "x" = int displayinfo
 "pins" = [ (array of int) ], array of pin pgids in the bus
 "names" = [ (array of strings) ], array of pinnames in the bus, 149475
}

json vecter (as not to confuse it with a std::vector )
{
 "a" = string, after vecter comment string
 "b" = string, before vecter comment string
 "c" = string, vecter comment string
 "d" = string, DSP Ref string
 "h" = string, SignalHeader name
 "i" = string, Index string
 "l" = string, Label(s) string
 "m" = string, Microinstruction string / scan bkg vector name
 "n" = int,    SignalHeader handle
 "s" = string, Sync Ref string
 "v" = string, Vector string
 "w" = string, Waveform Ref string
 "q" = string,  contains the letters of the fields which have changed
}

json validate, sent
{
 "n" = myvector number int
 "h" = headerid int
 "f" = field int
 "s" = check string
}

json validate, returned
{
 "n" = myvector number int
 "f" = vector failed int
 "l" = Label failed int
 "a" = label exists at vector 152895 
 "w" = Waveform Ref failed int
 "m" = Microinstruction failed int
 "d" = string, DSP Ref string
 "s" = string, Sync Ref string
 "v" = string, Vector string
}

json map ( array of insert and delete directives in an updateworkspace )
{
  "i" = int, an insert directive at int vector number
  "d" = int, a  delete directive at int vector number
  "n" = int, the number of vectors to insert or delete
}

json tx ( translate vector from one signal header to another )
{
 "x"  // tool index, int         (i/o)
 "n"  // current shid, int       (i/o)
 "w"  // wftid nanme, string     (i)
 "v"  // aliases,  string        (i/o)
 "f"  // shid to convert to, int (i)
}

json pattern ( base container )
{
  "headers"  = array of header objects
  "vecters"  = array of vecter objects
  "validate" = array of validate objects
  "maps"     = array of map objects
  "domains"  = array of domain group names and domain names
}

json domain ( a domain definition ) 152038
{
  "group" = domain group name string
  "name" =  domain name string
}


json command
{
 "command" = string, command
 "resource" = string, source or destination resource
 "view" = int, unique view of resource
 "domain" = int target domain of intrest
 "domains" = in number of domains
  ... ( varies per command type )
 "onchange" - string, a CSV list of resources to update on change 148535
 "delstart" - int for delete command 148983
 "delend"   - int for delete command 148983
 "delkind"  - int for delete command 148983,  what is being deleted: 0=cell, 1=row, 2=block, 3=column, 4=everything
}

#endif



// cajun JSON 2010-08-04 05:45:05 PDT how do i get the value of UnknownElement?
// If you know the expected type of the element, you can take advantage of
// UnknownElement's cast operator:
//   cont String& strValue = member.element; cout << strValue.Value() << std::endl;
// Note that if you mispredict the type, the operator will throw an exception. If you
// can't predict the type of the object, you'll need to use a visitor.
// See Writer::Write_i(const UnknownElement& unknown) for details. This class has
//a layer of indirection that you will not need, but should still help answer your
//question. http://sourceforge.net/projects/cajun-jsonapi/forums/forum/911680/topic/3795231
// VG has a different solution...
#include <string>
#include <vector>

using namespace std;

#define CJT_UNKNOWN  0
#define CJT_NULL     1
#define CJT_OBJECT   2
#define CJT_ARRAY    3
#define CJT_NUMBER   4
#define CJT_BOOL     5
#define CJT_STRING   6

int getElementType ( const json::UnknownElement& element );
int getMemberType ( const json::Object::Member& member );
void discover_object ( const json::Object::Member& foo );
void discover_number ( const json::Object::Member& foo );
void discover_null ( const json::Object::Member& foo );
void discover_bool ( const json::Object::Member& foo );
void discover_string ( const json::Object::Member& foo );
void discover_array ( const json::Object::Member& foo );
void discover_object ( const json::Object::Member& foo );

// more concise accessors, returns true if successful, fail is false
int get_json_int ( const json::Object &myobj, const std::string &name, int * );
int get_json_str ( const json::Object &myobj, const std::string &name, std::string & );
int get_json_obj ( const json::Object &myobj, const std::string &name, json::Object & );
int get_json_array ( const json::Object &myobj, const std::string &name, json::Array & );

/** transferCell, a structure to move cell data and attributes,
repurposed for signal header signals */
struct transferCell
{
  int x;    ///< x index     | sh signal index
  int y;    ///< y index     | sh nchars
  int z;    ///< z index     | sh scan chain len
  int attr; ///< attr handle | sh pin pgid
  int cmbo; ///< combo index | sh bus index/handle
  int sel;  ///< selected    | sh hasSep
  int ena;  ///< enabled     | sh hidden
  std::string dsply; ///< the displayed string | sh name
  std::string expr; ///< expression string
  std::string tip; ///< tooltip string
  int warn; ///< warning flag
};

/** transferBus, a structure to move sh bus definitions
*/
struct transferBus
{
  int sn;  ///< "a" = signal number?
  int ws;  ///< "w" = workspace start column?
  int ds;  ///< "d" = data start column ?
  int fr;  ///< "f" = from radix
  int tr;  ///< "t" = to radix
  int di;  ///< "r" = display info (radix) ascii=1,binary=2,hex=16 for header spacing, 149475
  int num; ///< "n" =  number of pins in the bus
  std::vector <int> pins; ///< "pins" = array of pin pgids in the bus
  std::vector <std::string> names; ///< "names" = array of pinnames in the bus, 149475
};

/** transferVec, a structure to move vector definitions
 */
struct transferVec
{
  std::string aa; ///< "a" = string, after vecter comment string
  std::string bb; ///< "b" = string, before vecter comment string
  std::string cc; ///< "c" = string, vecter comment string
  std::string dd; ///< "d" = string, DSP Ref string
  std::string hh; ///< "h" = string, SignalHeader name
  std::string ii; ///< "i" = string, Index string
  std::string ll; ///< "l" = string, Label(s) string
  std::string mm; ///< "m" = string, Microinstruction string
  std::string ss; ///< "s" = string, Sync Ref string
  std::string vv; ///< "v" = string, Vector string
  std::string ww; ///< "w" = string, Waveform Ref string
  int nn;         ///< "n" = int,    SignalHeader handle
  int xx;         ///< "x" = int,    Index number
  int qq;         ///< "q" = int,    changed fields flag
};




#ifndef _pt_hxx_
#endif
#ifndef  PatDisp_H
#include <patDisp.hxx>
#endif
#ifndef _patData_hxx_
#include <patData.hxx>
#endif

#include "cap/area/CapArea.h"
#include "UtlObjectFinder.h"

using namespace LTXC;
using namespace Cosmos;

class PatToolApp;
class UIBlock;
class CapItem;
class CapList;
class CapSheet;
class CapPatted;

/** objectfinder servant, rpelaces shared memory access with
    subcap services */
class udig_object_finder
{
protected:
  PatToolApp *m_pta;
  void*                  m_application_data;
  utlObjectFinderDialog* m_finderDialog;

  //
  // cap based mapping callback. simply fills in the list with the
  //  previously set object names
  //
  static void udig_map_cb( Widget, XtPointer client_data, XtPointer );

 public :
  udig_object_finder( Widget parent );
  ~udig_object_finder();

  void* GetApplicationData()            { return  m_application_data; }
  void  SetApplicationData(void* value) { m_application_data = value; }
  void SetPta ( PatToolApp *pta ) { m_pta = pta; }
  PatToolApp *GetPta () const { return m_pta; }
  utlObjectFinderDialog* GetFinderDialog() { return m_finderDialog; }

  void ShowFinder(ev_type type, XtCallbackProc ok_callback);
  void SetObjectNames(const char *objlist);
  void ClearObjectNames();
};

class aliasmap_finder : public ev_object_finder
{
protected:
  PatToolApp *m_pta;

public :
  aliasmap_finder(Widget parent);
  ~aliasmap_finder();

  void SetPta(PatToolApp *pta) { m_pta = pta; }
  PatToolApp *GetPta() const   { return m_pta; }
};

// no semaphore object finder
//void cap_object_finder( ev_type );
//void got_cap_object ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );

/** @enum uiblockAction,  base actions to perform. */
enum uiblockAction
{
  uiblockActionInit,     ///< initialize servant
  uiblockActionCreate,   ///< create servant object (command)
  uiblockActionRead,     ///< retrieve servant object data
  uiblockActionUpdate,   ///< modify servant object data (command)
  uiblockActionDelete,   ///< destroy servant object (command)
  uiblockActionReload,   ///< reload exising content
  uiblockActionLast      ///< end of the line
};


/** UIBlock is the base class for ui servants */
class UIBlock
{
  void set_view_handle();

protected:
  Cosmos::CapArea::Pointer m_cap;  ///< pointer to cap area
  LTXC::Cosmos::Token m_resource_name; ///< what resource we are representing
  int m_view_handle;  ///< which view we are
  std::vector <UIAttr*> m_attrdb; ///< local database of attributes, plugs into CacheCells
  std::vector <UIChoice*> m_choicesdb; ///< local database of choices
  int m_domain;  ///< domain number needed for some blocks
  Widget m_widget;      ///< widget being used by block

  virtual void nominal_state() { } ///< what to do with no data or communication
  virtual void createCell( transferCell & );
  virtual void InitializeAction();  // action to be taken on init message

public:

  UIBlock ( Cosmos::CapArea::Pointer capptr, const LTXC::Cosmos::Token& resource )
    : m_cap(capptr),
      m_resource_name(resource),
      m_view_handle(-1),
      m_attrdb(),
      m_choicesdb(),
      m_domain(DOMAIN_ZERO),
      m_widget(0)
  {
    set_view_handle();
  }
  virtual ~UIBlock() { m_cap=NULL;  }
  Cosmos::CapArea::Pointer get_cap_ptr() { return m_cap; }
  const std::string get_name() { return m_resource_name.str(); }
  void set_resource (const LTXC::Cosmos::Token &resource_name ) { m_resource_name = resource_name; }
  int get_view_handle() const { return m_view_handle; }
  int get_domain() const { return m_domain; }
  void set_domain(int handle) { m_domain = handle; }
  virtual void JSONCommand( const json::Object & ) { fprintf (stderr,"UIBlock::JSONCommand() stub\n"); }
  virtual int decode_JSON_attrs (const json::Array & );
  virtual int decode_JSON_combos (const json::Array &);
  virtual int decode_JSON_cells (const json::Array & );
  virtual UIAttr* GetAttrByHandle( int handle );
  virtual UIAttr* GetAttrByIndex( int indx );
  virtual void format_initialize ( std::string &cmd );
  virtual void format_update ( std::string &cmd, int row, int col, const std::string &str );
  virtual void format_updates ( std::string &cmd,  const std::vector <transferCell> &updates );
  static bool isJsonFormat ( const std::string &str );
  virtual UIChoice* GetChoiceByIndex( int indx );
  virtual UIChoice* GetChoiceByName( const std::string & );
  void clear_attrs();
  void clear_choices();
  void add_attr( UIAttr * );
  void add_choice (UIChoice *);
  int num_attr();
  int num_choice();

  // tasatrya, SPR155654, 02 June 2015, iNowVector
  virtual bool FillService(int iNowVector=-1) { return false; }  ///< does this servant need more data
  virtual void set_widget ( Widget widget ) { m_widget = widget; }
  virtual Widget get_widget() const { return m_widget; }
  virtual void  onAction ( uiblockAction ) { ; }  // directive to do action 148535
  static uiblockAction getAction ( const std::string &name );

};


/** CapItem is an item (motif widget) for cap */
class CapItem : public UIBlock
{
protected:
  virtual void nominal_state(); ///< what to do with no data or communication
  virtual void createCell( transferCell & );

  /// figure out what type of motif widget we are attached to and
  /// provide a string interface where possible...
  virtual void set_widget_string ( const std::string & );
  virtual void get_widget_string ( std::string & );
  virtual void format_read ( std::string &cmd );
  virtual void InitializeAction();  // action to be taken on init message

public:
  CapItem( Cosmos::CapArea::Pointer capptr, const LTXC::Cosmos::Token& resource ) :  ///< pointer to cap area
    UIBlock (capptr,resource)
  {
  }
  virtual ~CapItem() { m_cap = NULL; m_widget = NULL; }
  virtual void send_cap_request( uiblockAction ); ///< collect actions and send json string to servant
  virtual void get_cap_response(); ///< go fetch the stuff accumulated in the servant
  virtual void JSONCommand( const json::Object & );
  virtual void onAction ( uiblockAction ); // directive to do action 148535
};


/** CapList motif list for cap - not implemented */

// struct uiRcRect in UIInterchage.h
// {
//   int uiTop;
//   int uiLeft;
//   int uiBottom;
//   int uiRight;
// };


/** CapSheet is an LTX table for cap */
class CapSheet : public SpreadsheetInterface, public UIBlock ///< ooh polymorphic!
{
protected:
  int m_srows, m_scols; ///< sheet rows, columns
  int m_winrows, m_wincols;  ///< size of the cachetable data window
  CacheTable *m_cacheTable; ///< lazy local data repository
  int m_hrows, m_hcols; ///< rows, cols to freeze for simulated headers
  int m_trow, m_brow, m_lcol, m_rcol;  ///< visible top,bottom rows, left,right cols
  bool m_magiccell;  ///< does this sheet support the magic cell?
  bool m_magiccell_isrow;  ///< is magic cell in a row?
  int m_magiccell_index; ///< index of the magic cell?
  evm_multimenu *m_popup_menu; ///< m3 popup menus
  std::vector <SS_CELL_POPUP> m_cell_popups; ///<cell popup index
  std::vector <uiRcRect> m_spans; ///< span/overlap database 148983

  const char * getCellText(int row, int col); ///< just return the text in a cell
  void SetHeadRow( int );  ///< need to cache since the sheet wont give it back ;(
  void SetHeadCol( int ); ///< need to cache since the sheet wont give it back ;(
   virtual void make_magic_partition ( int rmax, int cmax); ///< implement the magic

  virtual void createCell( transferCell & );  ///< general on demand cache cell creation
  virtual void makeCell(int ss_row, int ss_col); ///< construct a cachetable cell. subject to windowing
  virtual void requestCell(int ss_row, int ss_col); ///< fetch & create a cachetable cell.
  virtual void nominal_state(); ///< what to do with no data or communication
  virtual void calc_visible(); //</ figure out the visible area of the sheet
  // format a read command dat into json, then into a string
  virtual void format_read ( std::string &cmd, int hdrow, int hdcol, int r1, int c1, int r2, int c2 );
  virtual int empty_cache ( int hdcol, int r1, int c1, int r2, int c2,  ///< pass in regoin of interest
		      int *er1, int *ec1, int *er2, int *ec2 );  ///< if any are empty, pass out region
  virtual void InitializeAction();  // action to be taken on init message
  virtual int getCellPopup(int row, int col, int state = 0 );  // looks in SS_CELL_POPUP db to get popup index

  virtual int numSpan() const;  // num span regions 148983
  virtual int setSpan( int indx, int row, int col ); // program span regions
  virtual int getSpanRegion(  int row, int col  ); // is the cell in a span region, returns index?
  virtual Boolean getSpanOrigin( int indx, int row, int col, int *row1, int *col1 ); // is span origin - return bottom right cell
  virtual Boolean getSpanUnder( int indx, int row, int col, int *row1, int *col1 ); // is under span - top left cell

public:

  CapSheet( Cosmos::CapArea::Pointer capptr, const LTXC::Cosmos::Token& resource_name,
	    Widget sheet, Widget HSB, Widget VSB );  ///< pointer to cap area
  virtual ~CapSheet(); // dtor

  // ahhhhh this makes patterntool run out of memory! (when it just returns true)
  virtual Boolean FetchCellOverlap(int row, int col, int &toRow, int &toCol, int &obscuringRow, int &obscuringCol);
  virtual void FetchCellStyle(int row, int col, SHStyleData *style);
  virtual char * FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp);
  virtual void DrawCell(int ss_row, int ss_col);
  virtual Boolean StoreCellText(int, int, const char *, Boolean, SHUndoEvent *);

  virtual void get_visible (int *trow, int *lcol, int *brow, int *rcol );   ///< size of visible area
  virtual int GetNumRows() const;
  virtual int GetNumCols() const; ///< sheet rows, columns
  virtual int GetWinRows () const { return m_winrows; }
  virtual int GetWinCols () const { return m_wincols; } ///< size of the cachetable data window

  virtual void zapCache();
  virtual void resync_size();
  virtual Boolean Redimension();

  virtual void DebugDump();
  int GetHeadRow() const { return m_hrows; }
  int GetHeadCol() const { return m_hcols; }
  void MagicCell ( bool ena, bool isrow, int indx ); ///< declare a magic cell.

  virtual void send_cap_request( uiblockAction ); ///< collect actions and send json string to servant
  virtual void get_cap_response(); ///< go fetch the stuff accumulated in the servant

  virtual void JSONCommand( const json::Object & );

  virtual int get_scrolled_row();  ///< return row scroll position
  virtual int get_scrolled_col();  ///< return col scroll position

  // allows the spreadsheet to inform other interested parties that a scrolling
  // event has occurred. By default, the sheet does nothing. These calls are
  // placed after the updateVScrollBarParams and updateHScrollBarParams as
  // appropriate. 117259 2007-11-09 MEM
  virtual void VScrolledEvent();
  virtual void HScrolledEvent();

  // allows the spreadsheet to inform other interested parties that a resize
  // event has occurred. By default, the sheet does nothing. This call is made
  // at the end of resize. 124564 2009-05-13 MEM
  virtual void ResizeEvent(bool suppressRedraw = false);

  virtual void create_popup_menu( int max_menus );   ///< method to create the popup menus
  virtual void add_popup_menu ( int number, const char *name, XtCallbackProc callback ); ///< make a popup menu
  virtual void add_popup_menu_entry ( int number, int element ); ///< make an entry in a popupmenu
  virtual void add_popup_cell ( int row, int col, int rowend, int colend, int primarynemu, int secndrymenu=MULTIMENU_DEFAULT ); ///< encode where the popup gies
  virtual void PostBGMenu(int row, int col, XEvent *event ); ///< and an activator
  Boolean MouseEvent(int row, int col, XEvent *event); ///< to doubleclick icon = examine
  virtual void onAction ( uiblockAction ); // directive to do action 148535
  void format_delete ( std::string &cmd, int row, int torow = -1, int kind=1 ); // 148983 generate delete row(s) message string
                                                                                // kinds are 0=cell, 1=row, 2=block, 3=everything

};

// a vec21 format buffer, a vec21 is the form of vector that
// is used by the patBuf, that uses a '\2' to separate fields and
// a '\1' to separate vectors.
class vec21Buffer
{
protected :
  char *m_buffer;  // data storage for vec21s
  int m_size;      // size of the m_buffer
  int m_startvec;  // starting vector of buffer

  char *transferVec2Vec21 ( const transferVec &myvec ); // convert transferVec to vec21
  int needsResize ( int numchars ); // check the size of the incoming string to see if it fits
  void doResize( int newsize ); // perform a resize operation, it wont fit the new data

public :
  vec21Buffer( int numchars = 300000 );  // constructor
  ~vec21Buffer(); // destructor
  void setStartingVector ( int ); // declare what the starting vector number should be
  void appendTv ( const transferVec &myvec ); // append a transfervec to the buffer
  int getStartingVector() const; // returns starting vector
  const char* getBuffer() const; // returns the vec21 buffer
  void appendvec21( const char * ); // append-ish a vec21 to the buffer
};

/** CapPatted is an pattern editor for cap */
class CapPatted : public UIBlock
{
protected:
  int m_rows;              ///< number of vector the object has
  int m_domain;            ///< domain number in pattern
  int m_defhdr;            ///< default header id
  int m_isscan;            ///< is it a scan pattern
  HeaderHandle m_txheader; ///< what header we are operating on
  int m_nowvector;         ///< what is the most relevant vector we are now at;
  int m_lastreqsrt, m_lastreqend; ///< last requested vector range
  bool m_loadhack;         ///< hack to reset the embedded patline and patvecs
  std::string m_ptname;    ///< patterntype name, extracted on initialize
  std::vector <transferVec> m_setv; ///< small editor transfer vec
  std::vector <transferVec> m_tx; ///< 153271 transfer vec storage

  void create_signal ( HeaderHandle handle, int nn, const transferCell &mycell);  ///< sends signal data into a header
  void create_bus (HeaderHandle handle, int nn, const transferBus &mybus);  ///< sends bus data into a header
  void create_dsp ( HeaderHandle handle, const std::string &str ); ///< add dsp names to header
  void create_sync ( HeaderHandle handle, const std::string &str ); ///< add sync names to header
  void create_pat ( int nvec );  ///< initializes virtual tilv pattern buffer

  HeaderData *GetHeader ( HeaderHandle handle ); ///< returns HeaderData for given handle
  void CreateHeader ( HeaderData * ); ///< creates a HeaderData for the given handle
  virtual void InitializeAction();  // action to be taken on init message
  void startloadhack();
  void didloadhack();
  bool getloadhack() const;
  virtual void format_JSON_vecter ( json::Array &, const vecTransport & );
  virtual void format_JSON_pattern ( json::Object &,           // make a update pattern json object
				     const json::Array &hdrs,  // optional array of headers 
                                     const json::Array &vecs,  // optional array of vecters
				     const json::Array &vals,  // optional array of validates
				     const json::Array &maps,  // optional array of ins/del maps 
				     const json::Array &tx );  // 153271 optional array of translations
  void setPatTypeName ( const std::string &name ) { m_ptname = name; }
  virtual void format_update_transaction( json::Object &sendobj, int utid, int uptn, int umax );

public:

  CapPatted ( Cosmos::CapArea::Pointer capptr,
	      const LTXC::Cosmos::Token& resource_name,
	      Widget edwidget,   ///< pointer to cap area
	      int domainnum );   ///< domain number in pattern
  virtual ~CapPatted();       ///< dtor
  virtual PatDispWidget get_pwidget() const { return (PatDispWidget)m_widget; }
  virtual int GetDomain() const { return m_domain; } /// domain number in pattern
  virtual void ChangeDomain( int domain_number ); // change domain, for cap patted only
  const std::string &getPatTypeName() { return m_ptname; }

  virtual void send_cap_request( uiblockAction ); ///< collect actions and send json string to servant
  virtual void send_cap_request( uiblockAction, int, int, int ); ///< collect actions and send json string to servant
  virtual void scrollto( int, int, int ); ///< collect actions and send json string to servant
  virtual void get_cap_response();        ///< go fetch the stuff accumulated in the servant
  virtual void JSONCommand( const json::Object & ); ///< commands from client messages

  virtual int decode_JSON_cells ( const json::Array & );
  virtual int decode_JSON_busses ( const json::Array & );
  virtual int decode_JSON_header ( const json::Object & );
  virtual int decode_JSON_vec ( const json::Object &, transferVec &tv );
  virtual int decode_JSON_pattern ( const json::Object & , int nrows = -1 );
  virtual int decode_JSON_validation ( const json::Object & );  // validation support
  virtual int decode_JSON_translations ( const json::Array & );  // 153271 translation support

  virtual void FormatHeader ( int handle, json::Object &myjsonheader ); ///< creates a json object for the header
  virtual void format_initialize ( std::string &cmd );  ///< create Init header

  virtual void RequestVectors ( int start, int stop, int args=0 );  ///< quick API for filling the virtual pattern
  virtual void FreezeVectors(); ///< prepare patdata for new vector transmission
  virtual void ThawVectors(); ///< give patdata the all clear that the new data is moved

  virtual bool FillRange ( int start, int stop, int *srt, int *stp ); ///< tilv auto-fill
  virtual void FillAlgorithm ( int locusvector, int screenlenish, int blocksize, int *srt, int *stp ); ///< fill strategy

  // tasatrya, SPR155654, 02 June 2015, iNowVector
  virtual bool FillService(int iNowVector=-1); ///< does this servant need more data
  virtual void SetNowVector ( int nvec );  ///< position in the view where we are doing stuff
  virtual int GetNowVector() const;   ///< returns position in the view

  virtual int RequestValidation(); ///<  API for request of vector validation, 152249 add return value
  virtual int UpdateWorkspaceAction( int arg1=0, int arg2=0, int arg3=0 );  // api to send data back to servant

  virtual void SETransferVector ( int vector, int shid, const char *name, const char *str, int chng );  // se vector storage
  virtual void onAction ( uiblockAction );  // directive to do action 148535
  virtual bool isCappatted() const { return true; }  // tell the difference between cappatted and edded
  virtual bool isScan() const { return m_isscan; }  // tell is the pattern is declared scan

  virtual void ClearTranslation(); ///< 153271 API for request of vector translation 
  virtual int RequestTranslation(); ///< 153271 API for request of vector translation 
  virtual void AddTranslation ( int handle, int shid, const char *wfref, const char * aliases, int newshid );
};






/** UDigDialog is the base dialog shell for the new generation
    of user dialogs */
class UDigDialog
{
protected:
  Widget  _parent; ///< parent widget to host from
  Widget  shell;   ///< the dialog shell widget
  Widget  mainForm; ///< the dialog mainform widget
  Widget  workArea; ///<
  Widget  buttonForm; ///<
  Widget  formSeparator; ///<
  Widget  okButton;///<
  Widget _support_prompt;///<
  Cosmos::CapArea::Pointer m_capptr;///<

  // default does nothing
  virtual void completePending() {}
  virtual void finalize_dlog(Gcm* global_gcm, Cosmos::CapArea::Pointer capptr ) = 0;
  virtual void updateInternals() = 0;
  virtual void SetDialogTitle( const std::string &basestring, const  std::string &otherstring ); // 152038
  virtual void Retitle(); // 152038 change the title on demand

public:

  /// pass the parent for the dialog. Probably going to be a main_window variation
  UDigDialog (Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~UDigDialog();

  Cosmos::CapArea::Pointer GetCap() { return m_capptr; }

  virtual void invokePrompt();
  virtual void Show();
  virtual void Hide();
  virtual void Kick();  // if managed, call the update func
  virtual Widget GetWidget() const { return shell; }
  virtual Widget GetForm() const { return mainForm; }
};



class AliasmapEditor : public UDigDialog
{
protected:
  Widget m_aliasbutton;
  Widget m_aliastext;
  Widget sheetWidget;
  CapSheet *m_sheet;
  CapItem *m_dam; ///< default aliasmap name

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  AliasmapEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~AliasmapEditor();

  CapSheet* getSheet() { return m_sheet;}
  CapItem * getItem() { return m_dam; }

  static void aliasmape_button (Widget widget, XtPointer client_data, XtPointer );
  static void aliasmape_text (Widget, XtPointer client, XtPointer calldata);
  static void aliasmape_map( Widget, XtPointer client_data, XtPointer );
  static void got_aliasmape(Widget widget, XtPointer client_data, XtPointer calldata );
  virtual void Kick();  // if managed, call the update func

  static void do_row_menu( Widget, XtPointer, XtPointer );
  static void do_am_menu( Widget, XtPointer, XtPointer );
  static void do_pg_menu( Widget, XtPointer, XtPointer );
};



class PinsEditor : public UDigDialog
{
protected:
  Widget m_pinsbutton;
  Widget m_pinsstext;
  Widget usageWidget, subsetWidget, busWidget, ratioWidget, reportWidget;
  CapSheet *m_usagesheet, *m_subsetsheet, *m_bussheet, *m_ratiosheet, *m_reportsheet;
  CapItem *m_pln; // pinlist name
  Widget m_pain1; // horiz 2 panes
  Widget m_pain2; // vert 5 panes
  Widget labelWidget; // SPR160444 Label of Subset Pins

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand
  void UpdateLabel();    //SPR160444 Set "Subset Pins" or "USeq Pins"

public:

  // pass the parent for the dlog. Probably going to be a main_window variation
  PinsEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~PinsEditor();

  CapSheet* getSheet1() { return m_usagesheet;}
  CapSheet* getSheet2() { return m_subsetsheet;}
  CapSheet* getSheet3() { return m_bussheet;}
  CapSheet* getSheet4() { return m_ratiosheet;}
  CapSheet* getSheet5() { return m_reportsheet;}
  CapItem * getItem() { return m_pln; }
  Widget getTextWidget() { return m_pinsstext; }

  static void pine_button (Widget widget, XtPointer client_data, XtPointer );
  static void pine_text (Widget, XtPointer client, XtPointer calldata);
  static void pine_map( Widget, XtPointer client_data, XtPointer );
  static void got_pine(Widget widget, XtPointer client_data, XtPointer calldata );
  virtual void Kick();  // if managed, call the update func

  static void do_purow_menu( Widget, XtPointer, XtPointer ); //pinusage callbacks
  static void do_pudt_menu( Widget, XtPointer, XtPointer );
  static void do_pupg_menu( Widget, XtPointer, XtPointer );
  static void do_puat_menu( Widget, XtPointer, XtPointer );
  static void do_ssrow_menu( Widget, XtPointer, XtPointer ); // ubset callbacks
  static void do_ssgen_menu( Widget, XtPointer, XtPointer );
  static void do_sspg_menu( Widget, XtPointer, XtPointer );
  static void do_busrow_menu( Widget, XtPointer, XtPointer ); // bus callbacks
  static void do_busgen_menu( Widget, XtPointer, XtPointer );
  static void do_buspg_menu( Widget, XtPointer, XtPointer );
  static void do_ratrow_menu( Widget, XtPointer, XtPointer ); //ratio callbacks
  static void do_ratgen_menu( Widget, XtPointer, XtPointer );
  static void do_ratpg_menu( Widget, XtPointer, XtPointer );
};


class DspEditor : public UDigDialog
{
protected:
  Widget sheetWidget;
  CapSheet *m_sheet;

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  DspEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~DspEditor();
  CapSheet* getSheet() { return m_sheet;}
  static void dspe_map( Widget, XtPointer client_data, XtPointer );
  virtual void Kick();  // if managed, call the update func
  static void do_row_menu( Widget, XtPointer, XtPointer ); // menu callbacks
  static void do_gen_menu( Widget, XtPointer, XtPointer );
  static void do_typ_menu( Widget, XtPointer, XtPointer );
  static void do_pg_menu( Widget, XtPointer, XtPointer );
};


class SyncEditor : public UDigDialog
{
protected:
  Widget sheetWidget;
  CapSheet *m_sheet;

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  SyncEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~SyncEditor();
  CapSheet* getSheet() { return m_sheet;}
  static void synce_map( Widget, XtPointer client_data, XtPointer );
  virtual void Kick();  // if managed, call the update func
  static void do_row_menu( Widget, XtPointer, XtPointer ); // menu callbacks
  static void do_gen_menu( Widget, XtPointer, XtPointer );
};


class DefaultsEditor : public UDigDialog
{
protected:
  Widget m_wftrbutton;
  Widget m_wftrtext;
  Widget sheetWidget;
  CapPatted *m_sheet;
  CapItem *m_dwr; // default waveform ref name
  Widget xSB[N_PAT_HORIZ_FIELDS+1]; // scrollbars for pat widget
  PatternData m_defData; // data bucket

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  DefaultsEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~DefaultsEditor ();
  CapPatted* getSheet() { return m_sheet;}
  CapItem * getItem() { return m_dwr; }
  PatternData *GetData() { return &m_defData; } /// returns the Editor's pattern data pointer

  static void defe_button (Widget widget, XtPointer client_data, XtPointer );
  static void defe_text (Widget, XtPointer client, XtPointer calldata);
  static void defe_map( Widget, XtPointer client_data, XtPointer );
  static void got_defe(Widget widget, XtPointer client_data, XtPointer calldata );
  virtual void Kick();  // if managed, call the update func
};




class ScanEditor : public UDigDialog
{
protected:
  Widget pinsWidget, vectorsWidget;
  Widget xSB[N_PAT_HORIZ_FIELDS+1]; // scrollbars for pat widget
  CapSheet *m_pinssheet;
  CapPatted *m_vectorssheet;
  PatternData m_scanData;
  Widget m_pain1; // 148983 paned area

  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  ScanEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~ScanEditor ();
  CapSheet* getSheet1() { return m_pinssheet;}
  CapPatted* getSheet2() { return m_vectorssheet;}
  /// returns the Editor's pattern data pointer
  PatternData *GetData() { return &m_scanData; }

  static void scane_map( Widget, XtPointer client_data, XtPointer );
  virtual void Kick();  // if managed, call the update func
  static void do_row_menu( Widget, XtPointer, XtPointer ); // menu callbacks
  static void do_gen_menu( Widget, XtPointer, XtPointer );
  static void do_pg_menu( Widget, XtPointer, XtPointer );
  static void do_block_menu( Widget, XtPointer, XtPointer );
};


class MtdEditor : public UDigDialog  // 152038
{
protected:
  Widget sheetWidget;
  CapSheet *m_sheet;
  virtual void finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual void updateInternals();
  virtual void Retitle(); // 152038 change the title on demand

public:
  // pass the parent for the dlog. Probably going to be a main_window variation
  MtdEditor (Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr );
  virtual ~MtdEditor();
  CapSheet* getSheet() { return m_sheet;}

  static void mtd_map( Widget, XtPointer client_data, XtPointer );
  virtual void Kick();  // if managed, call the update func
};


/** the main display pattern editor data port */
class edded : public CapPatted
{
protected:
  std::vector<mapTransport> m_positions;
  std::vector<vecTransport> m_vctrs;  ///< array of update vectors
  int m_utaid, m_utan, m_uta_max; // update transaction id, n, max values

  virtual void InitializeAction();  // action to be taken on init message
  virtual void format_JSON_map( json::Array &, bool, int, int );  // add items into json map
  virtual void format_update_transaction( json::Object &sendobj, int utid, int uptn, int umax );

public:

  edded ( Cosmos::CapArea::Pointer capptr,
	  const LTXC::Cosmos::Token& resource_name,
	  Widget edwidget,   ///< pointer to cap area
	  int domainnum );   ///< domain number in pattern
  virtual ~edded();          ///< dtor
  virtual void send_cap_request( uiblockAction ); ///< collect actions and send json string to servant
  virtual void send_cap_request( uiblockAction, int, int, int ); ///< collect actions and send json string to servant
  virtual void scrollto( int, int, int ); ///< collect actions and send json string to servant
  virtual void get_cap_response();        ///< go fetch the stuff accumulated in the servant
  virtual void JSONCommand( const json::Object & ); ///< commands from client messages
  virtual void format_initialize ( std::string &cmd );  ///< create Init header
  virtual void RequestVectors ( int start, int stop, int args=0 );  ///< quick API for filling the virtual pattern
  virtual int UpdateWorkspaceAction( int arg1=0, int arg2=0, int arg3=0 );
  std::vector<mapTransport> &Getpos() { return m_positions; }
  std::vector<vecTransport> &GetVecs() { return m_vctrs; }
  virtual int decode_JSON_validation ( const json::Object & );  // validation support
  virtual int decode_JSON_pattern ( const json::Object & , int nrows = -1 );
  virtual void onAction ( uiblockAction );  // directive to do action 148535
  virtual int RequestValidation(); ///<  API for request of vector validation
  virtual bool isCappatted() const { return false; }  // tell the difference between cappatted and edded

};











#endif
