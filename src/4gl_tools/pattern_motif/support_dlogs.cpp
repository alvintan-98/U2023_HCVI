////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// define VALDBG 1

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <UTL_ModelSupport.h>

#include <Xm/Xm.h>
#include <X11/Intrinsic.h>
#include <Xm/MwmUtil.h>

#include <Xm/ScrollBar.h>
#include <Xm/ScrolledW.h>
#include <Xm/CascadeB.h>
#include <Xm/PushB.h>
#include <Xm/MainW.h>
#include <Xm/Separator.h>
#include <Xm/Text.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/DialogS.h>
#include <Xm/RowColumn.h>
#include <Xm/FileSB.h>

#ifndef DEVICE_HXX
#include <Device.hxx>
#endif
#include <support_dlogs.hxx>
#include <pt.hxx>
#include <patTool.hxx>
#include <Source_Selection.hxx> // for chk_extension
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif
#ifndef PatDisp_H
#endif
#ifndef PATDISPP_H
#include <patDispP.hxx>
#endif

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
extern XmString ComboBoxGetSelectedItem( Widget combobox );
extern void ComboBoxDeleteAllItems( Widget combobox );
void AlertStatus (const  char* string ); //86643 5/12/2004 VG
void PostPatternLoadActions();  // in main.cpp

//
// UDIG
// UDIG
//

/*
 * FUNCTION: edit_cut_cb
 *  PURPOSE: handles cutting the selected data
 */
void edit_cut_cb( CapSheet *sheet )
{
  int row = 0, col = 0, tr=0, tc=0;
  // first set up the selection area if the focused widget is
  // a spreadsheet. Note that if there is already a selection,
  // we leave it alone.
   if ( sheet )
    {
      Widget focused_w = sheet->GetWidget();
      TR_DEBUG3 ( PATTERN_TOOL, BIT_6, 0, "edit_cut_cb( 0x%X %s) fwid=%s ", sheet,
		  sheet? (XtName(sheet->GetWidget()) ): "NULL",  focused_w ? (XtName(focused_w ) ): "NULL" );
      // the spreadsheet's ccp works off of the selected cells
      if ( !sheet->SelectedCells( row, col, tr, tc ) )
        {
	  // no one is selected... try to select the entry cell
	  if ( sheet->EntryCell ( row, col ) )
            {
	      sheet->SelectCells( row, col, row, col );
            }
	  // otherwise nothing is selected
        }
      // now do the cut
      evm_cut (focused_w); // cut service
      sheet->RedrawAll();  // update sheet
    }
}

/*
 * FUNCTION: edit_copy_cb
 *  PURPOSE: handles copying the selected data
 */
void edit_copy_cb( CapSheet *sheet )
{
  int row = 0, col = 0, tr=0, tc=0;
  if ( sheet )
    {
      Widget focused_w = sheet->GetWidget();  // XmGetFocusWidget ( ThePatApp->GetShell() );
      TR_DEBUG3 ( PATTERN_TOOL, BIT_6, 0, "edit_copy_cb( 0x%X %s) fwid=%s ", sheet,
		  sheet? (XtName(sheet->GetWidget()) ): "NULL",  focused_w ? (XtName(focused_w ) ): "NULL" );
      // the spreadsheet's ccp works off of the selected cells
      if ( !sheet->SelectedCells( row, col, tr, tc ) )
        {
	  // no one is selected... try to select the entry cell
	  if ( sheet->EntryCell ( row, col ) )
            {
	      sheet->SelectCells( row, col, row, col );
            }
	  // otherwise nothing is selected
        }
      // now do the copy
      evm_copy( focused_w );
    }
}

/*
 * FUNCTION:  edit_paste_cb
 *  PURPOSE:  Paste the contents of the paste buffer into the currently
 *            selected text region.
 */
void edit_paste_cb( CapSheet *sheet )
{
  if ( sheet )
    {
      Widget focused_w = sheet->GetWidget();  // XmGetFocusWidget ( ThePatApp->GetShell() );
      TR_DEBUG4 ( PATTERN_TOOL, BIT_6, 0, "edit_paste_cb( 0x%X %s) fwid=%s, canpaste = %s ", sheet,
		  sheet? (XtName(sheet->GetWidget()) ): "NULL",  focused_w ? (XtName(focused_w ) ): "NULL",
		  sheet->CanPasteClipboard()?"True":"false"  );

      // now do the paste
      evm_paste ( focused_w );
      sheet->RedrawAll();
    }
}


// off the net std string tokenizers
std::vector<std::string> &netsplit(const std::string &s, char delim, std::vector<std::string> &elems)
{
  std::stringstream ss(s);
  std::string item;
  while(std::getline(ss, item, delim))
    {
      elems.push_back(item);
    }
  return elems;
}

std::vector<std::string> netsplit(const std::string &s, char delim)
{
  std::vector<std::string> elems;
  return netsplit(s, delim, elems);
}

// http://www.codeproject.com/Articles/10880/A-trim-implementation-for-std-string
void trim2(string& str)
{
  string::size_type pos = str.find_last_not_of(' ');
  if(pos != string::npos) {
    str.erase(pos + 1);
    pos = str.find_first_not_of(' ');
    if(pos != string::npos) str.erase(0, pos);
  }
  else str.erase(str.begin(), str.end());
}


// try casting it to everything and see which works ?
// there has to be similar functionality already in
// there doesnt there?

// get type of an UnknownElement
int getElementType ( const json::UnknownElement& element )
{
  try
    {
      const json::Object &wasobj = element;
      //   std::cout << "Element cast to Object = " << &wasobj << std::endl;
      return CJT_OBJECT;
    }
  catch(...)
    {
    }

  try
    {
      const json::Array &wasarr = element;
      //   std::cout << "Element cast to Array = " << &wasarr << std::endl;
      return CJT_ARRAY;
    }
  catch(...)
    {
    }

  try
    {
      const json::Number &wasnum = element;
      //  std::cout << "Element cast to Number = " << &wasnum << std::endl;
      return CJT_NUMBER;
    }
  catch(...)
    {
    }

  try
    {
      const json::Boolean &wasboo = element;
      //    std::cout << "Element cast to Boolean = " << &wasboo << std::endl;
      return CJT_BOOL;
    }
  catch(...)
    {
    }

  try
    {
      const json::String &wasstr = element;
      //   std::cout << "Element cast to String  = " << &wasstr << std::endl;
      return CJT_STRING;
    }
  catch(...)
    {
    }

  try
    {
      const json::Null &wasnull = element;
      //     std::cout << "Element cast to Null = " << &wasnull << std::endl;
      return CJT_NULL;
    }
  catch(...)
    {
    }
  return CJT_UNKNOWN;
}

// get type for a member, use our rad element type finder
int getMemberType ( const json::Object::Member& member )
{
  return getElementType ( member.element );
}


void discover_object ( const json::Object::Member& foo );


void discover_number ( const json::Object::Member& foo )
{
  const json::Number &wasnum = foo.element;
  std::cout << "Number[" << foo.name << "] = " << wasnum.Value() << std::endl;
}

void discover_null ( const json::Object::Member& foo )
{
  const json::Null &wasnull = foo.element;
  std::cout << "Null[" << foo.name << "] = null" << std::endl;
}

void discover_bool ( const json::Object::Member& foo )
{
  const json::Boolean &wasboo = foo.element;
  std::cout << "Bool[" << foo.name << "] = " << wasboo.Value() << std::endl;
}

void discover_string ( const json::Object::Member& foo )
{
  const json::String &wasstr = foo.element;
  std::cout << "String[" << foo.name << "] = " << wasstr.Value() << std::endl;
}

void discover_array ( const json::Object::Member& foo )
{
  int nn=0;
  const json::Array &wasarr = foo.element;
  std::cout << "Array[" << foo.name << "] = " << &wasarr << "  [" <<std::endl;
  json::Array::const_iterator ita;
  for ( ita = wasarr.Begin(); ita != wasarr.End(); ita++)
    {
      int cjetype = getElementType(*ita); // std::cout << "type=" << getCJTypeName(cjetype) <<  std::endl;
      std::ostringstream strx;
      strx << nn;  // convert int to string
      json::Object::Member foo2; // make a member so we can use the discover functions
      foo2.name = strx.str();    // fill in the index as the name of the fake member
      foo2.element = *ita;       // and prime the element to disposition
      if ( cjetype == CJT_NULL ) discover_null (foo2);
      else if ( cjetype == CJT_OBJECT ) discover_object (foo2);
      else if ( cjetype == CJT_ARRAY ) discover_array (foo2);
      else if ( cjetype == CJT_NUMBER ) discover_number (foo2);
      else if ( cjetype == CJT_BOOL ) discover_bool (foo2);
      else if ( cjetype == CJT_STRING ) discover_string (foo2);

      nn++;  // inc the index
    }
  std::cout << "]" << std::endl;
}

void discover_object ( const json::Object::Member& foo )
{
  const json::Object &wasobj = foo.element;
  std::cout << "Object["  << foo.name << "] = " << &wasobj << "  {" <<std::endl;

  json::Object::const_iterator it;
  for ( it = wasobj.Begin(); it != wasobj.End(); it++)
    {
      const json::Object::Member &foo2 = *it;
      int cjtype = getMemberType(foo2);
      // std::cout << "object Member[" << foo.name << "] type = " << getCJTypeName(cjtype) << std::endl;
      if ( cjtype == CJT_NULL ) discover_null (foo2);
      else if ( cjtype == CJT_OBJECT ) discover_object (foo2);
      else if ( cjtype == CJT_ARRAY ) discover_array (foo2);
      else if ( cjtype == CJT_NUMBER ) discover_number (foo2);
      else if ( cjtype == CJT_BOOL ) discover_bool (foo2);
      else if ( cjtype == CJT_STRING ) discover_string (foo2);
    }

  std::cout << "}" << std::endl;
}


// more concise accessors, returns true if successful, fail is false
// we have to convert in a try block because it throws on a type mismatch
// sheesh.
int get_json_int ( const json::Object &myobj, const std::string &name, int *num )
{
  json::Object::const_iterator itj = myobj.Find( name );
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj;
      try
	{
 	  const json::Number &wasnum = foo.element;
	  *num = (int)wasnum;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}


int get_json_str ( const json::Object &myobj, const std::string &name, std::string &str )
{
  json::Object::const_iterator itj = myobj.Find( name );
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj;
      try
	{
 	  const json::String &wass = foo.element;
	  str = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}

int get_json_obj ( const json::Object &myobj, const std::string &name, json::Object &obj )
{
  json::Object::const_iterator itj = myobj.Find( name );
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj;
      try
	{
 	  const json::Object &wass = foo.element;
	  obj = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}

int get_json_array ( const json::Object &myobj, const std::string &name, json::Array &arry )
{
  json::Object::const_iterator itj = myobj.Find( name );
  if ( itj != myobj.End() )
    {
      const json::Object::Member &foo = *itj;
      try
	{
 	  const json::Array &wass = foo.element;
	  arry = wass;
	  return true;
	}
      catch(...)
	{
	  return false;
	}
    }
  return false;
}


bool UIBlock::isJsonFormat ( const std::string &str )
{
  if (str.empty()) return false;
  if (str[0] == '{' ) return true;
  return false;
}


UIAttr* UIBlock::GetAttrByHandle( int handle )
{
  int nn = 0;
  for ( nn=0; nn<m_attrdb.size(); nn++)
    if ( m_attrdb[nn]->getHandle() == handle )
      return m_attrdb[nn];
  return NULL;
}

UIAttr* UIBlock::GetAttrByIndex( int indx )
{
  if ( indx > -1 && indx < m_attrdb.size() )
    return m_attrdb[indx];
  return NULL;
}

UIChoice* UIBlock::GetChoiceByIndex( int indx )
{
  if ( indx > -1 && indx < m_choicesdb.size() )
    return m_choicesdb[indx];
  return NULL;
}

UIChoice* UIBlock::GetChoiceByName( const std::string &name )
{
  int nn = 0;
  for ( nn=0; nn< m_choicesdb.size(); nn++)
    if ( m_choicesdb[nn]->getName().compare(name) == 0 )
      return m_choicesdb[nn];
  return NULL;
}


int UIBlock::decode_JSON_attrs ( const json::Array &attrs )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::decode_JSON_attrs() has %d attrs",
	      attrs.Size() );
  int nn = 0, tf = 0, myhandle = 0;
  UIAttr *myattr = NULL;
  for ( nn=0; nn<attrs.Size(); nn++)
    {
      const json::Object attrx = attrs[nn];
      myattr = NULL;

      // get the attrx handle ...
      if (!get_json_int(attrx, "h", &myhandle ) )
	{
	  myhandle = -1;
	}

      myattr = GetAttrByHandle (myhandle);

      // if not create one...
      if ( myattr == NULL )
	{
	  myattr = new UIAttr(); // build the attr database
	  myattr->setHandle(myhandle); // and hookup the handle
	  add_attr (myattr); // use the accessor
	}

      //
      // then fill in (set) the states
      //
      if ( get_json_int(attrx, "t", &tf ) ) // type
	{
	  myattr->setType((UIType)tf );
	}

      if ( get_json_int(attrx, "a", &tf ) )  // alignment
	{
	  myattr->setAlign ((UIAlign)tf );
	}

      if ( get_json_int(attrx, "j", &tf ) ) // justify
	{
	  myattr->setJustify ((UIJustify)tf );
	}

      if ( get_json_int(attrx, "o", &tf ) )  // Orientation
	{
	  myattr->setOrientation((UIOrientation)tf );
	}

      if ( get_json_int(attrx, "m", &tf ) )  // marker
	{
	  myattr->setMarker((UIMarker)tf );
	}

      if ( get_json_int(attrx, "g", &tf ) )  // typearg
	{
	  myattr->setTypeArg ((short int)tf );
	}

      if ( get_json_int(attrx, "f", &tf ) ) // fgcolor
	{
	  myattr->setForeground(tf);
	}

      if ( get_json_int(attrx, "b", &tf ) )  // bgcolor
	{
	  myattr->setBackground(tf);
	}

      if ( get_json_int(attrx, "c", &tf ) )  // markercolor
	{
	  myattr->setMarkerColor (tf);
	}

      if ( get_json_int(attrx, "s", &tf ) ) //span
	{
	  myattr->setSpan (( short int )tf );
	}
    }
  //  if weve had changes, send back a flag.
  return 0;
}

int UIBlock::decode_JSON_combos (const json::Array &combos )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::decode_JSON_combos() has %d combos",
	      combos.Size() );

  MotifChoice *myc = NULL;
  int nn = 0;
  for ( nn=0; nn<combos.Size(); nn++)
    {
      json::Object combox = combos[nn];
      json::Object::const_iterator it;
      for ( it = combox.Begin(); it != combox.End(); it++)
	{
	  const json::Object::Member &foo = *it;
	  int cjtype = getMemberType(foo);
 	  myc = ( MotifChoice *) GetChoiceByName( foo.name );  // interface with database
 	  if ( myc == NULL )
	    {
	      myc = new MotifChoice(foo.name); // name didnt exist, create it
	      // myc->setName(foo.name); // add the name, too bad there is no ctor to do this
	      add_choice (myc);    // and insert it in the database
	    }
	  else // it should zap it and use sets or adds
	    myc->clear();

	  if ( cjtype == CJT_ARRAY ) // minimal error resistance... it SHOULD contain an array of strings
	    {
	      int ii=0; // array index counter
	      const json::Array &wasarr = foo.element;
	      json::Array::const_iterator ita;
	      for ( ita = wasarr.Begin(); ita != wasarr.End(); ita++)
		{
		  int cjetype = getElementType(*ita);
		  json::Object::Member foo2;   // make a member so we can use the discover functions
		  foo2.name = "";              // doent need a name...
		  foo2.element = *ita;         // and prime the element to disposition
		  if ( cjetype == CJT_STRING ) // minimal error resistance... it SHOULD be a string
		    {
		      const json::String &wasstr = foo2.element;
		       myc->setChoice(ii,wasstr.Value());
		       //myc->addChoice( wasstr.Value());
		    }
		  ii++;  // inc the index
		}
	    }

  	  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::decode_JSON_combos() combo[%d] = %s",
  		      nn, myc?myc->getName().c_str():"(NULL)" );
	  // printf ("UIBlock::decode_JSON_combos() combo[%d] = %s\n", nn, myc?myc->getName().c_str():"NULL" );
	  if(myc)
	    {
	      int zz=0;
	      for ( zz=0; zz<myc->num(); zz++)
		{
		  std::string str;
		  myc->getChoice(zz,str);
		  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::decode_JSON_combos()   [%d] = %s",
			      zz, str.c_str() );
		  //  printf ("UIBlock::decode_JSON_combos()   [%d] = %s\n", zz, str.c_str() );
		}
	    }
	}
    }
  return 0;
}

int UIBlock::decode_JSON_cells ( const json::Array &cells )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::decode_JSON_cells() has %d cells", cells.Size() );
  int nn = 0, tf = 0;
  std::string cstr;
  for ( nn=0; nn<cells.Size(); nn++)
    {
      const json::Object cellx = cells[nn];
      transferCell mycell;

      if ( get_json_int( cellx, "x", &tf ) )  // x/row
	mycell.x = tf;
      else mycell.x = -1;

      if ( get_json_int( cellx, "y", &tf ) ) // y/col
	  mycell.y = tf;
      else mycell.y = -1;

      if ( get_json_int( cellx, "z", &tf ) ) // z - another dimension
	mycell.z = tf;
      else mycell.z = -1;

      if ( get_json_int( cellx, "a", &tf ) ) // attr handle
	mycell.attr = tf;
      else mycell.attr = -1;

      if ( get_json_int( cellx, "c", &tf ) ) // combo handle
	mycell.cmbo = tf;
      else mycell.cmbo = -1;

      if ( get_json_int( cellx, "s", &tf ) ) // select
	mycell.sel = tf;
      else mycell.sel = -1;

      if ( get_json_int( cellx, "e", &tf ) ) // enable
	mycell.ena = tf;
      else mycell.ena = 1;

      if ( get_json_str( cellx, "d", cstr )) // display string
	mycell.dsply = cstr;

      if ( get_json_str( cellx, "v", cstr ))  // cmd value string
	mycell.expr = cstr;

      if ( get_json_str( cellx, "t", cstr ))  // tooltip string
	mycell.tip = cstr;

      if ( get_json_int( cellx, "w", &tf ) )   // warning!
	mycell.warn = tf;
      else mycell.warn = 0;

      createCell (mycell);
    }
  return 0;
}

void UIBlock::format_initialize ( std::string &cmd )
{
  json::Object updater;

  updater["command"] = json::String("Initialize");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number (get_view_handle());
  updater["domain"] = json::Number (get_domain() );   // encode target domain on all sent messages

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
      TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "format_initialize  = `%s`", cmd.c_str() );
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL UIBlock::format_initialize() %s ", EV_NS(e.what()) );
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}


void UIBlock::format_update ( std::string &cmd, int row, int col, const std::string &str )
{
  json::Object updater;
  json::Array cellarray;
  json::Object payload;

  updater["command"] = json::String("Update");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number (get_view_handle());
  updater["domain"] = json::Number (get_domain());   // encode target domain on all sent messages
  payload["x"] = json::Number (row);
  payload["y"] = json::Number (col);
  payload["d"] = json::String(str);
  cellarray[0] = payload;
  updater["cells"] = cellarray;

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
      TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::format_update() wrote = `%s`", cmd.c_str() );
     }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL UIBlock::format_update() %s ", EV_NS(e.what()) );
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}

void UIBlock::format_updates ( std::string &cmd, const std::vector <transferCell> &updates )
{
  int nn = 0;
  json::Object updater;
  json::Array cellarray;
  json::Object payload;

  updater["command"] = json::String("Update");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number(get_view_handle());
  updater["domain"] = json::Number (get_domain());   // encode target domain on all sent messages

  for ( nn=0; nn<updates.size(); nn++)
    {
      payload["x"] = json::Number (updates[nn].x);
      payload["y"] = json::Number (updates[nn].y);
      payload["d"] = json::String(updates[nn].dsply);
      cellarray[nn] = payload;
    }
  updater["cells"] = cellarray;

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
      TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::format_updates() wrote = `%s`", cmd.c_str() );
     }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL UIBlock::format_updates() %s ", EV_NS(e.what()) );
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}



void UIBlock::createCell( transferCell & )
{
}

uiblockAction  UIBlock::getAction ( const std::string &name )
{
  if ( name.compare ("Initialize" ) == 0 ) return uiblockActionInit;
  else if ( name.compare ("Create" ) == 0 ) return uiblockActionCreate;
  else if ( name.compare ("Read" ) == 0 ) return uiblockActionRead;
  else if ( name.compare ("Update" ) == 0 ) return uiblockActionUpdate;
  else if ( name.compare ("Delete" ) == 0 ) return uiblockActionDelete;
  else if ( name.compare ("Reload" ) == 0 ) return uiblockActionReload;
  return uiblockActionLast;
}

void UIBlock::InitializeAction()  // base class does nutin.
{
}

void UIBlock::clear_attrs()
{
  // dont leak memory!
  for ( std::vector <UIAttr*>::const_iterator ii = m_attrdb.begin(),
	  ee = m_attrdb.end(); ii != ee; ++ii)
    delete *ii;

  m_attrdb.clear();
}

void UIBlock::clear_choices()
{
 for ( std::vector <UIChoice*>::const_iterator ii = m_choicesdb.begin(),
	 ee = m_choicesdb.end(); ii != ee; ++ii)
    delete *ii;

  m_choicesdb.clear();
}

void UIBlock::add_attr( UIAttr *uia )
{
  m_attrdb.push_back(uia);
}

void UIBlock::add_choice (UIChoice *uich)
{
  m_choicesdb.push_back(uich );
}

int UIBlock::num_attr()
{
  return m_attrdb.size();
}

int UIBlock::num_choice()
{
  return m_choicesdb.size();
}

void UIBlock::set_view_handle()
{
    static unsigned int seed = time(0);
    m_view_handle = rand_r(&seed);
}



//------------------------------------------------------------------
// capitem
//------------------------------------------------------------------

void CapItem::nominal_state()  // what to do with no data or communication
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "CapItem::nominal_state() wid=%X", m_widget );
  if ( m_widget )
    {
      // if its got text entry capibilities, clear the text
      // ... (here)

      // and make it insensitive
      XtSetSensitive( m_widget, false);
    }
}

void CapItem::format_read ( std::string &cmd )
{
  json::Object updater;

  updater["command"] = json::String("Read");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number (get_view_handle());
  updater["domain"] = json::Number (get_domain());   // encode target domain on all sent messages

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
      TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "format_read = `%s`", cmd.c_str() );
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapItem::format_read() %s", EV_NS(e.what()));
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}



void CapItem::send_cap_request(uiblockAction action ) // collect actions and send json string to servant
{
  std::string mystring;

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
    case uiblockActionCreate:   // create servant object (command)
      {
	mystring = "{ \"command\" : \"Create\" }";
      }
      break;
    case uiblockActionRead:     // retrieve servant object data
      {
	format_read( mystring );
      }
      break;
    case uiblockActionUpdate:   // modify servant object data (command)
      {
	mystring = "{ \"command\" : \"Update\" }";
      }
      break;
    case uiblockActionDelete:   // destroy servant object (command)
      {
	mystring = "{ \"command\" : \"Delete\" }";
      }
      break;
    case uiblockActionReload : // window range of data
      {
	mystring = "{ \"command\" : \"Reload\", windowWidth : 16, windowHeight : 24 }";
      }
      break;
    }

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapItem::send_cap_request() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapItem::send_cap_request(%s) `%s`",
		m_resource_name.c_str(), mystring.c_str() );
      nominal_state();
    }

}

void CapItem::InitializeAction()
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapItem::InitializeAction (%s) RCV INIT ",
	      m_resource_name.c_str() );

  clear_attrs(); // we start from nothing
  clear_choices(); // we start from nothing
  set_widget_string ("");  // clear out widget string specifically
}


void CapItem::JSONCommand( const json::Object &directive )
{
  std::string incmd;  // incoming command
  std::string inres; // incoming resourcs
  int inview = 0;  // the view handle
  int inrows = 0;  // number of rows
  int incols = 0;  // number of cols

  get_json_str ( directive, "command", incmd );  // read (known) keyword values out of message
  get_json_str ( directive, "resource", inres);
  get_json_int ( directive, "view", &inview);
  get_json_int ( directive, "rows", &inrows);
  get_json_int ( directive, "cols", &incols);
  get_json_int ( directive, "domain", &m_domain);

  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "CapItem::JSONCommand(%s,%s) ",
	      inres.c_str(), incmd.c_str() );

//   std::cout << m_resource_name << "CapItem Command = " << incmd  << std::endl;
//   std::cout << m_resource_name << "CapItem resource = " << inres  << std::endl;
//   std::cout << m_resource_name << "CapItem view = " << inview  << std::endl;
//   std::cout << m_resource_name << "CapItem rows = " << inrows  << std::endl;
//   std::cout << m_resource_name << "CapItem cols  = " << incols  << std::endl;

  uiblockAction myaction = getAction (incmd);  // what we want to do

  if ( myaction == uiblockActionInit )
    {
      InitializeAction();
    }
  if ( myaction == uiblockActionRead        // read something
	|| myaction == uiblockActionInit )  // init can send back stuff too
    {
      // it may have a set of attrs -- this could be informational
      //  or they could have been changes in an attr, which could
      //  cause a zapall, or... otherwise check & merge
      const json::Object::const_iterator itj = directive.Find("attrs");
      if (itj != directive.End())
	{
	  const json::Object::Member &fooa = *itj;
	  const json::Array &nara = fooa.element;
	  int did = decode_JSON_attrs (nara);
	}

      // it may have a set of combos -- do a check & merge operation
      const json::Object::const_iterator itk = directive.Find("combos");
      if (itk != directive.End())
	{
	  const json::Object::Member &fooc = *itk;
	  const json::Array &narc = fooc.element;
	  decode_JSON_combos (narc);
	}

      // it may have a set of cells
      // process with a zap & createcell?
      const json::Object::const_iterator itl = directive.Find("cells");
      if (itl != directive.End())
	{
	  const json::Object::Member &foox = *itl;
	  const json::Array &nars = foox.element;
	  decode_JSON_cells (nars);
	}

    }

  if (  myaction == uiblockActionUpdate ) // 148535 update response actions
    {
      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }

  if (  myaction == uiblockActionDelete ) // 148983 delete response actions
    {
      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }
}

void CapItem::createCell( transferCell &txcell )
{
  if ( m_widget )
    XtSetSensitive( m_widget, txcell.ena );

  set_widget_string (txcell.dsply);

  int myattr = txcell.attr;
  if (txcell.attr > -1 )   // 153561 see if there is an attr
    {
      UIAttr *attr = GetAttrByHandle(myattr); // look up attr
      if ( attr) // decode attr effects
	{
	  if ( attr->getType() == uiReadOnly )  //153561 ro attr will trump the cell's ena field
	    XtSetSensitive( m_widget, false );
	}
    }
}


void CapItem::get_cap_response() // go fetch the stuff accumulated in the servant
{
  std::string mystring;
  try
    {
      m_cap->getS( m_resource_name, mystring ); // get the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapItem::get_cap_response () %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapItem::get_cap_response(%s)\n",
	 	m_resource_name.c_str());
      nominal_state();
    }

  // then discover, deploy contents

  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "CapItem::get_cap_response %s = `%s`", m_resource_name.c_str(), mystring.c_str() );
  if ( mystring.compare("NONE") == 0 )
    {
      nominal_state();
    }
  else if ( mystring.compare("EXECBUSY") == 0  )
    {
      // need to forward a message to the user that
      // the test program is executing, and they will
      // have to wait...
    }
  else if ( mystring.empty() )
    {
      // no data... this is allowed, I guess
    }
  else if ( isJsonFormat(mystring) ) // add JSON command detector here
    {
      try
	{
	  json::Object m_directive;
	  std::istringstream myiss( mystring );
	  json::Reader::Read( m_directive, myiss );

	  JSONCommand (m_directive);
	}
      catch ( json::Reader::ParseException& ee)
	{
	  // lines/offsets are zero-indexed, so bump them up by one for human presentation
	  std::cout << "Caught json::ParseException: "
		    << ee.what()
		    << ", Line/offset: "
		    << ee.m_locTokenBegin.m_nLine + 1
		    << '/'
		    << ee.m_locTokenBegin.m_nLineOffset + 1
		    << std::endl
		    << std::endl;
	}
      catch (exception& e)
	{
	  std::cout << "FAIL CapItem::get_cap_response() json " << e.what() << std::endl;
	}
     }
}

void CapItem::set_widget_string ( const std::string &str )
{
   if ( m_widget )
    {
       if ( XmIsText(m_widget) )  // text
	{
	  XmTextSetString ( m_widget, (char*)str.c_str() );
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "CapItem::set_widget_string(%s) text widget=%X",str.c_str(), m_widget );
	}
      else if ( XmIsTextField(m_widget) ) //textfield
	{
	  XmTextFieldSetString ( m_widget, (char*)str.c_str() );
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "CapItem::set_widget_string(%s) textfield widget=%X",str.c_str(), m_widget );
	}
      else if (XmIsToggleButton (m_widget) ) // toggle,check,radio
	{
	  bool state = true;
	  if ( str.compare ("off") == 0 ) state = false;
	  else if ( str.compare ("0") == 0 ) state = false;
	  else if ( str.compare ("false") == 0 ) state = false;
	  XmToggleButtonSetState (m_widget, state, false );
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "CapItem::set_widget_string(%s) toggle widget=%X",str.c_str(), m_widget );
	}
      else if (XmIsLabel( m_widget) )
	{
	  change_motif_label ( m_widget, (const char *)str.c_str() );
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "CapItem::set_widget_string(%s) label widget=%X",str.c_str(), m_widget );
	}
      else if (XmIsPushButton( m_widget) )
	{
	  change_motif_label ( m_widget, (const char *)str.c_str() );
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "CapItem::set_widget_string(%s) push widget=%X",str.c_str(), m_widget );
	}
      else //unsupported type
	{
	  // bad.
	  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "CapItem::set_widget_string(%s) unsupported widget=%X",
		      str.c_str(), m_widget );
	}
    }
}

void CapItem::get_widget_string ( std::string &str )
{
  str = "NONE";

  if ( m_widget )
    {
      if ( XmIsText(m_widget) )  // text
	{
	  char *strx = XmTextGetString ( m_widget );
	  str = strx;
	  XtFree(strx);
	}
      else if ( XmIsTextField(m_widget) )
	{
	  char *strx = XmTextFieldGetString ( m_widget );
	  str = strx;
	  XtFree(strx);
	}
      else if ( XmIsToggleButton (m_widget) ) // toggle,check,radio
	{
	  bool state = XmToggleButtonGetState (m_widget);
	  if (state == true ) str = "on";
	  else str = "off";
	}
      else if ( XmIsLabel( m_widget) )
	{
	  //change_motif_label ( m_widget, (const char *)str.c_str() );
	}
      else if ( XmIsPushButton( m_widget) )
	{
	  //change_motif_label ( m_widget, (const char *)str.c_str() );
	}
      else // unsupported type
	{
	  // bad.
	}
    }
}


void CapItem::onAction ( uiblockAction act ) // directive to do action 148535
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapItem::onAction(%d)", act );
  switch (act)
    {
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionReload:   // reload exising content
    case uiblockActionLast:      // end of the line
    default:
      break;
    case uiblockActionRead:     // retrieve servant object data
      send_cap_request (uiblockActionRead);
      break;
    case uiblockActionInit:     // initialize servant
      send_cap_request (uiblockActionInit );
      break;
    }
}

//------------------------------------------------------------------
// capsheet
//------------------------------------------------------------------


CapSheet::CapSheet( Cosmos::CapArea::Pointer capptr, const LTXC::Cosmos::Token &resource_name,
	    Widget sheet, Widget HSB, Widget VSB )
  :  SpreadsheetInterface(),
     UIBlock ( capptr, resource_name ), // what resource we are representing
     m_srows(0),
     m_scols(0), // sheet rows, columns
     m_winrows(0),
     m_wincols(0),  // size of the cachetable data window
     m_cacheTable(NULL),    // lazy local data repository
     m_hrows(0),
     m_hcols(0),
     m_trow(0),
     m_brow(0),   // row, col position to read
     m_lcol(0),
     m_rcol(0),   // visible number of rows, cols
     m_magiccell(false),  //does this sheet support the magic cell?
     m_magiccell_isrow(true),  // is magic cell in a row?
     m_magiccell_index(-1), // index of the magic cell?
     m_popup_menu(NULL), // m3 popup menus
     m_cell_popups(), // cell popup index
     m_spans() ///< span/overlap database
{
   XtVaSetValues ( sheet,  // connect the dots....... 3-27-03 VG (reconnect them 8/3/12)
		  spreadsheetNinterface, this,
		  spreadsheetNhScrollBar, HSB,
		  spreadsheetNvScrollBar, VSB,
		  NULL );

  xmAddMouseEventHandler( sheet );  // add M2 mouse wheel support

  SetDimensions( 1, 1 );
  EnableRowDragging(0);
  DisableResizeDragging(True, False);
  EnableCutPaste(true);
  m_cacheTable = new CacheTable; // persistant client side data store
  set_widget (sheet);
}

