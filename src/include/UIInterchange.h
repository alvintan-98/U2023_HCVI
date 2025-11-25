//================================================================
// UIAttr - this class defines attributes for items in an
// object adapter class.
//================================================================
#pragma once

#include <string>
#include <vector>

using namespace std;


/** item types, defines some display hints and behaviors **/
enum UIType
  {
    uiText=0,      /** text control (default) */
    uiHeader,      /** header cell */
    uiLabel,       /** label, not editable */
    uiToggle,      /** 2/3/n state, push to increment */
    uiCombobox,    /** combobox - arg is handle for UIChoice */
    uiObject,      /** object+hyperlink icon, arg is for which object evtype */
    uiEnumn,       /** enum+icom, arg is handle for UIChoice */
    uiExpr,        /** expression cell */
    uiReadOnly,    /** a read only text cell */
    uiGraphics,    /** some sort of graphics item */
    uiTreebranch,  /** cell is a branch in a tree, ref is a handle  */
    uiTreeleaf,    /** cell is a leaf in a tree, ref is a handle  */
    uiHyperlink,   /** object hyperlink, ref is for which object */
    uiButton,      /** button, push to do action */
    uiUser1,       /** app specific cell */
    uiUser2,       /** app specific cell */
    uiUser3,       /** app specific cell */
    uiUser4,       /** app specific cell */
    uiUser5,       /** app specific cell */
    uiLast         /** last entry   */
  };


/** item text alignment  **/
enum UIAlign
  {
    uiBottom=0, /** align text to bottom of cell (default) **/
    uiTop,      /** align text to top of cell  **/
    uiMiddle    /** align text to center of cell **/
  };


/** item text justification  **/
enum UIJustify
  {
    uiLeft=0,   /** justify text left in cell  (default) **/
    uiRight,    /** justify text right in cell **/
    uiCenter    /** justify text centered in cell **/
  };


/** item text orientation  **/
enum UIOrientation
  {
    uiHorizontal=0, /** horizontal orientation (default) **/
    uiVertical,     /** vertical orientation **/
    uiOther         /** not horizontal or vertical  **/
  };


/** item markers, implemented in renderers, some
    entries may only have partial support. **/
enum UIMarker
  {
    uiNoMarker=0,      /** no marker **/
    uiTopLeftCorner,   /** top corner triangle **/
    uiTopRightCorner,  /** top corner triangle **/
    uiUnderline,       /** underline text **/
    uiVertBrace,       /** [ ] vertical braces  **/
    uiHorvBrace,       /** horizontal braces  **/
    uiLeftBar,         /** left bar  **/
    uiRightBar,        /** right bar  **/
    uiTopBar,          /** top bar  **/
    uiBottomBar,       /** bottom bar (same as underline) **/
    uiLeftRightBar,    /** vertical bars  **/
    uiTopBottomBar,    /** horizontal bars **/
    uiBox              /** box around edge  **/
  };



 
/** the attribute base class **/
class UIAttr 
{
 protected: 
  int m_handle;            /** unique handle for attr **/
  UIType m_type;           /** what type of item **/
  UIAlign m_align;         /** alignment **/
  UIJustify m_justify;     /** justification **/
  UIOrientation m_orient;  /* orientation */
  UIMarker m_marker;       /** marker selection **/
  short int m_typearg;     /** some types need a qualifier **/
  short int m_fgcolor;     /** foreground color index into app colormap **/
  short int m_bgcolor;     /** background color index **/
  short int m_markercolor; /** marker color **/
  short int m_span;        /** span directive, number indicates span region, 0 = no span **/
  short int m_readonly;    /** 152653 readonly flag **/
  
 public:
  /** default ctor **/
  UIAttr();
  /** constructor that takes an encoded string **/
  UIAttr( const std::string & ); 
  /** constructor that takes a UIAttr **/
  UIAttr( const UIAttr & ); 
  /** destructor **/
  ~UIAttr();  
  
  // setters and getters
  void setHandle( int );
  void setType ( UIType );
  void setTypeArg ( short int );
  void setAlign( UIAlign );
  void setJustify( UIJustify );
  //  void setEnable( bool );
  void setForeground( short int );
  void setBackground( short int );
  void setMarker ( UIMarker );
  void setMarkerColor( short int );
  void setOrientation (UIOrientation);
  void setSpan ( short int );
  int           getHandle() const;
  UIType        getType() const;
  short int     getTypeArg() const;
  UIAlign       getAlign() const;
  UIJustify     getJustify() const;
  UIOrientation getOrientation();
  //  bool getEnable() const;
  short int     getForeground();
  short int     getBackground();
  UIMarker      getMarker();
  short int     getMarkerColor();
  short int     getSpan();
};


/** class which encapsulates the choice list for
    enumerations and comboboxes. Any intent will
    have to be handled on the object side. **/
class UIChoice
{
 protected :
  std::string m_name;  // name of choice
  std::vector<std::string> m_choices;  // vector of choice strings
  
 public:
  UIChoice();
  UIChoice( const std::string & );
  UIChoice( const std::string &, std::vector<std::string> & );
  virtual ~UIChoice();
  void setName(const std::string &); /** get name of choice **/
  std::string &getName(); /** get name of choice **/
  int num() const;   /** get number of (strings) choices **/
  void setChoice( int, const std::string & ); /** set a specific choice **/
  void addChoice ( const std::string & ); /** add a choice **/
  int getChoice( int, std::string & ); /** get a choice at index **/
  void clear(); /** clears the array of choices but retains the name */
};


/**small helper struct to define individual cell data (handles)
   used for row/col ints (enable,selection, etc) and strings **/

struct uiRcInt
{
  int uiX;   // row
  int uiY;   // col
  int uiZ;   // other dimension
  int value; // value 
};

struct uiRcString
{
  int uiX;   // row
  int uiY;   // col
  int uiZ;   // other dimension
  std::string string; // string
};

struct uiRcRect
{
  int uiTop;
  int uiLeft;
  int uiBottom;
  int uiRight;
};


/** replacement structure for window_notify_data_field payload.
    This struct overlays the data sub-field of the XClientMessageEvent.
    payload MUST add up to 20 8-bit values, 10 16-bit values, 
    or 5 32-bit values. This struct is compatible with the 
    existing window_notify_data_field structure.
*/
struct block_notify_data_field 
{
  short int param1;      //[0] 16-bit value
  short int param2;      //[1] 16-bit value or [0] 32-bit value
  short int param3;      //[2] 16-bit value
  short int param4;      //[3] 16-bit value or [1] 32-bit value
  short int param5;      //[4] 16-bit value
  short int progno;      //[5] 16-bit value or [2] 32-bit value
  short int sender_id;   //[6] 16-bit value
  short int command_id;  //[7] 16-bit value or [3] 32-bit value
  signed int  some_long;   //[4] 32-bit value
};

