
//================================================================
// BlockServant - this is the base class for object adapter class.
// BlockItemServant - derivation for an individual item 
// BlockListServant - derivation for a list
// BlockTableServant - derivation for a table
// UnisonBlockBase - base class for a servant container and router
//================================================================
#include <BlockServant.h>
#include <iostream>
#include <sstream>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <pthread.h>
#include <cstdio>
//================================================================
// BlockServant - this is the base class for as servant.
//================================================================

BlockServant::BlockServant( UnisonBlockBase * parent, const std::string &name ) :
  m_parent(parent),
  m_name(name),
  m_handle(0),
  m_attrs(),
  m_choices(),
  m_response(),
  m_onchange()  // 149542
{
}

BlockServant::~BlockServant()
{
  m_parent = NULL;
}

UnisonBlockBase *BlockServant::GetParent() const 
{ 
  return m_parent; 
}

int BlockServant::GetHandle() const 
{
  return m_handle; 
}

void BlockServant::Create( const std::string &name )
{
  m_name = name;
}

void BlockServant::Clear(bsclear clr)
{
  if ( clr == BSClearAll )
    {
      clear_attrs();
      clear_choices();
      m_response.clear();
    }
  else if (clr == BSClearAttr ) clear_attrs(); 
  else if (clr == BSClearChoices ) clear_choices(); 
  else if (clr == BSClearCells ) m_response.clear();
}

const std::string &BlockServant::GetName() const
{ 
  return m_name;
}


void BlockServant::SetOnChange( const std::string &str )  // string of change directives 149542
{
  m_onchange = str;
}

const std::string &BlockServant::GetOnChange() const  // return change directives string 149542
{ 
  return m_onchange;
}


int BlockServant::NumAttrs() const
{
  return m_attrs.size();
}

int BlockServant::AddAttr ( UIAttr *attr )
{
  if ( attr )
    {
      m_attrs.push_back ( attr );
      return attr->getHandle();
    }
  return -1;
}

// return attr in dictionary by index
UIAttr *BlockServant::GetAttr ( int indx )
{
  if ( ( indx > -1 ) && ( indx < m_attrs.size() ) )
    return ( m_attrs[indx] );
  return ( (UIAttr *)NULL );
}

// return attr in dictionary by index
UIAttr *BlockServant::GetAttrByHandle ( int handle )
{
  int nn = 0;
  for ( nn=0; nn< m_attrs.size(); nn++ )
    {
      if ( m_attrs[nn] && m_attrs[nn]->getHandle() == handle ) 
	return ( m_attrs[nn] );
    }
  return ( (UIAttr *)NULL );
}

// number of choices in dictionary 
int BlockServant::NumChoices() const  
{
  return m_choices.size();
}

// adds an choice to dictionary, referenced by index
int BlockServant::AddChoice ( UIChoice *bic )
{ 
  if ( bic )
    {
      int current_index = m_choices.size();
      m_choices.push_back ( bic );
      return current_index; 
    }
  return -1;
}

// returns choice by index
UIChoice *BlockServant::GetChoice ( int indx ) 
{
  if ( ( indx > -1 ) && ( indx < m_choices.size() ) )
    return m_choices [indx];
  return ( (UIChoice *)NULL );
}

// Set string to servant, in the base class does nothing
int BlockServant::SetAdapterString ( const std::string &str ) 
{
  std::cout << "BlockServant::SetAdapterString (" << str << ") in "<< m_name << "\n";
  return 0;
}
  

// Get string from servant, in the base class does nothing
int BlockServant::GetAdapterString( std::string &str ) 
{
  str = " BlockServant::GetAdapterString() str is called";
  std::cout << "BlockServant::GetAdapterString (" << str << ") in "<< GetName() << " \n";
  return 0;
}

// report contents
void BlockServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "BlockServant::DebugDump(%s) `%s` this=%p\n", str.c_str(), m_name.c_str(), this );
}

void BlockServant::clear_attrs()   // clears vector and deletes objects
{
  // dont leak memory!
  for ( std::vector <UIAttr*>::const_iterator ii = m_attrs.begin(),
	  ee = m_attrs.end(); ii != ee; ++ii)
    delete *ii;
  
  m_attrs.clear();
}

void BlockServant::clear_choices()  // clears vector and deletes objects
{
 for ( std::vector <UIChoice*>::const_iterator ii = m_choices.begin(), 
	 ee = m_choices.end(); ii != ee; ++ii)
    delete *ii;

  m_choices.clear();
}


//================================================================
// BlockItemServant - this is the base class for 
// a single item servant implementation
//================================================================

// adapter for a single item
BlockItemServant::BlockItemServant( UnisonBlockBase *parent, const std::string &name) 
  : BlockServant(parent, name),
    m_item_attr(-1), // attr for item
    m_selected(0),  // what indexes are selected
    m_enabled(1),  // enabled
    m_warn(0),    // warnings
    m_string(),  // string
    m_expr(),   // expr/commandline string
    m_tip()    // tooltip string
{  
}

BlockItemServant::~BlockItemServant()
{
}

void BlockItemServant::Create( const std::string &name )  // create and preset
{
  m_name = name;
  // do other stuff with parent
}

void BlockItemServant::SetItemAttr( int attr_handle ) 
{
  m_item_attr = attr_handle;
}

int BlockItemServant::GetItemAttr() 
{
  return m_item_attr;
}

int BlockItemServant::SetItemString( const std::string &str )  // set string
{
  m_string = str;
  return 0;
}

int BlockItemServant::SetItemExpr( const std::string &str ) // set expr string
{
  m_expr = str;
  return 0;
}

int BlockItemServant::SetItemTip( const std::string &str ) // set tooltip string
{
  m_tip = str;
  return 0;
}