CapSheet::~CapSheet()
{
  if( m_popup_menu )
    {
      delete m_popup_menu;
      m_popup_menu = NULL;
    }

  m_spans.clear();

  delete m_cacheTable;
  m_cacheTable = NULL;
  clear_attrs();
  clear_choices();

  m_cell_popups.clear();
}

void CapSheet::nominal_state()  // what to do with no data or communication
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::nominal_state() wid=%X", GetWidget() );
  // take out the cache
  zapCache();
  // clear sheet rows, columns
  m_srows=0;
  m_scols=0;
  // fix up the sheet
  Redimension();
  // and make it insensitive
  XtSetSensitive( GetWidget(), false);
}

// declare a magic cell and where it should be.
// a magic cell will add a synthetic r/c to the sheet
void CapSheet::MagicCell ( bool ena, bool isrow, int indx )
{
  m_magiccell = ena;  //does this sheet support the magic cell?
  m_magiccell_isrow = isrow;  // is magic cell in a row?
  m_magiccell_index = indx; // index of the magic cell?
}

int CapSheet::GetNumRows() const
{
  return m_srows;
}

int CapSheet::GetNumCols() const
{
   return m_scols;
}

void CapSheet::DebugDump()
{
  fprintf ( stderr, "CapSheet %tX `%s`\n", (uintptr_t)this, m_resource_name.c_str() );		// 32_to_64_porting
  fprintf ( stderr, "\tsize=%dx%d, window=%dx%d \n",m_srows,m_scols,m_winrows, m_wincols );
  fprintf ( stderr, "\tm_cacheTable %tX\n", (uintptr_t)m_cacheTable );
  fprintf ( stderr, "\tm_attrdb has %d attrs\n", num_attr());
  fprintf ( stderr, "\tm_choicesdb has %d combos\n", num_choice());
  fprintf ( stderr, "\tmagiccell %s, %s [%d] \n",
	    m_magiccell?"true":"false", m_magiccell_isrow?"row":"col", m_magiccell_index  );

  int rr=0,cc=0;
  for ( rr=0; rr<m_srows; rr++)
    {
      for ( cc=0; cc<m_scols; cc++)
	{
	  fprintf ( stderr,"\t\tcell[%d,%d] = %s\n",
		    rr,cc,
		    getCellText(rr,cc)? getCellText(rr,cc): "(NULL)" );
	}
    }
}


// cache these sizes because mark edel will
// only allow you to set them, and not get
// them back.
void CapSheet::SetHeadRow( int nn )
{
  m_hrows = nn;
  SetScrollRow( m_hrows ); // and tell the sheet
}

void CapSheet::SetHeadCol( int nn )
{
  m_hcols = nn;
  SetScrollCol(m_hcols);
}

char *CapSheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  CacheCell *cell = m_cacheTable->GetCell(row, col);

  if( cell == NULL )
    requestCell( row, col);
  cell = m_cacheTable->GetCell(row,col); // see if we can get it now

  if( cell )
    {
      return(SHStrDup(cell->FetchCellString(ev_ShowValue)));
    }

  return SHStrDup(NULL);
}

// Separate out how we get to the whole setting of cell text and updating the size
// of the spreadsheet. This allows us to implement this complex set of behaviors in
// one place 100088 5-11-2005 MEM  maybe. VG
Boolean CapSheet::StoreCellText( int row, int col, const char *text, Boolean isCellOp, SHUndoEvent *shEvent )
{
  TR_DEBUG5 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::StoreCellText(%d,%d,`%s`,%d,%X)",
	      row, col, text?text: "(NULL)", isCellOp, shEvent);
  Boolean rval = False;
  int previous_rows = GetNumRows();
  int previous_cols = GetNumCols();

  const char *got = getCellText( row, col ); // VG-UTT
  if( (got == NULL || *got == '\0')  && (text == NULL || *text == '\0') ) // object string is NULL,
    return(True); // and the entered string == "", just return, dont tell the object

  // From USING: In these cases, when isCellOp is true, the routine should treat
  // the incoming text as representing the entire contents of the cell, and when
  // it is false, it should treat it as text entry.
  if( ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    if( !isCellOp && strcmp ( got, text ) == 0 ) //have contents, current and new equal contents
      return(True); // just return, there is no change, do not tell the object.

  TR_DEBUG3 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::StoreCellText(%d,%d,%s)", row, col, text?text: "(NULL)" );

  try
    {
      std::string mystring;
      format_update ( mystring, row, col, text?text:"" ); // send the JSON formatted string genius
      m_cap->setS( m_resource_name, mystring );
     }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapSheet::StoreCellText() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapSheet::StoreCellText (%s)",
		m_resource_name.c_str());
    }

  // zap the sheet cachecells? will this make the update happy?
  zapCache();

  if ( m_magiccell ) // 151701 was this the magic cell? if so, redimension
    {                // the sheet. otherwise we are just spinning needlessly.
      if (m_magiccell_isrow) // row base orientation
	{
	  if (col == m_magiccell_index && row == NRows() - 1 )
	     Redimension();
	}
      else  // column base orientation
	{
	  if (col ==  NCols() - 1 && row == m_magiccell_index )
	     Redimension();
	}
    }

  return True;
}

void CapSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style )
{
  style->baseStyle = SH_STY_PLAIN; // start by setting the default style

  CacheCell * cell = m_cacheTable->GetCell(ss_row, ss_col);

  if( cell == NULL )
    requestCell( ss_row, ss_col);
  cell = m_cacheTable->GetCell(ss_row,ss_col); // see if we can get it now

  if( cell )
    {
      const SHStyleData * cell_style = cell->FetchCellStyle();
      if( cell_style )
        {
	  *style = *cell_style;
	  if ( cell_style->baseStyle == SH_STY_COMBO_BOX ) // elegant design to get combos
	    {
	      int whichcombo = cell->GetSpare1();
	      MotifChoice *combo = (MotifChoice*)GetChoiceByIndex(whichcombo);
	      if (combo)
		{
		  SS_CHOICE_STRING * choices = combo->sheetstrs;
		  if(choices && choices->num_strings > 0 && choices->strings)
		    {
		      style->changeChoiceList((const char**)choices->strings,
					      choices->num_strings, False);
		    }
		}
	    }
        }
    }
}

int CapSheet::numSpan() const  // num span regions
{
  return m_spans.size();
}

int CapSheet::setSpan( int indx, int row, int col ) // program span regions, collect TL and BR corners
{
   if ( indx >= numSpan() ) // need to add to vector
     {
       m_spans.resize(indx + 1);

       uiRcRect *ur = new uiRcRect;
       ur->uiTop = row;
       ur->uiLeft = col;
       ur->uiBottom = row;
       ur->uiRight = col;
       m_spans.insert( m_spans.begin()+indx, *ur );
     }

  if ( row < m_spans[indx].uiTop || m_spans[indx].uiTop == 0 ) m_spans[indx].uiTop = row;
  if ( col < m_spans[indx].uiLeft || m_spans[indx].uiLeft == 0 ) m_spans[indx].uiLeft = col;
  if ( row > m_spans[indx].uiBottom || m_spans[indx].uiBottom == 0 ) m_spans[indx].uiBottom = row;
  if ( col > m_spans[indx].uiRight || m_spans[indx].uiRight == 0  ) m_spans[indx].uiRight = col;
  return 0;
}

int CapSheet::getSpanRegion(  int row, int col  )  // is the cell in a span region, returns index?
{
  int nn=0;
  for ( nn=1; nn<m_spans.size(); nn++)
    {
      if ( row >= m_spans[nn].uiTop
	   && col >= m_spans[nn].uiLeft
	   && row <= m_spans[nn].uiBottom
	   && col <= m_spans[nn].uiRight )
	return nn;
    }
  return -1; // not in a span region
}


Boolean CapSheet::getSpanOrigin( int indx, int row, int col, int *row1, int *col1 ) // is span origin - return bottom right cell
{
  if ( indx < numSpan() && indx >= 0 )
    {
      if ( m_spans[indx].uiTop == 0 && m_spans[indx].uiLeft==0 && m_spans[indx].uiBottom == 0 && m_spans[indx].uiRight == 0)
	return false;

      if ( m_spans[indx].uiTop == row && m_spans[indx].uiLeft == col )
	{
	  *row1 = m_spans[indx].uiBottom;
	  *col1 = m_spans[indx].uiRight;
	  return true;
	}
    }
  return False;
}

Boolean CapSheet::getSpanUnder( int indx, int row, int col, int *row1, int *col1 ) // is under span - top left cell
{
  if ( indx < numSpan() && indx >= 0 )
    {
     if (  m_spans[indx].uiTop == 0 && m_spans[indx].uiLeft==0 && m_spans[indx].uiBottom == 0 && m_spans[indx].uiRight == 0)
	return false;

      if ( row >= m_spans[indx].uiTop
	   && col >= m_spans[indx].uiLeft
	   && row <= m_spans[indx].uiBottom
	   && col <= m_spans[indx].uiRight )
	{
	  *row1 = m_spans[indx].uiTop;
	  *col1 = m_spans[indx].uiLeft;
	  return true;
	}
    }
  return False;
}

Boolean CapSheet::FetchCellOverlap( int ss_row, int ss_col, int &toRow, int &toCol,
				    int &obscuringRow, int &obscuringCol)
{
  int nn=0, arg1=-1, arg2 = -1;
  nn = getSpanRegion( ss_row, ss_col );  // is the cell in a span region, returns index?
  if  ( nn > 0 )
    {
      if ( getSpanOrigin( nn, ss_row, ss_col, &arg1, &arg2 )  )  // this is the location of the top left cell of the overlap...
	{
	  toRow = arg1;  // give it back the bottom right cell
	  toCol = arg2;
	}
      else if ( getSpanUnder( nn, ss_row, ss_col, &arg1,  &arg2 )  )  // these are the cells under the overlap
	{
	  obscuringRow = arg1;  // give it back the top left cell
	  obscuringCol = arg2;
	  return True;
	}
    }
  return False;
}

// used to draw custom graphics
void CapSheet::DrawCell(int ss_row, int ss_col)
{
  if( m_cacheTable == NULL) { return; }
  if (ss_row <= 0 || ss_row >= NRows() ) { return; }

  CacheCell *cell = m_cacheTable->GetCell(ss_row, ss_col);
  if (cell && cell->FetchCellCacheType() == EV_OBJECT_CELL )
    {
      ObjectCacheCell *ocell = (ObjectCacheCell *)cell;  // cast to objcell
      Widget wid = GetWidget();
      Display *display = XtDisplay( wid );
      Window window = XtWindow(wid);
      pm_cache *icons = ThePatApp->GetIconsCache();
      GC gc = GetGC(ss_row, ss_col, True);

      int width = 16, height = 16;
      int left= 0, top=0, right=0, bottom=0;
      GetCellLocation(ss_row, ss_col, left, top, right, bottom);

      int myiconindex = 0;
      int myevtype = ocell-> FetchEvObjType();

      if (myevtype == EV_ALIAS_MAP) myiconindex = ICON_ALIASMAP;  // do a lookup here with myevtype

      Pixmap xPixMap = icons->get_pm_at (myiconindex );
      //   if ( getIconDimensions(xPixMap, (unsigned int *)&width, (unsigned int *)&height))
        {
	  width = height = 16;
        }
      if (xPixMap != None)
        {
	  XCopyArea( display, xPixMap, window, gc, 0, 0, width, height, left, top );  // do icon
        }
    }

}

void CapSheet::zapCache()
{
  if( m_cacheTable )
    {
      m_cacheTable->Zap();
    }

  m_spans.clear();  // clear span db too, it'll be regenerated.
}


// m_magiccell = ena;  //does this sheet support the magic cell?
// m_magiccell_isrow = isrow;  // is magic cell in a row?
// m_magiccell_index = indx; // index of the magic cell?

Boolean CapSheet::Redimension()
{
  Boolean was_redimensioned = False;
  int row_obj = GetNumRows();
  int col_obj = GetNumCols();
  int num_ss = NRows();

  TR_DEBUG7 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::Redimension() Rows[%d]%d Cols[%d]%d  magic%s,%s[%d]",
  	    GetNumRows(), NRows(), GetNumCols(),NCols(),
  	    m_magiccell?"T":"F", m_magiccell_isrow?"ROW":"COL", m_magiccell_index  );

  if (m_magiccell && m_magiccell_isrow)
    {
      row_obj++; // add the magic row
    }

  if( row_obj > num_ss )
    {
      // we must grow by adding rows at the end
      int nInsertedRows = row_obj - num_ss;
      InsertRows(nInsertedRows, num_ss, False, 0, NULL, True);
      was_redimensioned = True;
    }
  else if( row_obj < num_ss )
    {
      // we must shrink
      int nDeletedRows = num_ss - row_obj;

      // be sure to leave at LEAST 1 row:
      nDeletedRows -= (row_obj == 0)?1:0;

      if( nDeletedRows > 0 )
        {
	  DeleteRows(nDeletedRows, 0, False, 0, NULL, True);
	  was_redimensioned = True;
        }
    }

  // otherwise, there is no need to adjust the spreadsheet

  col_obj = GetNumCols();
  num_ss = NCols();

  if (m_magiccell && !m_magiccell_isrow )
    {
      col_obj++; // add the magic column
    }

  if( col_obj > num_ss )
    {
      // we must grow by adding cols at the end
      int nInsertedCols = col_obj - num_ss;
      InsertCols(nInsertedCols, num_ss, False, 0, NULL, True);
      was_redimensioned = True;
    }
  else if( col_obj < num_ss )
    {
      // we must shrink
      int nDeletedCols = num_ss - col_obj;

      // be sure to leave at LEAST 1 col:
      nDeletedCols -= (col_obj == 0)?1:0;

      if( nDeletedCols > 0 )
        {
	  DeleteCols(nDeletedCols, 0, False, 0, NULL, True);
	  was_redimensioned = True;
        }
    }

  // ad hoc cell "improvements" does little, in a fragile way...
  // should be replaced by per sheet/per col width configuration
  if ( m_magiccell_index > 0 || m_magiccell_index == -1 )
    {
      SetColMinWidth(10, True, 0, 0, false, true); // oh. this is kind of random...
      SetColMinWidth(130, True, 1 ); // oh. this is kind of random...
    }
  else
    SetColMinWidth(130, True); // oh. this is kind of random...

  if (m_magiccell) // 151701 enable persistant magic cell behavior
    make_magic_partition ( row_obj, col_obj ); // do magic

  return was_redimensioned;
}

// manufactures the offending magic cell row or column
void CapSheet::make_magic_partition ( int rmax, int cmax)
{
  if (m_magiccell)
    {
      int nn=0;
      int headrhandle = -1;
      transferCell txcell;

      txcell.attr = -1;
      txcell.cmbo = -1;
      txcell.warn = -1;

      for ( nn=0; nn<num_attr(); nn++) // find the/a header attr
	{
	  UIAttr *atrx = GetAttrByIndex( nn );
	  if ( atrx && atrx->getType() == uiHeader )
	    headrhandle = atrx->getHandle();
	}

  TR_DEBUG6 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::make_magic_partition(%d,%d) hh=%X, %d,%d   `%s`", rmax, cmax, headrhandle, m_hrows,m_hcols, get_name().c_str() );

      int rn=-1, cn=-1;
      EntryCell(rn, cn); // will return -1,-1 if it fails

      if (m_magiccell_isrow)  // is the magic cell in a row?
	{
	  // if there is a hc value defined, find,assign the attr
	  for ( nn=0; nn<cmax; nn++)
	    {
 	      txcell.ena = (nn==m_magiccell_index)?1:0;
	      txcell.x = rmax-1;
	      txcell.y = nn;
	      if ((m_hrows-1) == nn )
		{
		  txcell.attr = headrhandle;
		  txcell.ena = 1;
		}
	      else txcell.attr = -1;
 	      createCell( txcell );
	    }
	  if ( rn != -1 && rn + 1 < NRows() )
	    ChangeEntryCell( rn+1, cn );  // 149542 fix magic cell entry row post magic
	}
      else // else it in a column
	{
	  // if there is a hr value defined, find,assign the attr
	  for ( nn=0; nn<rmax; nn++)
	    {
 	      txcell.x = nn;
	      txcell.y = cmax-1;
	      txcell.ena = (nn==m_magiccell_index)?1:0;
	      if ((m_hcols-1) == nn )
		{
		  txcell.attr = headrhandle;
		  txcell.ena = 1;
		}
	      else txcell.attr = -1;
	      createCell( txcell );
	    }
	  if ( cn != -1 && cn + 1 < NCols() )  // 149542 fix magic cell entry row post magic
	    ChangeEntryCell( rn, cn+1 );
 	}
    }
}


void CapSheet::resync_size()
{
}


const char * CapSheet::getCellText(int row, int col)
{
  if (m_cacheTable)
    {
      CacheCell * cell = NULL;
      cell = m_cacheTable->GetCell(row, col);

      if( cell == NULL )
	requestCell( row, col);
      cell = m_cacheTable->GetCell(row,col); // see if we can get it now

      if( cell )
	{
	  return(cell->FetchCellString(ev_ShowValue));
	}
    }

  return(NULL);
}

int CapSheet::empty_cache ( int hdcol, int r1, int c1, int r2, int c2,  // pass in regoin of interest
		      int *er1, int *ec1, int *er2, int *ec2 )   // if any are empty, pass out region
{
  int has_holes = 0;
  int rr=0, cc=0;
  int minrow=r2, maxrow=r1;
  int mincol=c2, maxcol=c1;
  CacheCell *cell = NULL;

  for ( rr=r1; rr<=r2; rr++ ) // do row range
    {
      for ( cc=c1; cc<=c2; cc++) // do col range too
	{
	  cell = m_cacheTable->GetCell(rr,cc);
	  if (cell== NULL)
	    {
	      if ( rr < minrow ) minrow = rr;
	      if ( rr > maxrow ) maxrow = rr;
	      if ( cc < mincol ) mincol = cc;
	      if ( cc > maxcol ) maxcol = cc;
	      has_holes++; // update count
	    }
	}
    }
  *er1 = minrow;
  *er2 = maxrow;
  *ec1 = mincol;
  *ec2 = maxcol;
  return has_holes;
}

void CapSheet::requestCell(int ss_row, int ss_col)  // fetch & create a cachetable cell.
{
  // move data from JSON infeed to m_cacheTable cells, and db vectors
  // check the window extents -- if there is one defined, fetch an entire
  // window, not jus this one cell.

  int r1=0, c1=0, r2=0, c2=0;
  get_visible ( &r1, &c1, &r2, &c2 );  // get the visible area of the screen-ish

  // is the requested cell in this region?
  if ( ss_row >= r1
       && ss_row < r2
       && ss_col >= c1
       && ss_col < c2 )
    {

    }
  else // no its not, grab requested cell, + some
    {
      r1 = ss_row - 7;
       if ( r1 < 0 ) r1 = 0;
       c1 = ss_col - 7;
       if ( c1 < 0 ) c1 = 0;
       r2 = ss_row + 7;
       if ( r2 > NRows() ) r2 = NRows();
       c2 = ss_col + 7;
       if ( c2 > NCols() ) c2 = NCols();
    }
}

// attribute UIType == uiUser1 is for the scan table spanned cells.
//  UIType == uiUser2 is for the MTX table spanned cells for loose and tight domain coupling.
void CapSheet::createCell( transferCell &txcell )
{
  TR_DEBUG4 ( PATTERN_TOOL, BIT_7, 0, "CapSheet::createCell(%d,%d) attr=%d str=`%s`", txcell.x, txcell.y, txcell.attr, txcell.dsply.c_str() );

  CacheCellBuilder builder;

  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

  int myattr = txcell.attr;
  if ( myattr > -1 ) // translate UIAttr into sheet capibilities
    {
      UIAttr *attr = GetAttrByHandle(myattr);

      if ( attr && attr->getSpan() > 0 ) // we won't use span 0, its the default value 148983
	{
	  setSpan( attr->getSpan(), txcell.x, txcell.y ); // accumulate span region
	  builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN)); // and put text on top
	}

      if ( attr && attr->getType() == uiHeader )
	{
	  Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
	  builder.SetAttribute( ATTR_BG_COLOR, new PixelAData(newColor) );

	  if ( txcell.y == 0 )
	    {
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION
								 | SH_READ_ONLY
								 | SH_ROW_HEADING_BEHAVIOR
								 | SH_HEADING_SHADOWS));
	      SetHeadRow (1);  // this should be a formula
	    }
	  else
	    {
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION
								 | SH_READ_ONLY
								 | SH_COL_HEADING_BEHAVIOR
								 | SH_HEADING_SHADOWS));
	      SetHeadCol(1);
	    }
	}
      else if ( attr && attr->getType() == uiToggle )
	{
	  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_TOGGLE_BUTTON));
	}
      else if ( attr && attr->getType() == uiReadOnly )
	{
	  Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
	  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));
	  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));

	  if (  txcell.x == 0 && txcell.y == 0 ) // this is a special message. It is a directive to make the sheet
	    {                                    // insensitive when fed the RO type attribute 153561
	      XtSetSensitive ( GetWidget(), false );
	    }
	}
      else if ( attr && attr->getType() == uiLabel )
	{
	  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));
	}
       else if (attr && attr->getType() == uiObject )
	{
	  CacheCellBuilder obuilder;  // obj builder

	  obuilder.SetAttribute(ATTR_BUILDER_ID, new IntAData(OBJECT_BUILDER ));  // tell it its an object builder
	  obuilder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_OBJECT_CELL));  //tag it as an objectcell

	  // by default, the ss style will be SH_STY_PLAIN. b/c this needs an obj icon,
	  // it should all be SH_STY_MIXED, this will manifest itself in DrawCell()...
	  obuilder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

	  int *rect = new int[4];
	  rect[0] = 16+2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
	  obuilder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect)); // move the text over for the icon

	  obuilder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(attr->getTypeArg()));  // encode the object ev_type encode as the typearg
	  obuilder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(txcell.dsply.c_str())));  // add the object name
	  CacheCell *ocell = obuilder.MakeCacheCell();
	  if( ocell )
	    {
	      m_cacheTable->SetCell(ocell,  txcell.x, txcell.y );
	    }
	  return;
 	}

      if ( attr && attr->getType() == uiUser2 && attr->getSpan() > 0 ) // 152653 special handling for mtd grouping
	{
	  Pixel pix = 0;
	  if ( attr->getTypeArg() % 2 == 1 ) // do cheap even - odd coloring
	    pix = gcm->get_color( GCM_CELL_SELECT );
	  else
	    pix = gcm->get_color( GCM_CELL_TITLE );
	  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(pix));
	  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));  // and no edit
	}

    }

// typedef struct transferCell
// {
//   int x; row
//   int y; col
//   int z; anotherdimension
//   int attr; attr
//   int cmbo; comboboxrecipe
//   int sel; selection--do that here?
//   int ena; enabled -- grap color
//   std::string dsply;
//   std::string expr;
//   std::string tip;
//   int warn; -- warn color overrides regular cell bgcolor
// };

  if ( txcell.cmbo > -1 ) // look up the recipe and install the strings
    {
      builder.SetAttribute(ATTR_SPARE_1, new IntAData(txcell.cmbo));  // encode which combo recipe
      builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX)); // tel it to be the combo

      MotifChoice *uich = (MotifChoice *) GetChoiceByIndex( txcell.cmbo ); // lookup choices
      if (uich)
	{
	  if ( uich->sheetstrs == NULL ) // its not done yet
	    {
	      uich->sheetstrs = new SS_CHOICE_STRING;
	      memset( uich->sheetstrs, 0, sizeof(SS_CHOICE_STRING));
	      uich->sheetstrs->num_strings = uich->num();
	      uich->sheetstrs->strings = new char *[ uich->sheetstrs->num_strings+1];
	      memset( uich->sheetstrs->strings, 0, sizeof(char*)* uich->sheetstrs->num_strings+1);
	      int nn=0;
	      std::string str;
	      for ( nn=0; nn< uich->num(); nn++)
		{
		  uich->getChoice( nn, str );
		  uich->sheetstrs->strings[nn] = SHStrDup (str.c_str());
		}
	    }
	}
    }

  if ( txcell.ena < 1 ) // cell is disabled, gray its color and make it read only
    {
      Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
      builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(newColor));
      builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(SH_READ_ONLY));
    }

  if ( txcell.warn > 0 ) // cell is problematic, replace the bg color
    {
      Pixel newColor = gcm->get_color(GCM_CELL_ERROR);
      builder.SetAttribute( ATTR_BG_COLOR, new PixelAData(newColor) );
    }

  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(txcell.expr.c_str())));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(txcell.dsply.c_str())));

  CacheCell *cell = builder.MakeCacheCell();
  if( cell )
    {
      m_cacheTable->SetCell(cell, txcell.x, txcell.y );
    }
}

// FYI - makeCell may not be used, look at createCell instead.
void CapSheet::makeCell(int ss_row, int ss_col)
{
  // not used because of the way the data comes in.
}

void CapSheet::VScrolledEvent()
{
  calc_visible();  // figure out whats visible...
}

void CapSheet::HScrolledEvent()
{
  calc_visible();  // figure out whats visible...

}

// allows the spreadsheet to inform other interested parties that a resize
// event has occurred. By default, the sheet does nothing. This call is made
// at the end of resize. 124564 2009-05-13 MEM
void CapSheet::ResizeEvent(bool suppressRedraw )
{
  // this is a heavyweight action, can we gate it a little?

  calc_visible();  // figure out whats visible...

//   int r1=0, c1=0, r2=0, c2=0;
//   get_visible ( &r1, &c1, &r2, &c2 );
//   fprintf ( stderr, "visible range = %d,%d to %d,%d\n", r1, c1, r2, c2 );
}

void CapSheet::get_visible (int *trow, int *lcol, int *brow, int *rcol )    // size of visible area
{
  *trow = m_trow;
  *lcol = m_lcol;
  *brow = m_brow;
  *rcol = m_rcol;
}

void CapSheet::calc_visible()  // figure out whats visible...
{
 // theoritical visible area detection.....

  int rpos = get_scrolled_row();  // return row scroll position
  int cpos = get_scrolled_col();  // return col scroll position

  TR_DEBUG4 ( PATTERN_TOOL, BIT_6, 0, "calc_visible() starting scrollr[%d], scrollc[%d], freezr[%d], freezc[%d]\n",
  	        rpos, cpos, m_hrows, m_hcols );

  int rr=0, cc=0;

  // rows are somewhat predictable, since we can get the row number
  // instead of the pixels (like columns), so pick the (valid) 1st
  // row, and scan the columns to see the range visible...

  int rcmin = NCols();
  int rcmax = -1;

  if ( m_hrows > 0 ) rr = rpos+1; // the non-scrolling rows whack this out.
  else rr = rpos;

  for ( cc=m_hcols; cc<NCols(); cc++)
    {
      int left= 0, top=0, right=0, bottom=0;
      if ( GetCellLocation( rr, cc, left, top, right, bottom))
	{
	  if ( cc<rcmin) rcmin = cc;
	  if ( cc>rcmax) rcmax = cc;
	}
      else
	{
	  if ( cc>rcmax && rcmax>rcmin ) break; // break fast do less work
	}
    }

  m_lcol = rcmin;
  m_rcol = rcmax;
  if ( rcmax - rcmin  < 0 )
    {
      m_rcol = rcmin;
    }
  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, "calc_visible() column range is %d..%d",  rcmin, rcmax );

  // now that we know the visible cols, we can pick the 1st visible col
  // and run thru the rows too.

  cc = rcmin;  // pick 1st visible column
  rcmin = NRows();
  rcmax=-1;
  for ( rr=m_hrows; rr<NRows(); rr++)
    {
      int left= 0, top=0, right=0, bottom=0;
      if ( GetCellLocation(rr, cc, left, top, right, bottom))
	{
	  if ( rr<rcmin) rcmin = rr;
	  if ( rr>rcmax) rcmax = rr;
	}
      else
	{
	  if ( rr>rcmax && rcmax>rcmin) break; // break fast do less work
	}
     }

  m_trow = rcmin;
  m_brow = rcmax;
  if ( rcmax - rcmin  < 0 )
    {
      m_brow = rcmin;
    }
  TR_DEBUG3 ( PATTERN_TOOL, BIT_6, 0, "calc_visible() row range %d is %d..%d", m_hrows, rcmin, rcmax );
}


int CapSheet::get_scrolled_row()  //utility return row scroll position
{
  int vs = 0;
  Widget n_scrollBar = NULL; // get vertical sb, ask it where it is
  XtVaGetValues ( GetWidget(), spreadsheetNvScrollBar, &n_scrollBar, NULL );
  if (n_scrollBar) // up/down position
    {
      XtVaGetValues ( n_scrollBar, XmNvalue, &vs, NULL );
      return vs;
    }
  return 0;
}

int CapSheet::get_scrolled_col()  //utility return col scroll position
{
  int vs = 0;
  Widget n_scrollBar = NULL;
  XtVaGetValues ( GetWidget(), spreadsheetNhScrollBar, &n_scrollBar, NULL );
  if (n_scrollBar)// left/right position
    {
      XtVaGetValues ( n_scrollBar, XmNvalue, &vs, NULL );
      return vs;
    }
  return 0;
}


void CapSheet::format_read ( std::string &cmd, int hdrow, int hdcol, int r1, int c1, int r2, int c2 )
{
  int nn = 0;
  json::Object updater;

  updater["command"] = json::String("Read");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number(get_view_handle());
  updater["domain"] = json::Number (get_domain());   // encode target domain on all sent messages

  if (hdrow > 0 )
    updater["hr"] = json::Number ( hdrow );
  if ( hdcol > 0 )
    updater["hc"] = json::Number ( hdcol );

  updater["tr"] = json::Number (r1);
  updater["br"] = json::Number (r2);
  updater["lc"] = json::Number (c1);
  updater["rc"] = json::Number (c2);

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
    }
  catch (exception& e)
    {
      std::cout << "FAIL CapSheet::format_read() " << e.what() << std::endl;
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}


void CapSheet::format_delete (  std::string &cmd, int row, int torow, int kind )  // 148983 generate delete row(s) message string
{
  int nn = 0;
  json::Object updater;

  updater["command"] = json::String("Delete");
  updater["resource"] = json::String(get_name());
  updater["view"] = json::Number(get_view_handle());
  updater["domain"] = json::Number (get_domain());   // encode target domain on all sent messages
  updater ["delstart"] = json::Number (row);  // starting value to delete
  updater ["delend"] = json::Number (torow);  // ending value to delete, or -1 for a single value
  updater ["delkind"] = json::Number(kind);  // what is being deleted: 0=cell, 1=row, 2=block, 3=column, 4=everything

  try
    {
      std::stringstream stream;
      json::Writer::Write(updater, stream);
      cmd = stream.str();
    }
  catch (exception& e)
    {
      std::cout << "FAIL CapSheet::format_delete () " << e.what() << std::endl;
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }
}


void CapSheet::send_cap_request( uiblockAction action ) // collect actions and send json string to servant
{
  std::string mystring;

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
    case uiblockActionCreate:   // create servant object (command)
      {
	mystring = "{ \"command\" : \"Create\" }";
      }
      break;
    case uiblockActionRead:     // retrieve servant object data
      {
	int r1=0, c1=0, r2=0, c2=0;
	get_visible ( &r1, &c1, &r2, &c2 );  // get the visible area of the screen-ish
	format_read ( mystring, m_hrows, m_hcols, r1, c1, r2, c2 ); //  JSON formatted string
      }
      break;
    case uiblockActionUpdate:   // modify servant object data (command)
      {
	mystring = "{ \"command\" : \"Update\" }";
      }
      break;
    case uiblockActionDelete:   // destroy servant object (command)
      {
	// fish the sheet for the 1st selected row number
	int row1 = -1, row2 = -1, kind = 1;
	int fromRow = 0, fromCol= 0, toRow = 0, toCol = 0;

	if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
	  {
	    row1 = fromRow;
	    if (fromRow!=toRow )
	      row2 = toRow;
	  }
	else  // nothing is selected, so where is the entry cell then?
	  {
	    if ( EntryCell( fromRow, fromCol ) ) // there is one, get the row value
	      {
		row1 = fromRow;
	      }
	  }

	if ( row1 == -1 )
	  {
	     AlertStatus ("Please select a row to delete from the table." );
	     return;
	  }

	if (get_name().compare("pattern.scanpins.table") == 0 && fromCol == 1 ) // barnicle for block delete ONLY in scan editor
	  {                                                                     // to delete rows or blocks 148983
	    kind = 2; // do a block
	  }

	format_delete ( mystring, row1, row2, kind );
	TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::send_cap_request(uiblockActionDelete) msg=`%s`",
		    mystring.c_str() );
      }
      break;
    case uiblockActionReload : // window range of data
      {
	mystring = "{ \"command\" : \"Reload\", windowWidth : 20, windowHeight : 20 }";
      }
      break;
    }

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapSheet::send_cap_request() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "AIL CapSheet::send_cap_request(%s) `%s`",
		m_resource_name.c_str(), mystring.c_str());
    }

}


