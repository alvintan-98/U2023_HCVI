/////////////////////////////////////////////////////////////////////////////
// Name:        IdeStcEditor.h
// Purpose:     Styled text Ctrl ewView
// Author:      Val Greene
// Licence:	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEGDT_H
#define IDEGDT_H   

#define SC_ROWS 50  ///< fake data for now.
#define SC_COLS 100

#include <wx/grid.h>
#include <wx/scrolwin.h>
#include <wx/combobox.h>
#include <wx/calctrl.h>
#include <wx/choice.h>
#include <wx/button.h>
#include <wx/gauge.h>
#include <wx/spinctrl.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/tglbtn.h>
#include <wx/slider.h>

#ifndef _WX_CONTROL_H_BASE_
#include <wx/control.h>
#endif

#include <XMLParser.h>

#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif

#ifndef EWDOCVIEWH 
#include "EWDocView.h"
#endif

#ifndef IDEIDS_H
#endif

class IdeFrame;
class expat_gdt_parser;
class GdtDiagram;
class wxstring_list;

// motif gdt compatibility defines

#define SHAPE_SOLID                   0
#define SHAPE_DOT                      1
#define SHAPE_TRANSPARENT  2

#define FONTFAMILY_DEFAULT      0
#define FONTFAMILY_DECORATIVE   1
#define FONTFAMILY_ROMAN        2
#define FONTFAMILY_SCRIPT       3
#define FONTFAMILY_SWISS        4 
#define FONTFAMILY_MODERN       5
#define FONTFAMILY_TELETYPE     6

// Block Diagram syntax....
#define ARG_0  0 //  Arg0 ID   -- this is the handle to the widget
#define ARG_1  1 //  Arg1 Type -- this is the type of the widget
#define ARG_2  2 //  Arg2 X    -- the x offset from 0
#define ARG_3  3 //  Arg3 Y    -- the y offset from 0
#define ARG_4  4 //  Arg4 W    -- the width of the widget
#define ARG_5  5 //  Arg5 H    -- the height of the widget
#define ARG_6  6 //  Arg6..N   -- type specific items for the widget.
#define ARG_7  7
#define ARG_8  7
#define ARG_9  9

//=================================================================
//char_list string indexes
//=================================================================
#define DIA_INSTRUMENT 0
#define DIA_PINMAP     1
#define DIA_HISTORY    2
#define DIA_REVISION   3

#define CON_TYPE       0
#define CON_ID         1
#define CON_NAME       2 
#define CON_X1         3 
#define CON_Y1         4 
#define CON_X2         5 
#define CON_Y2         6 
#define CON_TOOLTIP    7
#define CON_CWIDTH     9  // combo/choice/spin characters displayed
#define CON_STRINGS    8  // simulate only combo/choice/spin strings

#define PIC_NAME       0
#define PIC_OFFX       1
#define PIC_OFFY       2

#define ELM_TYPE       0
#define ELM_VISIBLE    1
#define ELM_COLOR      2
#define ELM_STYLE      3
#define ELM_WIDTH      4
#define ELM_FILL       5
#define ELM_FAMILY     6 
#define ELM_POINTS     7 
#define ELM_STRING     8 
#define ELM_X1         9  
#define ELM_Y1         10
#define ELM_X2         11
#define ELM_Y2         12 
#define ELM_TAG        13
#define ELM_OFFX       14
#define ELM_OFFY       15

#define USR_COLORD     0
#define USR_COLOR1     1
#define USR_COLOR2     2
#define USR_COLOR3     3
#define USR_COLOR4     4
#define USR_COLOR5     5

#define EVM_FGSHADE_DEFAULT 0
#define EVM_FGSHADE_UNIFORM 1
#define EVM_FGSHADE_STORED  2