int BlockItemServant::SetItemString( const char *str ) // set string
{
  if (str == NULL) m_string = "";
  else m_string = str;
  return 0;
}

int BlockItemServant::SetItemExpr( const char *str ) // set expr string
{
  if (str == NULL) m_expr = "";
  else m_expr = str;
  return 0;
}

int BlockItemServant::SetItemTip( const char *str ) // set tooltip string
{
  if (str == NULL) m_tip = "";
  else m_tip = str;
  return 0;
}


int BlockItemServant::GetItemString( std::string &str ) // get string
{
  str = m_string;
  return 0;
}

int BlockItemServant::GetItemExpr( std::string &str ) // get expr string
{
  str = m_expr;
  return 0;
}

int BlockItemServant::GetItemTip( std::string &str ) // get tooltip string
{
  m_tip = str;
  return 0;
}

void BlockItemServant::SetSelection ( int sel ) // sets selection state
{
  m_selected = sel;
}

int BlockItemServant::GetSelection () const // returns selection state
{
  return m_selected;
} 

void BlockItemServant::SetEnable ( int val ) 
{
  m_enabled = val; 
}

int BlockItemServant::GetEnable() const 
{
  return m_enabled; 
}

void BlockItemServant::SetWarn ( int val ) 
{ 
  m_warn = val; 
}

int BlockItemServant::GetWarn() const 
{ 
  return m_warn; 
}



int BlockItemServant::SetAdapterString ( const std::string &str )
{
  std::cout << " BlockItemServant::SetAdapterString (" << str << ") in " << m_name << "\n";
  // send JSON formatted string into adapter
  return 0;
}

int BlockItemServant::GetAdapterString(std::string &str) 
{
  // get JSON formatted string from adapter
  std::cout << " BlockItemServant::GetAdapterString () parent  " 
	    << m_parent 
	    << " in "
	    << m_name
	    << "\n";
  if (m_parent) 
    {
      // do stuff in parent sh object
      str = "BlockItemServant::GetAdapterString() is called "; 
      return 0;
    }
  return 1;    
}

void BlockItemServant::Clear(bsclear clr)
{
  if ( clr == BSClearAll )
    {
      clear_attrs();  // base items
      clear_choices();
      m_response.clear();
      m_item_attr = 0; // item additions
      m_selected = 0;
      m_enabled = 0;
      m_warn = 0;
      m_string.clear();
      m_expr.clear();
      m_tip.clear();
    }
  else if (clr == BSClearAttr )
    {
      m_item_attr = 0;
      clear_attrs();
    }
  else if (clr == BSClearChoices ) clear_choices();
  else if (clr == BSClearCells )
    {
      m_selected = 0;
      m_enabled = 0;
      m_string.clear();
      m_expr.clear();
      m_tip.clear();
      m_response.clear();
    }
  else if (clr == BSClearCellStrings )
    {
      m_string.clear();
      m_expr.clear();
      m_tip.clear();
    }
  else if (clr == BSClearWarnings )
    {
      m_warn = 0;
    }
}

// report contents
void BlockItemServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "BlockItemServant::DebugDump(%s) `%s` this=%p\n", str.c_str(), m_name.c_str(), this );
}



//================================================================
//  BlockListServant - this is the base class for 
// a servant list implementation
//================================================================

BlockListServant::BlockListServant(UnisonBlockBase *obj, const std::string &name) 
  : BlockServant (obj, name),
    m_list_rows(0),
    m_list_cols(0),
    m_col_widths(),
    m_row_heights(0),
    m_list_attr(-1),
    m_row_attrs(),
    m_selected(), 
    m_warn(), 
    m_strings(),  // what indexes have strings
    m_exprs(),    // what indexes have expr/commandline strings
    m_tips()      // what indexes hand tooltip strings
{
}

BlockListServant::~BlockListServant()
{
}

void BlockListServant::Create( const std::string &name )  // create and preset
{
  m_name = name;
}

int BlockListServant::GetNumberRows() const
{
  return m_list_rows;
}

int BlockListServant::GetNumberCols() const
{
  return m_list_cols;
} 

//  row and column sizing
void BlockListServant::SetColWidth ( int nn, int val )
{
  if ( nn >= 0 )
    {
      if ( nn >= m_col_widths.size() )
	m_col_widths.resize( nn, val );
      else
	m_col_widths[nn] = val;
    }
}

void BlockListServant::SetRowHeight ( int nn, int val ) 
{
  if ( nn >= 0 )
    {
      if ( nn >= m_row_heights.size() )
	m_row_heights.resize( nn, val ); 
      else
	m_row_heights[nn] = val;
    }
}

int BlockListServant::GetColWidth ( int nn )
{
  if ( ( nn > -1 ) && ( nn < m_col_widths.size() ) )
    return m_col_widths[nn];
  return ( -1 );		// UDIG, HELP : Confirm with Val for the default of -1 is correct.
}

int BlockListServant::GetRowHeight ( int nn )
{
  if ( ( nn > -1 ) && ( nn < m_row_heights.size() ))
    return m_row_heights[nn];
  return ( -1 );		// UDIG, HELP : Confirm with Val for the default of -1 is correct.
}

// row and column mapping conversions 
int BlockListServant::ListRow(int list_row)
{
  return list_row;
}

int BlockListServant::ListCol(int list_col)
{
  return list_col;
}

int BlockListServant::ObjectRow(int obj_row)
{
  return obj_row;
}

int BlockListServant::ObjectCol(int obj_col )
{
  return obj_col;
}
bool BlockListServant::List2ObjectCoords(int list_row, int list_col, int& obj_row, int& obj_col)
{
  return true;
}
  
