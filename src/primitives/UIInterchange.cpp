////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2012 by LTXC,                //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <UIInterchange.h>
#include <string>
#include <vector>


//================================================================
// UIChoice class which encapsulates the choice list for 
// enumerations and comboboxes. Any intent will have to be 
// handled on the object side. 
//================================================================

UIChoice::UIChoice() : m_name(), m_choices() 
{ 
}

UIChoice::UIChoice( const std::string &str  ) 
  :m_name(str), m_choices() 
{ 
}

UIChoice::UIChoice( const std::string &str, std::vector<std::string> &choices ) 
  :m_name(str), m_choices(choices) 
{ 
}

UIChoice::~UIChoice() 
{ 
}

void UIChoice::clear() /** clears the array of choices but retains the name */ 
{
  m_choices.clear();
}


void UIChoice::setName(const std::string &str )  /** get name of choice **/
{
  m_name = str;
}

std::string &UIChoice::getName()  /** get name of choice **/
{
  return m_name;
}

int UIChoice::num() const 
{
  return m_choices.size(); 
}

void UIChoice::setChoice( int nn, const std::string &str ) 
{ 
  if ( nn < 0 ) return;
  if ( nn >= m_choices.size() )
    m_choices.insert( m_choices.begin()+nn, str );
  else
    m_choices[nn] = str; 
}

void UIChoice::addChoice ( const std::string &str )
{ 
  m_choices.push_back(str); 
} 


int UIChoice::getChoice( int nn, std::string &str )
{
  str = m_choices[nn]; 
  return 0; 
}

//================================================================
// UIAttr - this class defines attributes for items in an
// object adapter class.
//================================================================

UIAttr::UIAttr() :
  m_handle(0),
  m_type(uiText), 
  m_align(uiBottom), 
  m_justify(uiLeft),
  m_orient(uiHorizontal),
  m_marker(uiNoMarker),
  m_typearg(0),
  m_fgcolor(0),
  m_bgcolor(0),
  m_markercolor(0),
  m_span(0),
  m_readonly(0)
{
  m_handle = reinterpret_cast<intptr_t>(this) & 0x7fff; // encode unique handle
}

UIAttr::UIAttr( const std::string &str )  :
  m_handle(0),
  m_type(uiText), 
  m_align(uiBottom), 
  m_justify(uiLeft),
  m_orient(uiHorizontal),
  m_marker(uiNoMarker),
  m_typearg(0),
  m_fgcolor(0),
  m_bgcolor(0),
  m_markercolor(0),
  m_span(0),
  m_readonly(0)
{
  m_handle = reinterpret_cast<intptr_t>(this) & 0x7fff;  // semirand handle
}

UIAttr::UIAttr( const UIAttr &other ) :
  m_handle(0),
  m_type(uiText), 
  m_align(uiBottom), 
  m_justify(uiLeft),
  m_orient(uiHorizontal),
  m_marker(uiNoMarker),
  m_typearg(0),
  m_fgcolor(0),
  m_bgcolor(0),
  m_markercolor(0),
  m_span(0),
  m_readonly(0)
{
  m_handle = reinterpret_cast<intptr_t>(this) & 0x7fff;
}

UIAttr::~UIAttr()
{
}

void UIAttr::setHandle ( int val ) { m_handle = val; }
void UIAttr::setType ( UIType val ) { m_type = val; }
void UIAttr::setTypeArg ( short int val ) { m_typearg = val; }
void UIAttr::setAlign( UIAlign val ) { m_align = val; }
void UIAttr::setJustify( UIJustify val ) { m_justify = val; }
void UIAttr::setForeground( short int val ) { m_fgcolor = val; }
void UIAttr::setBackground( short int val ) { m_bgcolor = val; } 
void UIAttr::setMarker (UIMarker val ) { m_marker = val; } 
void UIAttr::setMarkerColor( short int val ) { m_markercolor = val; } 
void UIAttr::setOrientation (UIOrientation val ) { m_orient = val; } 
void UIAttr::setSpan ( short int val ) { m_span = val; } 
int           UIAttr::getHandle() const { return m_handle; } 
UIType        UIAttr::getType() const { return m_type; } 
short int     UIAttr::getTypeArg() const { return m_typearg; } 
UIAlign       UIAttr::getAlign() const { return m_align; } 
UIJustify     UIAttr::getJustify() const { return m_justify; } 
UIOrientation UIAttr::getOrientation() { return m_orient; } 
short int     UIAttr::getForeground() { return m_fgcolor; } 
short int     UIAttr::getBackground() { return m_bgcolor; } 
UIMarker      UIAttr::getMarker() { return m_marker; } 
short int     UIAttr::getMarkerColor() { return m_markercolor; } 
short int     UIAttr::getSpan() { return m_span; };


 