#define EVM_BGSHADE_DEFAULT  0
#define EVM_BGSHADE_USR1     1
#define EVM_BGSHADE_USR2     2
#define EVM_BGSHADE_USR3     3
#define EVM_BGSHADE_USR4     4
#define EVM_BGSHADE_USR5     5 
#define EVM_BGSHADE_READONLY 6
#define EVM_BGSHADE_UNIFORM  7
#define EVM_BGSHADE_APPLY    8
#define EVM_BGSHADE_ERROR    9
#define EVM_BGSHADE_STORED   10 



enum control_type
  {
    ct_pushbutton,
    ct_checkbutton,
    ct_choice,
    ct_combo,
    ct_list,
    ct_spinbox,
    ct_spintext, // added 
    ct_text,
    ct_custom,
    ct_label,
    ct_led,   // added
    ct_plot,  // added
    ct_sheet, // prototype
    ct_last
  };

enum dc_elem_type
  {
    dc_elem_point = 0,
    dc_elem_line,
    dc_elem_circle,
    dc_elem_rect,
    dc_elem_text,
    dc_elem_dot,
    dc_elem_last
  };

// a graphic primitive for wxWidgets
class dc_elem
{
 protected:
  dc_elem_type elem; // what it is
  int visible;  // draw enable 
  int color; // brush,pen,font color attributes
  int style; // brush,pen style
  int width; // pen (line) width 
  int fill;  // fill shapes
  int font_family; // font attributes 
  int font_points;
  int font_style;
  int rotate;      // rotation for text, and jumpers
  wxString string; // string to display
  wxString tag; // primitive grouping
  int x1,y1,x2,y2; // basic coordinates
  int offx, offy;  // group offset 

 public:
  dc_elem();
  ~dc_elem();
  void set_offsets ( int xx, int yy );
  void render ( wxDC *dc );

  // added from gdt_motif
  dc_elem ( const dc_elem & ); // copy constructor
  dc_elem (  wxstring_list * );  
  void output_xml ( FILE *, int );
  const char* to_string ( int );
  void from_string ( int, const char* );
  void set_visible ( int );
  void set_color ( int );
  const char *get_group_tag(); 
  static const char* type_to_str ( dc_elem_type ); // enum type conversion
  static dc_elem_type str_to_type ( const char* );
  static const char* style_to_str ( int ); // graphics style conversions
  static int str_to_style ( const char* );
  static int str_to_family ( const char* );
  static int str_to_index ( const char* );
  const char *get_string() { return string; }
  dc_elem_type get_type() { return elem; } // what it is 

  int to_brush_style( int );  
  int to_font_style( int );  

};

//=================================================================
// expandable array of dc_elems
//=================================================================
class elem_list : public pointer_base  
{
 protected :
  int last_add;
  void dealloc_node ( int at_index );
 public :
  elem_list();
  virtual ~elem_list();
  dc_elem* get_elem ( int );
  void output_xml ( FILE *, int );
  void change_group_color ( const char *tag, int color_index );
  void change_group_visible ( const char *tag, int vis );
  int get_num();
};

// class that is a collection of dc_elems
class dc_picture
{
 protected :
  elem_list *igraphics; // array of dc_elems
  int offsetx, offsety;       // offset for group of dc_elems
  wxString name;              // name of the group
  int drawit;               // render control
 public:
  dc_picture( const char *name = NULL );
  dc_picture( wxstring_list * );
  ~dc_picture();

  //   void add(const dc_elem& x );
  void render ( wxDC *dc );
  const char *get_name();
  void set_name( const char * );

  /// additions from gdt_motif 
    void add_elem( dc_elem *);
    int get_num();
    void set_data (wxstring_list *);
    void output_xml ( FILE *, int );
    void change_group_color ( const char *tag, int color_index );
    void change_group_visible ( const char *tag, int vis );
    elem_list *get_elems() { return igraphics; }  // gr support
    void render_elem ( wxDC *dc, int ); 
};