void CapSheet::InitializeAction()
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapSheet::InitializeAction (%s) RCV INIT ",
	      m_resource_name.c_str() );
  if ( !XtIsSensitive(GetWidget()) )       // 153561 make the widget sensitive at the start of construction,
    XtSetSensitive ( GetWidget(), true );  // it may a message later to become insensitive
  zapCache();
  Redimension();
  RedrawAll();
}


void CapSheet::JSONCommand( const json::Object &directive )
{
  std::string incmd;  // incoming command
  std::string inres; // incoming resourcs
  int inview = 0;  // the view handle
  int inrows = 0;  // number of rows
  int incols = 0;  // number of cols

  get_json_str ( directive, "command", incmd );  // read (known) keyword values out of message
  get_json_str ( directive, "resource", inres);
  get_json_int ( directive, "view", &inview);
  get_json_int ( directive, "rows", &inrows);
  get_json_int ( directive, "cols", &incols);
  get_json_int ( directive, "domain", &m_domain);

  uiblockAction myaction = getAction (incmd);  // what we want to do

  TR_DEBUG6 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::JSONCommand( cmd[%s %d] res[%s] view[%d] size[%d,%d] )",
	      incmd.c_str(), (int)myaction, inres.c_str(), inview, inrows, incols );

  if ( myaction == uiblockActionInit )
    {
      int tf = 0;
      if (get_json_int ( directive, "rows", &tf) ) // extract rows
	m_srows = tf;
      if (get_json_int ( directive, "cols", &tf) ) // extract cols
	m_scols = tf;
      TR_DEBUG3 ( PATTERN_TOOL, BIT_6, 0, "CapSheet::JSONCommand(%s) Initialize sets [%d,%d]",
		  m_resource_name.c_str(), m_srows, m_scols );

      InitializeAction();
     }

  if ( myaction == uiblockActionRead        // read something
       || myaction == uiblockActionInit )  // init can send back stuff too
    {

      int tf = 0, temprow = -1, tempcol = -1;
      if (get_json_int ( directive, "rows", &tf) ) // extract rows
	 temprow = tf;

      if (get_json_int ( directive, "cols", &tf) ) // extract cols
	 tempcol = tf;

      if ( temprow > -1 || tempcol> -1 ) // some one was extracted
	{
	  if ( m_srows != temprow || m_scols != tempcol || myaction == uiblockActionInit ) // someone was different, 151701 add initial condition support
	    {
	      m_srows = temprow;
	      m_scols = tempcol;
	      // zapCache(); -- do we need to clear anything?
	      // save sb positions
	      if ( Redimension() ) // redimension the table
		{
		  RedrawAll();
		  // restore sb positions?
		}
	    }
	}

      // it may have a set of attrs -- this could be informational
      // or they could have been changes in an attr, which could
      // cause a zapall, or... otherwise check & merge
      const json::Object::const_iterator itj = directive.Find("attrs");
      if (itj != directive.End())
	{
	  const json::Object::Member &fooa = *itj;
	  const json::Array &nara = fooa.element;
	  int did = decode_JSON_attrs (nara);
// 	  if (did != 0 )
// 	    zapCache();
	}

      // it may have a set of combos -- do a check & merge operation
      const json::Object::const_iterator itk = directive.Find("combos");
      if (itk != directive.End())
	{
	  const json::Object::Member &fooc = *itk;
	  const json::Array &narc = fooc.element;
	  decode_JSON_combos (narc);
	}

      // it may have a set of cells
      // process with a zap & createcell?
      const json::Object::const_iterator itl = directive.Find("cells");
      if (itl != directive.End())
	{
	  const json::Object::Member &foox = *itl;
	  const json::Array &nars = foox.element;
	  decode_JSON_cells (nars);
	}

      // and do some drawing
      RedrawAll();
    }

  if ( myaction == uiblockActionUpdate ) // 148535 update response actions
    {
      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }

  if ( myaction == uiblockActionDelete ) // 148983 delete response actions
    {
      Unselect(); // if there are any selections  remove them.

      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }

}


void CapSheet::get_cap_response() // go fetch the stuff accumulated in the servant
{
  std::string mystring = "";
  try
    {
      m_cap->getS( m_resource_name, mystring ); // get the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapSheet::get_cap_response() %s", EV_NS( e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapSheet::get_cap_response(`%s`),",
		m_resource_name.c_str() );
      nominal_state();
    }

  // then discover, deploy contents

  TR_DEBUG2 ( PATTERN_TOOL, BIT_6, 0, " CapSheet::get_cap_response %s = for %d character string\n",
	    m_resource_name.c_str(), mystring.length() );
  TR_DEBUG2 ( PATTERN_TOOL, BIT_16, 0, " CapSheet::get_cap_response %s = %s\n",
	    m_resource_name.c_str(), mystring.c_str() );

  if ( mystring.compare("NONE") == 0 )
    {
      nominal_state();
    }
  else if ( mystring.empty() )
    {
      // no data... this is allowed, I guess
    }
  else if ( mystring.compare("EXECBUSY") == 0  )
    {
      // need to forward a message to the user that
      // the test program is executing, and they will
      // have to wait...
    }
  else if ( isJsonFormat(mystring) ) // is it formatted json
    {
      try
	{
	  json::Object m_directive;
	  std::istringstream myiss( mystring );
	  json::Reader::Read( m_directive, myiss );

	  JSONCommand  ( m_directive );
	}
      catch ( json::Reader::ParseException& ee)
	{
	  // lines/offsets are zero-indexed, so bump them up by one for human presentation
	  std::cout << "Caught json::ParseException: "
		    << ee.what()
		    << ", Line/offset: "
		    << ee.m_locTokenBegin.m_nLine + 1
		    << '/'
		    << ee.m_locTokenBegin.m_nLineOffset + 1
		    << std::endl
		    << std::endl;
	}
    }
}

// popup menu activity. Because the dialogs are using un-derived capsheets,
// the popup menus must be programmable without having derived methods to
// use them. The solution is to program the the menus externally and map
// the positions, and use the intrinsic behavior to operate.

void CapSheet::create_popup_menu( int max_menus ) ///< method to create the popup menus
{
  if (m_popup_menu) // if it is already created, remove it.
    {
      delete m_popup_menu;
      m_popup_menu = NULL;
    }
  if ( max_menus > 0 )
    {
      m_popup_menu = new evm_multimenu ( GetWidget(), max_menus );
      m_popup_menu->set_info_pointer((XtPointer)this );  // the sheet pointer is encoded in the info pointer
    }
}

// note the menu entry strings are derivitive of the menuname string.
void CapSheet::add_popup_menu ( int number, const char *menuname, XtCallbackProc callbackx ) ///< make a popup menu
{
  if ( number >= 0 && menuname != NULL )
    {
      m_popup_menu ->add_menu( number, menuname , (XtCallbackProc)callbackx );
    }
}

// note : you put the strings for the elements in the app-defaults file
void CapSheet::add_popup_menu_entry ( int number, int element )  ///< make an entry in a popupmenu
{
  if ( number >=0 && element >=0 )
    {
      m_popup_menu->add_menu_entry( number, element );
    }
}

int CapSheet::getCellPopup(int row, int col, int state ) // looks in SS_CELL_POPUP db to get popup index
{
  // search the vector for exact coords
  // if there is a -1 as row or col, then assume all of range
  // and look at state to determine if we return primary or secondary popup
  int nn = 0;
  for ( nn=0; nn<m_cell_popups.size(); nn++) // is r,c in the defined rectangle
    {
      TR_DEBUG7 ( PATTERN_TOOL, BIT_7, 0,  "CapSheet::getCellPopup(%d,%d) [%d] row %d .. %d, col %d .. %d",
		  row, col,  nn,
		  m_cell_popups[nn].row, m_cell_popups[nn].row1+1,
		  m_cell_popups[nn].col, m_cell_popups[nn].col1+1 );

      if ( row < 0 && col >= m_cell_popups[nn].col && col < m_cell_popups[nn].col1+1 ) // do ranged row option
	{
	  if ( state > 0 )  //check state too
	    return m_cell_popups[nn].popup2;

	  return m_cell_popups[nn].popup1;
	}
      else if ( row >= m_cell_popups[nn].row && row < m_cell_popups[nn].row1+1 && col < 0 ) // do ranged col option
	{
	  if ( state > 0 )  //check state too
	    return m_cell_popups[nn].popup2;

	  return m_cell_popups[nn].popup1;
	}
      else if ( row >= m_cell_popups[nn].row && row < m_cell_popups[nn].row1+1  // look at the coords
	   && col >= m_cell_popups[nn].col && col < m_cell_popups[nn].col1+1 )
	{
	  if ( state > 0 )  //check state too
	    return m_cell_popups[nn].popup2;

	  return m_cell_popups[nn].popup1;
	}
    }
  return MULTIMENU_DEFAULT;   // return -1, no menu for this cell.
}

void CapSheet::add_popup_cell ( int row, int col, int row1, int col1, int primarynemu, int secndrymenu ) ///< encode where the popup goes
{
  SS_CELL_POPUP *insme = new SS_CELL_POPUP;
  if (insme)
    {
      insme->row = row;
      insme->col = col;
      insme->row1 = row1;
      insme->col1 = col1;
      insme->popup1 = primarynemu;
      insme->popup2 = secndrymenu;
      m_cell_popups.push_back ( *insme );
    }
}

void CapSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event ) ///< and an activator
{
  int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
  int menu_to_use = MULTIMENU_DEFAULT;
  TR_DEBUG5 ( PATTERN_TOOL, BIT_7, 0,  "CapSheet::PostBGMenu (%d,%d,%X) to %d,%d ", mouse_row, mouse_col, event, NRows(), NCols() );
  if((mouse_row >= 0 || mouse_col >= 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
      if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {
	  // There is a selection, is our point in the selection?
	  if ( (mouse_row < fromRow) || (mouse_row > toRow)
	       || (mouse_col < fromCol) || (mouse_col > toCol) )
            {
	      // Either no selection exists or the mouse click was not in the
	      // selected region. We need to adjust the current selection and the
	      // entry cell as appropriate.
	      // mouse click was in an everyday cell. move the entry cell
	      Unselect();
	      ChangeEntryCell(mouse_row, mouse_col);
	      EntryCell(fromRow, fromCol);
	      if(mouse_row != fromRow && mouse_col != fromCol)
                {
		  // this should cause the default menu to popup
		  fromRow = toRow = mouse_row = -1;
		  fromCol = toCol = mouse_col = -1;
                }
            }
        }
      else if ( !EntryCell(fromRow, fromCol) )
        {
	  // there is no entry cell yet, so make one
	  ChangeEntryCell(mouse_row, mouse_col);
	  EntryCell(fromRow, fromCol);
	  if(mouse_row != fromRow && mouse_col != fromCol )
            {
	      // this should cause the default menu to popup
	      fromRow = toRow = mouse_row = -1;
	      fromCol = toCol = mouse_col = -1;
            }
	  else
            {
	      fromRow = toRow = mouse_row;
	      fromCol = toCol = mouse_col;
            }
        }
      else
        {
	  // EntryCell(fromRow, fromCol); already done in the else if above
	  if(mouse_row != fromRow && mouse_col != fromCol)
            {
	      // this should cause the default menu to popup
	      fromRow = toRow = mouse_row = -1;
	      fromCol = toCol = mouse_col = -1;
            }
	  else
            {
	      fromRow = toRow = mouse_row;
	      fromCol = toCol = mouse_col;
	    }
        }

      // for now until we get a final answer, the column must match
      if(fromCol != toCol)
        {
 	  mouse_col = -1;
        }

      menu_to_use = getCellPopup (mouse_row, mouse_col, 0);
    }

  TR_DEBUG6 ( PATTERN_TOOL, BIT_7, 0,  "CapSheet::PostBGMenu (%d,%d,%X) to %d,%d menu=%d",
	      mouse_row, mouse_col, event, NRows(), NCols(), menu_to_use);

  if (m_popup_menu)
    {
      if ( menu_to_use != MULTIMENU_DEFAULT)
	m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
      else
	XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
    }
}

// to doubleclick icon = examine, aliasmap right now
Boolean CapSheet::MouseEvent(int row, int col, XEvent *event)
{
  static int lastClick = 0;  // oh just hack it why dont ya.

  TR_DEBUG4 ( PATTERN_TOOL, BIT_7, 0,  "CapSheet::MouseEvent(%d,%d,%X) lc=%d", row, col, event, lastClick);

  switch ( event->type )
    {
    case ButtonPress:
      {
	if ( event->xbutton.button == 1 ) // only with MB1
	  {
	    if ( col == 1 ) // only in col 1
	      {
		int left = 0, top = 0, right = 0, bottom = 0;
		GetCellLocation( row, col, left, top, right, bottom );

		// make sure that we are in the graphics region
		if ( event->xbutton.x < left || event->xbutton.x > left + 25 )
		  {
		    return True;
		  }

		if ( event->xbutton.time <= (lastClick + XtGetMultiClickTime(XtDisplay(GetWidget()))) )
		  {
		    // handle double click... only activates in aliasmap
 		    char *target_name = FetchCellText( row, col, False, False );
		    if ( target_name )
		      {
		 	ChangeEntryCell( row, col ); // doesn't always get done
			if (target_name)
			  ThePatApp->ExamineAliasMap (target_name);
			delete [] target_name;
		      }
		  }
		lastClick = 0; // prevent a triple click!
	      }
	    lastClick = event->xbutton.time;
	  }
      }
      break;
    }
  return TRUE;
}

void CapSheet::onAction ( uiblockAction act )  // directive to do action 148535
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapSheet::onAction(%d)", act );
  switch (act)
    {
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionReload:   // reload exising content
    case uiblockActionLast:      // end of the line
    default:
      break;
    case uiblockActionRead:     // retrieve servant object data
      send_cap_request (uiblockActionRead);
      break;
    case uiblockActionInit:     // initialize servant
      send_cap_request (uiblockActionInit );
      break;
    }
}


//
//
//
//-------------------------------------------------------------------------------------- UDigDialog
//
//
//


UDigDialog::UDigDialog( Widget parent, Gcm*, Cosmos::CapArea::Pointer capptr )
  : _parent(parent),
    shell(NULL),
    mainForm(NULL),
    workArea(NULL),
    buttonForm(NULL),
    formSeparator(NULL),
    okButton(NULL),
    _support_prompt(NULL),
    m_capptr(capptr)
{
}

UDigDialog::~UDigDialog()
{
}

void UDigDialog::SetDialogTitle( const std::string &basestring, const  std::string &otherstring ) // 152038
{
  std::string mytitle = basestring + otherstring;
  XtVaSetValues( shell, XmNtitle, mytitle.c_str(), NULL );
}

void UDigDialog::Retitle() // 152038 change the title on demand
{
}

void UDigDialog::invokePrompt()
{
  if(mainForm && XtIsManaged(mainForm) && _support_prompt == NULL)
    {
      _support_prompt = XmCreatePromptDialog(mainForm, (String)"Enter Name", NULL, 0);
    }
  XtManageChild(_support_prompt);
}

void UDigDialog::Show()
{
  if(mainForm)
    {
      if (! XtIsManaged(mainForm))
	{
	  XtManageChild(mainForm);
	  XtPopup(XtParent(mainForm), XtGrabNone);
	}
      else UnisonRaiseDialog (XtDisplay(mainForm), XtWindow(XtParent(mainForm)) ); //140398 replace XRaiseWindow

      updateInternals();
    }
}

void UDigDialog::Hide()
{
  if(mainForm)
    {
      // complete any pending entry first.
      completePending();
      XSync(XtDisplay(mainForm), False);
      XtPopdown(XtParent(mainForm));
      XtUnmanageChild(mainForm);
    }
}

void UDigDialog::Kick()   // if managed, call the update func
{
  ;
}


void validateDefault( const void *cbArg )
{
#ifdef VALDBG
  printf ( "DBG validateDefault() ... only calls reqvali... \n");
#endif

  DefaultsEditor *ded = (DefaultsEditor *)cbArg;
  if (ded)
    {
      CapPatted *cpat = ded->getSheet();
      if ( cpat )
	{
	  cpat->RequestValidation();
	}
    }
}

void validateBackground ( const void *cbArg )
{
#ifdef VALDBG
  printf ( "DBG validateBackground() \n");
#endif
  ScanEditor *sed = (ScanEditor*)cbArg;
  if (sed)
    {
      CapPatted *spat = sed->getSheet2();
      if ( spat )
	{
	  spat->RequestValidation();
	}
    }
}


// callbacks to induce an update for a change in these editors
void modifiedDefault(int vector, int nVectorsInserted, int nVectorsDeleted,
		     int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
		     int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg)
{

  if (nCharsInserted == 0 && nCharsDeleted == 0 && nVectorsInserted == 0 && nVectorsDeleted == 0 ) return; // do nothing

#ifdef VALDBG
  printf ( "DBG modifiedDefault( %d,  %d,%d,%d,  %d,%d,  %d,%d,%d   `%s` %X)\n",
 	   vector,
 	   nVectorsInserted, nVectorsDeleted,  nVectorsRestyled,
 	   inField, fieldPos,
	   nCharsInserted, nCharsDeleted, nCharsRestyled,
 	   deletedText?deletedText:"NULL", cbArg );
#endif

  DefaultsEditor *ded = (DefaultsEditor *)cbArg;
  if (ded)
    {
      PatternData *cdat = ded->GetData();
      CapPatted *cpat = ded->getSheet();
      if (cpat && cdat)
	{
	  cdat->AddToValidate ( vector, inField ); // directive to validate
	  validateDefault(cbArg);  // send the changed data to validate
	}
    }
}

// callbacks to induce an update for a change in these editors
void modifiedBackground(int vector, int nVectorsInserted, int nVectorsDeleted,
			int nVectorsRestyled, int inField, int fieldPos, int nCharsInserted,
		     int nCharsDeleted, int nCharsRestyled, const char *deletedText, const void *cbArg)
{

  if (nCharsInserted == 0 && nCharsDeleted == 0 && nVectorsInserted == 0 &&  nVectorsDeleted == 0 ) return; // do nothing

#ifdef VALDBG
      printf ( "DBG modifiedBackground ( %d,  %d,%d,%d,  %d,%d,  %d,%d,%d   `%s` %X)\n",
   	   vector,
   	   nVectorsInserted, nVectorsDeleted,  nVectorsRestyled,
   	   inField, fieldPos,
  	   nCharsInserted,  nCharsDeleted,   nCharsRestyled,
  	   deletedText?deletedText:"NULL", cbArg );
#endif

  ScanEditor *sed = (ScanEditor*)cbArg;
  if (sed)
    {
      PatternData *sdat = sed->GetData();
      CapPatted *spat = sed->getSheet2();
      if (spat && sdat )
	{
	  sdat->AddToValidate ( vector, inField ); ///< directive to validate
 	  validateBackground ( cbArg );
 	}
    }
}



//
//
//
//-------------------------------------------------------------------------------------- AliasmapEditor
//
//
//

AliasmapEditor::AliasmapEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    m_aliasbutton(0),
    m_aliastext(0),
    sheetWidget(0),
    m_sheet(NULL),
    m_dam(NULL)
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::AliasmapEditor()" );
  finalize_dlog( global_gcm, capptr );
}

AliasmapEditor::~AliasmapEditor()
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::~AliasmapEditor()" );
  if(m_sheet)
    {
      delete m_sheet;
      m_sheet = NULL;
    }
  if (m_dam )
    {
      delete m_dam;
      m_dam = NULL;
    }
}


void AliasmapEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Aliasmap Editor", dname );
}

void AliasmapEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::finalize_dlog ()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Aliasmap Editor"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  shell = XtCreatePopupShell("amwShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 310); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNheight, 30 ); ac++;
  XtSetArg(args[ac], XmNtopOffset, 3); ac++;
  buttonForm = XmCreateForm(mainForm,(String)"buttonForm",args, ac);
  XtManageChild(buttonForm);

  ac = 0;
  {
    XmString tmp0;
    tmp0 = (XmString) BX_CONVERT(buttonForm, "Default AliasMap:",
				 XmRXmString, 0, &argok);
    XtSetArg(args[ac], XmNlabelString, tmp0); if (argok) ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    m_aliasbutton  = XmCreatePushButton(buttonForm,(String)"aliasmapButton",args, ac);
    XtManageChild( m_aliasbutton );

    /*
     * Free any memory allocated for resources.
     */
    XmStringFree((XmString)tmp0);
  }

  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNleftWidget, m_aliasbutton ); ac++;
  // XtSetArg(args[ac], XmNtopOffset, 2); ac++;
  m_aliastext = XmCreateTextField( buttonForm,(String)"aliasMapText",args, ac);
  XtManageChild( m_aliastext );

  m_dam = new CapItem( capptr, "pattern.defaliasmap.item" );
  if ( m_dam )
    {
      m_dam->set_widget (m_aliastext);
    }

  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow = XmCreateScrolledWindow(workArea,(String)"ameScrolledWindow",args, ac);
  XtManageChild(scrolledWindow);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  Widget vsb = XmCreateScrollBar(scrolledWindow,(String)"ameVSB",args, ac);
  XtManageChild(vsb);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb = XmCreateScrollBar(scrolledWindow,(String)"ameHSB",args, ac);
  XtManageChild(hsb);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  sheetWidget = XtCreateManagedWidget("ameWidget",spreadsheetWidgetClass,
				      scrolledWindow, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, buttonForm ); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetValues(workArea, args, ac);

  m_sheet = new CapSheet( capptr, "pattern.aliasmap.table", sheetWidget, hsb, vsb );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, sheetWidget); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb); ac++;
  XtSetValues(scrolledWindow, args, ac);

  XtAddCallback(mainForm, XmNmapCallback, aliasmape_map, (XtPointer)this);
  XtAddCallback(m_aliasbutton, XmNactivateCallback, aliasmape_button, (XtPointer)this);
  XtAddCallback(m_aliastext, XmNactivateCallback, aliasmape_text,(XtPointer) this);

  if (m_sheet)
    {
      m_sheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      ThePatApp->RegisterUiblock((UIBlock*)m_sheet);

      // fill in the popup menus
      m_sheet->create_popup_menu( 3 );   // method to create the popup menus
      m_sheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc) AliasmapEditor::do_row_menu ); // make a row popup menu
      m_sheet->add_popup_menu ( 1, "aliasMenu", (XtCallbackProc) AliasmapEditor::do_am_menu ); // make a aliasmap popup menu
      m_sheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc) AliasmapEditor::do_pg_menu ); // make a pins popup menu
      m_sheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON ); // aliasmap find... 0
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON ); // aliasmap examine... 1
      m_sheet->add_popup_menu_entry ( 1, XmSEPARATOR );  // aliasmap sep 2
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap cut 3
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap copy 4
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap paste 5
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find...
      m_sheet->add_popup_menu_entry ( 2, XmSEPARATOR );  // pingroup  sep
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste
      m_sheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_sheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_sheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
    }

  if (m_dam)
    {
      ThePatApp->RegisterUiblock(m_dam);
    }

  Retitle();
}

void AliasmapEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
 Retitle();
}

void AliasmapEditor::updateInternals()
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::updateInternals()");
  string mystring;

  if (m_sheet)
    {
      m_sheet->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
      // m_sheet->get_cap_response();
    }

  if (m_dam)
    {
      m_dam->send_cap_request( uiblockActionRead );
      // m_dam->get_cap_response();
    }

  XmTextFieldSetString (m_aliastext, (char*)mystring.c_str() );

  Retitle();
}


void AliasmapEditor::aliasmape_button (Widget widget, XtPointer client_data, XtPointer cbs )
{
  TR_DEBUG3 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::aliasmape_button(%X,%X,%X)\n", widget, client_data, cbs );
  AliasmapEditor *ed = static_cast<AliasmapEditor *>(client_data);
  aliasmap_finder *objf = NULL;
  if (ed)
    {
      objf = ThePatApp->ObtainAliasMapFinder(widget);
      TR_DEBUG1 ( PATTERN_TOOL, BIT_9, 0, " AliasmapEditor::aliasmape_button() objf = %X", objf );
       if (objf)
	 {
	   objf->SetApplicationData( ed );
           objf->Show(EV_ALIAS_MAP, AliasmapEditor::got_aliasmape, "AliasMaps", "" );
	 }
    }
}


void AliasmapEditor::aliasmape_text (Widget widget, XtPointer client_data, XtPointer calldata)
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::aliasmape_text()");
  AliasmapEditor *ed = static_cast<AliasmapEditor *>(client_data);
  if (ed)
    {
      char *mystring = (char *)XmTextFieldGetString(widget);
      try
	{
	  std::string cmd;
	  ed->getItem()->format_update ( cmd, 0, 0, mystring ?mystring :"" );
	  ed->GetCap()->setS("pattern.defaliasmap.item", cmd );
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::aliasmape_text() message = %s", cmd.c_str() );
	}
      catch (exception& e)
	{
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL AliasmapEditor::aliasmape_text() %s", EV_NS(e.what()));
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL AliasmapEditor::aliasmape_text no-set %s",
		    mystring);
	}
      XtFree(mystring);
    }
}

void AliasmapEditor::aliasmape_map( Widget, XtPointer client_data, XtPointer )
{
  AliasmapEditor *ed = (AliasmapEditor *)client_data;
  if (ed)
    {
      if ( ed->getSheet() )
	{
	  ed->getSheet()->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	}

      if (ed->getItem())
	{
	  ed->getItem()->send_cap_request( uiblockActionInit );
	}

      ed->updateInternals();
    }
}

void AliasmapEditor::got_aliasmape(Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG3 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::got_aliasmape(%X,%X,%X)\n", widget, client_data, calldata );
  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;
  aliasmap_finder *objf = static_cast<aliasmap_finder*>( client_data );
  if(widget == NULL || scb == NULL || objf == NULL ){ return; }

  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
      AliasmapEditor *eds = static_cast<AliasmapEditor*>(objf->GetApplicationData());
      TR_DEBUG1 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::got_aliasmape() eds=%X", eds );

      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; }

      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0'){ return; }
       if ( eds )
	{
	  TR_DEBUG2 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::got_aliasmape(%X) got %s,\n",
		    eds, cstring);
	  try
	    {
	      // eds->GetCap()->invoke("pattern.invoke.debug");
	      std::string cmd;
	      eds->getItem()->format_update ( cmd, 0, 0, cstring ?cstring :"" );
 	      eds->GetCap()->setS("pattern.defaliasmap.item", cmd );
	      TR_DEBUG1 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::got_aliasmape() message  =%s", cmd.c_str());
	    }
	  catch (exception& e)
	    {
	      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL AliasmapEditor::got_aliasmape() %s", EV_NS(e.what()));
	    }
	  catch (...)
	    {
	      // it didnt work, this isnt going to happen...
	      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL AliasmapEditor::got_aliasmape() no-set %s",
			cstring );
	    }
	}
       if (cstring)
	 XtFree(cstring);
    }
}

void AliasmapEditor::do_row_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
  TR_DEBUG2 ( PATTERN_TOOL, BIT_9, 0,  "AliasmapEditor::do_row_menu() entry = %td, sheet =%X", item_no, sheet );

  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0:
	  sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	  break;
	}
    }
}

void AliasmapEditor::do_am_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
  TR_DEBUG2 ( PATTERN_TOOL, BIT_9, 0,  "AliasmapEditor::do_am_menu() entry = %td, sheet =%X", item_no, sheet );

  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0:  // find EV_ALIAS_MAP
	  {
	    ThePatApp->ObtainSMObjfinder (sheet, fromRow, fromCol,  EV_ALIAS_MAP, NULL );
	  }
	  break;
	case 1: // examine
	  {
	    char *myam = sheet->GetCellText( fromRow, fromCol);
	    ThePatApp->ExamineAliasMap ( myam );
	    XtFree (myam);
	  }
	  break;
	case 2 : break; // sep
	case 3: edit_cut_cb(sheet); break; // cut
	case 4: edit_copy_cb (sheet); break;  // copy
	case 5: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}

void AliasmapEditor::do_pg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
  intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
  CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
  TR_DEBUG2 ( PATTERN_TOOL, BIT_9, 0, "AliasmapEditor::do_pg_menu() entry = %td, sheet =%X", item_no, sheet );

  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0:
	  {
	    char *myseed = sheet->GetCellText( fromRow, fromCol);
	    ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	    XtFree (myseed);
	  }
	  break;
	case 1: break; // separator
	case 2: edit_cut_cb(sheet); break; // cut
	case 3: edit_copy_cb (sheet); break;  // copy
	case 4: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}



//
//
//
//--------------------------------------------------------------------------------------  PinsEditor
//
//
//



PinsEditor::PinsEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    m_pinsbutton(0),
    m_pinsstext(0),
    usageWidget(0),
    subsetWidget(0),
    busWidget(0),
    ratioWidget(0),
    reportWidget(0),
    m_usagesheet(NULL),
    m_subsetsheet(NULL),
    m_bussheet(NULL),
    m_ratiosheet(NULL),
    m_reportsheet(NULL),
    m_pln(NULL), // pinlist name
    m_pain1(0), // horiz 2 panes
    m_pain2(0), // vert 5 panes
    labelWidget(0) // SPR160444 Label of Subset/Useq Pins
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor::PinsEditor()" );
  finalize_dlog( global_gcm, capptr );
}

PinsEditor::~PinsEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor::~PinsEditor()" );
  if( m_usagesheet )
    {
      delete  m_usagesheet;
      m_usagesheet = NULL;
    }
  if( m_subsetsheet )
    {
      delete  m_subsetsheet;
      m_subsetsheet = NULL;
    }
  if( m_bussheet )
    {
      delete  m_bussheet;
      m_bussheet = NULL;
    }
  if( m_ratiosheet )
    {
      delete  m_ratiosheet;
      m_ratiosheet = NULL;
    }
  if( m_reportsheet )
    {
      delete  m_reportsheet;
      m_reportsheet = NULL;
    }
  if( m_pln )
    {
      delete m_pln;
      m_pln = NULL;
    }
}



void PinsEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Pin Attributes", dname );
}


#define PANELWIDTH 800
#define PANELHEIGHT 800
#define PHALFWIDTH ( PANELWIDTH / 2 )
#define PNAMEEIGHT 30
#define SECTHEIGHT 200

void PinsEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor:: finalize_dlog()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Pin Attributes"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, PANELWIDTH ); ac++;
  XtSetArg(args[ac], XmNheight, PANELHEIGHT ); ac++;
  shell = XtCreatePopupShell("peShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNwidth, PANELWIDTH ); ac++;
  XtSetArg(args[ac], XmNheight, PANELHEIGHT ); ac++;
  XtSetArg(args[ac], XmNtopOffset, 5); ac++;
  XtSetArg(args[ac], XmNbottomOffset, 5); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  //--------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, PANELWIDTH ); ac++;
  XtSetArg(args[ac], XmNheight, PANELHEIGHT ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);

  //--------------------------------------------------------
  m_pain1 = XtVaCreateManagedWidget("pane1", xmPanedWindowWidgetClass, workArea,
				    XmNmarginWidth, 0,
				    XmNmarginHeight, 0,
				    XmNseparatorOn, true, //False,
				    XmNspacing, 2,// 0,
				    XmNleftAttachment, XmATTACH_FORM,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
				    XmNbottomAttachment, XmATTACH_FORM,
				    XmNbottomOffset, 0,
				    XmNallowResize, true,
				    XmNorientation,XmHORIZONTAL,
            NULL);		// 32_to_64_porting

  m_pain2 = XtVaCreateManagedWidget("pane2", xmPanedWindowWidgetClass, m_pain1,
				    XmNmarginWidth, 0,
				    XmNmarginHeight, 0,
				    XmNseparatorOn,  true, //False,
				    XmNspacing, 2, // 0,
				    XmNleftAttachment, XmATTACH_FORM,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
				    XmNbottomAttachment, XmATTACH_FORM,
				    XmNbottomOffset, 0,
				    XmNwidth, PHALFWIDTH,
				    XmNallowResize, true,
				    XmNorientation,XmVERTICAL,
          NULL);		// 32_to_64_porting

  // pinlist ---------------------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNheight, PNAMEEIGHT ); ac++;
  XtSetArg(args[ac], XmNwidth, PHALFWIDTH ); ac++;
  XtSetArg(args[ac], XmNpaneMinimum, 32 ); ac++;
  buttonForm = XmCreateForm( m_pain2,(String)"buttonForm",args, ac);
  XtManageChild(buttonForm);

  ac = 0;
  {
    XmString tmp0;
    tmp0 = (XmString) BX_CONVERT(buttonForm, "PinList:",
				 XmRXmString, 0, &argok);
    XtSetArg(args[ac], XmNlabelString, tmp0); if (argok) ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNheight, PNAMEEIGHT ); ac++;
    m_pinsbutton = XmCreatePushButton(buttonForm,(String)"PinlistButton",args, ac);
    XtManageChild( m_pinsbutton );

    /*
     * Free any memory allocated for resources.
     */
    XmStringFree((XmString)tmp0);
  }

  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNleftWidget, m_pinsbutton ); ac++;
  m_pinsstext = XmCreateText( buttonForm,(String)"PinListText",args, ac);
  XtManageChild( m_pinsstext );

  m_pln = new CapItem( capptr, "pattern.pinlist.item" );
  if (m_pln )
    {
      m_pln->set_widget (m_pinsstext);
    }

  // Pin Usage sheet --------------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNheight, SECTHEIGHT ); ac++;
  XtSetArg(args[ac], XmNpaneMinimum, 10 ); ac++;
  XtSetArg(args[ac], XmNmarginHeight, 2); ac++;
  Widget formu = XmCreateForm( m_pain2,(String)"FormUsage",args, ac);
  XtManageChild(formu );

  Widget labelu = XtVaCreateManagedWidget("Usage Pins", xmLabelWidgetClass,  formu,
					  XmNleftAttachment, XmATTACH_FORM,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNrightAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_NONE,
            NULL);		// 32_to_64_porting
  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, labelu ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  Widget scrolledWindow1 = XmCreateScrolledWindow( formu, (String)"pinsScrolledWindow1", args, ac);
  XtManageChild(scrolledWindow1);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb1 = XmCreateScrollBar(scrolledWindow1,(String)"pinsVSB1",args, ac);
  XtManageChild(vsb1);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb1 = XmCreateScrollBar(scrolledWindow1,(String)"pinsHSB1",args, ac);
  XtManageChild(hsb1);

  ac = 0;
  usageWidget = XtCreateManagedWidget("usageWidget",spreadsheetWidgetClass,
				      scrolledWindow1, args, ac);

  m_usagesheet = new CapSheet( capptr, "pattern.pinusage.table", usageWidget,hsb1,vsb1);

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, usageWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb1); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb1); ac++;
  XtSetValues(scrolledWindow1, args, ac);

  // subsets ------------------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNpaneMinimum, 10 ); ac++;
  XtSetArg(args[ac], XmNheight, SECTHEIGHT ); ac++;
  Widget forms = XmCreateForm( m_pain2, (String)"FormUsage",args, ac);
  XtManageChild( forms );

  labelWidget = XtVaCreateManagedWidget("Subset Pins", xmLabelWidgetClass, forms,
					  XmNleftAttachment, XmATTACH_FORM,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNrightAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_NONE,
            NULL);	// 32_to_64_porting
  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, labelWidget ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  Widget scrolledWindow2 = XmCreateScrolledWindow(forms,(String)"pinsScrolledWindow2",args, ac);
  XtManageChild(scrolledWindow2);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb2 = XmCreateScrollBar(scrolledWindow2,(String)"pinsVSB2",args, ac);
  XtManageChild(vsb2);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb2 = XmCreateScrollBar(scrolledWindow2,(String)"pinsHSB2",args, ac);
  XtManageChild(hsb2);

  ac = 0;
  subsetWidget = XtCreateManagedWidget("subsetWidget",spreadsheetWidgetClass,
				       scrolledWindow2, args, ac);

  m_subsetsheet = new CapSheet( capptr, "pattern.pinsubset.table", subsetWidget,hsb2,vsb2 );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, subsetWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb2); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb2); ac++;
  XtSetValues(scrolledWindow2, args, ac);

  // bus ---------------------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNpaneMinimum, 10 ); ac++;
  XtSetArg(args[ac], XmNheight, SECTHEIGHT ); ac++;
  Widget formb = XmCreateForm( m_pain2, (String)"FormBus",args, ac);
  XtManageChild( formb );

  Widget labelb = XtVaCreateManagedWidget("Bus", xmLabelWidgetClass,  formb,
					  XmNleftAttachment, XmATTACH_FORM,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNrightAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_NONE,
            NULL);	// 32_to_64_porting
  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, labelb ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  Widget scrolledWindow3 = XmCreateScrolledWindow( formb, (String)"pinsScrolledWindow3",args, ac);
  XtManageChild(scrolledWindow3);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb3 = XmCreateScrollBar(scrolledWindow3,(String)"pinsVSB3",args, ac);
  XtManageChild(vsb3);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb3 = XmCreateScrollBar(scrolledWindow3,(String)"pinsHSB3",args, ac);
  XtManageChild(hsb3);

  ac = 0;
  busWidget = XtCreateManagedWidget("busWidget",spreadsheetWidgetClass,
				    scrolledWindow3, args, ac);

  m_bussheet = new CapSheet( capptr, "pattern.pinbus.table", busWidget,hsb3,vsb3 );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, busWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb3); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb3); ac++;
  XtSetValues(scrolledWindow3, args, ac);

  // ratio -------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNpaneMinimum, 10 ); ac++;
  Widget formr = XmCreateForm( m_pain2,(String)"FormRatio",args, ac);
  XtManageChild( formr );

  Widget labelr = XtVaCreateManagedWidget("Data Ratio", xmLabelWidgetClass,  formr,
					  XmNleftAttachment, XmATTACH_FORM,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNrightAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_NONE,
            NULL);	// 32_to_64_porting
  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, labelr ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  Widget scrolledWindow4 = XmCreateScrolledWindow( formr,(String)"pinsScrolledWindow4",args, ac);
  XtManageChild(scrolledWindow4);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb4 = XmCreateScrollBar(scrolledWindow4,(String)"pinsVSB4",args, ac);
  XtManageChild(vsb4);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb4 = XmCreateScrollBar(scrolledWindow4,(String)"pinsHSB4",args, ac);
  XtManageChild(hsb4);

  ac = 0;
  ratioWidget = XtCreateManagedWidget("ratioWidget",spreadsheetWidgetClass,
				      scrolledWindow4, args, ac);

  m_ratiosheet = new CapSheet( capptr, "pattern.pinratio.table", ratioWidget,hsb4,vsb4 );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, ratioWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb4); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb4); ac++;
  XtSetValues(scrolledWindow4, args, ac);

  // report --------------------------------------------------------------------

  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNwidth, PHALFWIDTH ); ac++;
  Widget scrolledWindow5 = XmCreateScrolledWindow( m_pain1,(String)"pinsScrolledWindow5",args, ac);
  XtManageChild(scrolledWindow5);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb5 = XmCreateScrollBar(scrolledWindow5,(String)"pinsVSB5",args, ac);
  XtManageChild(vsb5);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb5 = XmCreateScrollBar(scrolledWindow5,(String)"pinsHSB5",args, ac);
  XtManageChild(hsb5);

  ac = 0;
  reportWidget = XtCreateManagedWidget("reportWidget",spreadsheetWidgetClass,
				       scrolledWindow5, args, ac);

  m_reportsheet = new CapSheet( capptr, "pattern.pinreport.table", reportWidget,hsb5,vsb5 );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, reportWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb5); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb5); ac++;
  XtSetValues(scrolledWindow5, args, ac);

  XtAddCallback(mainForm, XmNmapCallback, pine_map, (XtPointer)this);
  XtAddCallback(m_pinsbutton, XmNactivateCallback, pine_button, (XtPointer)this);
  XtAddCallback(m_pinsstext, XmNactivateCallback, pine_text, this);

  if (m_usagesheet)
    {
      m_usagesheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      // fill in the popup menus
      m_usagesheet->create_popup_menu( 4 );   // method to create the popup menus
      m_usagesheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc)  PinsEditor::do_purow_menu ); // make a row popup menu
      m_usagesheet->add_popup_menu ( 1, "dtypeMenu", (XtCallbackProc)  PinsEditor::do_pudt_menu ); // make a aliasmap popup menu
      m_usagesheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc)  PinsEditor::do_pupg_menu ); // make a pins popup menu
      m_usagesheet->add_popup_menu ( 3, "attrsMenu", (XtCallbackProc)  PinsEditor::do_puat_menu ); // make a aliasmap popup menu
      m_usagesheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete 0
      m_usagesheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // dtype cut 0
      m_usagesheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  dtype copy 1
      m_usagesheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  dtype paste 2
      m_usagesheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find... 0
      m_usagesheet->add_popup_menu_entry ( 2, XmSEPARATOR );   //  pingroup  sep 1
      m_usagesheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  //  pingroup cut 2
      m_usagesheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  //  pingroup copy 3
      m_usagesheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  //  pingroup paste 4
      m_usagesheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // attrs cut 0
      m_usagesheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  //  attrs copy 1
      m_usagesheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  //  attrs paste 2
      m_usagesheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_usagesheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_usagesheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
      m_usagesheet->add_popup_cell ( 1, 3, 32000, 3,  3,3 ); // encode where the popup goes

      ThePatApp->RegisterUiblock((UIBlock*)m_usagesheet );
      m_usagesheet->send_cap_request( uiblockActionInit );
    }
  if (m_subsetsheet)
    {
      m_subsetsheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      // fill in the popup menus
      m_subsetsheet->create_popup_menu( 3 );   // method to create the popup menus
      m_subsetsheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc)  PinsEditor::do_ssrow_menu ); // make a row popup menu
      m_subsetsheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc)  PinsEditor::do_ssgen_menu ); // make a aliasmap popup menu
      m_subsetsheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc)  PinsEditor::do_sspg_menu ); // make a pins popup menu
      m_subsetsheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete 0
      m_subsetsheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // name cut 0
      m_subsetsheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name copy 1
      m_subsetsheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name paste 2
      m_subsetsheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find... 0
      m_subsetsheet->add_popup_menu_entry ( 2, XmSEPARATOR );  // pingroup  sep 1
      m_subsetsheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut 2
      m_subsetsheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy 3
      m_subsetsheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste 4
      m_subsetsheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_subsetsheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_subsetsheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes

      ThePatApp->RegisterUiblock((UIBlock*)m_subsetsheet );
      m_subsetsheet->send_cap_request( uiblockActionInit );
    }
  if (m_bussheet)
    {
      m_bussheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      m_bussheet->create_popup_menu( 3 );   // method to create the popup menus
      m_bussheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc)  PinsEditor::do_busrow_menu ); // make a row popup menu
      m_bussheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc)  PinsEditor::do_busgen_menu ); // make a aliasmap popup menu
      m_bussheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc)  PinsEditor::do_buspg_menu ); // make a pins popup menu
      m_bussheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete 0
      m_bussheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // name cut 0
      m_bussheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name copy 1
      m_bussheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name paste 2
      m_bussheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find... 0
      m_bussheet->add_popup_menu_entry ( 2, XmSEPARATOR );  // pingroup  sep 1
      m_bussheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut 2
      m_bussheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy 3
      m_bussheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste 4
      m_bussheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_bussheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_bussheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
      m_bussheet->add_popup_cell ( 1, 3, 32000, 3,  1,1 ); // encode where the popup goes
      ThePatApp->RegisterUiblock((UIBlock*)m_bussheet );
      m_bussheet->send_cap_request( uiblockActionInit );
    }
  if (m_ratiosheet)
    {
      m_ratiosheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      m_ratiosheet->create_popup_menu( 3 );   // method to create the popup menus
      m_ratiosheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc)  PinsEditor::do_ratrow_menu ); // make a row popup menu
      m_ratiosheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc)  PinsEditor::do_ratgen_menu ); // make a aliasmap popup menu
      m_ratiosheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc)  PinsEditor::do_ratpg_menu ); // make a pins popup menu
      m_ratiosheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete 0
      m_ratiosheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // name cut 0
      m_ratiosheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name copy 1
      m_ratiosheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  name paste 2
      m_ratiosheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find... 0
      m_ratiosheet->add_popup_menu_entry ( 2, XmSEPARATOR );  // pingroup  sep 1
      m_ratiosheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut 2
      m_ratiosheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy 3
      m_ratiosheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste 4
      m_ratiosheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_ratiosheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_ratiosheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
      ThePatApp->RegisterUiblock((UIBlock*)m_ratiosheet );
      m_ratiosheet->send_cap_request( uiblockActionInit );
    }
  if (m_reportsheet)
    {
      m_reportsheet->EnableCutPaste(false);  // this sheet is readonly, dont paste into it.
      ThePatApp->RegisterUiblock((UIBlock*)m_reportsheet );
      m_reportsheet->send_cap_request( uiblockActionInit );
    }
  if (m_pln)
    {
      ThePatApp->RegisterUiblock( m_pln );
      m_pln->send_cap_request( uiblockActionInit );
    }

  // add a handler to keep the width of the contraption in sync with the
  // width of the controlling window
//   XtAddEventHandler ( workArea, StructureNotifyMask, False,
// 		      (XtEventHandler)btender_widget::btResizeCB,
// 		      (XtPointer)m_contraption );

  Retitle();
  UpdateLabel();    //SPR160444 Set "Subset Pins" or "USeq Pins"
}

void PinsEditor::updateInternals()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor::updateInternals()");

  string mystring;
    if (m_usagesheet)
    {
       m_usagesheet->send_cap_request( uiblockActionRead );
    }
    if (m_subsetsheet)
    {
       m_subsetsheet->send_cap_request( uiblockActionRead );
    }
    if (m_bussheet)
    {
       m_bussheet->send_cap_request( uiblockActionRead );
    }
    if (m_ratiosheet)
    {
       m_ratiosheet->send_cap_request( uiblockActionRead );
    }
    if (m_reportsheet)
    {
       m_reportsheet->send_cap_request( uiblockActionRead );
    }
    if (m_pln)
    {
      m_pln->send_cap_request( uiblockActionRead );
    }

  XmTextSetString ( m_pinsstext, (char*)mystring.c_str() );

  Retitle();
  UpdateLabel();    //SPR160444 Set "Subset Pins" or "USeq Pins"
}

void PinsEditor::pine_button (Widget widget, XtPointer client_data, XtPointer )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor::pine_button()" );
  PinsEditor *ed = static_cast<PinsEditor*>(client_data);
  if (ed)
    {
      const char *seed = XmTextGetString( ed->getTextWidget() );
      TR_DEBUG1( PATTERN_TOOL, BIT_9, 0, "PinsEditor::pine_button() seed = %s", seed?seed:"NULL" );
      ThePatApp->ButtonSMPinfinder ( (UDigDialog*)ed, seed, (XtCallbackProc)got_pine );
      XtFree((char*)seed);
    }
}

void PinsEditor::pine_text (Widget widget, XtPointer client_data, XtPointer calldata)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinsEditor::pine_text()" );
  PinsEditor *ed = ( PinsEditor*)client_data;
  if (ed)
    {
      char *mystring = (char *)XmTextGetString(widget);
      try
	{
	  std::string cmd;
	  ed->getItem()->format_update ( cmd, 0, 0, mystring ? mystring :"" );
	  ed->GetCap()->setS("pattern.pinlist.item", cmd );
	}
      catch (exception& e)
	{
	  TR_DEBUG1( PATTERN_TOOL, BIT_9, 0, "FAIL PinsEditor::pine_text() %s ", EV_NS(e.what()));
	}
       catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL PinsEditor::pine_text no-set %s,",
		     mystring);
	}
      XtFree(mystring);
    }
}

void PinsEditor::pine_map( Widget, XtPointer client_data, XtPointer )
{
  PinsEditor*ed = ( PinsEditor *)client_data;
  if (ed)
    ed->updateInternals();
}

void PinsEditor::got_pine(Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG3( PATTERN_TOOL, BIT_9, 0, "PinsEditor::got_pine(%X,%X,%X)", widget, client_data, calldata );
  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;

  if(widget == NULL || scb == NULL ){ return; }
  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; }
      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0'){ return; }

      PinsEditor *eds = NULL;
      XtVaGetValues( widget, XmNuserData, &eds, NULL);
      if ( eds )
	{
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "PinsEditor::got_pine(%X) got %s,",
		     eds, cstring);
	  try
	    {
	      std::string cmd;
	      eds->getItem()->format_update ( cmd, 0, 0, cstring ? cstring :"" );
 	      eds->GetCap()->setS("pattern.pinlist.item", cmd );
	      XmTextFieldSetString ( text, cstring );
	    }
	  catch (exception& e)
	    {
	      TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL PinsEditor::got_pine() %s ", EV_NS(e.what()));
	    }
	  catch (...)
	    {
	      // it didnt work, this isnt going to happen...
	      TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL PinsEditor::got_pine() no-set %s,\n",
			 cstring);
	    }
	}
      if (cstring)
	XtFree(cstring);
    }
}

//SPR160444 Set "Subset Pins" or "USeq Pins"
void PinsEditor::UpdateLabel()
{
    PatternEditor * patternEditor = ThePatApp->GetPatternEditor();
    if (patternEditor) {
        edded *ed0 = patternEditor->GetDataPort(0);
        Boolean isUSeq = (ed0 && ed0->getPatTypeName().compare("USeq") == 0);

        XmString mystr = XmStringCreateSimple((char *) (isUSeq ? "USeq Pins" : "Subset Pins"));
        XtVaSetValues( labelWidget, XmNlabelString, mystr, NULL); 
        XmStringFree(mystr);
    }
}

void PinsEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
  Retitle();
  UpdateLabel();    //SPR160444 Set "Subset Pins" or "USeq Pins"
}

void PinsEditor::do_purow_menu( Widget ww, XtPointer client_data, XtPointer )  //pinusage callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "PinsEditor::do_purow_menu () entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void PinsEditor::do_pudt_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_pudt_menu(() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}

void PinsEditor::do_pupg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "PinsEditor::do_pupg_menu () entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}

void PinsEditor::do_puat_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_puat_menu() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void PinsEditor::do_ssrow_menu( Widget ww, XtPointer client_data, XtPointer )  // ubset callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  " PinsEditor::do_ssrow_menu () entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void PinsEditor::do_ssgen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  " PinsEditor::do_ssgen_menu() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void PinsEditor::do_sspg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "PinsEditor::do_sspg_menu () entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}
void PinsEditor::do_busrow_menu( Widget ww, XtPointer client_data, XtPointer )  // bus callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "PinsEditor::do_busrow_menu () entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void PinsEditor::do_busgen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_busgen_menu() entry = %td, sheet =%X\n", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void PinsEditor::do_buspg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_buspg_menu() entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}
void PinsEditor::do_ratrow_menu( Widget ww, XtPointer client_data, XtPointer )   //ratio callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_ratrow_menu() entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void PinsEditor::do_ratgen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "PinsEditor::do_ratgen_menu () entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void PinsEditor::do_ratpg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, " PinsEditor::do_ratpg_menu() entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}

//
//
//
//--------------------------------------------------------------------------------------  DspEditor
//
//
//

DspEditor::DspEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    sheetWidget(0),
    m_sheet(NULL)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DspEditor::DspEditor()" );
  finalize_dlog( global_gcm, capptr );
}

DspEditor::~DspEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DspEditor::~DspEditor()" );
  if(m_sheet)
    {
      delete m_sheet;
      m_sheet = NULL;
    }
}


void DspEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Pin Reference Editor", dname ); // 155684 DSP -> PIN
}

void DspEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "PinEditor:: finalize_dlog()" ); // 155684 DSP -> PIN
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Pin Reference Editor"); ac++; // 155684 DSP -> PIN
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  shell = XtCreatePopupShell("pinShell", xmDialogShellWidgetClass, _parent, args, ac); // 155684 DSP -> PIN

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 310); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);

  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow = XmCreateScrolledWindow(workArea,(String)"dspScrolledWindow",args, ac);
  XtManageChild(scrolledWindow);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  Widget vsb = XmCreateScrollBar(scrolledWindow,(String)"dspVSB",args, ac);
  XtManageChild(vsb);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb = XmCreateScrollBar(scrolledWindow,(String)"dspHSB",args, ac);
  XtManageChild(hsb);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  sheetWidget = XtCreateManagedWidget("dspWidget",spreadsheetWidgetClass,
				      scrolledWindow, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetValues(workArea, args, ac);

  m_sheet = new CapSheet( capptr, "pattern.dspref.table", sheetWidget,hsb,vsb );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, sheetWidget); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb); ac++;
  XtSetValues(scrolledWindow, args, ac);

  XtAddCallback(mainForm, XmNmapCallback, dspe_map, (XtPointer)this);

  if (m_sheet)
    {
      m_sheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      m_sheet->create_popup_menu( 4 );   // method to create the popup menus
      m_sheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc) DspEditor ::do_row_menu ); // make a row popup menu
      m_sheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc) DspEditor ::do_gen_menu ); // make a aliasmap popup menu
      m_sheet->add_popup_menu ( 2, "typeMenu", (XtCallbackProc) DspEditor::do_typ_menu ); // make a pins popup menu
      m_sheet->add_popup_menu ( 3, "pingroupMenu", (XtCallbackProc) DspEditor::do_pg_menu ); // make a aliasmap popup menu
      m_sheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // gen  cut
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen copy
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen paste
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // type cut
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  //  type copy
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  //  type paste
      m_sheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // pingroup find...
      m_sheet->add_popup_menu_entry ( 3, XmSEPARATOR );   // pingroup  sep
      m_sheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // pingroup cut
      m_sheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // pingroup copy
      m_sheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // pingroup paste
      m_sheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_sheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_sheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
      m_sheet->add_popup_cell ( 1, 3, 32000, 3,  3,3 ); // encode where the popup goes
      ThePatApp->RegisterUiblock((UIBlock*)m_sheet );
      m_sheet->send_cap_request( uiblockActionInit );
    }
  Retitle();
}

void DspEditor::updateInternals()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DspEditor::updateInternals()" );
  if (m_sheet)
    {
      m_sheet->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
    }
  Retitle();
}

void DspEditor::dspe_map( Widget, XtPointer client_data, XtPointer )
{
  DspEditor *ed = (DspEditor *)client_data;
  if (ed)
    ed->updateInternals();
}

void DspEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
  Retitle();
}

void DspEditor::do_row_menu( Widget ww, XtPointer client_data, XtPointer ) // menu callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "DspEditor::do_row_menu() entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void DspEditor::do_gen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "DspEditor::do_gen_menu() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void DspEditor::do_typ_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "DspEditor::do_typ_menu() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}
void DspEditor::do_pg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "DspEditor::do_pg_menu() entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}
//
//
//
//--------------------------------------------------------------------------------------  SyncEditor
//
//
//

SyncEditor::SyncEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    sheetWidget(0),
    m_sheet(NULL)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, " SyncEditor::SyncEditor()" );
  finalize_dlog( global_gcm, capptr );
}

SyncEditor::~SyncEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, " SyncEditor::~SyncEditor()" );
  if(m_sheet)
    {
      delete m_sheet;
      m_sheet = NULL;
    }
}

void SyncEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Sync Reference Editor", dname );
}

void SyncEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "SyncEditor::finalize_dlog()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Sync Reference Editor"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  shell = XtCreatePopupShell("dspShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 310); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);

  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow = XmCreateScrolledWindow(workArea,(String)"dspScrolledWindow",args, ac);
  XtManageChild(scrolledWindow);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  Widget vsb = XmCreateScrollBar(scrolledWindow,(String)"dspVSB",args, ac);
  XtManageChild(vsb);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb = XmCreateScrollBar(scrolledWindow,(String)"dspHSB",args, ac);
  XtManageChild(hsb);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  sheetWidget = XtCreateManagedWidget("dspWidget",spreadsheetWidgetClass,
				      scrolledWindow, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetValues(workArea, args, ac);


  m_sheet = new CapSheet( capptr, "pattern.syncref.table", sheetWidget,hsb,vsb );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, sheetWidget); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb); ac++;
  XtSetValues(scrolledWindow, args, ac);

  XtAddCallback(mainForm, XmNmapCallback, synce_map, (XtPointer)this);

  if (m_sheet)
    {
      m_sheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      m_sheet->create_popup_menu( 2 );   // method to create the popup menus
      m_sheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc) SyncEditor::do_row_menu ); // make a row popup menu
      m_sheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc) SyncEditor::do_gen_menu ); // make a aliasmap popup menu
      m_sheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // gen  cut
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen copy
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen paste
      m_sheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_sheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes

      ThePatApp->RegisterUiblock((UIBlock*)m_sheet );
      m_sheet->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
     }
  Retitle();
}

void SyncEditor::updateInternals()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "SyncEditor::updateInternals()" );
  if (m_sheet)
    {
      m_sheet->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
    }
  Retitle();
}

void SyncEditor::synce_map( Widget, XtPointer client_data, XtPointer )
{
  SyncEditor *ed = ( SyncEditor *)client_data;
  if (ed)
    ed->updateInternals();
}

void SyncEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
  Retitle();
}

void SyncEditor::do_row_menu( Widget ww, XtPointer client_data, XtPointer ) // menu callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "SyncEditor::do_row_menu() entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void SyncEditor::do_gen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "SyncEditor::do_gen_menu() entry = %td, sheet =%X", item_no, sheet );
  int fromRow= 0, fromCol= 0;
  if ( sheet )
    {
      sheet->EntryCell(fromRow, fromCol);
      switch ( item_no )
	{
	case 0: edit_cut_cb(sheet); break; // cut
	case 1: edit_copy_cb (sheet); break;  // copy
	case 2: edit_paste_cb (sheet); break; // paste
	default : break;
	}
    }
}

//
//

//
// This routine kludges around an awful design flaw in Motif, that you can't
// stop the bulletin-board widget from installing it's own translations for
// return and cancel on its child widgets.  There should be a way to tell the
// bulletinBoard (via form) widget not to install these translations, but the
// method it seems to use, appears to install them blindly on any widget
// which is not an XmText.
//
static void seBBTranslations(Widget w)
{
  static XtTranslations table = NULL;
  static const char *translations =
    "Shift Ctrl<KeyPress>Return: insert_comment(\"before\")\n\
	 Ctrl<KeyPress>Return: insert_comment()\n\
	 Shift <KeyPress>Return: insert_vector(\"before\")\n\
	 <KeyPress>Return: insert_vector()\n\
	 <KeyPress>osfCancel: process_cancel()\n";

  if (table == NULL)
    table = XtParseTranslationTable(translations);
  XtOverrideTranslations(w, table);
}


extern int PDHiddenField(PatDispWidget w, int field);
extern void PatDispInsertVector(Widget w, int before, int vector );



//
//
//
//-------------------------------------------------------------------------------------- DefaultsEditor
//
//
//

DefaultsEditor::DefaultsEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    m_wftrbutton (0),
    m_wftrtext(0),
    sheetWidget(0),
    m_sheet(NULL),
    m_dwr(NULL),  // default waveform ref name
    xSB(),
    m_defData("defaults", DOMAIN_ZERO )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::DefaultsEditor()" );

  m_defData.RegisterHeaderData ( ThePatApp->GetHeaderDomainArray(), ThePatApp->GetHeaderDataArray(ThePatApp->GetTargetDomain()) );  // this will have to be re-encode once domains are online.
  m_defData.SetPatternLoaded(); // make it editable
  m_defData.SetNVectorsPerGroup(1); // gray out fields
  m_defData.AddModifyCB( modifiedDefault, this );  // add cb for interaction
  m_defData.AddValidateCB( validateDefault, this);
  m_defData.SetSERowView ( 0, SE_ONLYVEC );  //small editor view

  finalize_dlog( global_gcm, capptr );
}

DefaultsEditor::~DefaultsEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::~DefaultsEditor()" );
  if(m_sheet)
    {
      delete m_sheet;
      m_sheet = NULL;
    }
  if( m_dwr)
    {
      delete m_dwr;
      m_dwr = NULL;
    }
}

void DefaultsEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Defaults Editor", dname );
}

void DefaultsEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor:: finalize_dlog()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Defaults Editor"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  shell = XtCreatePopupShell("amwShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 310); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNheight, 30 ); ac++;
  XtSetArg(args[ac], XmNtopOffset, 3); ac++;
  buttonForm = XmCreateForm(mainForm,(String)"buttonForm",args, ac);
  XtManageChild(buttonForm);

  ac = 0;
  {
    XmString tmp0;
    tmp0 = (XmString) BX_CONVERT(buttonForm, "Default Waveform Reference:",
				 XmRXmString, 0, &argok);
    XtSetArg(args[ac], XmNlabelString, tmp0); if (argok) ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    m_wftrbutton = XmCreatePushButton(buttonForm,(String)"wftrButton",args, ac);
    XtManageChild(m_wftrbutton );
    /*
     * Free any memory allocated for resources.
     */
    XmStringFree((XmString)tmp0);
  }

  ac = 0;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNleftWidget, m_wftrbutton ); ac++;
  // XtSetArg(args[ac], XmNtopOffset, 2); ac++;
  m_wftrtext = XmCreateTextField( buttonForm,(String)"wftrText",args, ac);
  XtManageChild( m_wftrtext );

  m_dwr = new CapItem( capptr, "pattern.defwft.item" );
  if (m_dwr)
    {
      m_dwr->set_widget ( m_wftrtext);
    }

  ac = 0;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, buttonForm ); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetValues(workArea, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow2 = XmCreateForm(workArea,(String)"patForm", args, ac);
  XtManageChild(scrolledWindow2);

  char buff[128];
  for (int ii = 0; ii < N_PAT_HORIZ_FIELDS; ii++)
    {

      sprintf(buff, "hScrollBar%d", ii);
      xSB[ii] = XtVaCreateManagedWidget(buff, xmScrollBarWidgetClass, scrolledWindow2,
					XmNorientation, XmHORIZONTAL,
					XmNbottomAttachment, XmATTACH_FORM,
					XmNleftAttachment, XmATTACH_FORM,
          XmNleftOffset, ii*5, NULL);		// 32_to_64_porting
    }
  // Create the vertical scroll bar
  xSB[N_PAT_HORIZ_FIELDS] = XtVaCreateManagedWidget("vScrollBar", xmScrollBarWidgetClass, scrolledWindow2,
						    XmNtopAttachment, XmATTACH_FORM,
						    XmNrightAttachment, XmATTACH_FORM,
						    XmNbottomAttachment, XmATTACH_WIDGET,
                XmNbottomWidget, xSB[0], NULL);		// 32_to_64_porting

  // Create the pattern display widget, and pass it all the scroll bar
  // widget ids for it to manage
  sheetWidget = XtVaCreateManagedWidget("dpatDisp", patDispWidgetClass, scrolledWindow2,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   XmNbottomWidget, xSB[0],
					   XmNrightAttachment, XmATTACH_WIDGET,
					   XmNrightWidget, xSB[N_PAT_HORIZ_FIELDS],
					   patDispNdata, &m_defData,
					   patDispNvScrollBar, xSB[N_PAT_HORIZ_FIELDS],
					   patDispNindexScrollBar, xSB[HF_INDEX],
					   patDispNlabelScrollBar, xSB[HF_LABEL],
					   patDispNvectorScrollBar, xSB[HF_VECTOR],
					   patDispNwfRefScrollBar, xSB[HF_WFREF],
					   patDispNmicroInstScrollBar, xSB[HF_MICRO],
					   patDispNdspControlScrollBar, xSB[HF_DSP],
					   patDispNeventScrollBar, xSB[HF_SYNC],
             patDispNcommentScrollBar, xSB[HF_COMMENT], NULL);		// 32_to_64_porting
  //  XtAddCallback( vectorsWidget, patDispNfocusCallback, focusCB, this);

  // Install sick hack for getting rid nasty BulletinBoard behavior
  seBBTranslations(sheetWidget);

  PatDispWidget pdw = (PatDispWidget)sheetWidget;

  // and hide the columns we are not using... index col WONT be hidden!
  // must not pass in >= N_PAT_HORIZ_FIELDS(==8)
  //PDHiddenField( (PatDispWidget)vectorsWidget, 0 ); // HF_INDEX
  PDHiddenField(pdw, 3 ); // HF_WFREF
  PDHiddenField(pdw, 4 ); // HF_MICRO
  PDHiddenField(pdw, 5 ); // HF_DSP
  PDHiddenField(pdw, 6 ); // HF_SYNC
  PDHiddenField(pdw, 7 ); // HF_COMMENT


  m_sheet = new CapPatted ( capptr, "pattern.defaults.table", sheetWidget, 0 );


  XtAddCallback(mainForm, XmNmapCallback, defe_map, (XtPointer)this);
  XtAddCallback(m_wftrbutton, XmNactivateCallback, defe_button, (XtPointer)this);
  XtAddCallback(m_wftrtext, XmNactivateCallback, defe_text, this);

  if (m_sheet)
    {
      ThePatApp->RegisterUiblock((UIBlock*)m_sheet );
      m_sheet->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
    }
  if (m_dwr)
    {
      ThePatApp->RegisterUiblock(m_dwr );
      m_dwr->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
    }
  Retitle();
}

void DefaultsEditor::updateInternals()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::updateInternals()" );
  if (m_sheet)
    {
      m_sheet->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
      PatDispWidget pdw = (PatDispWidget)m_sheet->get_widget();
       PatDispRefreshDataDisplay ( pdw );
       PatDispScrollTo ( m_sheet->get_widget(), 0, 0);
     }
  if (m_dwr)
    {
      m_dwr->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
    }
  Retitle();
}

void DefaultsEditor::defe_button (Widget widget, XtPointer client_data, XtPointer )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::defe_button()" );
  DefaultsEditor *ed = static_cast<DefaultsEditor*>(client_data);
  udig_object_finder *objf = NULL;
  if (ed)
    {
      objf = ThePatApp->ObtainWfTableFinder(widget);
      TR_DEBUG1( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::defe_button () objf = %X", objf );
       if (objf)
	 {
	   objf->SetApplicationData( ed );
	   objf->SetObjectNames("WFTRefHack"); // 152994
	   objf->ShowFinder(EV_WAVEFORM_TABLE, DefaultsEditor::got_defe);
	 }
    }
}