// attribute mapping
void BlockListServant::SetListAttr( int attr_handle )
{
  m_list_attr = attr_handle;                // base attr for the entire list
}

void BlockListServant::SetListRowAttr( int list_row, int attr_handle )
{ 
  if ( list_row >= m_row_attrs.size()  )
    m_row_attrs.resize ( list_row, attr_handle );
  else
    m_row_attrs[list_row] = attr_handle;
}  

void BlockListServant::SetListCellAttr( int list_row, int list_col, int attr_handle )
{ //typical lists wont have separate attrs across the columns of a single row.
}

int BlockListServant::GetListAttr()
{
  return m_list_attr;
}

int BlockListServant::GetListRowAttr( int list_row )
{
  if ( ( list_row > -1) && ( list_row < m_row_attrs.size() ) )
    return m_row_attrs[list_row];
  return -1;
}

int BlockListServant::GetListCellAttr( int list_row, int list_col )
{
  return 0;
}

// string access
int BlockListServant::SetListCellString( int list_row, int list_col, const std::string &str ) // Set string
{
  int num = IndexRCString(list_row, list_col);
  if ( num >  -1 )
    {
      m_strings[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = list_row;
      rcv.uiY = list_col;
      rcv.string = str;
      m_strings.push_back (rcv);
    }
  return 0;
}

int BlockListServant::SetListCellExpr( int list_row, int list_col, const std::string & str) // set expr string
{
  int num = IndexRCExpr(list_row, list_col);
  if ( num >  -1 )
    {
      m_exprs[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = list_row;
      rcv.uiY = list_col;
      rcv.string = str;
      m_exprs.push_back (rcv);
    }
  return 0;
}

int BlockListServant::SetListCellTip( int list_row, int list_col, const std::string &str ) // set tooltip string
{
  int num = IndexRCTip(list_row, list_col);
  if ( num >  -1 )
    {
      m_tips[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = list_row;
      rcv.uiY = list_col;
      rcv.string = str;
      m_tips.push_back (rcv);
    }
  return 0;
}

int BlockListServant::GetListCellString( int list_row, int list_col, std::string &str ) // get string
{
  int nn = 0;
  for ( nn=0; nn< m_strings.size(); nn++)
    {
      if ( m_strings[nn].uiX == list_row && m_strings[nn].uiY == list_col )
	{
	  str = m_strings[nn].string;
	  return 0;
	}
    }
  return -1;  
}  

int BlockListServant::GetListCellExpr( int list_row, int list_col, std::string &str ) // get expr string
{
  int nn = 0;
  for ( nn=0; nn< m_exprs.size(); nn++)
    {
      if ( m_exprs[nn].uiX == list_row && m_exprs[nn].uiY == list_col  )
	{
	  str = m_exprs[nn].string;
	  return 0;
	}
    }
  return -1;  
}

int BlockListServant::GetListCellTip( int list_row, int list_col, std::string &str ) // get tooltip string
{
  int nn = 0;
  for ( nn=0; nn< m_tips.size(); nn++)
    {
      if ( m_tips[nn].uiX == list_row  && m_tips[nn].uiY ==list_col   )
	{
	  str = m_tips[nn].string;
	  return 0;
	}
    }
  return -1; 
}

int BlockListServant::IndexRCString ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_strings.size(); nn++)
    if ( m_strings[nn].uiX == rr && m_strings[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockListServant::IndexRCExpr ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_exprs.size(); nn++)
    if ( m_exprs[nn].uiX == rr && m_exprs[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockListServant::IndexRCTip ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_tips.size(); nn++)
    if ( m_tips[nn].uiX == rr && m_tips[nn].uiY == cc )
      return nn;
  return -1;
}

// selection
void BlockListServant::SetSelection ( int list_row, int val ) // sets selection to row, all else cleared 
{
  if ( list_row >= m_selected.size()  )
    m_selected.resize ( list_row, val );
  else m_selected[list_row] = val;
}

int BlockListServant::GetSelection ( std::vector <int> &seld )  // returns vector of selections
{
  seld = m_selected;
  return 0;
}

// warnings
void BlockListServant::SetWarn ( int list_row, int val ) // sets selection to row, all else cleared 
{
  if (list_row >=  m_warn.size()  )
    m_warn.resize ( list_row, val );
  else m_warn[list_row] = val;
}

int BlockListServant::GetWarn ( std::vector <int> &weld )  // returns vector of selections
{
  weld = m_warn;
  return 0;
}

  
// string access into adapter
int BlockListServant::SetAdapterString ( const std::string &str )  // send JSON formatted string into adapter
{
  std::cout << "BlockListServant::SetAdapterString (" << str << ") in " << m_name << "\n";
  return 0;
}

int BlockListServant::GetAdapterString(std::string &str) // get JSON formatted string from adapter
{
  str = "NONE";
  std::cout << " BlockListServant::GetAdapterString ("<< str << ") in "<< m_name << "\n";
  return 0;  
}

void BlockListServant::Clear(bsclear clr)
{
  if ( clr == BSClearAll )
    {
      clear_attrs();  // base items
      clear_choices();
      m_response.clear();
      m_list_rows = 0;  // list items
      m_list_cols = 0;
      m_col_widths.clear();  
      m_row_heights.clear();
      m_list_attr = 0;
      m_row_attrs.clear();
      m_selected.clear();
      m_warn.clear();
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
    }
  else if (clr == BSClearAttr )
    {
      clear_attrs(); 
      m_list_attr = 0;
      m_row_attrs.clear();
    }
  else if (clr == BSClearChoices ) clear_choices(); 
  else if (clr == BSClearCells )
    {
      m_selected.clear();
      m_warn.clear();
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
      m_response.clear();
    }
  else if (clr == BSClearCellStrings )
    {
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
    }
  else if (clr == BSClearWarnings )
    {
      m_warn.clear();
    }
  else if ( clr == BSClearGeometry )
    {
      m_list_rows = 0;
      m_list_cols = 0;
      m_col_widths.clear();  
      m_row_heights.clear();
    }
}

// report contents
void BlockListServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "BlockListServant::DebugDump(%s) `%s` this=%p\n", str.c_str(), m_name.c_str(), this );
}






//================================================================
// BlockTableServant  - this is the base class for 
// a servant table implementation
//================================================================

BlockTableServant::BlockTableServant(UnisonBlockBase *obj, const std::string &name)
  : BlockServant (obj, name),
    m_col_widths(),
    m_row_heights(),
    m_table_attr(-1),
    m_col_attrs(),
    m_row_attrs(),
    m_model_rows(0),
    m_model_cols(0),
    m_cell_attrs(),
    m_selected(),
    m_enabled(),    // what indexes are enabled
    m_warn(),       // what indexes have warnings
    m_strings(),    // what indexes have strings
    m_exprs (),     // what indexes have expr/commandline strings
    m_tips(),       // what indexes hand tooltip strings
    m_table_combo(-1), // base combo for the entire table
    m_col_combos(), // col combo handles, if required
    m_row_combos(), // row combo handles , if required 
    m_cell_combos() // define individual cell combos
{
}

BlockTableServant:: ~BlockTableServant() 
{
}

void BlockTableServant::Create( const std::string &name ) // create and preset
{
  m_name = name;
}
  
// model or object extents
int BlockTableServant::GetNumberRows() const
{
  return 0;
}

int BlockTableServant::GetNumberCols() const
{
  return 0;
}

//  row and column sizing
void BlockTableServant::SetColWidth ( int nn, int val )
{
  if ( nn >= m_col_widths.size() )
    m_col_widths.resize ( nn, val );
  else
    m_col_widths[nn] = val;
}    

void BlockTableServant::SetRowHeight ( int nn, int val )  
{
  if ( nn >= m_row_heights.size() )
    m_row_heights.resize ( nn, val );
  else
    m_row_heights[nn] = val; 
}

int BlockTableServant::GetColWidth ( int nn )
{
  if ( ( nn > -1 ) && ( nn < m_col_widths.size() ) )
    return m_col_widths[nn];
  return ( -1 );		// UDIG, HELP : Confirm with Val for the default of -1 is correct.
}

int BlockTableServant::GetRowHeight ( int nn )
{
  if ( ( nn > -1 ) && ( nn < m_row_heights.size() ) )
    return m_row_heights[nn];
  return ( -1 );		// UDIG, HELP : Confirm with Val for the default of -1 is correct.
}

// row and column mapping conversions 
int BlockTableServant::TableRow(int table_row) // table to object row index conversion
{
  return table_row;
}

int BlockTableServant::TableCol(int table_col) // table to object col index conversion 
{
  return table_col;
}

int BlockTableServant::ObjectRow(int obj_row) // object to table row index conversion
{
  return obj_row;
}

int BlockTableServant::ObjectCol(int obj_col ) // object to table col index conversion 
{
  return obj_col;
}

bool BlockTableServant::Table2ObjectCoords(int table_row, int table_col, int& obj_row, int& obj_col)
{
  return 0;
}
  
// attribute mapping
void BlockTableServant::SetTableAttr( int attr_handle )
{
  m_table_attr = attr_handle;
}

void BlockTableServant::SetTableRowAttr( int table_row, int attr_handle )
{
  if ( table_row >= m_row_attrs.size() )
    m_row_attrs.insert ( m_row_attrs.begin() + table_row, attr_handle );
  else
    m_row_attrs[table_row] = attr_handle;
}

void BlockTableServant::SetTableColAttr( int table_col, int attr_handle )
{
  if ( table_col >= m_col_attrs.size() )
    m_col_attrs.insert ( m_col_attrs.begin() + table_col, attr_handle );
  else
    m_col_attrs[table_col] = attr_handle;
}

void BlockTableServant::SetTableCellAttr( int table_row, int table_col, int attr_handle )
{
  int nn = 0; 
  for ( nn=0;nn<m_cell_attrs.size(); nn++)
    if ( m_cell_attrs[nn].uiX == table_row  && m_cell_attrs[nn].uiY == table_col )
      {
	m_cell_attrs[nn].value = attr_handle;
	return;
      }
  
  // is not a known cell, create and assign it  
  uiRcInt rcv;
  rcv.uiX = table_row;
  rcv.uiY = table_col;
  rcv.value = attr_handle;
  m_cell_attrs.push_back (rcv);
}

int BlockTableServant::GetTableAttr()
{
  return m_table_attr;
}

int BlockTableServant::GetTableRowAttr( int table_row )
{
  if ( ( table_row > -1 ) && ( table_row < m_row_attrs.size() ) )
    return m_row_attrs[table_row];
  return ( -1 );
}

int BlockTableServant::GetTableColAttr( int table_col )
{
  if ( ( table_col > -1 ) && ( table_col < m_col_attrs.size() ) )
    return m_col_attrs[table_col];
  return ( -1 );
}

int BlockTableServant::GetTableCellAttr( int table_row, int table_col )
{
  // find r,c in vector, then return handle
  int nn = 0;
  for ( nn=0; nn<m_cell_attrs.size(); nn++)
    {
      if ( m_cell_attrs[nn].uiX == table_row && m_cell_attrs[nn].uiY == table_col )
	{
	  return m_cell_attrs[nn].value;
	}
    }
   return -1;
}
 
  // string access
int BlockTableServant::SetTableCellString( int table_row, int table_col, const std::string &str ) // set string
{
  int num = IndexRCString( table_row, table_col );
  if ( num >  -1 )
    {
      m_strings[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.string = str;
      m_strings.push_back (rcv);
    }
  return 0;
}

int BlockTableServant::SetTableCellExpr( int table_row, int table_col, const std::string &str ) // set expr string
{
  int num = IndexRCExpr(table_row, table_col );
  if ( num >  -1 )
    {
      m_exprs[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.string = str;
      m_exprs.push_back (rcv);
    }
  return 0;
}

int BlockTableServant::SetTableCellTip( int table_row, int table_col, const std::string &str ) // set tooltip string
{
  int num = IndexRCTip( table_row, table_col );
  if ( num >  -1 )
    {
      m_tips[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.string = str;
      m_tips.push_back (rcv);
    }
  return 0;
}



int BlockTableServant::SetTableCellString( int table_row, int table_col, const char *str ) // set string
{
  int num = IndexRCString( table_row, table_col );
  if ( num >  -1 )
    {
      if (str == NULL) m_strings[num].string = "";
      else m_strings[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      if (str == NULL) rcv.string = "";
      else rcv.string = str;
      m_strings.push_back (rcv);
    }
  return 0;
}

int BlockTableServant::SetTableCellExpr( int table_row, int table_col, const char *str ) // set expr string
{
  int num = IndexRCExpr(table_row, table_col );
  if ( num > -1 )
    {
      if (str == NULL) m_exprs[num].string = "";
      else m_exprs[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      if (str == NULL) rcv.string = "";
      else rcv.string = str;
      m_exprs.push_back (rcv);
    }
  return 0;
}

int BlockTableServant::SetTableCellTip( int table_row, int table_col, const char *str ) // set tooltip string
{
  int num = IndexRCTip( table_row, table_col );
  if ( num >  -1 )
    {
      if (str == NULL) m_tips[num].string = "";
      else m_tips[num].string = str;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcString rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      if (str == NULL) rcv.string = "";
      else rcv.string = str;
      m_tips.push_back (rcv);
    }
  return 0;
}



int BlockTableServant::GetTableCellString( int table_row, int table_col, std::string &str ) // get string
{
  int nn = 0;
  for ( nn=0; nn< m_strings.size(); nn++)
    {
      if ( m_strings[nn].uiX == table_row && m_strings[nn].uiY == table_col )
	{
	  str = m_strings[nn].string;
	  return 0;
	}
    }
  return -1;
}

int BlockTableServant::GetTableCellExpr( int table_row, int table_col, std::string &str )  // get expr string
{
  int nn = 0;
  for ( nn=0; nn< m_exprs.size(); nn++)
    {
      if ( m_exprs[nn].uiX == table_row && m_exprs[nn].uiY == table_col )
	{
	  str = m_exprs[nn].string;
	  return 0;
	}
    }
  return -1;
}

int BlockTableServant::GetTableCellTip( int table_row, int table_col, std::string &str ) // get tooltip string
{
  int nn = 0;
  for ( nn=0; nn< m_tips.size(); nn++)
    {
      if ( m_tips[nn].uiX == table_row && m_tips[nn].uiY == table_col )
	{
	  str = m_tips[nn].string;
	  return 0;
	}
    }
  return -1;
}

// sets selection to rc, all else cleared 
void BlockTableServant::SetSelection ( int table_row, int table_col )
{
  m_selected.clear();
  
  // SPR 161384 Klocwork memory leak
  uiRcInt rcv;
  rcv.uiX = table_row;
  rcv.uiY = table_col;
  rcv.value = true;
  m_selected.push_back (rcv);
}

// adds rc to selection, if multiple select, otherwise does set.
void BlockTableServant::AddSelection ( int table_row, int table_col ) 
{
  uiRcInt *rcv = new uiRcInt;
  rcv->uiX = table_row;
  rcv->uiY = table_col;
  rcv->value = true;
  m_selected.push_back (*rcv);
}

int BlockTableServant::GetSelection ( std::vector <uiRcInt>&rcv )  // returns vector of selections
{
  rcv = m_selected;
  return 0; 
}

// enable
void BlockTableServant::SetEnable ( int table_row, int table_col, bool ena ) // sets rc enable
{
  int nn = IndexRCEnable(table_row, table_col);
  if ( nn > -1)
    {
      m_enabled[nn].value = ena;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcInt rcv; // else fall thru and create, assign
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.value = ena;
      m_enabled.push_back (rcv);
    }
}

void BlockTableServant::AddEnable ( int table_row, int table_col ) // adds rc enable 
{
  if ( IndexRCEnable(table_row, table_col) == -1 )
    {
      // SPR 161384 Klocwork memory leak
      uiRcInt rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.value = true;
      m_enabled.push_back (rcv);
    }
}

int BlockTableServant::GetEnable ( std::vector <uiRcInt> &rcv )  // returns vector of enables
{
  rcv = m_enabled;
  return 0;
}


void BlockTableServant::SetWarn ( int table_row, int table_col, int war ) // sets rc warn
{
  int nn = IndexRCWarn(table_row, table_col);
  if ( nn > -1)
    {
      m_warn[nn].value = war;
    }
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcInt rcv; // else fall thru and create, assign
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.value = war;
      m_warn.push_back (rcv);
    }
}

int BlockTableServant::GetWarn ( std::vector <uiRcInt> &rcv )  // returns vector of warns
{
  rcv = m_warn;
  return 0;
}

// string access into adapter
int BlockTableServant::SetAdapterString ( const std::string &str )  // send string to servant
{
  std::cout << "BlockTableServant::SetAdapterString (" << str << ") in "<< m_name << " \n";
  return 0;
}

int BlockTableServant::GetAdapterString(std::string &str) // get string from servant
{
  str = "BlockTableServant::GetAdapterString() is called";
  std::cout << " BlockTableServant::GetAdapterString (" << str << ") in " << m_response << "\n";
  return 0;
}

void BlockTableServant::Clear(bsclear clr)
{
  if ( clr == BSClearAll )
    {
      clear_attrs();  // base items
      clear_choices();
      m_response.clear();
      m_model_rows = 0;
      m_model_cols = 0;
      m_col_widths.clear();
      m_row_heights.clear(); 
      m_table_attr = 0;
      m_col_attrs.clear();
      m_row_attrs.clear(); 
      m_cell_attrs.clear(); 
      m_selected.clear();
      m_enabled.clear();
      m_warn.clear();
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
    }
  else if (clr == BSClearAttr )
    {
      clear_attrs();  // base items
      m_table_attr = 0;
      m_col_attrs.clear();
      m_row_attrs.clear(); 
      m_cell_attrs.clear();    
    }
  else if (clr == BSClearChoices ) clear_choices(); 
  else if (clr == BSClearCells )
    {
      m_selected.clear();
      m_enabled.clear();
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
      m_response.clear();
    }
  else if (clr == BSClearCellStrings )
    {
      m_strings.clear();
      m_exprs.clear();
      m_tips.clear();
    }
  else if (clr == BSClearWarnings )
    {
      m_warn.clear();
    }
  else if ( clr == BSClearGeometry )
    {
      m_model_rows = 0;
      m_model_cols = 0;
      m_col_widths.clear();
      m_row_heights.clear(); 
    }
}



// report contents
void BlockTableServant::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "BlockTableServant::DebugDump(%s) `%s` this=%p\n", str.c_str(), m_name.c_str(), this );
}

// std vector flatteners, returns the attr handle for 
// the target r,c, it returns -1 if the attr isnt programmed
int BlockTableServant::IndexRCAttr ( int rr, int cc )
{
  int nn=0; // linear search - cells have highest priority
  for ( nn=0;nn<m_cell_attrs.size(); nn++)
    if ( m_cell_attrs[nn].uiX == rr && m_cell_attrs[nn].uiY == cc )
      return m_cell_attrs[nn].value;
  
  // if fall thru, check to see if that row has an attr
  if ( rr < m_row_attrs.size() )
    {
      nn = m_row_attrs[rr]; //.at(rr);
      if ( nn > 0 )
	return nn;
    }
  
  // if fall thru, check to see if that col has an attr
  if ( cc < m_col_attrs.size() )
    {
      nn = m_col_attrs[cc]; //.at(cc);
      if ( nn > 0 )
	return nn;
    }
  
  // if fall thru, check to see if table has an attr
  if ( m_table_attr > 0 )
    return m_table_attr;
  
  return -1;
}

int BlockTableServant::IndexRCSelection ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn< m_selected.size(); nn++)
    if ( m_selected[nn].uiX == rr && m_selected[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockTableServant::IndexRCEnable ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_enabled.size(); nn++)
    if ( m_enabled[nn].uiX == rr && m_enabled[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockTableServant::IndexRCWarn ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_warn.size(); nn++)
    if ( m_warn[nn].uiX == rr && m_warn[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockTableServant::IndexRCString ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_strings.size(); nn++)
    if ( m_strings[nn].uiX == rr && m_strings[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockTableServant::IndexRCExpr ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_exprs.size(); nn++)
    if ( m_exprs[nn].uiX == rr && m_exprs[nn].uiY == cc )
      return nn;
  return -1;
}

int BlockTableServant::IndexRCTip ( int rr, int cc )
{
  int nn=0; // linear search
  for ( nn=0;nn<m_tips.size(); nn++)
    if ( m_tips[nn].uiX == rr && m_tips[nn].uiY == cc )
      return nn;
  return -1;
}
 

// returns the index to the target r,c, -1 if it doesnt exist
int BlockTableServant::IndexRCCombo ( int rr, int cc )  
{
  int nn=0; // linear search
  for ( nn=0;nn<m_cell_combos.size(); nn++)
    if ( m_cell_combos[nn].uiX == rr && m_cell_combos[nn].uiY == cc )
      return m_cell_combos[nn].value;
  
  // if fall thru, check to see if that row has an attr
  if ( rr < m_row_combos.size() )
    {
      nn = m_row_combos[rr]; //.at(rr);
      if ( nn > -1)
	return nn;
    }
  
  // if fall thru, check to see if that col has an attr
  if ( cc < m_col_combos.size() )
    {
      nn = m_col_combos[cc]; //.at(cc);
      if ( nn > -1 )
	return nn;
    }
  
  // if fall thru, check to see if table has an attr
  if ( m_table_combo > -1 )
    return m_table_combo;
  
  return -1;
}


// combo mapping
void BlockTableServant::SetTableCombo( int combo_handle )
{
  m_table_combo = combo_handle;
}

void BlockTableServant::SetTableRowCombo( int table_row, int combo_handle )
{
  if ( table_row >= m_row_combos.size() )
    m_row_combos.insert ( m_row_combos.begin() + table_row, combo_handle );
  else
    m_row_combos[table_row] = combo_handle;
}

void BlockTableServant::SetTableColCombo( int table_col, int combo_handle )
{
  if ( table_col >= m_col_combos.size() )
    m_col_combos.insert ( m_col_combos.begin() + table_col, combo_handle );
  else
    m_col_combos[table_col] = combo_handle;
}

void BlockTableServant::SetTableCellCombo( int table_row, int table_col, int combo_handle )
{
  int nn = IndexRCCombo(table_row, table_col);
  if ( nn>-1)
    m_cell_combos[nn].value = combo_handle;
  else
    {
      // SPR 161384 Klocwork memory leak
      uiRcInt rcv;
      rcv.uiX = table_row;
      rcv.uiY = table_col;
      rcv.value = combo_handle;
      m_cell_combos.push_back (rcv);
    }
}

int BlockTableServant::GetTableCombo()
{
  return m_table_combo;
}

int BlockTableServant::GetTableRowCombo( int table_row)
{
  if ( ( table_row > -1 ) && ( table_row < m_row_combos.size() ) )
    return m_row_combos[table_row];
  return -1;
}

int BlockTableServant::GetTableColCombo( int table_col )
{
  if ( ( table_col > -1 ) && ( table_col < m_col_combos.size() ) )
    return m_col_combos[table_col];
  return -1;
}

int BlockTableServant::GetTableCellCombo( int table_row, int table_col )
{
  // find r,c in vector, then return h
  int nn = 0;
  for ( nn=0; nn<m_cell_combos.size(); nn++)
    {
      if ( m_cell_combos[nn].uiX == table_row && m_cell_combos[nn].uiY == table_col )
	{
	  return m_cell_combos[nn].value;
	}
    }
   return -1;
}




//================================================================
// BlockNotify - servant to tool notification class.
//================================================================
#ifndef WNID_HXX
#include <wnid.hxx>
#endif
 
BlockNotify::BlockNotify( UnisonBlockBase *ubb ) : m_parent(ubb)
{
}

BlockNotify::~BlockNotify()
{
  m_parent = NULL;
}

//Display *local_dpy = NULL;  // hack this, otherwise use control notifies

int BlockNotify::SendEvent( const block_notify_data_field &f1 )
{
  signed int status = 1;
 

#if 0
  fprintf ( stderr, "BlockNotify::SendEvent() paren=%X, dpy=%X, win=%X [%d,%d,%d,%d], [%d,%d,%d,%d]\n", 
	    m_parent,
 	    m_parent?(int)m_parent->GetAppDpy(): 0,
	    m_parent?m_parent->GetAppId():0,
	    f1.param1,f1.param2,f1.param3,f1.param4,
	    f1.param5,f1.progno,f1.sender_id,f1.command_id );
#endif

  ControlNotify( f1.param1, f1.param2, f1.param3, f1.param4 );

#if 0   

  // this stuff isnt working :(

  if (local_dpy == NULL) 
    {
      local_dpy = XOpenDisplay(getenv("DISPLAY")); 
    }

  if ( m_parent && m_parent->GetAppId() > 0 && m_parent->GetAppDpy() > 0 )
    {      
      Window Win = (Window)m_parent->GetAppId();
      Display *Dpy = local_dpy;
      if (Dpy)
	{
	  XClientMessageEvent CME = { ClientMessage, 0, False,(Display*)m_parent->GetAppDpy(), Win, 0, 32 };
	  memset( &CME.data, 0, sizeof( CME.data )); // create, init client message structure
	  struct block_notify_data_field *data_ptr = (struct block_notify_data_field *) & CME.data.l[0];
	  
	  data_ptr->param1 = f1.param1; // copy in the goods
	  data_ptr->param2 = f1.param2;
	  data_ptr->param3 = f1.param3;
	  data_ptr->param4 = f1.param4; 
	  data_ptr->param5 = f1.param5; 
	  data_ptr->progno = f1.progno; 
	  data_ptr->sender_id = f1.sender_id; 
	  data_ptr->command_id = f1.command_id;
	  data_ptr->some_long = f1.some_long; 
	  
	  //guard against thread cancellation around this call so to make sure X lock  
	  //is not locked when the thread is cancelled
	  pthread_setcancelstate (PTHREAD_CANCEL_DISABLE, NULL);
	  status = XSendEvent (Dpy, Win, 1, 0, (XEvent *) & CME); /* Send the Event. */
	  pthread_setcancelstate (PTHREAD_CANCEL_ENABLE, NULL);
	}

      if (status != 1)   /* If the call failed. */
	{
	  fprintf ( stderr, "FAILURE : BlockNotify::SendEvent() XSendEvent(dpy=%X, win=%X, CME) returns %d\n", 
		    Dpy, Win, status );  
	}
      else
	fprintf ( stderr, "BlockNotify::SendEvent() XSendEvent(dpy=%X, win=%X, CME) returns %d\n", 
		  Dpy, Win, status );  
     }
#endif

  return (int)status;
}
  
int BlockNotify::Notify ( short int p1, short int p2, short int p3, short int p4 ) 
{
  block_notify_data_field z1;
  z1.param1 = p1;
  z1.param2 = p2;
  z1.param3 = p3;
  z1.param4 = p4;
  z1.param5 = 0;
  z1.progno = 0;
  z1.sender_id = BLOCK_SENDER_ID;
  z1.command_id = 0;
  z1.some_long = 0L;
  return SendEvent (z1);
}

int BlockNotify::NotifyCustom ( short int p1, short int p2, short int p3, short int p4, 
				 short int p5, short int p6, short int p7, short int p8 ) 
{
  block_notify_data_field z1;
  z1.param1 = p1;
  z1.param2 = p2;
  z1.param3 = p3;
  z1.param4 = p4;
  z1.param5 = p5;
  z1.progno = p6;
  z1.sender_id = p7;
  z1.command_id = p8;
  z1.some_long = 0L;
  return SendEvent (z1);
}

int BlockNotify::NotifyString ( short int p1, short int p2, short int p3, short int p4, const std::string &str )
{
  if (m_parent )
    m_parent->PushNotifyString (str); // send in the string
 return Notify (p1, p2, p3, p4 );  // and pull the cord
}

int BlockNotify::NotifyStringCustom ( short int p1, short int p2, short int p3, short int p4, 
                                      short int p5, short int p6, short int p7, short int p8, const std::string &str )
{
  if (m_parent )
    m_parent->PushNotifyString (str); // send in the string
 return NotifyCustom (p1, p2, p3, p4, p5, p6, p7, p8 );  // and pull the cord
}




//================================================================
// UnisonBlockBase - this is the base class for 
// ui - object interface class. 
//================================================================

UnisonBlockBase::UnisonBlockBase ( const std::string &name )
  : m_name(name), 
    m_servants(),
    m_notify(NULL),
    m_notification(),
    m_appid(0), // notify appid (windowid)
    m_appdpy(NULL)
{
}

UnisonBlockBase::~UnisonBlockBase () 
{
  m_appid = 0;
  // remove the pointers too, genuis, when derived
  if (m_notify)
    {
      delete m_notify;
      m_notify = NULL;
    }
  m_notification.clear();
  ClearServants();
}

int UnisonBlockBase::SetServantS ( std::string name, const std::string &str )
{  
  BlockServant *bs = GetServantName ( name );  //lookup servant by name, and throw str at it.
  if ( bs ) 
    {
      bs->SetAdapterString (str);
      return 0;
    }
  return 1;
}


int UnisonBlockBase::GetServantS ( std::string name, std::string &str )
{
  str = "NONE no servant found for ";
  str.append(name);

  //lookup servant by name, and get a str from it.
  BlockServant *bs = GetServantName ( name ); 
  if ( bs ) 
    {
      bs->GetAdapterString(str);
      return 0;
    }
  return 1;
}

void UnisonBlockBase::AddServant ( BlockServant *ma )
{
  m_servants.push_back (ma);
}

BlockServant *UnisonBlockBase::GetServantNumber ( int num )
{
  if ( ( num > -1 ) && ( num < m_servants.size() ) )
    return m_servants[num];
  return ( (BlockServant *)NULL );
}

BlockServant *UnisonBlockBase::GetServantName ( const std::string &str )
{
  int nn=0;
  for ( nn=0; nn<m_servants.size(); nn++ )
    if ( m_servants[nn]->GetName().compare(str) == 0 )
      return m_servants[nn];
  return NULL;
}
  
void UnisonBlockBase::ClearServants() // removes vector and objects
{
  for ( std::vector < BlockServant*>::const_iterator ii = m_servants.begin(),
	  ee = m_servants.end(); ii != ee; ++ii)
    delete *ii;
  m_servants.clear();
}


void UnisonBlockBase::RegNotify ( long win, void *dpy )
{
   m_appid = win;
   m_appdpy = dpy;
#if 0
   fprintf ( stderr, "UnisonBlockBase::RegNotify ( win=%X, dpy=%X )\n", m_appid, (int)m_appdpy );
#endif
}
	   

void UnisonBlockBase::SetAppId ( long val )
{
  m_appid = val;
}

long UnisonBlockBase::GetAppId () const 
{
  return m_appid;
}

void UnisonBlockBase::SetAppDpy ( void *val ) 
{
  m_appdpy = val;
}

void *UnisonBlockBase::GetAppDpy() const 
{
  return m_appdpy;
}

BlockNotify *UnisonBlockBase::ObtainNotify()
{
  if (m_notify == NULL)
    m_notify = new BlockNotify(this);
  return m_notify;
}


void UnisonBlockBase::SetNotify ( BlockNotify *bn )
{
  if (m_notify)
    {
      delete m_notify;
      m_notify = NULL;
    }
  m_notify = bn;
}
 
BlockNotify *UnisonBlockBase::GetNotify()
{
  return m_notify;
}

void UnisonBlockBase::PushNotifyString ( const std::string &str )
{
  m_notification.push_back (str);
}
 
void UnisonBlockBase::GetNotifyString ( std::string &str ) 
{
  if ( m_notification.size() > 0 )
    {
      str = m_notification[0];    // copy the string
      m_notification.pop_front(); // get rid of it
    }
}

int UnisonBlockBase::NumNotifyString()
{
  return m_notification.size();
}

// report contents
void UnisonBlockBase::DebugDump( const std::string &str )   // report
{
  fprintf ( stderr, "UnisonBlockBase::DebugDump(%s) this=%p\n", str.c_str(), this );
  fprintf ( stderr, "name = `%s`\n", m_name.c_str() );
  fprintf ( stderr, "appid=%lX, appdpy=%p, blocknotifyptr=%p )\n", m_appid, m_appdpy, m_notify );
  int nn=0;
  for ( nn=0; nn<m_servants.size(); nn++ )
    {
      fprintf ( stderr, "  Servant[%d]=", nn );
      m_servants[nn]->DebugDump("ub");
    }
  fprintf ( stderr, "\n" );
}

// generic object control
int UnisonBlockBase::NewObject( const std::string & ) 
{
  return 0;
}

int UnisonBlockBase::LoadObject( const std::string & ) 
{
  return 0;
}

int UnisonBlockBase::CloneObject( const std::string & ) // sbadalya 151312 03-20-2015
{
  return 0;
}

int UnisonBlockBase::UnloadObject() 
{
  return 0;
}

int UnisonBlockBase::DeleteObject() 
{
  return 0;
}

int UnisonBlockBase::RenameObject( const std::string & ) 
{
  return 0;
}

int UnisonBlockBase::CommentObject( const std::string & ) 
{
  return 0;
}

int UnisonBlockBase::GetObjectName( std::string &str ) 
{
  str = "NONE";
  return 0;
}

int UnisonBlockBase::GetObjectComment( std::string &str ) 
{
  str = "NONE";
  return 0;
}

// sbadalya 151322 03-20-2015
int UnisonBlockBase::RevertObject()
{
  return 0;
}