//=================================================================
// expandable array of dc_elems
//=================================================================
class picture_list : public pointer_base  
{
 protected :
  int last_add;
  void dealloc_node ( int at_index );
 public :
  picture_list();
  virtual ~picture_list();
  void Zap(); 
  dc_picture* get_picture ( int );
  int add_picture(dc_picture*);
  void output_xml ( FILE *, int );   
  int get_num();
};

// wrapper around wxWidget controls for xml loading
class control
{
 protected :
  wxWindow *m_control;
  control_type m_type;
  wxString m_name;
  wxString m_value;
  // additions from gdt_motif
  signed int m_id;
  int m_x1, m_y1, m_x2, m_y2;
  picture_list *m_custom_content;  // for custom controls
  int m_custom_state; // for custom control
  int m_shade_fg, m_shade_bg;  // for status changes
  wxString m_tip;
  int m_half; // half size controls...

 public:
  control();
  control(wxstring_list *);
  ~control();
  void set_control ( wxWindow * );
  wxWindow *get_control();
  control_type get_type();

  // additions from gdt_motif
  void set_data (wxstring_list *);
  void set_name(const char *);
  const char *get_name();
  void set_value(const char *str, int update = 0, int custom_exception = -1 );
  const char *get_value();
  signed int get_id();
  void set_geo ( int,int,int,int );
  int get_x1();
  int get_y1();
  int get_x2();
  int get_y2();
  void manifest_control ( wxWindow *parent, void *data, void *callback );
  picture_list *get_custom_pictures(); // custom drawing content
  int get_custom_state();
  void set_custom_state ( int );
  void inc_custom_state ();
  void output_xml ( FILE *, int );
  void set_shade ( int, int );
  int get_shade( int );
  static const char* type_to_str ( control_type ); // enum type conversion
  static control_type str_to_type ( const char* );
  void set_tooltip(const char *);
  const char *get_tooltip();

};


//=================================================================
// expandable array of controls
//=================================================================
class control_list : public pointer_base  
{
 protected :
  int last_add;
  void dealloc_node ( int at_index );
 public :
  control_list();
  virtual ~control_list();
  void Zap(); 
  control* get_control ( int );
  int add_control(control*);
  control* find_control ( const char * );
  void output_xml ( FILE *, int );
  int get_num();
};

/// converter functions 12/14/05 
dc_elem_type str_to_elem_type ( const char* );
int str_to_brush_style ( const char* );
int str_to_pen_style ( const char* );
int str_to_font_family ( const char* );
int str_to_font_style ( const char* );
control_type str_to_control_type ( const char* );
 
class wxstring_list : public pointer_base  
{
 protected :
  wxString *alloc_node ();
  void dealloc_node ( int at_index );
 public :
  wxstring_list();
  virtual ~wxstring_list();
  void Zap(); 
  wxString* get_wxstring ( int );
  const char *get_str( int );
  int get_len (int);
  void set_string ( int, const char* );
  void DebugDump() const;
};


/** custom toggle control for implementing block diagrams */
// the single event tag
#define wxEVT_COMMAND_CUSTOM_TOGGLED ( IDE_CUSTOM_EVENT_NUM  )

// the event table entry macro
#define EVT_CUSTOM_TOGGLE(id,func) \
	EVT_CUSTOM(wxEVT_COMMAND_CUSTOM_TOGGLED,id,func)

// constants for event handler functions to test against event.GetInt()
#define wxCUSTOM_TOGGLE_IS_UP   		0
#define wxCUSTOM_TOGGLE_IS_DOWN 	1


class customToggle : public wxControl
{
  private:
   signed int m_drawing_number;
   int m_down;		               // keeps track of toggle state
   int m_maxstates;               // maximum number of states (1=bool toggle)
   picture_list *m_pictures;    // vector <dc_picture> pictures; // array of state pictures
							     
   DECLARE_DYNAMIC_CLASS( customToggle )
   DECLARE_EVENT_TABLE()
 
  void Init();		// "standard" Init() function

 protected:
   virtual wxSize DoGetBestSize() const; // overrided version for wxControl:DoGetBestSize()