void DefaultsEditor::defe_text (Widget widget, XtPointer client_data, XtPointer calldata)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::defe_text()" );
  DefaultsEditor *ed = static_cast<DefaultsEditor  *>(client_data);
  if (ed)
    {
      char *mystring = (char *)XmTextFieldGetString(widget);
      try
	{
	  std::string cmd;
	  ed->getItem()->format_update ( cmd, 0, 0, mystring ? mystring :"" );
	  ed->GetCap()->setS("pattern.defwft.item", cmd );
	}
      catch (exception& e)
	{
	  TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL DefaultsEditor::defe_text() %s ", EV_NS(e.what()));
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL DefaultsEditor::defe_text no-set %s,",
		     mystring);
	}
      XtFree(mystring);
    }


}

void DefaultsEditor::defe_map( Widget, XtPointer client_data, XtPointer )
{
  DefaultsEditor *ed = ( DefaultsEditor  *)client_data;
  if (ed)
    ed->updateInternals();
}

void DefaultsEditor::got_defe (Widget widget, XtPointer client_data, XtPointer calldata )
{
  TR_DEBUG3( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::got_defe(%X,%X,%X)", widget, client_data, calldata );
  XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct*)calldata;
  udig_object_finder *objf = static_cast<udig_object_finder*>( client_data );
  if(widget == NULL || scb == NULL || objf == NULL ){ return; }

  if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
       DefaultsEditor *eds = static_cast< DefaultsEditor*>(objf->GetApplicationData());
       TR_DEBUG1( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::got_defe() eds=%X", eds );

      Widget text = XmSelectionBoxGetChild(widget, XmDIALOG_TEXT);
      if ( text == NULL ){ return; }

      char *cstring = XmTextGetString(text);
      if( cstring == NULL || *cstring == '\0'){ return; }
       if ( eds )
	{
	  TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "DefaultsEditor::got_defe(%X) got %s,\n",
		     eds, cstring );
	  try
	    {
	      std::string cmd;
	      eds->getItem()->format_update ( cmd, 0, 0, cstring ? cstring :"" );
 	      eds->GetCap()->setS("pattern.defwft.item", cmd );
	      XmTextFieldSetString ( text, cstring );
	    }
	  catch (exception& e)
	    {
	      TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL DefaultsEditor::got_defe() %s", EV_NS(e.what()));
	    }
	  catch (...)
	    {
	      // it didnt work, this isnt going to happen...
	      TR_DEBUG1( PATTERN_TOOL, BIT_0, 0, "FAIL DefaultsEditor::got_defe() no-set %s,",
			 cstring);
	    }
	}
       if (cstring)
	 XtFree(cstring);
    }
}

void DefaultsEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }

  Retitle();
}


//
//
//
//-------------------------------------------------------------------------------------- MtdEditor 152038
//
//
//

MtdEditor::MtdEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    sheetWidget(0),
    m_sheet(NULL)
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "MtdEditor::MtdEditor()" );
  finalize_dlog( global_gcm, capptr );
}

MtdEditor::~MtdEditor()
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "MtdEditor::~MtdEditor()" );
  if(m_sheet)
    {
      delete m_sheet;
      m_sheet = NULL;
    }
}

void MtdEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Multi Time Domain Editor", dname );
}

void MtdEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "MtdEditor::finalize_dlog ()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "MTD Editor"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  shell = XtCreatePopupShell("mtdShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 355); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 0); ac++;
  XtSetArg(args[ac], XmNy, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 310); ac++;
  workArea = XmCreateForm(mainForm,(String)"workArea",args, ac);
  XtManageChild(workArea);


  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow = XmCreateScrolledWindow(workArea,(String)"mtdScrolledWindow",args, ac);
  XtManageChild(scrolledWindow);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  Widget vsb = XmCreateScrollBar(scrolledWindow,(String)"mtdVSB",args, ac);
  XtManageChild(vsb);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb = XmCreateScrollBar(scrolledWindow,(String)"mtdHSB",args, ac);
  XtManageChild(hsb);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 400); ac++;
  XtSetArg(args[ac], XmNheight, 400); ac++;
  sheetWidget = XtCreateManagedWidget("mtdWidget",spreadsheetWidgetClass,
				      scrolledWindow, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetValues(workArea, args, ac);

  m_sheet = new CapSheet( capptr, "pattern.mtd.table", sheetWidget, hsb, vsb );
  XtAddCallback(mainForm, XmNmapCallback, mtd_map, (XtPointer)this);

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, sheetWidget); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb); ac++;
  XtSetValues(scrolledWindow, args, ac);


  if (m_sheet)
    {
      //  m_sheet->MagicCell ( true, true, 1 ); // declare a magic cell.
      ThePatApp->RegisterUiblock((UIBlock*)m_sheet);

#if 0
      // fill in the popup menus
      m_sheet->create_popup_menu( 3 );   // method to create the popup menus
      m_sheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc) MtdEditor::do_row_menu ); // make a row popup menu
      m_sheet->add_popup_menu ( 1, "aliasMenu", (XtCallbackProc) MtdEditor::do_am_menu ); // make a aliasmap popup menu
      m_sheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc) MtdEditor::do_pg_menu ); // make a pins popup menu
      m_sheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON ); // aliasmap find... 0
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON ); // aliasmap examine... 1
      m_sheet->add_popup_menu_entry ( 1, XmSEPARATOR );  // aliasmap sep 2
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap cut 3
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap copy 4
      m_sheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // aliasmap paste 5
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find...
      m_sheet->add_popup_menu_entry ( 2, XmSEPARATOR );  // pingroup  sep
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy
      m_sheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste
      m_sheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
      m_sheet->add_popup_cell ( 1, 1, 32000, 1,  1,1 ); // encode where the popup goes
      m_sheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the popup goes
#endif
    }
  Retitle();
}

void MtdEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
  Retitle();
}

void MtdEditor::updateInternals()
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_9, 0, "MtdEditor::updateInternals()");

  if (m_sheet)
    {
      m_sheet->send_cap_request( uiblockActionRead ); // collect actions and send json string to servant
      // m_sheet->get_cap_response();
    }
  Retitle();
}


void MtdEditor::mtd_map( Widget, XtPointer client_data, XtPointer )
{
  MtdEditor *ed = (MtdEditor *)client_data;
  if (ed)
    {
      if ( ed->getSheet() )
	{
	  ed->getSheet()->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
	}
      ed->updateInternals();
    }
}






//
//
//
//-------------------------------------------------------------------------------------- ScanEditor
//
//
//

ScanEditor::ScanEditor(Widget parent, Gcm* global_gcm, Cosmos::CapArea::Pointer capptr )
  : UDigDialog( parent, global_gcm, capptr ),
    pinsWidget(0),
    vectorsWidget(0),
    m_pinssheet(NULL),
    m_vectorssheet (NULL), // default background vector name
    m_scanData("scan", DOMAIN_ZERO ),
    m_pain1 (0)
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "ScanEditor::ScanEditor()" );
  m_scanData.RegisterHeaderData ( ThePatApp->GetHeaderDomainArray(), ThePatApp->GetHeaderDataArray(ThePatApp->GetTargetDomain()) );  // this will have to be re-encode once domains are online.
  m_scanData.SetPatternLoaded(); // make it editable
  //  m_scanData.SetNVectorsPerGroup(2); // but not too editable
  m_scanData.AddModifyCB( modifiedBackground, this );  // add cb for interaction
  m_scanData.AddValidateCB( validateBackground, this);

  m_scanData.SetSERowView ( 0, SE_ONLYVEC );  //small editor view
  m_scanData.SetSERowView ( 1, SE_LABVEC );
  m_scanData.SetSERowView ( 2, SE_LABVEC );
  m_scanData.SetSERowView ( 3, SE_LABVEC );
  m_scanData.SetSERowView ( 4, SE_LABVEC );
  m_scanData.SetSERowView ( 5, SE_LABVEC );

  finalize_dlog( global_gcm, capptr );
}

ScanEditor::~ScanEditor()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "ScanEditor::~ScanEditor()" );
  if(m_pinssheet )
    {
      delete m_pinssheet;
      m_pinssheet = NULL;
    }
  if(m_vectorssheet)
    {
      delete m_vectorssheet;
      m_vectorssheet = NULL;
    }
}

void ScanEditor::Retitle() // 152038 change the title on demand
{
  int targetd = ThePatApp->GetTargetDomain();
  std::string dname;
  ThePatApp->GetDomainName( targetd, dname );
  if (!dname.empty())
    dname = dname.insert( 0, " For ");
  SetDialogTitle ( "Scan Setup Editor", dname );
}


void ScanEditor::finalize_dlog(Gcm *global_gcm, Cosmos::CapArea::Pointer capptr )
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "ScanEditor:: finalize_dlog()" );
  Cardinal ac = 0;
  Arg args[256];
  Boolean  argok = False;

  ac = 0;
  XtSetArg(args[ac], XmNtitle, "Scan Setup Editor"); ac++;
  XtSetArg(args[ac], XmNmwmInputMode, MWM_INPUT_FULL_APPLICATION_MODAL); ac++;
  XtSetArg(args[ac], XmNdeleteResponse, XmUNMAP); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 433); ac++;
  shell = XtCreatePopupShell("amwShell", xmDialogShellWidgetClass, _parent, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
  XtSetArg(args[ac], XmNx, 531); ac++;
  XtSetArg(args[ac], XmNy, 109); ac++;
  XtSetArg(args[ac], XmNwidth, 616); ac++;
  XtSetArg(args[ac], XmNheight, 433); ac++;
  XtSetArg(args[ac], XmNleftOffset, 5); ac++;
  XtSetArg(args[ac], XmNrightOffset, 5); ac++;
  XtSetArg(args[ac], XmNtopOffset, 5); ac++;
  XtSetArg(args[ac], XmNbottomOffset, 5); ac++;
  mainForm = XmCreateForm(shell,(String)"mainForm",args, ac);

  m_pain1 = XtVaCreateManagedWidget("pane1", xmPanedWindowWidgetClass, mainForm,
				    XmNmarginWidth, 0,
				    XmNmarginHeight, 0,
				    XmNseparatorOn, true, //False,
				    XmNspacing, 2,// 0,
				    XmNleftAttachment, XmATTACH_FORM,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
				    XmNbottomAttachment, XmATTACH_FORM,
				    XmNbottomOffset, 0,
				    XmNallowResize, true,
				    XmNorientation,XmVERTICAL,
            NULL);	// 32_to_64_porting

  ac = 0;
  XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNheight, 200); ac++;
  Widget scrolledWindow1 = XmCreateScrolledWindow( m_pain1,(String)"pinsScrolledWindow1",args, ac);
  XtManageChild(scrolledWindow1);

  ac = 0;
  XtSetArg(args[ac], XmNwidth, 15); ac++;
  Widget vsb1 = XmCreateScrollBar(scrolledWindow1,(String)"pinsVSB1",args, ac);
  XtManageChild(vsb1);

  ac = 0;
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNheight, 15); ac++;
  Widget hsb1 = XmCreateScrollBar(scrolledWindow1,(String)"pinsHSB1",args, ac);
  XtManageChild(hsb1);

  ac = 0;
  pinsWidget = XtCreateManagedWidget("usageWidget",spreadsheetWidgetClass,
				     scrolledWindow1, args, ac);

  m_pinssheet = new CapSheet( capptr, "pattern.scanpins.table", pinsWidget,hsb1,vsb1 );

  ac = 0;
  XtSetArg(args[ac], XmNworkWindow, pinsWidget ); ac++;
  XtSetArg(args[ac], XmNverticalScrollBar, vsb1); ac++;
  XtSetArg(args[ac], XmNhorizontalScrollBar, hsb1); ac++;
  XtSetValues(scrolledWindow1, args, ac);

  ac = 0;
  XtSetArg(args[ac], XmNresizable, True); ac++;
  XtSetArg(args[ac], XmNheight, 200 ); ac++;
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
  XtSetArg(args[ac], XmNtopWidget, scrolledWindow1 ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
  Widget scrolledWindow2 = XmCreateForm( m_pain1,(String)"patForm", args, ac);
  XtManageChild(scrolledWindow2);

  char buff[128];
  for (int ii = 0; ii < N_PAT_HORIZ_FIELDS; ii++)
    {

      sprintf(buff, "hScrollBar%d", ii);
      xSB[ii] = XtVaCreateManagedWidget(buff, xmScrollBarWidgetClass, scrolledWindow2,
					XmNorientation, XmHORIZONTAL,
					XmNbottomAttachment, XmATTACH_FORM,
					XmNleftAttachment, XmATTACH_FORM,
          XmNleftOffset, ii*5, NULL);		// 32_to_64_porting
    }
  // Create the vertical scroll bar
  xSB[N_PAT_HORIZ_FIELDS] = XtVaCreateManagedWidget("vScrollBar", xmScrollBarWidgetClass, scrolledWindow2,
						    XmNtopAttachment, XmATTACH_FORM,
						    XmNrightAttachment, XmATTACH_FORM,
						    XmNbottomAttachment, XmATTACH_WIDGET,
                XmNbottomWidget, xSB[0], NULL);		// 32_to_64_porting

  // Create the pattern display widget, and pass it all the scroll bar
  // widget ids for it to manage
  vectorsWidget = XtVaCreateManagedWidget("xpatDisp", patDispWidgetClass, scrolledWindow2,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   XmNbottomWidget, xSB[0],
					   XmNrightAttachment, XmATTACH_WIDGET,
					   XmNrightWidget, xSB[N_PAT_HORIZ_FIELDS],
					   patDispNdata, &m_scanData,
					   patDispNvScrollBar, xSB[N_PAT_HORIZ_FIELDS],
					   patDispNindexScrollBar, xSB[HF_INDEX],
					   patDispNlabelScrollBar, xSB[HF_LABEL],
					   patDispNvectorScrollBar, xSB[HF_VECTOR],
					   patDispNwfRefScrollBar, xSB[HF_WFREF],
					   patDispNmicroInstScrollBar, xSB[HF_MICRO],
					   patDispNdspControlScrollBar, xSB[HF_DSP],
					   patDispNeventScrollBar, xSB[HF_SYNC],
             patDispNcommentScrollBar, xSB[HF_COMMENT], NULL);		// 32_to_64_porting
  //  XtAddCallback( vectorsWidget, patDispNfocusCallback, focusCB, this);

  // Install sick hack for getting rid nasty BulletinBoard behavior
  seBBTranslations(vectorsWidget);

  PatDispWidget pdw = (PatDispWidget)vectorsWidget;

  // hide the columns we are not using... index col WONT be hidden!
  // must not pass in >= N_PAT_HORIZ_FIELDS(==8)
  //PDHiddenField( (PatDispWidget)vectorsWidget, HF_INDEX ); // HF_INDEX
  PDHiddenField(pdw, HF_WFREF );
  PDHiddenField(pdw, HF_MICRO );
  PDHiddenField(pdw, HF_DSP );
  PDHiddenField(pdw, HF_SYNC );
  PDHiddenField(pdw, HF_COMMENT );

  m_vectorssheet = new CapPatted ( capptr, "pattern.scanbkg.table", vectorsWidget, 0 );
  XtAddCallback(mainForm, XmNmapCallback, scane_map, (XtPointer)this);

  if (m_pinssheet)
    {
      m_pinssheet->MagicCell ( true, true, 1 ); // declare a magic cell.
     m_pinssheet->create_popup_menu( 4 );   // method to create the popup menus
     m_pinssheet->add_popup_menu ( 0, "rowMenu", (XtCallbackProc) ScanEditor::do_row_menu ); // make a row popup menu
     m_pinssheet->add_popup_menu ( 1, "nameMenu", (XtCallbackProc) ScanEditor::do_gen_menu ); // make a generic ccp popup menu
     m_pinssheet->add_popup_menu ( 2, "pingroupMenu", (XtCallbackProc) ScanEditor::do_pg_menu ); // make a pingroup popup menu
     m_pinssheet->add_popup_menu ( 3, "blockMenu", (XtCallbackProc) ScanEditor::do_block_menu ); // 148983  make a block popup menu
     m_pinssheet->add_popup_menu_entry ( 0, XmPUSHBUTTON ); // row delete
     m_pinssheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  // gen  cut
     m_pinssheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen copy
     m_pinssheet->add_popup_menu_entry ( 1, XmPUSHBUTTON );  //  gen paste
     m_pinssheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup find...
     m_pinssheet->add_popup_menu_entry ( 2, XmSEPARATOR );   // pingroup  sep
     m_pinssheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup cut
     m_pinssheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup copy
     m_pinssheet->add_popup_menu_entry ( 2, XmPUSHBUTTON );  // pingroup paste
     m_pinssheet->add_popup_menu_entry ( 3, XmPUSHBUTTON );  // block delete
     m_pinssheet->add_popup_cell ( 1, 0, 32000, 0,  0,0 ); // encode the rectangle where this popup goes
     m_pinssheet->add_popup_cell ( 1, 3, 32000, 5,  1,1 ); // encode where the generic popup goes
     m_pinssheet->add_popup_cell ( 1, 2, 32000, 2,  2,2 ); // encode where the pingroup popup goes
     m_pinssheet->add_popup_cell ( 1, 1, 32000, 1,  3,3 ); // encode where the block popup goes

      ThePatApp->RegisterUiblock((UIBlock*)m_pinssheet );
      m_pinssheet->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
    }
  if (m_vectorssheet )
    {
      ThePatApp->RegisterUiblock((UIBlock*)m_vectorssheet );
      m_vectorssheet->send_cap_request( uiblockActionInit );
    }
  Retitle();
}

void ScanEditor::updateInternals()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_9, 0, "ScanEditor::updateInternals()" );
  std::string mystring;
  if (m_pinssheet )
    {
      m_pinssheet->send_cap_request( uiblockActionRead );
     }
  if ( m_vectorssheet )
    {
      m_vectorssheet->send_cap_request( uiblockActionRead );

      if ( m_scanData.NVectors() == 0 ) //GetDefaultSignalHeaderID() == -1 )
	{
	  char defhdr[32];
	  sprintf ( defhdr, "%d", -1 );
	  HeaderDataArray *hda = ThePatApp->GetHeaderDataArray(ThePatApp->GetTargetDomain());  // this will have to be re-encode once domains are online.
	  if (hda)
	    {
	      m_scanData.RegisterHeaderData ( ThePatApp->GetHeaderDomainArray(), ThePatApp->GetHeaderDataArray( ThePatApp->GetTargetDomain()) );  // this will have to be re-encode once domains are online.

	      sprintf ( defhdr, "%d", hda->GetDefaultId() );
	      m_scanData.InsertEmptyVector(0, hda->GetDefaultId() );
	      m_scanData.InsertEmptyVector(0, hda->GetDefaultId() );
	      m_scanData.InsertEmptyVector(0, hda->GetDefaultId() );

	      // add "default" vector label to look like concept doc
	      int ev=0, ep=0;

	      m_scanData.InsertText(0, PDFV_LABEL, 0, "Default", &ev, &ep );
	      m_scanData.InsertText(0, N_PAT_HORIZ_FIELDS-1, 0, "This is the Default scan vector", &ev, &ep );

	    }
	  if (m_vectorssheet->get_widget())
	    XtManageChild (m_vectorssheet->get_widget());

	  //  printf ( "scan updateInternals default header id = %s\n", defhdr );
 	}
    }
  Retitle();
}

void ScanEditor::scane_map( Widget, XtPointer client_data, XtPointer )
{
  ScanEditor *ed = ( ScanEditor *)client_data;
  if (ed)
    ed->updateInternals();
}

void ScanEditor::Kick() // if managed, call the update func
{
  if (XtIsManaged(GetWidget()))
    {
      XtCallCallbacks ( GetForm(), XmNmapCallback, (XtPointer)this);
    }
  Retitle();
}


void ScanEditor::do_row_menu( Widget ww, XtPointer client_data, XtPointer ) // menu callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "ScanEditor::do_row_menu() entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void ScanEditor::do_block_menu( Widget ww, XtPointer client_data, XtPointer ) // menu callbacks
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0,  "ScanEditor::do_block_menu() entry = %td, sheet =%X", item_no, sheet );
    if ( sheet )
      {
	switch ( item_no )
	  {
	  case 0:
	    sheet->send_cap_request( uiblockActionDelete ); // delete selected row message
	    break;
	  }
      }
}

void ScanEditor::do_gen_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "ScanEditor::do_gen_menu() entry = %td, sheet =%X", item_no, sheet );
    int fromRow= 0, fromCol= 0;  // 153289 fix generic menu for scaneditor for cut copy paste
    if ( sheet )
      {
	sheet->EntryCell(fromRow, fromCol);
	switch ( item_no )
	  {
	  case 0: edit_cut_cb(sheet); break; // cut
	  case 1: edit_copy_cb (sheet); break;  // copy
	  case 2: edit_paste_cb (sheet); break; // paste
	  default : break;
	  }
      }
}

void ScanEditor::do_pg_menu( Widget ww, XtPointer client_data, XtPointer )
{
  // 32_to_64_porting
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data);
    CapSheet *sheet = ( CapSheet *)evm_get_info_pointer ( ww );  // the sheet pointer is encoded in the info pointer
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "ScanEditor::do_pg_menu() entry = %td, sheet =%X", item_no, sheet );
    switch (item_no )
      {
      case 0:
	{
	  int fromRow= 0, fromCol= 0;
	  sheet->EntryCell(fromRow, fromCol);
	  char *myseed = sheet->GetCellText( fromRow, fromCol);
	  ThePatApp->ObtainSMPinfinder ( sheet, fromRow, fromCol, myseed );
	  XtFree (myseed);
	}
	break;
      case 1: break; // separator
      case 2: edit_cut_cb(sheet); break; // cut
      case 3: edit_copy_cb (sheet); break;  // copy
      case 4: edit_paste_cb (sheet); break; // paste
      default : break;
      }
}

void udig_object_finder::SetObjectNames(const char *objlist)
{
    if (!GetPta()->CapObjf() || !m_finderDialog)
        return;

    std::string ltoken = "testprog.objectfinder.list";
    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "udig_object_finder(%s) requesting list for `%s`,\n",
             ltoken.c_str(), objlist);
    try  // if you arent sure of the tokens do this or else exception out of the tool!
      {
        GetPta()->CapObjf()->setS( ltoken.c_str(), objlist ); // we want the list of evtypes
      }
    catch (...)
      {
        TR_DEBUG2( PATTERN_TOOL, BIT_0, 0, "FAILED udig_object_finder() request list for %s `%s`,\n",
                 ltoken.c_str(), objlist);
        // it didnt work, this isnt going to happen...
      }

    std::string levelslist;
    try
      {
        GetPta()->CapObjf()->getS( ltoken.c_str(), levelslist ); // got a list maybe?
        TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "udig_object_finder::udig_map_cb(%s) got = `%s`",
                   ltoken.c_str(), levelslist.c_str() );
      }
    catch (...)
      {
        TR_DEBUG2( PATTERN_TOOL, BIT_0, 0, "FAILED udig_object_finder() got %s = `%s`,",
                 ltoken.c_str(), levelslist.c_str());
        // it didnt work, this isnt going to happen...
      }

    // unwrap levelslist into the list widget instead of the map callback
    std::vector<std::string> mine;
    mine = netsplit( levelslist, ',');
    int num = mine.size();

    TR_DEBUG2( PATTERN_TOOL, BIT_9, 0, "udig_object_finder(%s) mine split into %d items", objlist,  num  );

    if ( num > 0 )                                 // lets fill it up, its got contents
      {
        SharedMemory::lock shmLock;
        std::vector<BaseSymbol*> objs;
        objs.reserve(num);
        for (auto name: mine)
        {
            trim2(name); // trim spaces around tokens
            BaseSymbol* obj = TR_FindSymbol(name.c_str());
            if (obj)
                objs.push_back(obj);
        }
        m_finderDialog->SetObjects(objs);
      }
}

void udig_object_finder::ClearObjectNames()
{
    if (m_finderDialog)
        m_finderDialog->ClearObjects();
}

void udig_object_finder::ShowFinder(ev_type type, XtCallbackProc ok_callback)
{
    if (m_finderDialog)
        m_finderDialog->ShowFinder(type, ok_callback, this);
}



udig_object_finder::udig_object_finder( Widget parent )
  : m_pta(NULL), m_application_data(nullptr)
{
    m_finderDialog = utlCreateObjectFinder(parent, gcm);
}

udig_object_finder::~udig_object_finder()
{
}

aliasmap_finder::aliasmap_finder( Widget parent )
  : ev_object_finder (parent), m_pta(NULL)
{
}

aliasmap_finder::~aliasmap_finder()
{
  m_pta = NULL;
  if ( m_dialog )
    XtUnmanageChild( m_dialog ); // leave the destory to the parent

  ClearList();

  if (m_hidden_text) XtDestroyWidget(m_hidden_text);
  m_hidden_text = NULL;
}


//  ==============================================================================
//
//  vec21Buffer -- a specialized char buffer
//
//
//  ==============================================================================
// a vec21 format buffer, a vec21 is the form of vector that
// is used by the patBuf, that uses a '\2' to separate fields and
// a '\1' to separate vectors.

vec21Buffer::vec21Buffer( int numchars )  // constructor
  : m_buffer(NULL),   // data storage for vec21s
    m_size(numchars), // size of the m_buffer
    m_startvec(-1)    // starting vector of buffer
{
  m_size = 1;
  if ( numchars > 1 ) m_size = numchars;
  m_buffer = new char[m_size];
  memset( m_buffer, 0, m_size ); // clear it
}

vec21Buffer::~vec21Buffer() // destructor
{
  delete [] m_buffer;
  m_buffer = NULL;
  m_size = 0;
}


void vec21Buffer::setStartingVector ( int vecn )  // declare what the starting vector number should be
{
  m_startvec = vecn;
}

void vec21Buffer::appendTv ( const transferVec &myvec ) // append a transfervec to the buffer
{
  char *b1 = transferVec2Vec21 (myvec);
  if (b1)
    appendvec21( b1 );
  delete [] b1;
}

int vec21Buffer::getStartingVector() const  // returns starting vector
{
  return m_startvec;
}

const char* vec21Buffer::getBuffer() const // returns the vec21 buffer
{
  return m_buffer;
}

char *vec21Buffer::transferVec2Vec21 ( const transferVec &myvec ) // convert transferVec to vec21
{
  int guess = 4444;

  guess = myvec.ll.size() + myvec.ww.size() + myvec.mm.size() + myvec.dd.size() + myvec.ss.size() +
    myvec.cc.size() + myvec.aa.size() + myvec.bb.size() + myvec.vv .size() + 128;  // guess better.

  char *buf = new char[guess];
  memset( buf, 0, guess );
  sprintf( buf, "\2%s\2%d\2%s\2%s\2%s\2%s\2%s\2%s\2%s\2%s\1",
	   myvec.ll.c_str(),
	   myvec.nn,
	   myvec.ww.c_str(),
	   myvec.mm.c_str(),
	   myvec.dd.c_str(),
	   myvec.ss.c_str(),
	   myvec.cc.c_str(),
	   myvec.bb.c_str(),  // 153058 the before/after vector comments were
	   myvec.aa.c_str(),  // being put in to each others slot, causing mayhem.
	   myvec.vv.c_str() );

  return buf;
}

void vec21Buffer::appendvec21( const char *invec )   // append a vec21 to the buffer
{
  if ( invec )
    {
      int len = strlen ( invec ) + 1;
      int mul = 8;
      if ( len > 6666 ) mul = 2;

      if ( needsResize (len) )
	{
	  doResize ( m_size + (len * mul ) );
	}
      strcat ( m_buffer, invec );
    }
}

int vec21Buffer::needsResize ( int numchars ) // check the size of the incoming string to see if it fits
{
  int blen = 0;
  if (m_buffer)
    {
      blen = strlen ( m_buffer );
      if ( numchars + blen > m_size )
	return true;
    }
  return false;
}

void vec21Buffer::doResize( int newsize ) // perform a resize operation, it wont fit the new data
{
  // printf ( "vec21Buffer::doResize(%d) vs %d\n", newsize, m_size );

  char *tmpb = new char[newsize];
  memset( tmpb, 0, newsize );
  strcpy ( tmpb, m_buffer );
  char *oldb = m_buffer;
  m_buffer = tmpb;
  delete [] oldb;
  oldb = NULL;
  m_size = newsize;
}

//  ==============================================================================
//
//   CapPatted -- pattern editor data interface
//
//
//  ==============================================================================
//class CapPatted:: public UIBlock
//Widget m_edWidget; ///< pattern editor widget

// SPR 159195
#define VECRANGE  4096 //256 // 512 // 4096


CapPatted::CapPatted ( Cosmos::CapArea::Pointer capptr,
		       const LTXC::Cosmos::Token& resource_name,  // resource name
		       Widget editorwid,  /// pattern editor widget
		       int domainnum      /// domain number in pattern
 )
  : UIBlock( capptr, resource_name ),
    m_rows(0),            ///< number of vectors in pattern
    m_domain(domainnum),  ///< domain number in pattern
    m_defhdr(0),          ///< default header id
    m_isscan(false),      ///< is it a scan pattern
    m_txheader(-1),        ///< what header we are operating on
    m_nowvector(0),         ///< what is the most relevant vector we are now at;
    m_lastreqsrt(-1),
    m_lastreqend(-1), ///< last requested vector range
    m_loadhack(true),         ///< hack to reset the embedded patline and patvecs
    m_ptname(),   ///< patterntype name, extracted on initialize
    m_setv(),     ///< small editor transfer vec
    m_tx()        ///< 153271 transfer vec storage
{
  set_widget(editorwid); ///< pattern editor widget
  TR_DEBUG0( PATTERN_TOOL, BIT_10, 0, "CapPatted::CapPatted()" );
}

CapPatted::~CapPatted()
{
  TR_DEBUG0( PATTERN_TOOL, BIT_10, 0, "CapPatted::~CapPatted()" );
  m_setv.clear();
  m_tx.clear();
  m_txheader = 0;
  m_widget = NULL;
}



// hack to reset the vertical scrollbar and dump the
// line height and pat length caches in the widget VG UDIG
void CapPatted::startloadhack() { m_loadhack = true; }
void CapPatted::didloadhack() { m_loadhack = false; }
bool CapPatted::getloadhack() const { return m_loadhack; }

void CapPatted::ChangeDomain( int domain_number ) // change domain, for cap patted only
{
  m_domain = domain_number;
  if (m_widget)  // send it into the patData too. do we need to fix the headerdomainindex also?
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	patData->ChangeDomain(domain_number);
    }
}


void CapPatted::SetNowVector ( int nvec ) ///< position in the view where we are doing stuff
{
  TR_DEBUG2( PATTERN_TOOL, BIT_28, 0, "CapPatted::SetNowVector (%d) was %d", nvec, m_nowvector );
  m_nowvector = nvec;
}

int CapPatted::GetNowVector () const ///< returns position in the view
{
  return m_nowvector;
}

/// sends signal data into a header
void CapPatted::create_signal ( HeaderHandle handle, int nn, const transferCell &mycell)
{
  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0, "CapPatted::create_signal(%d,%d) %s  ",
	     handle, nn, mycell.dsply.c_str() );
  HeaderData *hdr = GetHeader( handle );  // request (or create?) headerData
  if ( hdr )
    {
      hdr->HeaderSignal ( nn, mycell.attr, mycell.dsply.c_str(), mycell.y,
			  mycell.ena, mycell.sel, mycell.cmbo, mycell.z, mycell.warn );
    }
}

/// sends bus data into a header
void CapPatted::create_bus ( HeaderHandle handle, int nn, const transferBus &mybus)
{
  HeaderData *hdr = GetHeader( handle );  // request (or create?) headerData
  TR_DEBUG3( PATTERN_TOOL, BIT_14, 0, "CapPatted::create_bus(%d,%d) hdr= %X", handle, nn, hdr );
  if ( hdr )
    {
      hdr->Headerbus ( nn, mybus.sn, mybus.ws, mybus.ds, mybus.fr, mybus.tr, mybus.di, mybus.pins, mybus.names );
    }
}

void CapPatted::create_dsp ( HeaderHandle handle, const std::string &str )  ///< add dsp names to header
{
  HeaderData *hdr = GetHeader( handle );  // request (or create?) headerData
  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0, "CapPatted::create_dsp( shid=%d, `%s` ) hdr=%X", handle, str.c_str(), hdr);
  if ( hdr )
    {
      hdr->AddDspRefName(str.c_str());  // add in the data
    }
}
void CapPatted::create_sync ( HeaderHandle handle, const std::string &str )  ///< add sync names to header
{
  HeaderData *hdr = GetHeader( handle );  // request (or create?) headerData
  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0, "CapPatted::create_sync(shid=%d,`%s`) hdr=%X", handle, str.c_str(), hdr);
  if ( hdr )
    {
      hdr->AddSyncRefName (str.c_str());  // add in the data
    }
}


void CapPatted::create_pat ( int nrows )
{
  TR_DEBUG1( PATTERN_TOOL, BIT_28, 0, "CapPatted::create_pat(%d)", nrows ); //BIT_10

  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->setVirtualVectors ( nrows );
	}
    }
}


void CapPatted::FreezeVectors() ///< prepare patdata for new vector transmission
{
  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "CapPatted::FreezeVectors() %X, %X", this, m_widget );
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->SetVirtualDraw(0); // tell everyone to stop pattern layer drawing
	  // patData->VirtualClear(); // removes content from virtual pattern layer -- stop doing this...
          //  it makes adding in vectors incrementally, well, impossible.
	}
    }
}

void CapPatted::ThawVectors() ///< give patdata the all clear that the new data is moved
{
  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "CapPatted::ThawVectors() %X, %X", this, m_widget );
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->SetVirtualDraw(1); // tell everyone to do pattern layer drawing
	}
    }
}

HeaderData *CapPatted::GetHeader ( HeaderHandle handle )
{
  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "CapPatted::GetHeader(%d) for domain %d", (int)handle, GetDomain() );
  if (m_widget)
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget;
      // lookup the widget that is holding the headerlist
      PatternData *patData = pwidget->patDisp.data;
      if (patData)
	{
	  return ( patData->GetHeaderData(handle)); // get the headerlist
	}                                            // fishy out with the handle
    }
  return NULL;
}

void CapPatted::CreateHeader ( HeaderData *hdx )
{
  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "CapPatted::CreateHeader(%X)  for domain %d", hdx, GetDomain()  );
  if (m_widget)
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget;
      PatternData *patData =  pwidget->patDisp.data; //GetData(); // lookup the widget that is holding the headerlist
      if (patData)
	{
 	  patData->AddHeader(hdx); //  stuff in actual (syntho-signal) header
	}
    }
}

void CapPatted::ClearTranslation() ///< 153271 API for request of vector translation
{
  m_tx.clear();
}

int CapPatted::RequestTranslation() ///< 153271 API for request of vector translation
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::RequestTranslation() sz=%d", m_tx.size() );

  if ( m_tx.size() > 0 )
    {
      json::Object updater;
      json::Array myvecs, junk1, junk2, junk3, junk4, mtx;

      format_update_transaction( updater, 0,0,0 );

      int nn=0;
      for (nn=0; nn< m_tx.size(); nn++)  // copy buffer into json
	{
	  json::Object container;
	  container["x"] = json::Number ( m_tx[nn].xx );  // handle
	  container["n"] = json::Number ( m_tx[nn].nn );  // shid
	  container["v"] = json::String ( m_tx[nn].vv.c_str() ); // vector
	  container["w"] = json::String ( m_tx[nn].ww.c_str() ); // wfref
	  container["f"] = json::Number ( m_tx[nn].qq );   // new shid
	  mtx.Insert (container);
	}

      format_JSON_pattern ( updater, // make a update pattern json object
			    junk1,   // optional array of headers
			    junk4,   // optional array of vecters
			    junk2,   // optional array of validates
			    junk3,   // optional array of ins/del maps
			    mtx );   // 153271 optional array of translations

      std::string cmd;

      try
	{
	  std::stringstream stream;
	  json::Writer::Write(updater, stream);
	  cmd = stream.str();
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "CapPatted::RequestTranslation() wrote = `%s`", cmd.c_str() );
	}
      catch (exception& e)
	{
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestTranslation() %s ", EV_NS(e.what()) );
	  cmd = "";
	}
      catch (...)
	{
	  cmd = "";
	}

      TR_DEBUG1( PATTERN_TOOL, BIT_10, 0,  "CapPatted::RequestTranslation() %s\n", cmd.c_str() );

      try
	{
	  m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
	}
      catch (exception& e)
	{
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestTranslation() %s", EV_NS(e.what()));
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestTranslation(%s) `%s`",
		      m_resource_name.c_str(), cmd.c_str() );
	  nominal_state();
	}
    }

  m_tx.clear(); // and clear it for the next use
  return 0;
}

void CapPatted::AddTranslation ( int handle, int shid, const char *wfref, const char * aliases, int newshid )
{
  transferVec *tvi = new transferVec;
  tvi->xx = handle; // assign index
  tvi->nn = shid; // assign shid
  tvi->vv = aliases; // assign index
  tvi->ww = wfref;  //  "w" = string, Waveform Ref string
  tvi->qq = newshid;  // "q" = int, changed fields flag
  m_tx.push_back( *tvi );

  TR_DEBUG5( PATTERN_TOOL, BIT_12, 0, "CapPatted::AddTranslation ( %d, shid[%d] wfref[%s] %s to shid[%d] )\n",
	     handle, shid, EV_NS(wfref), EV_NS(aliases), newshid );
}

/// collect actions and send json string to servant
void CapPatted::send_cap_request( uiblockAction action )
{
  std::string mystring;

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
     case uiblockActionRead:     // retrieve servant object data
      {
	// format_read( mystring );
	mystring.append ( "{ " ); // start
	mystring.append ( " \"command\" : \"Read\", ");
	mystring.append ( " \"resource\" : \"" );
	mystring.append ( get_name() );
	mystring.append ("\", ");
	char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
	mystring.append ( " \"view\" : " );
	mystring.append ( buff );

	sprintf ( buff, "%d, ", GetDomain() );  //ThePatApp->GetTargetDomain() );  // 152038
	mystring.append ( " \"domain\" : " );
	mystring.append ( buff );

 	mystring.append ( " \"hdr\" : -1, ");
	mystring.append ( " \"vecstart\" : 0, ");
	mystring.append ( " \"vecrange\" : ");// 70
	sprintf ( buff, "%d", VECRANGE );
	mystring.append ( buff );
	mystring.append ( "}" ); // end

      }
      break;

    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionReload :  // reload existing content
    default:
      {
	mystring = "{ \"command\" : \"Legacy\"  }";
      }
      break;
    }

  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "CapPatted::send_cap_request(%d) %s", action, mystring.c_str() );

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::send_cap_request() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::send_cap_request(%s) `%s`",
		m_resource_name.c_str(), mystring.c_str() );
      nominal_state();
    }
}

///< collect actions and send json string to servant
void CapPatted::send_cap_request( uiblockAction action, int arg1, int arg2, int arg3 )
{
  std::string mystring;
  TR_DEBUG4( PATTERN_TOOL, BIT_10, 0, "CapPatted::send_cap_requesta ( %d, %d,%d,%d ) ", action, arg1, arg2, arg3 );

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
    case uiblockActionRead:     // retrieve servant object data
      {
	// format_read( mystring );
	mystring.append ( "{ " ); // start
	mystring.append ( " \"command\" : \"Read\", ");
	mystring.append ( " \"resource\" : \"" );
	mystring.append ( get_name() );
	mystring.append ("\", ");
	char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
	mystring.append ( " \"view\" : " );
	mystring.append ( buff );
        sprintf ( buff, "%d, ", GetDomain() ); //ThePatApp->GetTargetDomain() );  // 152038
        mystring .append ( " \"domain\" : " );
	mystring.append ( buff );
	mystring.append ( " \"hdr\" : -1, ");
	mystring.append ( " \"vecstart\" : 0, ");
	mystring.append ( " \"vecrange\" : "); // 70
	sprintf ( buff, "%d", VECRANGE );
	mystring.append ( buff );
	mystring.append ( "}" ); // end

      }
      break;
    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionReload:   ///< reload exising content
    default:
      {
	mystring = "{ \"command\" : \"Non\"  }";
      }
      break;
    }

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::send_cap_requesta() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::send_cap_requesta(%s) `%s`",
		  m_resource_name.c_str(), mystring.c_str() );
      nominal_state();
    }
}

// specialized message to tell the servant we need a range of vectors
// this is not getting called
void CapPatted::scrollto( int arg1, int arg2, int arg3 )
{
  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0, "CapPatted::scrollto ( %d,%d,%d ) ", arg1, arg2, arg3 );
  m_nowvector = arg1;
  ThePatApp->StartFillTimer();
}

// quick API for filling the virtual pattern
void CapPatted::RequestVectors ( int start, int stop, int )
{
  std::string cmd;
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Read\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ",  GetDomain() ); // ThePatApp->GetTargetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", start );
  cmd.append ( " \"vecstart\" : ");
  cmd.append ( buff );
  sprintf ( buff, "%d ", stop - start );
  cmd.append ( " \"vecrange\" : ");
  cmd.append ( buff );
  cmd.append ( "}" ); // end

  try
    {
      m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestVectors() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestVectors(%s) `%s`",
		  m_resource_name.c_str(), cmd.c_str() );
      nominal_state();
    }
}

void CapPatted::format_initialize ( std::string &cmd )
{
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Initialize\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", GetDomain() ); // ThePatApp->GetTargetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );

  cmd.append ( " \"hdr\" : -1, ");
  cmd.append ( " \"vecstart\" : 0, ");
  cmd.append ( " \"vecrange\" : "); //70
  sprintf ( buff, "%d", VECRANGE );
  cmd.append ( buff );
  cmd.append ( "}" ); // end
  TR_DEBUG1( PATTERN_TOOL, BIT_10, 0, "CapPatted::format_initialize(%s) ", cmd.c_str()  );
}


/// go fetch the stuff accumulated in the servant
void CapPatted::get_cap_response()
{
  std::string mystring = "";
  try
    {
      m_cap->getS( m_resource_name, mystring ); // get the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::get_cap_response() %s", EV_NS( e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::get_cap_response(`%s`),",
		m_resource_name.c_str() );
      nominal_state();
    }

  // then discover, deploy contents

  TR_DEBUG2 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::get_cap_response %s = for %d character string\n",
	    m_resource_name.c_str(), mystring.length() );
  TR_DEBUG2 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::get_cap_response %s = %s\n",
	    m_resource_name.c_str(), mystring.c_str() );

  if ( mystring.compare("NONE") == 0 )
    {
      nominal_state();
    }
  else if ( mystring.empty() )
    {
      // no data... this is allowed, I guess
    }
  else if ( mystring.compare("EXECBUSY") == 0  )
    {
      // need to forward a message to the user that
      // the test program is executing, and they will
      // have to wait...
    }
  else if ( isJsonFormat(mystring) ) // is it formatted json
    {
      try
	{
	  json::Object m_directive;
	  std::istringstream myiss( mystring );
	  json::Reader::Read( m_directive, myiss );
	  JSONCommand ( m_directive );
	}
      catch ( json::Reader::ParseException& ee)
	{
	  // lines/offsets are zero-indexed, so bump them up by one for human presentation
	  std::cout << "Caught json::ParseException: "
		    << ee.what()
		    << ", Line/offset: "
		    << ee.m_locTokenBegin.m_nLine + 1
		    << '/'
		    << ee.m_locTokenBegin.m_nLineOffset + 1
		    << std::endl
		    << std::endl;
	}
    }
}

void CapPatted::InitializeAction()
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapPatted::InitializeAction (%s) RCV INIT ",
	      m_resource_name.c_str() );

  startloadhack();
  SetNowVector (0);
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData = pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->Clear();
	  patData->setVirtualVectors(m_rows);
	  patData->SetDefaultHeader (m_defhdr);
	  PatternControl *pec = ThePatApp->GetPatternControl();
	  pec->SetPatTypeName( getPatTypeName().c_str() );
	}
    }
}


/// commands from client messages
void CapPatted::JSONCommand( const json::Object &directive )
{
  std::string incmd;  // incoming command
  std::string inres; // incoming resourcs
  std::string intype; // incoming pattern type
  int inview = -1;  // the view handle
  int inrows = -1;  // num vec
  int incols = -1;  // ?
  int inhrds = -1;  // num sh
  int inscan = -1;  // scan pat?
  int intargetdom = -1;  // target domain
  int indh = -1;  // defsh id

  get_json_str ( directive, "command", incmd );  // read (known) keyword values out of message
  get_json_str ( directive, "resource", inres);
  get_json_int ( directive, "view", &inview);
  if (get_json_int ( directive, "rows", &inrows))
    m_rows = inrows;
  get_json_int ( directive, "cols", &incols);
  get_json_int ( directive, "hdrs", &inhrds); // use right tag, its not "headers"
  if ( get_json_int ( directive, "scan", &inscan ) )
    m_isscan = inscan;
  if ( get_json_int ( directive, "domain", &intargetdom ))
    m_domain = intargetdom;
  if ( get_json_int ( directive, "defhdr", &indh ))
    m_defhdr = indh;
  if ( get_json_str ( directive, "type", intype )) // read pattern type string
    setPatTypeName (intype);

  TR_DEBUG9 ( PATTERN_TOOL, BIT_10, 0,
        "CapPatted::JSONCommand( cmd[%s] res[%s] view[%d] ) R=%d,C=%d,H=%d, S=%d,D=%d,dhdr=%d ",
	      incmd.c_str(), inres.c_str(), inview,
	      inrows,incols,inhrds,
	      inscan, intargetdom, indh );

  uiblockAction myaction = getAction (incmd);  // what we want to do

  //PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      //patData = pwidget->patDisp.data; // get PatternData ptr
    }
  //  printf ( "CapPatted::JSONCommand() action[%d], domain[%d]  --------------- `%s` \n", myaction, m_domain, patData?patData->get_tag(): "NULL"   );

  if ( myaction == uiblockActionInit )
    {
      InitializeAction();
    }

  if ( myaction == uiblockActionRead        // read something
       || myaction == uiblockActionInit
       || myaction == uiblockActionUpdate )   // init can send back stuff too
    {
      if ( myaction == uiblockActionRead )   ///HACK to make it just read vectors ....
 	 inrows = -1;

      json::Object mypat;
      if ( get_json_obj ( directive, "pattern", mypat) )
	decode_JSON_pattern ( mypat, inrows );

      // and do some drawing
      // RedrawAll();
    }
  if (  myaction == uiblockActionUpdate ) // 148535 update response actions
    {
      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }
}


int CapPatted::decode_JSON_cells ( const json::Array &cells )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_cell() has %d cells", cells.Size() );
  int nn = 0, tf = 0;
  std::string cstr;
  for ( nn=0; nn<cells.Size(); nn++)
    {
      const json::Object cellx = cells[nn];
      transferCell mycell;

      if ( get_json_int( cellx, "x", &tf ) ) //  "x" = row | sh signal index??
	mycell.x = tf;
      else mycell.x = -1;

      if ( get_json_int( cellx, "y", &tf ) ) // "y" = column | sh nchars
	  mycell.y = tf;
      //else mycell.y = -1;
// HACKY alert -- need to fix the servant to send "y" information
      else mycell.y = 1;

      if ( get_json_int( cellx, "z", &tf ) ) // "z" = another dimension | sh scan chain len
	mycell.z = tf;
      else mycell.z = -1;

      if ( get_json_int( cellx, "a", &tf ) ) // "a" =  attr handle | sh pin (pgid?)
	mycell.attr = tf;
      else mycell.attr = -1;

      if ( get_json_int( cellx, "c", &tf ) ) // "c" = combo index | sh bus index/handle
	mycell.cmbo = tf;
      else mycell.cmbo = -1;

      if ( get_json_int( cellx, "s", &tf ) ) // "s" = select | sh hasSep
	mycell.sel = tf > 0 ? 1 : 0;
      else mycell.sel = -1;

      if ( get_json_int( cellx, "e", &tf ) ) // "e" = enable | sh hidden
	mycell.ena = tf;
      else mycell.ena = 1;

      if ( get_json_str( cellx, "d", cstr )) // "d" = display string | sh signal name
	mycell.dsply = cstr;

      if ( get_json_str( cellx, "v", cstr )) // "v" = cmd value string
	mycell.expr = cstr;

      if ( get_json_str( cellx, "t", cstr )) // "t" = tooltip string
	mycell.tip = cstr;

      if ( get_json_int( cellx, "r", &tf ) ) // "r" = display info / radix in sh, will override "w" on demand
	mycell.warn = tf;
      else
	{
	  if ( get_json_int( cellx, "w", &tf ) ) // "w" = warning!
	    mycell.warn = tf;
	  else mycell.warn = -1;
	}

      create_signal (m_txheader, nn, mycell);
    }
  return 0;
}

int CapPatted::decode_JSON_busses ( const json::Array &cells )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_14, 0, "CapPatted::decode_JSON_busses() has %d items", cells.Size() );
  int nn = 0, tf = 0;
  std::string cstr;
  for ( nn=0; nn<cells.Size(); nn++)
    {
      const json::Object cellx = cells[nn];
      transferBus mybus;

      if ( get_json_int( cellx, "a", &tf ) ) //  "a" = signal number
	mybus.sn = tf;
      else mybus.sn = -1;
      if ( get_json_int( cellx, "w", &tf ) ) // "w" = workspace start column?
	mybus.ws = tf;
      else mybus.ws= -1;
      if ( get_json_int( cellx, "d", &tf ) ) // "d" = data start column ?
	mybus.ds = tf;
      else mybus.ds = -1;
      if ( get_json_int( cellx, "f", &tf ) ) //  "f" = from radix
	mybus.fr = tf;
      else mybus.fr = -1;
      if ( get_json_int( cellx, "t", &tf ) ) // "t" = to radix
	mybus.tr = tf;
      else mybus.tr = -1;
      if ( get_json_int( cellx, "n", &tf ) ) //  "n" =  number of pins in the bus
	mybus.num = tf;
      else mybus.num = -1;
      if ( get_json_int( cellx, "r", &tf ) ) //  "r" =  display info, ascii=1,binary=2,hex=16, 149475
	mybus.di = tf;
      else mybus.di = 1; // default to ascii

      //  "pins" = array of pin pgids in the bus
      json::Array pina;
      if ( get_json_array( cellx, "pins", pina ) )
	{
	  TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_bussesd  unpacking `pins`"  );
	  json::Array::const_iterator ipi;
	  for ( ipi = pina.Begin(); ipi != pina.End(); ipi++) // unpack it
	    {
	      json::Object::Member foodp;
	      foodp.element = *ipi;
	      const json::Number &wasnum = foodp.element;
	      mybus.pins.push_back((int) wasnum.Value());
	    }
	}

      //  "names" = array of pinnames in the bus 149475
      json::Array pinn;
      if ( get_json_array( cellx, "names", pinn ) )
	{
	  TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_bussesd,unpacking `names`" );
	  json::Array::const_iterator ipn;
	  for ( ipn = pinn.Begin(); ipn != pinn.End(); ipn++) // unpack it
	    {
	      json::Object::Member foodn;
	      foodn.element = *ipn;
	      const json::String &wasn = foodn.element;
	      mybus.names.push_back( wasn.Value());
	    }
	}

      create_bus ( m_txheader, nn, mybus );
    }
  return 0;
}


// shared between patted and edded editors.
int CapPatted::decode_JSON_header (const json::Object &inheader )
{
  int nn = 0, tf = 0;
  std::string cstr;
  std::string hname;
  HeaderData *hdrx = NULL;

  m_txheader = -1;

  if ( get_json_int( inheader, "a", &tf ) ) // "a" = int, header id/handle
    m_txheader = tf;

  // look up this handle, either get the header, or create one...
  hdrx = GetHeader ( m_txheader );

  if (hdrx) // clear out header for an incremental update
    hdrx->Clear(false); // 152977 but only clear sync dsprefs on the 1st signal header.

  if ( get_json_str( inheader, "d", hname )) // "d" = display string | sh signal name
    if (hdrx)
 	hdrx->SetName( hname );
   TR_DEBUG4( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header (handle=%d), hdrx=%X, name=%s domain[%d]",
	       m_txheader, hdrx,  hname.c_str(), GetDomain() );

  int ncols = 0; // num columns
  int nbus = 0; // num busses
  int nsig = 0; // num signals
  int scanh = 0; // is scan header
  //int vcols = 0; // visible cols
  std::string fmterr; // format err string
  std::string hidstr; // hidden chars

  if ( get_json_int( inheader, "b", &tf ) ) // "b" = int, num busses
    nbus = tf;
  if ( get_json_int( inheader, "c", &tf )) // "c" = int, num columns
    ncols = tf;
  if ( get_json_int( inheader, "n", &tf )) // "n" = int, num signals
    nsig = tf;
  if ( get_json_int( inheader, "s", &tf )) //  "s" = int, is scan header
    scanh = tf;
  /*if ( get_json_int( inheader, "c", &tf )) // "v" = int, visible cols
    vcols = tf;*/
  if ( get_json_str( inheader, "f", cstr )) //  "f" = string, format err string
    fmterr = cstr;
  if ( get_json_str( inheader, "h", cstr )) //   "h" = string, hidden chars
    hidstr = cstr;

  TR_DEBUG6 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header (id=%d) %X bus%d, col%d, sig%d, scan%d",
	      m_txheader, hdrx, nbus, ncols, nsig, scanh );

  if ( hdrx == NULL ) // we may have deferred header creation until
    {                 // we collected all pertinent information
      hdrx = new HeaderData( m_txheader, hname.c_str(), nsig, nbus, scanh );
      CreateHeader ( hdrx ); // creates a HeaderData for the given handle
      TR_DEBUG7 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header (id=%d) CREATE %X from %s,%d,%d,%d domain[%d]",
		  m_txheader, hdrx, hname.c_str(), nsig, nbus, scanh,GetDomain() );
    }

  // "cells" = [ (array of cell) ], signals list
  json::Array cella;
  if ( get_json_array( inheader, "cells", cella ) )
    {
      if (hdrx) hdrx->ProcessSignals( nsig, nbus ); //  refill rawsignals, busses
      TR_DEBUG1 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header(%d) unpacking `cells`", m_txheader );
      decode_JSON_cells ( cella );
    }

 // "busses" = [ (array of bus) ], bus list
  json::Array bussa;
  if ( get_json_array( inheader, "bus", bussa ) )  // its bus, not busses
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_14, 0, "CapPatted::decode_JSON_header(%d) unpacking `busses`", m_txheader );
      decode_JSON_busses (bussa);
    }

  // "dsp" = [ (array of string) ], dspref names
  json::Array dspa;
  if ( get_json_array( inheader, "dsp", dspa ) )
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header(%d) unpacking `dsp`", m_txheader  );
      json::Array::const_iterator idi;
      for ( idi = dspa.Begin(); idi != dspa.End(); idi++) // unpack it
	{
	  json::Object::Member foodi;
	  foodi.element = *idi;
	  const json::String &mystr = foodi.element;
	  create_dsp ( m_txheader, mystr.Value() ); //  add dsp names to header
 	}
    }

  // "sync" = [ (array of string) ], syncref names
  json::Array synca;
  if ( get_json_array( inheader, "sync", synca ) )
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_header(%d) unpacking `sync`", m_txheader  );
      json::Array::const_iterator isi;
      for ( isi = synca.Begin(); isi != synca.End(); isi++) // unpack it
	{
	  json::Object::Member foods;
	  foods.element = *isi;
	  const json::String &mystr = foods.element;
	  create_sync ( m_txheader, mystr.Value() ); //  add dsp names to header
 	}
    }

  if (hdrx)
    hdrx->ProcessHeader(); ///< process header from data transfer

  return 0;
}


// converts a json vector recipe into a returned  transfer vector
int CapPatted::decode_JSON_vec ( const json::Object &jvec, transferVec &tv )
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_vec()"  );
  int nn = 0, tf = 0;
  std::string cstr;

  if ( get_json_str( jvec, "a", cstr )) // "a" = string, after vecter comment string
    tv.aa = cstr;
  if ( get_json_str( jvec, "b", cstr )) // "b" = string, before vecter comment string
    tv.bb = cstr;
  if ( get_json_str( jvec, "c", cstr )) // "c" = string, vecter comment string
    tv.cc = cstr;
  if ( get_json_str( jvec, "d", cstr )) // "d" = string, DSP Ref string
    tv.dd = cstr;
  if ( get_json_str( jvec, "h", cstr )) // "h" = string, SignalHeader name
    tv.hh = cstr;
  if ( get_json_str( jvec, "i", cstr )) // "i" = string, Index string
    tv.ii = cstr;
  if ( get_json_str( jvec, "l", cstr )) // "l" = string, Label(s) string
    tv.ll = cstr;
  if ( get_json_str( jvec, "m", cstr )) // "m" = string, Microinstruction string
    tv.mm = cstr;
  if ( get_json_str( jvec, "s", cstr )) // "s" = string, Sync Ref string
    tv.ss = cstr;
  if ( get_json_str( jvec, "v", cstr )) // "v" = string, Vector string
    tv.vv = cstr;
  if ( get_json_str( jvec, "w", cstr )) // "w" = string, Waveform Ref string
    tv.ww = cstr;
  if ( get_json_int( jvec, "n", &tf ))  // "n" = int, SignalHeader handle (shorthand)
   tv.nn = tf;
  else tv.nn = -1;
  if ( get_json_int( jvec, "x", &tf ))  // "x" = int, Index number (shorthand)
   tv.xx = tf;
  else tv.nn = -1;
  return 0;
}

int CapPatted::decode_JSON_translations ( const json::Array &txvec )  // 153271 translation support
{
  TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_translations()" );
  int nn = 0;
  int startingvector = -1;
  int startingshid = -1;
  std::vector <std::string> vectstrings;
  int conv=0, aa=0, bb=0, cc=0;
  std::string dd,ee;

  for ( nn=0; nn<txvec.Size(); nn++)
    {
      const json::Object cellx = txvec[nn];
      if ( get_json_int( cellx, "x", &conv )) // "x" = int, Index number (shorthand)
	aa = conv;
      else aa = -1;
      if ( get_json_int( cellx, "n", &conv )) // "n" = int, SignalHeader handle (shorthand)
	bb = conv;
      else bb = -1;
      if ( get_json_str( cellx, "v", dd ))   // "v" = string, Vector string
	ee = dd;
      else ee = "";

      if ( startingvector == -1) // get the starting index
	startingvector = aa;     // wel'll assume they are consecutive.

      if (startingshid == -1 )  // get the starting shid
	startingshid = bb;      // these should all be the same...

      if ( bb != startingshid )
	{
	  printf ( "incoming vector[%d] is declaring it wants shid[%d] instead of shid[%d]\n", aa, bb, startingshid );
	}

      vectstrings.push_back( ee ); // and collect the new string
      TR_DEBUG4 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::decode_JSON_translation() [%d] index[%d], shid[%d], vector= `%s`",
		  nn, aa, bb, ee.c_str() );
    }

  //stuff the resulting info back into (local) patData buffer.
  PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
  PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr

  TR_DEBUG3 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::decode_JSON_translation() reconstruction patData=%p, index[%d], shid[%d] ",
	      patData, startingvector, startingshid );
  if (patData)
    {
      if ( patData->ValidateHeader( startingshid, true) )  // did we get back a good header?
	{
	  vec21Buffer myvecs(2048);
	  myvecs.setStartingVector(startingvector);
	  for ( nn=0; nn<vectstrings.size(); nn++)
	    {
	      const char *currentvec = patData->GetVectorRange( nn+startingvector, nn+startingvector+1 ); // iterate thru vectors
	      if (currentvec)
		{
		  std::string split1, split2; // chop and replace the shid and aliases
		  int len = 0;
		  int ii=0, tcount = 0, t2 =0;
		  len = strlen(currentvec);

		  char *rc = strdup (currentvec);
		  for ( ii=0; ii<strlen(rc); ii++ )
		    {
		      if ( rc [ii] == '\2' ) rc[ii] = '^';
		      if ( rc [ii] == '\1' ) rc[ii] = '@';
		    }
		  TR_DEBUG2 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::decode_JSON_translation() vector[%d] = %s",
			      nn,  EV_NS(rc)  );
		  free(rc);
		  rc = NULL;

		  for ( ii=0; ii<len; ii++ )
		    {
		      if ( currentvec[ii] == '\2' )
			{
			  if (tcount==1)  // end of split 1
			    {
			      split1 = std::string(currentvec, 0, ii+1 );  //copy 0-nn into split1
			    }
			  else if (tcount==2) // start of split 2
			    {
			      t2 = ii; // mark
			    }
			  else if (tcount==9)  // end of split 2
			    {
			      split2 = std::string(currentvec, t2, (ii-t2)+1 );// copy t2-nn into split2
			    }
			  tcount++;
			}
		    }

		  char str[40];
		  char *grrr = new char [2];
		  grrr[0] = '\1';
		  grrr[1] = '\0';

		  sprintf(str, "%d", startingshid ); // convert shid to text
		  split1.append( str );    // rebuild the string
		  split1.append( split2 );
		  split1.append( vectstrings[nn] );
		  split1.append( grrr );  /// <<<  this is not happening!

		  myvecs.appendvec21  (split1.c_str());  // append it to the big list
		  myvecs.appendvec21  ( grrr );  // so manually add it! grrr

		  // myvecs.DebugDump();

		  delete [] grrr;
 		}
 	    }

	  TR_DEBUG3( PATTERN_TOOL, BIT_12, 0, "CapPatted::decode_JSON_translation() ReplaceVectors( %d,%d, ,%d)",
		      startingvector,  startingvector + vectstrings.size(), vectstrings.size()  );

	  patData->ReplaceVectors( startingvector,        // starting vector
				   startingvector + vectstrings.size(), // ending vector
				   myvecs.getBuffer(),      // block of text for this range
				   vectstrings.size());   // now many vectors are in vectorData
	  return 0;
	}
    }
  return 1;
}

void PDDrawTopHeader(PatDispWidget w, int rectX, int rectY,
		     int rectWidth, int rectHeight,
		     int fromChar, int toChar );

void PDDrawData(PatDispWidget w, int rectX, int rectY,
		int rectWidth, int rectHeight, int fromVector,
		int toVector, int inField, int fromChar,
		int toChar);


int CapPatted::decode_JSON_pattern ( const json::Object &jpat, int nrows )
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_28, 0, "CapPatted::decode_JSON_pattern( %d )     ***", nrows ); //BIT_10

#ifdef VALDBG
  printf ( "DBG CapPatted::decode_JSON_pattern (%d) lghack = %d, nrows %d, %d doms\n", nrows, getloadhack(), nrows, ThePatApp->NumDomains() );
#endif


  json::Array vald;
  if ( get_json_array( jpat, "validate", vald ) )
    {
      TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_pattern() unpacking `validate`"  );
      json::Array::const_iterator ithv;
      for ( ithv = vald.Begin(); ithv != vald.End(); ithv++) // unpack it
  	{
   	  decode_JSON_validation (*ithv);
 	}
      return 1; // try this ... yes, jumping out here avoids the Defaults dialog lockup
    }

  // "translation", only handed in edded class

  json::Array hdrs;
  if ( get_json_array( jpat, "headers", hdrs ) )
    {
       TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_pattern() unpacking `headers`"  );
      json::Array::const_iterator ithi;
      for ( ithi = hdrs.Begin(); ithi !=  hdrs.End(); ithi++) // unpack it
  	{
   	  decode_JSON_header (*ithi);
 	}
     }

  if ( nrows > -1 ) // hay, genius, we arent going to be calling this, we now ONLY pass -1 to this method.
    {               // this functionality was taken over by InitializeAction()...
      create_pat ( nrows );  // initializes virtual tilv pattern buffer
    }

  json::Array vecs;
  if ( get_json_array( jpat, "vecters", vecs ) )  // HAY - who the heck capitolized "Vectors" ???
    {
     FreezeVectors(); // prepare patdata for new vector transmission

      TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_pattern() unpacking `vecters`"  );

#if 0
	  transferVec tvec;
	  if ( decode_JSON_vec ( *itvi, tvec ) == 0 ) // convert a vector recipe into a transfervec
	    {
	      if (srt == -1 ) srt = tvec.xx;
	      stp = tvec.xx;
	      create_vec ( tvec ); // apply the transfer vector into the patterndata->m_tilv buffer
	    }
#endif // do it in bulk.

      vec21Buffer myv21(300000); // best tuned size...
      json::Array::const_iterator itvi;
      for ( itvi = vecs.Begin(); itvi != vecs.End(); itvi++) // unpack it
	{
	  transferVec tvec;
	  if ( decode_JSON_vec ( *itvi, tvec ) == 0 ) // convert a vector recipe into a transfervec
	    {
	      if ( myv21.getStartingVector() == -1 )
		{
		  myv21.setStartingVector( tvec.xx );
		}
	      myv21.appendTv( tvec ); // apply the transfer vector into the patterndata->m_tilv buffer
	    }
	}

      // myv21.DebugDump();

      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->setVirtualBuffer ( myv21.getStartingVector(), // starting at vector number
				      myv21.getBuffer() );       // the buffer
	}

      ThawVectors(); // give patdata the all clear that the new data is moved
    }


  // need to update the display, and scale the scrollbars...


#if 0  // no.
  // PatDispRefreshDataDisplay((PatDispWidget)m_widget);  // and kick, 1 2, 3, (doesnt appear to :( )

  // this is better except the header height is not computed yet/correctly...
  PDDrawTopHeader( (PatDispWidget)m_widget, 0, 0, INT_MAX, INT_MAX, 0, INT_MAX);
  PDDrawData((PatDispWidget)m_widget,0,0,
  	     INT_MAX,INT_MAX,0,
  	     INT_MAX,PDFV_ALL_FIELDS,0,
  	     INT_MAX);

  // vscrollbar is not scaled correctly :(

  PatternEditor *pex = ThePatApp->GetPatternEditor();
  if ( pex ) pex->Show();

  PatternEditor *pex = ThePatApp->GetPatternEditor();
  if ( pex )
    {
      pex->Hide();
      pex->Show();
      // pex->RefreshDisplay();
    }

#endif

#if 0 // no. NO.
  PatternControl *pcx = ThePatApp->GetPatternControl();
  if ( pcx )
    pcx->activateEditor();  //  this hammer worked. but flashes a bit.

  // works the 1st time only... prolly because the subsequent times
  // the resize does not need to fire...