 public:
   customToggle(); // Default constructor.
   customToggle( wxWindow* parent, // Constructor, creating and showing a toggle.
		     wxWindowID id,
		     const wxString& label,
		     const wxPoint& pos = wxDefaultPosition,
		     const wxSize& size = wxDefaultSize,
		     signed int style = 0,
		     const wxValidator& val = wxDefaultValidator );
  ~customToggle(); //Destructor, destroying the toggle.
  bool Create( wxWindow* parent, // Creates the toggle for two-step construction.
			    wxWindowID id,
			    const wxString& label,
			    const wxPoint& pos = wxDefaultPosition,
			    const wxSize& size = wxDefaultSize,
			    signed int style = 0,
			    const wxValidator& val = wxDefaultValidator  );
  
  // for a true toggle there are only two states, but this can support
  // n states, and have a graphic per state
  void SetPictures ( picture_list * );
  // overrided standard events handled differently for this control
  virtual void OnPaint(wxPaintEvent &event);
  virtual void OnLeftClick(wxMouseEvent &event);
 
};




// gdt xml object composition, ORable
#define   elem_diagram    1
#define   elem_control      2
#define   elem_picture      4
#define   elem_element    8
#define   elem_last           0

// xml extracted string indexes
#define DO_NOTHING    -1

class expat_gdt_parser : public XMLEvtHandler
{
 private :
  wxString m_element;
   
  // load it up
  GdtDiagram *src; // what object to stuff it into?
  int read_context;	// what are we doing NOW?
  int read_data;	// what are we doing NOW?
  wxstring_list *dia;	// cache of diagram strings
  int dia_n;	// which instance of dia   ?
  wxstring_list* dia_con;
  int dia_con_n;         // which instance of dia con ?
  wxstring_list* dia_con_pic;
  int dia_con_pic_n; 
  wxstring_list* dia_con_pic_elem;
  int dia_con_pic_elem_n; 
  wxstring_list* dia_pic;
  int dia_pic_n; 
  wxstring_list* dia_pic_elem;
  int dia_pic_elem_n; 

 public:
  expat_gdt_parser(GdtDiagram *);
  virtual ~expat_gdt_parser();
  
  /** Called when a start element is encountered. `name' contains name of
      the element, and `attrs' element's attributes. `attrs' is an array
      of strings, each a pair with the attribute name first, with its
      value in the element following.
  */
  void OnStartElement(const XML_Char* , const XML_Char** );
  /** Called when an end element is encountered. See above.
   */
  void OnEndElement(const XML_Char* );
  /**  A block of plain text. -- note, it will need white space removed */
  void OnCharacterData(const XML_Char* , int );
  /** collect the element name for use in OnCharacterData() */
  const wxString &GetElement() const;
  /** retrieve the name of the current element name */
  void SetElement( const char * );
};


/** GdtDataSource is the interface to the shared memory 
    property data. it is pare of the ewDocument.
*/
class GdtDataSource : public wxGridTableBase
{
 private:
 protected: // simp instrument persistance
  char *m_stupidCache[SC_ROWS][SC_COLS]; //opaque.
  
 public:
  
  GdtDataSource();
  ~GdtDataSource();
  
  int GetNumberRows();
  int GetNumberCols();
  bool IsEmptyCell(int row, int col);
  wxString GetValue(int row, int col);
  void SetValue(int row, int col, const wxString& value);
  wxString GetTypeName(int row, int col);
};





/** this is a gdt block diagram implementation
    that will occupy a GdtView, along with a 
    GdtSheet
*/
class GdtDiagram : public wxScrolledWindow
{ 
 private:
  DECLARE_EVENT_TABLE() 
  ewView *m_view; ///< the view the gdt is associated with.
  control_list *m_controls; ///< the raw graphics in a diagram
  picture_list *m_pictures; ///< the graphic collections in a diagram
  wxString m_instrument;
  wxString m_pmap;
  wxString m_history;
  wxString m_revision;
  double m_scale;
	