#endif

  // yes. (ish)
  // since the fix_sb arg now also clears the line cache, only call it
  // when the init comes thru.

  //  PatDispRefreshDataDisplay((PatDispWidget)m_widget, getloadhack() );  // and kick, 1 2, 3 AGAIN!
  XtManageChild (m_widget);

  if (XtIsManaged(m_widget))
    {
      PatDispRefreshDataDisplay((PatDispWidget)m_widget, getloadhack() );  // 152038 and kick  AGAIN!
    }


#if 0
  //debug
  ThePatApp->GetHeaderDomainArray()->DebugDump(1);


  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data; // get PatternData ptr
    }
  printf ( "DBG CapPatted::decode_JSON_pattern (%d) lghack = %d, nrows %d, domains = %d   --------------- `%s` end\n",
	   nrows, getloadhack(), nrows, ThePatApp->NumDomains(),  patData?patData->get_tag(): "NULL" );
#endif



  didloadhack(); // and do this only once
  return 0;
}


/// creates a json object for the header
void CapPatted::FormatHeader ( int handle, json::Object &myjsonheader )
{
  HeaderData *hdrx = NULL;
  hdrx = GetHeader ( handle );

  TR_DEBUG2 ( PATTERN_TOOL, BIT_10, 0, "CapPatted::FormatHeader(%d) hdrx=%X", handle, hdrx );
  // clear the myjsonheader ?

  if ( hdrx )
    {
      int nbus=0, ncol=0;
      myjsonheader["b"] = json::Number(nbus); // "b" = int, num busses
      myjsonheader["c"] = json::Number(ncol); // "c" = int, num columns
      /// @todo  myjsonheader["f"] = json::String(hdrx-> ); //  "f" = string, format err string
      /// @todo  myjsonheader["h"] = json::String(hdrx-> ); //  "h" = string, hidden chars

      myjsonheader["d"] = json::String(hdrx->GetName() ); // "d" = string, display string for header name
      myjsonheader["s"] = json::Number(hdrx->GetID() ); // "a" = int, header id/handle
      myjsonheader["n"] = json::Number(hdrx->NSignalsInHeader() ); // "n" = int, num signals
      myjsonheader["s"] = json::Number(hdrx->IsScanHeader() ); // "s" = int, is scan header
      myjsonheader["v"] = json::Number(hdrx->NVisibleColumns() ); // "v" = int, visible cols

      int nn=0;
      json::Array cellarray; // "cells" = [ (array of cell) ], signals list
      for ( nn=0; nn<hdrx->NSignalsInHeader(); nn++ )
	{
	  json::Object mycell;
	  mycell["a"] = json::Number(0); // "a" = int, sh pin (pgid?)
	  mycell["c"] = json::Number(0); // "c" = int, sh bus index/handle
	  mycell["d"] = json::String("string"); // "d" = string, sh signal name
	  mycell["e"] = json::Number(0); // "e" = int, sh hidden
	  mycell["s"] = json::Number(0); // "s" = int, sh hasSep
	  mycell["x"] = json::Number(0); // "x" = int, sh nchars
	  mycell["z"] = json::Number(0); // "z" = int, sh scan chain len
	  cellarray.Insert( mycell );
	}
      myjsonheader["cells"] = cellarray;

      json::Array busarray; // "busses" = [ (array of bus) ], bus list
      for ( nn=0; nn<0; nn++ )  /// @todo == whats the max value
	{
	  json::Object mybus;
	  mybus["a"] = json::Number(0); // "a" = int, signal number?
	  mybus["w"] = json::Number(0); // "w" = int, workspace start column?
	  mybus["d"] = json::Number(0); // "d" = int, data start column ?
	  mybus["f"] = json::Number(0); // "f" = int, from radix
	  mybus["t"] = json::Number(0); // "t" = int, to radix
	  mybus["b"] = json::Number(0); // "n" = int number of pins in the bus
	  int pp = 0;  /// @warn  will this construct work
	  for ( pp=0; pp<0; pp++ ) /// @todo  == whats the max pins value
	    {     // "pins" = [ (array of int) ], array of pin pgids in the bus
	       mybus["pins"][pp] = json::Number(0);
	    }
	  busarray.Insert( mybus );
	}
      myjsonheader["busses"] = busarray;

       json::Array dsparray;  // "dsp" = [ (array of string) ], dspref names
       for ( nn=0; nn<hdrx->NDspRefNames(); nn++)
	 {
	   json::String mystr = json::String(hdrx->GetDspRefName(nn));
	   dsparray.Insert( mystr);
	 }
       myjsonheader["dsp"] = dsparray;

       json::Array syncarray;  //  "sync" = [ (array of string) ], syncref names
       for ( nn=0; nn<hdrx->NSyncRefNames(); nn++)
	 {
	   json::String mystr = json::String(hdrx->GetSyncRefName(nn));
	   syncarray.Insert( mystr);
	 }
       myjsonheader["sync"] = syncarray;

       json::Array vvarray;   //  "v2d" = [ (array of int) ], visible to data list
       for ( nn=0; nn<hdrx->NSignalsInHeader(); nn++) /// @todo == whats the max value
	 {
	   json::Number mynum = json::Number(hdrx->VisColToDataCol(nn));
	   vvarray.Insert(mynum);
	 }
       myjsonheader["v2d"] = vvarray;

       json::Array pparray;   // "p2p" = [ (array of int) ], position to pin list
       for ( nn=0; nn<hdrx->NSignalsInHeader(); nn++) /// @todo == whats the max value
	 {
	   json::Number mynum = json::Number(hdrx->DataColToVisCol(nn));
	   vvarray.Insert(mynum);
	 }
       myjsonheader["dsp"] = pparray;
    }
}


/** tilv auto-fill -- find 1st range of empty vectors in the declared range.
    Returns true if there an empty range(s), and false  if the entire range is
    filled. When true, the srt, stp arguments will contain the actual values
    for the empty range, if start==stop, this is an indication that nothing
    needs to occur.
 **/
bool CapPatted::FillRange ( int start, int stop, int *srt, int *stp )
{
  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data;   // get PatternData ptr
    }

  TR_DEBUG3 ( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillRange (%d,%d) for `%s` ",
	      start, stop, patData?patData->get_tag(): "NULL" );

  if ( start == stop )  // nothing to change, return false
    return false;

  if (patData)
    {
      return patData->FillRange ( start, stop, srt, stp );
    }

  return false; // we are missing some pointers, return false
}

/** fill strategy
    @param locusvector is the cursorvector or the topline vector if the cursor is not relevant.
    @param  screenlenish is the average or actual number of vectors displayed, if they are
      playing around in the middle of the screen, you shouldnt need to take any action.
    @param blocksize is how big of a block of vectors to center around the locusvector,
      we can (theoritically) use this to find the max cap message size... just so
      we know what it is, so we can avoid it.
    @param srt  returned starting vector to check based on the output of the algorithm
    @param stp returned calculated end range we should be filling
    It should also know how many vectors there are in a pattern to cap the start,stop values.
**/
void CapPatted::FillAlgorithm ( int locusvector, int screenlenish, int blocksize, int *srt, int *stp )
{
  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data; // get PatternData ptr
    }
  int tmpstart = 0, tmpend = 0;

  int halfblock = blocksize/2;

  tmpstart = locusvector - halfblock;
  if (tmpstart < 0) tmpstart = 0; // cap it, in case we are bad at math.

  tmpend = locusvector + halfblock;

  // check to see if we are greater than the number of vectors too

  TR_DEBUG6( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillAlgorithm(%d,%d,%d, %d,%d ) for `%s`",
	     locusvector, screenlenish, blocksize, tmpstart, tmpend,
	     patData?patData->get_tag(): "NULL"  );

  *srt = tmpstart;
  *stp = tmpend;
}

#define VBLOCKSIZE (VECRANGE*2)   //250

bool CapPatted::FillService(int iNowVector) ///< does this servant need more data
{
  // tasatrya, SPR155654, 02 June 2015
  if (iNowVector != -1)
  {
    m_nowvector = iNowVector;
  }

  PatternData *patData = NULL;
  int endv = 0, endc = -1;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data;   // get PatternData ptr
      endv = pwidget->patDisp.data->NVectors();
      if ( pwidget->patDisp.lineCountCacheValid )
	endc = pwidget->patDisp.cachedLineCount;
   }
  // get the topvector or the cursorvector, decide which is more relevant
  int now_vector = m_nowvector;
  int gosrt = -1;
  int gostp = -1;
  int havesrt = -1;
  int havestp = -1;

  TR_DEBUG8( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillService()1 `%s` now=%d, s1=%d,e1=%d, s2=%d,e2=%d vec[%d/%d]      FillService()1",
	     patData?patData->get_tag(): "NULL", now_vector,  gosrt, gostp, havesrt, havestp, endv, endc );

  FillAlgorithm ( now_vector, 0, VBLOCKSIZE, &gosrt, &gostp );

  TR_DEBUG6( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillService()2 `%s` now=%d, s1=%d,e1=%d, s2=%d,e2=%d       FillService()2",
	      patData?patData->get_tag(): "NULL",now_vector, gosrt, gostp, havesrt, havestp );

  // gostp = endv; // force a load of everything...

  if ( FillRange ( gosrt, gostp, &havesrt, &havestp) )
    {
      TR_DEBUG8( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillService()3t `%s` now=%d, s1=%d,e1=%d, s2=%d,e2=%d  vec[%d/%d]      FillService()3",
		 patData?patData->get_tag(): "NULL",now_vector, gosrt, gostp, havesrt, havestp, endv, endc );


      if ( m_lastreqsrt != havesrt || m_lastreqend != havestp ) ///< last requested vector range
	{
	  RequestVectors ( havesrt, havestp, 0 ); // request vectors!
	  m_lastreqsrt = havesrt;
	  m_lastreqend = havestp;
	  return true;
	}
      else
	{
 TR_DEBUG6( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillService()3x `%s` now=%d, last=%d,%d, req=%d,=%d ignore      FillService()3",
	    patData?patData->get_tag(): "NULL", now_vector, m_lastreqsrt, m_lastreqend, havesrt, havestp );
 	}
    }

  TR_DEBUG7( PATTERN_TOOL, BIT_28, 0, "CapPatted::FillService()4f `%s` now=%d, s1=%d,e1=%d, s2=%d,e2=%d  vec[%d]      FillService()4",
	      patData?patData->get_tag(): "NULL",now_vector, gosrt, gostp, havesrt, havestp, endv );

  return false;
}


// json validate, returned
// {
//  "n" = myvector number int
//  "f" = failed int ( contains at least one failure )
//  "l" = Label failed int
//  "w" = Waveform Ref failed int
//  "m" = Microinstruction failed int
//  "d" = string, DSP Ref string
//  "s" = string, Sync Ref string
//  "v" = string, Vector string
// }
int CapPatted::decode_JSON_validation ( const json::Object &vobj ) // validation support
{
  std::string str;
  int conv = -1;
  validateGrant vgt;
  int field = 0; // determine field incase we have to send it as an update

  vgt.id = -1;  // 153038 init the fields, its a struct without a ctor.
  vgt.isbad = 0;
  vgt.badLabel = 0;
  vgt.badWFRef = 0;
  vgt.badMicro = 0;
  vgt.badVector = 0;
  vgt.vectormap.clear();
  vgt.eventmap.clear();
  vgt.dspmap.clear();
  vgt.labelInPattern = -1; // 152895 cooperative label validation support
  vgt.labelString.clear(); // 152895 label support

  if ( get_json_int(  vobj, "n", &conv )) //  "n" = myvector number, int
    vgt.vector = conv;
  else vgt.vector = -1;
  if ( get_json_int(  vobj, "f", &conv )) //  "f" = vector failed, int
    vgt.isbad = conv;
  else vgt.isbad = 0;
  if ( get_json_int(  vobj, "l", &conv )) //  "l" = Label failed, int
    {
      vgt.badLabel = conv;
      field |= ( 1 << PDFV_LABEL);
    }
  else vgt.badLabel = 0;
  if ( get_json_int(  vobj, "w", &conv )) //  "w" = Waveform Ref failed, int
    {
      vgt.badWFRef  = conv;
      field |= ( 1 << PDFV_WFREF );
    }
  else vgt.badWFRef = 0;
  if ( get_json_int(  vobj, "m", &conv ))  //  "m" = Microinstruction failed, int
    {
      vgt.badMicro = conv;
      field |= ( 1 << PDFV_MICRO );
    }
  else vgt.badMicro = 0;
  if ( get_json_str(  vobj, "d", str )) //  "d" = string, DSP Ref string
    {
      vgt.dspmap = str;
      field |= ( 1 << PDFV_DSP );
    }
  if ( get_json_str(  vobj, "s", str )) //  "s" = string, Sync Ref string
    {
      vgt.eventmap = str;
      field |= ( 1 << PDFV_SYNC );
    }
  if ( get_json_str(  vobj, "v", str ))  //  "v" = string, Vector string
    {
      vgt.vectormap = str;
      field |= ( 1 << PDFV_VECTOR );
    }

  TR_DEBUG8( PATTERN_TOOL, BIT_11, 0, "CapPatted::decode_JSON_validation() [%d] %s=%d,%d,%d,`%s`,`%s`,`%s`",
	     vgt.vector,  vgt.isbad?"FAIL":"PASS",  vgt.badLabel, vgt.badWFRef,	vgt.badMicro,
	     vgt.dspmap.c_str(),  vgt.eventmap.c_str(), vgt.vectormap.c_str() );

#ifdef VALDBG
  printf (  "DBG CapPatted::decode_JSON_validation(%X) [%d] %s=%d,%d,%d,`%s`,`%s`,`%s`\n",field,
	    vgt.vector, vgt.isbad?"FAIL":"PASS",  vgt.badLabel, vgt.badWFRef,	vgt.badMicro,
	    vgt.dspmap.c_str(),  vgt.eventmap.c_str(), vgt.vectormap.c_str() );
#endif


  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data;   // get PatternData ptr
    }

  if ( vgt.isbad ) // if there is badness, cache it, otherwise ignore it
    {
#ifdef VALDBG
      printf ("DBG CapPatted::decode_JSON_validation FAIL on vector %d, tell the patdata, redraw?\n",  vgt.vector );
#endif
      if (patData)
	patData->AddValidated (vgt); // send the information in so it can display the badness

    }
  else // this field is A-O-K dispatch it to the servants.
    {
#ifdef VALDBG
      printf ("DBG ---HEY CapPatted::decode_JSON_validation success, send UPDATE to servant\n" );
#endif

      // we need to get the field from the edit buffer(in patdata) and send that down as an UPDATE
      //  put it into whatever UpdateWorkspaceAction is expecting...
      // put vec(s) into m_setv structure
      char *fstr1 = NULL, *fstr2 = NULL;

      if ( field & ( 1 << PDFV_VECTOR ) )
	fstr1 = patData->GetFieldString( vgt.vector, PDFV_VECTOR );
      if ( field & ( 1 << PDFV_LABEL ) )
	fstr2 = patData->GetFieldString( vgt.vector, PDFV_LABEL );


      TR_DEBUG4( PATTERN_TOOL, BIT_10, 0, "CapPatted::decode_JSON_validation() success = vec[%d] fields[%d] = vec `%s` or name `%s`",
		 vgt.vector, field, fstr1?fstr1:"NULL", fstr2?fstr2:"NULL" );


      SETransferVector ( vgt.vector, patData->GetDefaultSignalHeaderID(), fstr2, fstr1, field );  // se vector storage

      delete [] fstr2;
      delete [] fstr1;

      //  put it into whatever UpdateWorkspaceAction is expecting...
      // put vec(s) into m_setv structure
      // then pull the chain.
      UpdateWorkspaceAction( 0, 0, 0 ); //args dont matter in this class

      if (field & (1 << PDFV_LABEL))
	{
	  //	  printf ( "In  CapPatted::decode_JSON_validation got a label change, domain[%d] reload the pattern\n", GetDomain() );
	  ThePatApp->ReloadPattern( false );
	}
    }

  PatDispRefreshDataDisplay( (PatDispWidget)m_widget, 0 );

  return 0;
}


// json validate requested
// {
//  "n" = myvector number int
//  "h" = headerid int
//  "f" = field int
//  "s" = check string
// }
int CapPatted::RequestValidation() ///<  API for request of vector validation, 152249 add return value
{
  // form an update header...
  TR_DEBUG0( PATTERN_TOOL, BIT_10, 0, "CapPatted::RequestValidation()" );

  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data; // get PatternData ptr
    }

  if ( patData == NULL ) return 0; // nothing to do

  // do the local checking here
  // update the results if necessary
  // and remove local, non-shared records from list
  // and recheck the length
  int got = patData->ProcessToValidate();

#ifdef VALDBG
  printf ( "DBG  CapPatted::RequestValidation() has %d items to validate... \n", got );
#endif

  if ( got < 1 )
    {
      // redraw because it was a local fail, and it wont get a redraw otherwise.
      PDDrawData((PatDispWidget)m_widget,
		 0,       //int rectX,        // Geometric x limit
		 0,       //int rectY,        // Geometric y limit
		 INT_MAX, //int rectWidth,    // Geometric w limit
		 INT_MAX, //int rectHeight,   // Geometric h limit
		 0,       //int fromVector,   // vector number min limit
		 INT_MAX, //int toVector,     // vector number max limit
		 PDFV_ALL_FIELDS, //int inField,      // Character within field
		 0,       //int fromChar,     // char number min limit
		 INT_MAX  //int toChar        // char number max limit
		 );

      return 0; // nothing to do
    }

  std::string cmd;
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Update\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", GetDomain() ); // ThePatApp->GetTargetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );

  cmd.append ( "\"pattern\" : { \n" ); // for a pattern block
  cmd.append ( "\"validate\" : [ \n" ); // with a validate out array

  // and send it out.
  int nn=0,ix=0, vx=0, fx=0;
  char *fstr = NULL;
  for ( nn=0; nn < patData->NumToValidate(); nn++ )
    {
      patData->GetToValidate ( nn, &ix, &vx, &fx );
      //     ix =  -1;  // ********************** for testing ... patData->GetSignalHeaderID(vx); ******
      ix = patData->GetSignalHeaderID(vx);
      fstr = patData->GetFieldString(vx, fx);
#ifdef VALDBG
      printf ( "DBG CapPatted::RequestValidation() ToValidate[%d] = vec[%d] field[%d] = `%s`\n",
	       nn, vx, fx, fstr?fstr:"NULL" );
#endif
      cmd.append ( " { \"n\" : " );
      sprintf ( buff, "%d, ", vx ); // myvec
      cmd.append ( buff );
      cmd.append ( "\"h\" : " );
      sprintf ( buff, "%d, ", ix ); // headerid
      cmd.append ( buff );
      cmd.append ( "\"f\" : " );
      sprintf ( buff, "%d, ", fx ); // field num
      cmd.append ( buff );
      cmd.append ( "\"s\" : \"");
      cmd.append ( fstr );
      cmd.append ( "\" }, \n" );

      delete [] fstr;
    }

  cmd.append ( "  ]\n" ); // end array
  cmd.append ( " }\n" );  //end pattern
  cmd.append ( "}" ); // end message

  patData->ClearToValidate();  // dump the buffer of tovalidate entries

  // printf ( "CapPatted::RequestValidation() domain[%d] cmd = `%s`\n", GetDomain(), cmd.c_str() );

  try
    {
      m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestValidation() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestValidation(%s) `%s`",
		  m_resource_name.c_str(), cmd.c_str() );
      nominal_state();
    }
  return got;  // 152249 how many validates must the servant validate
}


void CapPatted::format_JSON_vecter ( json::Array &veca, const vecTransport &vecx )
{
  json::Object container;
  std::string mychars;
  int field = 0, nn=0, len = 0;

  char *mbstr = NULL;
  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data;   // get PatternData ptr
      mbstr = patData->GetVectorRange( vecx.vec, vecx.vec+1 ); //will this work? yes we wont have to fish modbuf directly
      if (mbstr) len = strlen (mbstr);
      else return;

#if 0
      char *wtf = strdup ( mbstr );
      int ii=0,len = strlen( wtf );
      for ( ii=0; ii<len; ii++ )
	{
	  if (wtf[ii] == 0x02) wtf[ii] = '^';
	  if (wtf[ii] == 0x01) wtf[ii] = '\n';
	}
      printf ( "format_JSON_vecter[%d] `%s`", vecx.vec, wtf );
      free (wtf);
      wtf = NULL;
#endif

   }

  container["x"] = json::Number (vecx.vec);   //  "x" = int, Index number
  container["q"] = json::Number (vecx.chg);   // and decode "q" data from vecx.chg

  for ( nn=0; nn<len; nn++)
    {
      if ( mbstr[nn] == '\2' || mbstr[nn] == '\1' ) // found EOF, EOV markers
	{
	  switch (field)
	    {
 	    case PDFV_LABEL:          // 1 Label data field
	      if (!mychars.empty())
		container["l"] = json::String ( mychars.c_str() );   //  "l" = string, Label(s) string
	      break;
	    case PDFV_HEADER:         // 2 ascii representation of signal header id number
	      if  (!mychars.empty())
		{
		  int hdr = atoi ( mychars.c_str() );
		  container["n"] = json::Number (hdr);              //  "n" = int, SignalHeader handle
		}
	      break;
	    case PDFV_WFREF:          // 3 WFRef data field
	      if (!mychars.empty())
		container["w"] = json::String ( mychars.c_str() );   //  "w" = string, Waveform Ref string
	      break;
	    case PDFV_MICRO:          // 4 Microinstructions data field
	      if (!mychars.empty())
		container["m"] = json::String ( mychars.c_str() );  //  "m" = string, Microinstruction string
	      break;
	    case PDFV_DSP:            // 5 DSPRef data field
	      if (!mychars.empty())
		container["d"] = json::String (mychars.c_str() );   //  "d" = string, DSP Ref string
	      break;
	    case PDFV_SYNC:           // 6 SyncRef data field
	      if (!mychars.empty())
		container["s"] = json::String ( mychars.c_str() );   //  "s" = string, Sync Ref string
	      break;
	    case PDFV_COMMENT:        // 7 Vector Comment data field
	      if (!mychars.empty())
		container["c"] = json::String ( mychars.c_str());    //  "c" = string, vecter comment string
	      break;
	    case PDFV_COMMENT_BEFORE: // 8 comment before vector data field
	      if (!mychars.empty())
		container["b"] = json::String (mychars.c_str() );   //  "b" = string, before vecter comment string
	      break;
	    case PDFV_COMMENT_AFTER:  // 9 comment after vector data field
	      if (!mychars.empty())
		container["a"] = json::String ( mychars.c_str());   //  "a" = string, after vecter comment string
	      break;
	    case PDFV_VECTOR:         // 10 Vector Data field
	      if (!mychars.empty())
		container["v"] = json::String ( mychars.c_str() );   //  "v" = string, Vector string
	      break;
	    case PDFV_INDEX:          // 0 Index data field
	    case PDFV_ALL_FIELDS:     // 11 All data fields
 	    case PDFV_NO_FIELD:       // 12 no data field
	    default :
	      break;
	    }
	  field++;           // inc field
	  mychars.clear();  // clear the string for the next field
	}
      else // collect chars
	{
	  mychars.push_back ( (char)mbstr[nn] );
	}
    }

  veca.Insert (container);

}


void CapPatted::format_JSON_pattern ( json::Object &sendobj,   // make a update pattern json object
				     const json::Array &hdrs,  // optional array of headers
				     const json::Array &vecs,  // optional array of vecters
				     const json::Array &vals,  // optional array of validates
				     const json::Array &maps,  // optional array of ins/del maps
				     const json::Array &tx ) // 153271 optional array of translations
{
  json::Object pats;
  if (hdrs.Size() > 0 )  // insert sections if they have content
    {
      pats ["headers"] = hdrs;
    }
  if (maps .Size() > 0 )
    {
      pats ["maps"] = maps;
    }
  if ( vals.Size() > 0 )
    {
      pats ["validate"] = vals;
    }
  if (vecs.Size() > 0 )
    {
      pats ["vecters"] = vecs;
    }
  if ( tx.Size() > 0 )  // 153271 optional array of translations
    {
      pats ["translation"] = tx;
    }
  sendobj["pattern"] = pats;  // and add pats
}


// create json object container for sending.
void CapPatted::format_update_transaction( json::Object &sendobj, int utid, int uptn, int umax )
{
  // default preamble
  sendobj["command"] = json::String ("Update");
  sendobj["resource"] = json::String ( get_name() );
  sendobj["view"] = json::Number ( get_view_handle());
  sendobj["domain"] = json::Number( GetDomain() ); // ThePatApp->GetTargetDomain());   // encode target domain on all sent messages
  // do we need these?
  sendobj["hdr"] = json::Number(-1);
  sendobj["vecstart"] = json::Number(0);
  sendobj["vecrange"] = json::Number(0);
  // we need these
  sendobj["utid"] = json::Number(utid);
  sendobj["uptn"] = json::Number(uptn);
  sendobj["umax"] = json::Number(umax);
}


//utility function to convert small editor pattern data to update
void CapPatted::SETransferVector ( int vector, int shid, const char *name, const char *str, int chng )
{
  TR_DEBUG5 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::SETransferVector ( %d,%d,%s %s, 0x%X)",
	      vector, shid, name?name:"NULL", str?str:"NULL", chng );

  transferVec avec;
  avec.xx = vector;               // vector number
  if (str) avec.vv = str?str:"";  // vector string
  avec.qq = chng;                 // what changed
  avec.nn = shid;                 // shid
  if (name) avec.ll = name?name:""; // label, ie name of vector
  m_setv.push_back( avec );
}


// api to send data back to servant, service for default and scan background
// editors.
int CapPatted::UpdateWorkspaceAction( int arg1, int arg2, int arg3 )
{
  TR_DEBUG4 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::UpdateWorkspaceAction(%d,%d,%d) sz=%d", arg1,arg2, arg3, m_setv.size() );

  if ( m_setv.size() > 0 )
    {
      json::Object updater;
      json::Array myvecs, junk1, junk2, junk3, junk4;
      format_update_transaction( updater, 0,0,0 );
      int nn=0;
      for (nn=0; nn< m_setv.size(); nn++)
	{
	  json::Object container;
	  container["x"] = json::Number ( m_setv[nn].xx );
	  container["l"] = json::String ( m_setv[nn].ll.c_str() );
	  container["v"] = json::String ( m_setv[nn].vv.c_str() );
	  container["q"] = json::Number ( m_setv[nn].qq );
	  myvecs.Insert (container);
	}

      format_JSON_pattern ( updater,  // make a update pattern json object
			    junk1,    // optional array of headers
			    myvecs,   // optional array of vecters
			    junk2,    // optional array of validates
			    junk3,    // optional array of ins/del maps
			    junk4 ); // 153271 optional array of translations
      std::string cmd;

      try
	{
	  std::stringstream stream;
	  json::Writer::Write(updater, stream);
	  cmd = stream.str();
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "UIBlock::format_update() wrote = `%s`", cmd.c_str() );
	}
      catch (exception& e)
	{
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL UIBlock::format_update() %s ", EV_NS(e.what()) );
	  cmd = "";
	}
      catch (...)
	{
	  cmd = "";
	}

#ifdef VALDBG
        printf( "DBG CapPatted::UpdateWorkspaceAction()sz=%d `%s`\n", m_setv.size(), cmd.c_str() );
#endif

      TR_DEBUG1( PATTERN_TOOL, BIT_10, 0, "CapPatted::UpdateWorkspaceAction () %s",  cmd.c_str() );

      try
	{
	  m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
	}
      catch (exception& e)
	{
	  TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::UpdateWorkspaceAction()  %s", EV_NS(e.what()));
	}
      catch (...)
	{
	  // it didnt work, this isnt going to happen...
	  TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::UpdateWorkspaceAction (%s) `%s`",
		      m_resource_name.c_str(), cmd.c_str() );
	  nominal_state();
	}

    }

  m_setv.clear(); // and clear it for the next use
  return 0;
}

void CapPatted::onAction ( uiblockAction act )  // directive to do action 148535
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "CapPatted::onAction(%d)", act );
  switch (act)
    {
    case uiblockActionInit:     // initialize servant
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionRead:     // retrieve servant object data
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionReload:   // reload exising content
    case uiblockActionLast:      // end of the line
    default:
      break;
    }
}


//  ==============================================================================
//
//  edded -- main editor specializations
//
//
//  ==============================================================================

edded::edded ( Cosmos::CapArea::Pointer capptr,
	       const LTXC::Cosmos::Token& resource_name,  ///< pointer to cap area
	       Widget edwidget,   // the pateeditor widget
	       int domainnum )    // domain number in pattern
: CapPatted ( capptr, resource_name, edwidget, domainnum ),
  m_positions(),
  m_vctrs(),       ///< array of update vectors
  m_utaid(0),      // update transaction id, n, max values
  m_utan(0),
  m_uta_max(0)
{
}


edded::~edded() ///< dtor
{
  m_positions.clear();
  m_vctrs.clear();
  m_txheader = 0;
  m_widget = NULL;
}


/// collect actions and send json string to servant
void edded::send_cap_request( uiblockAction action )
{
  std::string mystring;

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
     case uiblockActionRead:     // retrieve servant object data
      {
	// format_read( mystring );
	mystring.append ( "{ " ); // start
	mystring.append ( " \"command\" : \"Read\", ");
	mystring.append ( " \"resource\" : \"" );
	mystring.append ( get_name() );
	mystring.append ("\", ");
	char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
	mystring.append ( " \"view\" : " );
	mystring.append ( buff );
	sprintf ( buff, "%d, ",  GetDomain() );  // 152038
	mystring.append ( " \"domain\" : " );
	mystring.append ( buff );
 	mystring.append ( " \"hdr\" : -1, ");
	mystring.append ( " \"vecstart\" : 0, ");
	mystring.append ( " \"vecrange\" : "); // 70
	sprintf ( buff, "%d", VECRANGE );
	mystring.append ( buff );
	mystring.append ( "}" ); // end

      }
      break;

    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionReload:  ///< reload exising content
    default:
      {
	mystring = "{ \"command\" : \"Legacy\"  }";
      }
      break;
    }

  TR_DEBUG2( PATTERN_TOOL, BIT_10, 0, "edded::send_cap_request(%d) %s", action, mystring.c_str() );

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::send_cap_request() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::send_cap_request(%s) `%s`",
		m_resource_name.c_str(), mystring.c_str() );
      nominal_state();
    }
}

///< collect actions and send json string to servant
void edded::send_cap_request( uiblockAction action, int arg1, int arg2, int arg3 )
{
  std::string mystring;
  TR_DEBUG4( PATTERN_TOOL, BIT_10, 0, "edded::send_cap_requesta ( %d, %d,%d,%d ) ", action, arg1, arg2, arg3 );

  // encode action into json-format
  switch (action)
    {
    case uiblockActionInit:    // initialize servant
      {
	format_initialize ( mystring );
      }
      break;
    case uiblockActionRead:     // retrieve servant object data
      {
	// format_read( mystring );
	mystring.append ( "{ " ); // start
	mystring.append ( " \"command\" : \"Read\", ");
	mystring.append ( " \"resource\" : \"" );
	mystring.append ( get_name() );
	mystring.append ("\", ");
	char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
	mystring.append ( " \"view\" : " );
	mystring.append ( buff );
	sprintf ( buff, "%d, ", GetDomain() );  // 152038
	mystring.append ( " \"domain\" : " );
	mystring.append ( buff );
	mystring.append ( " \"hdr\" : -1, ");
	mystring.append ( " \"vecstart\" : 0, ");
	mystring.append ( " \"vecrange\" : "); //70
	sprintf ( buff, "%d", VECRANGE );
	mystring.append ( buff );
	mystring.append ( "}" ); // end

      }
      break;
    case uiblockActionDelete:   // destroy servant object (command)
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionReload:  ///< reload exising content
    default:
      {
	mystring = "{ \"command\" : \"Non\"  }";
      }
      break;
    }

  try
    {
      m_cap->setS( m_resource_name, mystring ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::send_cap_requesta() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::send_cap_requesta(%s) `%s`",
		  m_resource_name.c_str(), mystring.c_str() );
      nominal_state();
    }
}

// specialized message to tell the servant we need a range of vectors
// this is not getting called.
void edded::scrollto( int arg1, int arg2, int arg3 )
{
  TR_DEBUG3( PATTERN_TOOL, BIT_10, 0, "edded::scrollto ( %d,%d,%d ) ", arg1, arg2, arg3 );
  m_nowvector = arg1;
  ThePatApp->StartFillTimer();
}

// quick API for filling the virtual pattern
void edded::RequestVectors ( int start, int stop, int )
{
  std::string cmd;
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Read\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", GetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", start );
  cmd.append ( " \"vecstart\" : ");
  cmd.append ( buff );
  sprintf ( buff, "%d, ", stop-start );
  cmd.append ( " \"vecrange\" : ");
  cmd.append ( buff );
  cmd.append ( "}" ); // end

  try
    {
      m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::RequestVectors() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::RequestVectors(%s) `%s`",
		  m_resource_name.c_str(), cmd.c_str() );
      nominal_state();
    }
}