 public:
  /** GdtDiagram constructor
      @param vv  is the view this controls is linked to
      @param parentw  is the aui notebook tab in the editor farm
      @param pos  is the position (aui notbook will override this)
      @param size  is the size of the control (aui notbook will override this)
      @param style  is the window styles flag
  */
  GdtDiagram(ewView *vv, wxWindow *parentw, const wxPoint& pos, const wxSize& size, signed int style);
  virtual ~GdtDiagram();
  void OnFocusWindow( wxFocusEvent & event); // focus 
  ewView *GetView() const { return m_view; }
  
  virtual void OnDraw(wxDC &dc);
  void OnMouseEvent(wxMouseEvent& event);
  bool LoadDiagram (const wxString& ); ///< load the diagram definition xml file 
  control_list *get_controls() { return m_controls; }  ///< the raw graphics in a diagram
  picture_list *get_pictures() { return m_pictures; } ///< the graphic collections in a diagram
  void set_data ( wxstring_list * );
  void manifest_controls();
};


/** class GdtSheet is the spreadsheet view of a 
    GDTs properties */
class GdtSheet : public wxGrid
{
 private:
  DECLARE_EVENT_TABLE()
  ewView *m_view;

 public:
  GdtSheet(ewView *vv, wxWindow *frame, const wxPoint& pos, const wxSize& size, signed int style);

  virtual void OnDraw(wxDC& dc);
  void OnMouseEvent(wxMouseEvent& event);
  void OnFocusWindow( wxFocusEvent & event); // focus 
  ewView *GetView() const { return m_view; }
};


/** The ewView class can be used to model the viewing and editing component 
    of an application's file-based data. It is part of the document/view framework 
    and cooperates with the ewDocument, ewDocTemplate and ewDocManager classes.
    The GdtView is specialized, in that it contains 2 viewing containers that
    can be swapped(split?) (diagram and spreadsheet)
*/
class GdtView : public ewView
{
  private:
   DECLARE_DYNAMIC_CLASS(GdtView)
   wxWindow  *m_frame; ///< pointer to the parent wxWindow object
   GdtDiagram *m_diagram;   ///< pointer to the diagram window
   GdtSheet *m_sheet;   ///< pointer to the sheet window
   ewViewIcons m_current_icon; ///< current icon being used
   int m_primary_view; ///< which view, diagram or sheet is being viewed.

  public:  
   GdtView();
   ~GdtView();
   GdtDiagram *GetDiagram() const { return m_diagram; }
   GdtSheet *GetSheet() const { return m_sheet; }
   bool OnCreate(ewDocument *doc, signed int flags);
   void OnDraw(wxDC *dc);
   void OnUpdate(ewView *sender, wxObject *hint = (wxObject *) NULL);
   bool OnClose(bool deleteWindow = true);
   void GotoLine(int){ ; } // no implementation 
   int PrimaryView() { return m_primary_view; }
   wxWindow *GetEditor();
   virtual void ChangeAuiTitle( const wxString & ) ; ///< for aui gui changes
   virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
   virtual void OnChangeFilename();
};



/** The ewDocument class can be used to model an application's object and 
    file-based data. It is part of the document/view framework, and cooperates 
    with the ewView, ewDocTemplate and ewDocManager classes.
    The GdtDocument will talk to the shared memory GDT class to get data for
    the displayed properties.
*/
class GdtDocument: public ewDocument
{
 private:
  DECLARE_DYNAMIC_CLASS(GdtDocument)
  GdtDataSource *m_gdtdata; ///< gdt property data storage

 public:
  GdtDocument();
  ~GdtDocument();
  virtual wxInputStream& LoadObject(wxInputStream& stream);
  virtual bool OnOpenDocument(const wxString& );
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
  virtual ewCommandProcessor *OnCreateCommandProcessor() { return NULL; }  // no implementation for now
  
  inline GdtDataSource * GetGdtDataSource(){ return m_gdtdata; };
};





#endif