void edded::format_initialize ( std::string &cmd )
{
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Initialize\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", GetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );
  cmd.append ( " \"hdr\" : -1, ");
  cmd.append ( " \"vecstart\" : 0, ");
  cmd.append ( " \"vecrange\" : "); // 70
  sprintf ( buff, "%d",VECRANGE );
  cmd.append ( buff );
  cmd.append ( "}" ); // end
  TR_DEBUG1( PATTERN_TOOL, BIT_10, 0, "edded::format_initialize(%s) ", cmd.c_str()  );
}


void edded::format_JSON_map( json::Array &mapa, bool isins, int from, int num )
{
  // insert a map entry into a pattern object
  json::Object container;
  if (isins )
    container["i"] = json::Number(from);
  else
    container["d"] = json::Number(from);
  container["n"] = json::Number(num);

  mapa.Insert( container );
}


/// go fetch the stuff accumulated in the servant
void edded::get_cap_response()
{
  std::string mystring = "";
  try
    {
      m_cap->getS( m_resource_name, mystring ); // get the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::get_cap_response() %s", EV_NS( e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::get_cap_response(`%s`),",
		m_resource_name.c_str() );
      nominal_state();
    }

  // then discover, deploy contents

  TR_DEBUG2 ( PATTERN_TOOL, BIT_10, 0, "edded::get_cap_response %s = for %d character string\n",
	    m_resource_name.c_str(), mystring.length() );
  TR_DEBUG2 ( PATTERN_TOOL, BIT_10, 0, "edded::get_cap_response %s = %s\n",
	    m_resource_name.c_str(), mystring.c_str() );

  if ( mystring.compare("NONE") == 0 )
    {
      nominal_state();
    }
  else if ( mystring.empty() )
    {
      // no data... this is allowed, I guess
    }
  else if ( mystring.compare("EXECBUSY") == 0  )
    {
      // need to forward a message to the user that
      // the test program is executing, and they will
      // have to wait...
    }
  else if ( isJsonFormat(mystring) ) // is it formatted json
    {
      try
	{
	  json::Object m_directive;
	  std::istringstream myiss( mystring );
	  json::Reader::Read( m_directive, myiss );
	  JSONCommand ( m_directive );
	}
      catch ( json::Reader::ParseException& ee)
	{
	  // lines/offsets are zero-indexed, so bump them up by one for human presentation
	  std::cout << "Caught json::ParseException: "
		    << ee.what()
		    << ", Line/offset: "
		    << ee.m_locTokenBegin.m_nLine + 1
		    << '/'
		    << ee.m_locTokenBegin.m_nLineOffset + 1
		    << std::endl
		    << std::endl;
	}
    }
}

void edded::InitializeAction()
{
  // 32_to_64_porting
  TR_DEBUG3( PATTERN_TOOL, BIT_7, 0, "edded::InitializeAction (%s, %td) RCV INIT  %d rows",
	     m_resource_name.c_str(), m_view_handle, m_rows );
  //  printf ( "edded::InitializeAction(), %d domains, domain[%d] entry m_defhdr = %d, m_widget = %p \n", ThePatApp->NumDomains(), GetDomain(), m_defhdr, m_widget  );

  startloadhack();
  SetNowVector (0);
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData = pwidget->patDisp.data;  // get PatternData ptr
      // printf ( "edded::InitializeAction(), %d domains, domain[%d] entry m_defhdr = %d, m_widget = %p patData = %p\n", ThePatApp->NumDomains(), GetDomain(), m_defhdr, m_widget, patData  );
       if (patData)
	{
	  patData->Clear();
	  //get the number of rows and put that in tilv
	  patData->setVirtualVectors(m_rows);
	  patData->SetDefaultHeader (m_defhdr);
 	}
    }
}



/// commands from client messages
void edded::JSONCommand( const json::Object &directive )
{
  std::string incmd;  // incoming command
  std::string inres; // incoming resourcs
  std::string intype; // incoming pattern type
  int inview = -1;  // the view handle
  int inrows = -1;  // num vectors
  int incols = -1;  // num cols?
  int inhrds = -1;  // num headers
  int inscan = -1;  // is it a scan pattern
  int intargetdom = -1;   // the target domain number
  int indh = -1;    // the default header id

  int tempi = 0;
  int in_update_id = -1;  // "utid" update transaction id
  int in_update_max = -1; // "umax" update messages to process
  int in_update_n = -1;   // "uptn" processed nth update message

  get_json_str ( directive, "command", incmd );  // read (known) keyword values out of message
  get_json_str ( directive, "resource", inres);
  get_json_int ( directive, "view", &inview);
  if ( get_json_int ( directive, "rows", &inrows) )
    m_rows = inrows;
  get_json_int ( directive, "cols", &incols);
  get_json_int ( directive, "hdrs", &inhrds); // use right tag, its not "headers"
  if ( get_json_int ( directive, "domain", &intargetdom  ) )
    m_domain = intargetdom;
  if ( get_json_int ( directive, "scan", &inscan ) )
    m_isscan = inscan;
  if ( get_json_int ( directive, "defhdr", &indh ))
    m_defhdr = indh;
  if ( get_json_str ( directive, "type", intype )) // read pattern type string
    setPatTypeName (intype);

  if ( get_json_int ( directive, "utid", &tempi ))  // update transaction id
      in_update_id = tempi;
  if ( get_json_int ( directive, "umax", &tempi ))  // number of sections in transaction
     in_update_max = tempi;
  if ( get_json_int ( directive, "uptn", &tempi )) // which transaction number was completed
     in_update_n = tempi;

  TR_DEBUG9 ( PATTERN_TOOL, BIT_12, 0,
	      "edded::JSONCommand( cmd[%s] res[%s] view[%d] ) R=%d,C=%d,H=%d, S=%d,D=%d,dh=%d",
	      incmd.c_str(), inres.c_str(), inview,
	      inrows, incols, inhrds,
	      inscan, intargetdom, indh );

  uiblockAction myaction = getAction (incmd);  // what we want to do

 //  printf ( "edded::JSONCommand() uiblockActionInit( action=%d) domain[%d] entry m_defhdr=%d edded=%p m_widget=%p view=%d (%d)\n",
// 	   myaction, m_domain, m_defhdr, this, m_widget, get_view_handle(),inview  );

  if ( myaction == uiblockActionInit )
    {
      if ( m_domain == 0 ) // "we" only do this action for domain[0]
	{
	  std::vector <int> groupidx; // capture group indexes
	  json::Array gnums;
	  if ( get_json_array( directive, "domnums", gnums ) ) // 52653 MTD work, get the domain grouping indexes
	    {
	      if ( gnums.Size() > 1 ) // have real content better than 1 domain
		{
		  json::Array::const_iterator gtr;
		  for ( gtr = gnums.Begin(); gtr != gnums.End(); gtr++) // unpack it, gtr done.
		    {
		      json::Object::Member gm;
		      gm.element = *gtr;
		      const json::Number &myg = gm.element;
		      groupidx.push_back( myg.Value() );  // cache it for AddDomainName() below
		    }
		}
	    }

	  std::vector <int> ratiox; // 52653 MTD work, get the domain grouping ratios
	  json::Array rats;
	  if ( get_json_array( directive, "domrats", rats ) )
	    {
	      if ( rats.Size() > 1 ) // have real content better than 1 domain
		{
		  json::Array::const_iterator grr;
		  for ( grr = rats.Begin(); grr != rats.End(); grr++) // unpack it, gtr done.
		    {
		      json::Object::Member gm;
		      gm.element = *grr;
		      const json::Number &myg = gm.element;
		      ratiox.push_back( myg.Value() );  // cache it for AddDomainName() below
		    }
		}
	    }

	  json::Array domn;
	  if ( get_json_array( directive, "domnames", domn ) ) //152038 Single MTD work, get the domain names, numbers and grouping indexes
	    {
 // printf ( "edded::JSONCommand() uiblockActionInit1 domain[%d %d] found tag `domnames`, has %d domnames\n", GetDomain(), m_domain, domn.Size() );
	      ThePatApp->ClearDomainNames();  //152038 always erase the current domain names, since we don't know whats comping in.
	      if ( domn.Size() > 1 )
		{
		  int ii=0; // domain numbers start at 0
		  //	  if ( ThePatApp->NumDomains() != domn.Size() ) // we changed number, lets react. we cleared it, it will always be true
		    {
		      json::Array::const_iterator itr;
		      for ( itr = domn.Begin(); itr != domn.End(); itr++) // unpack it
			{
			  json::Object::Member dom;
			  dom.element = *itr;
			  const json::String &mystr = dom.element;
			  ThePatApp->AddDomainName( ii, mystr.Value(), groupidx[ii], ratiox [ii] );
			  ii++;
			}
		    }

 		    //    at least 3 flashes during loading since edded::InitializeAction() may have been worse.
		  // 152038 check for the number of domains here, in their current form ( i.e. unknown ) and show the tabbies
		  PatternControl *pcx = ThePatApp->GetPatternControl();
 // printf ( "edded::JSONCommand() uiblockActionInit1, pcx=%X, now there are %d domains, we are domain[%d] \n", pcx, ThePatApp->NumDomains(), GetDomain() );
		  if (pcx)
		    {
		      pcx->reconfigure_domains( ThePatApp->NumDomains() );
		      if ( ThePatApp->NumDomains() > 0 && gcm )
			{
			  // base color on domain group name, somehow.
			  Pixel pix = 0;
			  int nn = 0;
			  std::string dname;
			  for ( nn=0; nn< ThePatApp->NumDomains(); nn++)
			    {
			      if (ThePatApp->GetDomainGroup(nn) % 2 == 1 ) // do even - odd coloring
				pix = gcm->get_color( GCM_CELL_SELECT );
			      else
				pix = gcm->get_color( GCM_CELL_TITLE );
 			      ThePatApp->GetDomainName(nn, dname ); //152038 return a domain name
			      pcx->set_domain_name (nn, dname.c_str(), pix );
			    }
			  // pcx->select_domain_tab ( ThePatApp->GetTargetDomain(), false );
			  // pcx->select_domain_tab ( 0, false );
			}
		    }

		  // get the created eddeds and have them do and init & read
		  int nn = 0;
		  for ( nn=1; nn<ii; nn++)
		    {
		      PatternEditor *pe = ThePatApp->GetDomainPatternEditor( nn ); // 152653 change API for MTD project
		      if  (pe)
			{
			  edded *ed = pe->GetDataPort(0);
			  if (ed)
			    {
			      // printf ( "edded::JSONCommand() uiblockActionInit1,  pe %p domain[%d] send edded %p cmds\n", pe,  nn, ed );
			      ed->send_cap_request( uiblockActionInit ); // collect actions and send json string to servant
			      ed->send_cap_request( uiblockActionRead );
			    }
			}
		    }
		}
	    }
	  else
	    {
	      ThePatApp->ClearDomainNames();  //152038 always erase the current domain names
	      PatternControl *pcx = ThePatApp->GetPatternControl();
	      if (pcx) pcx->reconfigure_domains( ThePatApp->NumDomains() );  // fix the tab area
	      if ( ThePatApp->GetTargetDomain() > 0 )
		ThePatApp->SetTargetDomain(0);  // 152038 keep the peace, depending on sequencing.
	    }
	}
      InitializeAction();
    }

  if ( myaction == uiblockActionRead        // read something
       || myaction == uiblockActionInit     // init can send back stuff too
       || myaction == uiblockActionUpdate ) // and theoretically, you could send in some headers and validates along with vectors and maps.
    {

      if ( myaction != uiblockActionInit )   ///HACK to make it just read vectors ....
 	 inrows = -1;

 // printf ( "edded::JSONCommand() RIU block action[%d] domain[%d] inrows = %d may call decode_JSON_pattern()\n", myaction, GetDomain(), inrows );

      json::Object mypat;
      if ( get_json_obj ( directive, "pattern", mypat) )
	decode_JSON_pattern ( mypat, inrows );


      // and do some drawing
      // RedrawAll();
    }

  if ( myaction == uiblockActionUpdate ) //and perhaps run an action sequencer step
    {
      TR_DEBUG3 ( PATTERN_TOOL, BIT_12, 0, "edded::JSONCommand() uiblockActionUpdate  in_update_id = %d, in_update_n = %d, in_update_max = %d \n",
		  in_update_id, in_update_n, in_update_max );
       if ( in_update_id  > 0 ) // we are transaacting an update workspace
	{
	  if ( in_update_n < in_update_max ) // if the `uptn` number is less than `umax`, prepare the next section of the transaction
	    {
	      in_update_n++;  // go to the next block
	      TR_DEBUG3( PATTERN_TOOL, BIT_7, 0, "edded::JSONCommand() do UpdateWorkspaceAction (%d, %d, %d) fetch more vectors",
			 in_update_id, in_update_n, in_update_max );
	      UpdateWorkspaceAction( in_update_id, in_update_n, in_update_max );
	    }
	  else // its the last ack message, either we reload the pattern here, or wait for a new message to reload...
	    {
	      m_utaid = 0;
	      m_utan  = 0;     // reset control variables
	      m_uta_max  = 0;

	      // reload the pattern
	      //	      printf ( "In  edded::JSONCommand() uiblockActionUpdate,  domain[%d of %d] force reload the pattern\n", GetDomain(), ThePatApp->NumDomains() );

	      // flash reducer  152653
	      if ( ( ThePatApp->isMTDMode() && GetDomain() == ThePatApp->NumDomains()-1 ) // MTD
		   || ( GetDomain() ==0 && ThePatApp->NumDomains() == 0 ))  //STD
		ThePatApp->ReloadPattern( true ); // force the reload the currently viewed pattern from the pattern object.
	    }
	}
    }
  if (  myaction == uiblockActionUpdate ) // 148535 update response actions
    {
      std::string onchg;  // incoming command
      get_json_str ( directive, "onchange", onchg  );  // read onchange string
      if (!onchg.empty() )
	ThePatApp->UiblockAction( onchg );
    }

  if (  myaction == uiblockActionInit )
    {
      if ( ThePatApp->NumDomains() > 0   // there be domains
	   && GetDomain() == ThePatApp->NumDomains() - 1 )  // and this one is the last one
	{
	  PatternControl *pcx = ThePatApp->GetPatternControl();
	  if (pcx)
	    {
	      // see if this is the selected one?

	      pcx->select_domain_tab ( ThePatApp->GetTargetDomain(), false );  //setup the display
	    }
	}
    }
}

 // validation support, only handles fails.
int edded::decode_JSON_validation ( const json::Object &vobj )
{
  std::string str;
  int conv = -1;
  validateGrant vgt;

  vgt.id = -1;  // 153038 init the fields, its a struct without a ctor.
  vgt.isbad = 0;
  vgt.badLabel = 0;
  vgt.badWFRef = 0;
  vgt.badMicro = 0;
  vgt.badVector = 0;
  vgt.vectormap.clear();
  vgt.eventmap.clear();
  vgt.dspmap.clear();
  vgt.labelInPattern = -1; // 152895 cooperative label validation support
  vgt.labelString.clear(); // 152895 label support


  if ( get_json_int(  vobj, "n", &conv )) //  "n" = myvector number int
    vgt.vector = conv;
  else vgt.vector = -1;
  if ( get_json_int(  vobj, "f", &conv )) //  "f" = vector failed int
    vgt.isbad = conv;
  else vgt.isbad = 0;
  if ( get_json_int(  vobj, "l", &conv )) //  "l" = Label failed int
    vgt.badLabel = conv;
  else vgt.badLabel = 0;
  if ( get_json_int(  vobj, "a", &conv )) //  "a" = label exists at vector
    vgt.labelInPattern = conv;  // 152895 cooperative label validation support
  else vgt.labelInPattern = -3;
  if ( get_json_int(  vobj, "w", &conv )) //  "w" = Waveform Ref failed int
    vgt.badWFRef  = conv;
  else vgt.badWFRef = 0;
  if ( get_json_int(  vobj, "m", &conv ))  //  "m" = Microinstruction failed int
    vgt.badMicro = conv;
  else vgt.badMicro = 0;
  if ( get_json_str(  vobj, "d", str )) //  "d" = string, DSP Ref string
    vgt.dspmap = str;
  if ( get_json_str(  vobj, "s", str )) //  "s" = string, Sync Ref string
    vgt.eventmap = str;
  if ( get_json_str(  vobj, "v", str ))  //  "v" = string, Vector string
    vgt.vectormap = str;

 if ( get_json_str( vobj, "y", str ))  // "x" = field number that was programmed
    vgt.labelString = str;
 if ( get_json_int( vobj, "x", &conv )) // "y" == typed label string
    vgt.id = conv;

  TR_DEBUG9( PATTERN_TOOL, BIT_10, 0, "edded::decode_JSON_validation() [%d] %s=%d,%d,%d,`%s`,`%s`,`%s` %d",
	     vgt.vector,  vgt.isbad?"FAIL":"PASS",  vgt.badLabel, vgt.badWFRef,	vgt.badMicro,
	     vgt.dspmap.c_str(),  vgt.eventmap.c_str(), vgt.vectormap.c_str(), vgt.labelInPattern );
  if ( vgt.isbad ) // if there is badness, cache it, otherwise ignore it
    {
      PatternData *patData = NULL;
      if (m_widget) // send the data into the widgets m_tilv pattern cache
	{
	  PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
	  patData = pwidget->patDisp.data;   // get PatternData ptr
	  if (patData)
	    patData->AddValidated (vgt); // send the information in.
	}
    }

  return 0;
}

int edded::decode_JSON_pattern ( const json::Object &jpat, int nrows )
{
  TR_DEBUG3 ( PATTERN_TOOL, BIT_28, 0, "edded::decode_JSON_pattern( %d ) view[%td], domain[%d] ***", nrows, get_view_handle(), GetDomain() ); //BIT_10
  json::Array vald;
  if ( get_json_array( jpat, "validate", vald ) )
    {
      TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "edded::decode_JSON_pattern() unpacking `validate`"  );
      json::Array::const_iterator ithv;
      for ( ithv = vald.Begin(); ithv != vald.End(); ithv++) // unpack it
  	{
   	  decode_JSON_validation (*ithv);
 	}
    }

  json::Array vtx;
  if ( get_json_array( jpat, "translation", vtx  ) )
    {
       TR_DEBUG0 ( PATTERN_TOOL, BIT_12, 0, "CapPatted::decode_JSON_pattern() unpacking `translation`"  );
       decode_JSON_translations (vtx);  // this fills up m_tx
     }

  json::Array hdrs;
  if ( get_json_array( jpat, "headers", hdrs ) )
    {
       TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "edded::decode_JSON_pattern() unpacking `headers`"  );
      json::Array::const_iterator ithi;
      for ( ithi = hdrs.Begin(); ithi !=  hdrs.End(); ithi++) // unpack it
  	{
	  if (ithi == hdrs.Begin())  // 152977 clear the stuff on the 1st signal header only
	    {
	      int nn = -1, tf = 0;
	      if ( get_json_int(  *ithi, "a", &tf ) ) // "a" = int, header id/handle
		nn = tf;
 	      HeaderData *hdrx = GetHeader (nn);  // we are only interested if it already exists
	      if (hdrx) // clear out header for an incremental update
		hdrx->Clear(true);  // and clear dsp, sync refs.
	    }
   	  decode_JSON_header (*ithi);
 	}
    }

  if ( nrows > -1 ) // hay, genius, we arent going to be calling this, we now ONLY pass -1 to this method.
    {               // this functionality was taken over by InitializeAction()...
      create_pat ( nrows );  // initializes virtual tilv pattern buffer
    }

  json::Array vecs;
  if ( get_json_array( jpat, "vecters", vecs ) )  // HAY - who the heck capitolized "Vectors" ???
    {
     FreezeVectors(); // prepare patdata for new vector transmission

      TR_DEBUG0 ( PATTERN_TOOL, BIT_10, 0, "edded::decode_JSON_pattern() unpacking `vecters`"  );

      vec21Buffer myv21(300000); // best tuned size...
      json::Array::const_iterator itvi;
      for ( itvi = vecs.Begin(); itvi != vecs.End(); itvi++) // unpack it
	{
	  transferVec tvec;
	  if ( decode_JSON_vec ( *itvi, tvec ) == 0 ) // convert a vector recipe into a transfervec
	    {
	      if ( myv21.getStartingVector() == -1 )
		{
		  myv21.setStartingVector( tvec.xx );
		}
	      myv21.appendTv( tvec ); // apply the transfer vector into the patterndata->m_tilv buffer
	    }
	}

      // myv21.DebugDump();

      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      PatternData *patData =  pwidget->patDisp.data;  // get PatternData ptr
      if (patData)
	{
	  patData->setVirtualBuffer ( myv21.getStartingVector(), // starting at vector number
				      myv21.getBuffer() );       // the buffer
	}

      ThawVectors(); // give patdata the all clear that the new data is moved
    }

  // 149542 (part of149381) do a header check if 0, then abort the load and tell the user of the issue.
  HeaderDataArray *hda = ThePatApp->GetHeaderDataArray( GetDomain() );  // this will have to be re-encode once domains are online.
  if (hda)
    {
      if ( hda->NumHeaders() == 0 ) // hay! we cant display vectors without headers
	{
	  tr_error_handler(ADVISORY, PATTERN_TOOL, TR, "ERROR_1_STR", 0,   // warn the user
			   __FILE__, __LINE__,  "Aborted pattern load, it has no signal headers." );
	  AlertStatus( "Aborted pattern load, it has no signal headers." );  // print out to the dashboard too

	  PatternEditor * patternEditor = ThePatApp->GetDomainPatternEditor ( GetDomain() ); //  PatternEditor * patternEditor = ThePatApp->GetPatternEditor();
	  if (patternEditor) patternEditor->ClearWindow();  // clear out stuff

	  PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
	  PatternData *patData = pwidget->patDisp.data;  // get PatternData ptr
	  if (patData)
	    {
	      patData->SetPatternUnloaded(); // this makes the menu dim
	    }
	  ThePatApp->ClearWindow();  // clear out the rest
	  ThePatApp->CheckMenuDimming();  // shut off the menu entries

	  // printf ( "edded::decode_JSON_pattern ( %d rows ) domain[%d], **** FAILED ***** the header test\n", nrows, GetDomain() );
    TR_DEBUG3 ( PATTERN_TOOL, BIT_29, 0, "edded::decode_JSON_pattern ( %d rows ) view[%td], domain[%d] **** FAILED ***** the header test",
		      nrows, get_view_handle(), GetDomain() ); //BIT_10
 	  return 1;  // get out with an error
	}
    }

  // yes. (ish)
  // since the fix_sb arg now also clears the line cache, only call it
  // when the init comes thru.
  PatDispRefreshDataDisplay((PatDispWidget)m_widget, getloadhack() );  // and kick, 1 2, 3 AGAIN!
  didloadhack(); // and do this only once

  // ThePatApp->GetHeaderDomainArray()->DebugDump(1);

  // flash reducer  152653
  if ( ( ThePatApp->isMTDMode() && GetDomain() == ThePatApp->NumDomains()-1 ) // MTD
       || ( GetDomain() ==0 && ThePatApp->NumDomains() == 0 ))  //STD
    {
//       printf ( "edded::decode_JSON_pattern( %d ) view[%d], domain[%d of %d] calling PostPatternLoadActions()\n",
// 	       nrows, get_view_handle(), GetDomain(), ThePatApp->NumDomains() ); //BIT_10

      if (ThePatApp->isMTDMode() && GetDomain() == ThePatApp->NumDomains()-1 ) // barnicle, should go thru the evm_tab front door.
	if (ThePatApp->GetDomainPatternEditor( ThePatApp->GetTargetDomain()) )
	  ThePatApp->GetDomainPatternEditor( ThePatApp->GetTargetDomain())->Show();

      PostPatternLoadActions();
    }

  return 0;
}

// worker function to transfer the changed map and vectors to the object servant for processing
int edded::UpdateWorkspaceAction( int arg1, int arg2, int arg3 )
{
  json::Object mysender;  // make json containers
  json::Array mymaps;
  json::Array myvecs;
  json::Array junkv, junkh;

  TR_DEBUG3( PATTERN_TOOL, BIT_7, 0, "edded::UpdateWorkspaceAction(%d,%d,%d) entry", arg1, arg2, arg3 );
  json::Array mytx;


  int nn=0, pp=0;

  if ( arg1 == 0 && arg2 == 0 && arg3 == 0 )  // initialize transaction number and range
    {
      m_utaid++;  // update transaction id, n, max values
      m_utan=0;

      int packets = 0;
      if ( m_vctrs.size() > VBLOCKSIZE )  // do math, if we have to
	  packets =  m_vctrs.size() / VBLOCKSIZE;

      m_uta_max = packets;  // prime the ending block number variable

      TR_DEBUG7( PATTERN_TOOL, BIT_7, 0, "edded::UpdateWorkspaceAction() INIT[ %ld / %ld = %ld as %ld]  %d,%d,%d",
		 m_vctrs.size() , VBLOCKSIZE, ( m_vctrs.size() /VBLOCKSIZE), packets, arg1, arg2, arg3 );

      // convert mapTransports into map clause ( array )
      for ( nn=0; nn<m_positions.size(); nn++ ) // send out the map in the 1st packet.
	{
	  format_JSON_map ( mymaps, m_positions[nn].isIns, m_positions[nn].vec, m_positions[nn].num ); // encode raw data into json
	}
    }

  if ( arg1 != 0 && m_utaid != arg1 )  // we have a problem... we have are in updateworkspace and it
    {                                  // the transaction id is different than the starting transaction id.
      m_uta_max = 0;   // STOP the current mess, this would be really bad, because
      m_utan = 0;      // the pattern servant may have changed part of the pattern,
      m_utaid = 0;     // and there wouldnt be a way to recover it, besides revert.
      AlertStatus ( "Failed Concurrent Update Workspace operations."); // issue statement of failure
      return 0;
    }
  else
    {
      m_utan = arg2; // assign the nth block variable
    }

  TR_DEBUG5( PATTERN_TOOL, BIT_7, 0, "edded::UpdateWorkspaceAction(%d,%d,%d) entry fix %d to %d \n",
	     arg1, arg2, arg3, arg2*VBLOCKSIZE, (arg2+1)*VBLOCKSIZE );

  // convert vecTransports into vector clause, if too many, send in blocks. VBLOCKSIZE=512ish
  for ( nn=arg2*VBLOCKSIZE; nn<(arg2+1)*VBLOCKSIZE; nn++ )  // package 512 vector blocks
    {
      if ( nn < m_vctrs.size() ) // dont read data past the end of the vector.
 	format_JSON_vecter ( myvecs, m_vctrs[nn] );  // encode raw data into json

    }

  // package it up in a pattern clause and send it out
  format_update_transaction( mysender, m_utaid, m_utan, m_uta_max );
  format_JSON_pattern (  mysender,     // make a update pattern json object
			 junkh,        // optional array of headers (empty)
			 myvecs,       // optional array of vecters
			 junkv,        // optional array of validates (empty)
			 mymaps,       // optional array of ins/del maps
			 mytx );       // 153271 optional array of translations
  std::string cmd; // convert json object heirarchy to string
  try
    {
      std::stringstream stream;
      json::Writer::Write( mysender, stream);
      cmd = stream.str();
      TR_DEBUG1 ( PATTERN_TOOL, BIT_6, 0, "edded::UpdateWorkspaceAction() wrote = `%s`", cmd.c_str() );
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::UpdateWorkspaceAction() %s ", EV_NS(e.what()) );
      cmd = "";
    }
  catch (...)
    {
      cmd = "";
    }

  try  // and use cap to send the string to the pattern object servant.
    {
      m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::UpdateWorkspaceAction () %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::UpdateWorkspaceAction (%s) `%s`",
		  m_resource_name.c_str(), cmd.c_str() );
      nominal_state();
    }

  return 0;
}

void edded::onAction ( uiblockAction act )  // directive to do action 148535
{
  TR_DEBUG1 ( PATTERN_TOOL, BIT_7, 0, "edded::onAction(%d)", act );
  switch (act)
    {
    case uiblockActionInit:     // initialize servant
    case uiblockActionCreate:   // create servant object (command)
    case uiblockActionRead:     // retrieve servant object data
    case uiblockActionUpdate:   // modify servant object data (command)
    case uiblockActionDelete:   // destroy servant object (command)
     case uiblockActionLast:      // end of the line
    default:
      break;
    case uiblockActionReload:   // reload exising content
//  printf ( "In  edded::onAction(uiblockActionReload), domain[%d] force reload the pattern\n", GetDomain() );
       ThePatApp->ReloadPattern( true );
      break;
    }
}


// json validate requested
// {
//  "n" = myvector number int
//  "h" = headerid int
//  "f" = field int
//  "s" = check string
// }
int edded::RequestValidation() ///<  API for request of vector validation
{
  // form an update header...
  TR_DEBUG0( PATTERN_TOOL, BIT_10, 0, "edded::RequestValidation()" );

  PatternData *patData = NULL;
  if (m_widget) // send the data into the widgets m_tilv pattern cache
    {
      PatDispWidget pwidget = (PatDispWidget)m_widget; // recast
      patData = pwidget->patDisp.data; // get PatternData ptr
    }

  if ( patData == NULL ) return 0; // nothing to do

  // do the local checking here
  // update the results if necessary
  // and remove local, non-shared records from list
  // and recheck the length
  int got = patData->ProcessToValidate();
  if ( got < 1 )
    {
      // redraw because it was a local fail, and it wont get a redraw otherwise.
      PDDrawData((PatDispWidget)m_widget,
		 0,       //int rectX,        // Geometric x limit
		 0,       //int rectY,        // Geometric y limit
		 INT_MAX, //int rectWidth,    // Geometric w limit
		 INT_MAX, //int rectHeight,   // Geometric h limit
		 0,       //int fromVector,   // vector number min limit
		 INT_MAX, //int toVector,     // vector number max limit
		 PDFV_ALL_FIELDS, //int inField,      // Character within field
		 0,       //int fromChar,     // char number min limit
		 INT_MAX  //int toChar        // char number max limit
		 );

      return 0; // nothing to do
    }

  std::string cmd;
  cmd.append ( "{ " ); // start
  cmd.append ( " \"command\" : \"Update\", ");
  cmd.append ( " \"resource\" : \"" );
  cmd.append ( get_name() );
  cmd.append ("\", ");
  char buff[80];
  sprintf ( buff, "%d, ", get_view_handle() );
  cmd.append ( " \"view\" : " );
  cmd.append ( buff );
  sprintf ( buff, "%d, ", GetDomain() );  // 152038
  cmd.append ( " \"domain\" : " );
  cmd.append ( buff );

  cmd.append ( "\"pattern\" : { \n" ); // for a pattern block
  cmd.append ( "\"validate\" : [ \n" ); // with a validate out array

  // and send it out.
  int nn=0,ix=0, vx=0, fx=0;
  char *fstr = NULL;
  for ( nn=0; nn < patData->NumToValidate(); nn++ )
    {
      patData->GetToValidate ( nn, &ix, &vx, &fx );
      ix = patData->GetSignalHeaderID(vx);
      fstr = patData->GetFieldString(vx, fx);
      cmd.append ( " { \"n\" : " );
      sprintf ( buff, "%d, ", vx ); // myvec
      cmd.append ( buff );
      cmd.append ( "\"h\" : " );
      sprintf ( buff, "%d, ", ix ); // headerid
      cmd.append ( buff );
      cmd.append ( "\"f\" : " );
      sprintf ( buff, "%d, ", fx ); // field num
      cmd.append ( buff );
      cmd.append ( "\"s\" : \"");
      cmd.append ( fstr );
      cmd.append ( "\" }, \n" );

      delete [] fstr;
    }

  cmd.append ( "  ]\n" ); // end array
  cmd.append ( " }\n" );  //end pattern
  cmd.append ( "}" ); // end message

  patData->ClearToValidate();  // dump the buffer of tovalidate entries
  try
    {
      m_cap->setS( m_resource_name, cmd ); // send the JSON formatted string
    }
  catch (exception& e)
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_0, 0, "FAIL CapPatted::RequestValidation() %s", EV_NS(e.what()));
    }
  catch (...)
    {
      // it didnt work, this isnt going to happen...
      TR_DEBUG2 ( PATTERN_TOOL, BIT_0, 0, "FAIL edded::RequestValidation(%s) `%s`",
		  m_resource_name.c_str(), cmd.c_str() );
      nominal_state();
    }
  return got;  // 152249 how many validates must the servant validate
}


// create json object container for sending.
void edded::format_update_transaction( json::Object &sendobj, int utid, int uptn, int umax )
{
  // default preamble
  sendobj["command"] = json::String ("Update");
  sendobj["resource"] = json::String ( get_name() );
  sendobj["view"] = json::Number ( get_view_handle());
  sendobj["domain"] = json::Number(GetDomain());   // encode target domain on all sent messages
  // do we need these?
  sendobj["hdr"] = json::Number(-1);
  sendobj["vecstart"] = json::Number(0);
  sendobj["vecrange"] = json::Number(0);
  // we need these
  sendobj["utid"] = json::Number(utid);
  sendobj["uptn"] = json::Number(uptn);
  sendobj["umax"] = json::Number(umax);
}


