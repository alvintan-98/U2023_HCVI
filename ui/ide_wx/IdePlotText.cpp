/////////////////////////////////////////////////////////////////////////////
// Name:        IdePlotText.cpp
// Purpose:     Data Analysis and Display Text (spreadsheet) viewing component
// Author:      Val Greene
// Licence:	LTXC Licence
/////////////////////////////////////////////////////////////////////////////
#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef IDEFRAME_H
#endif
 
#ifndef IDEPLOTTER_H
#endif

#ifndef DAHANDLE_H
#endif

#ifndef ICONSUPPORTH
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/arrimpl.cpp>
#include <wx/datetime.h>

#include <boost/lexical_cast.hpp>

#include <sstream>  // for number formatters
#include <iostream>


#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <limits>
#include "common/idelib_wx/IconSupport.h"

using UTL_SV_Helpers::GetVarSetup;

const char* svTypeName ( SV_TYPE foo ); // helper from IdeDebugService.cpp
const char* svConfigName ( SV_CONFIG cfg );

bool GetSiteVar (BasicVar &var, UTL::SITE site, BasicVar &siteVar);
bool GetSVSiteInfo (BasicVar &var, const UTL::SITE *&sites, int &nsites);

const int SVDATA_MIN_VALUE = -2; // Magic number for GetSVData row parameter, get the min value
const int SVDATA_MAX_VALUE = -3; // Magic number for GetSVData row parameter, get the min value
template <class T> bool GetSVData (const BasicVar &var, int row, int col, int bank, T &value);
template <class T> bool GetSVDataSite (const BasicVar &var, UTL::SITE site, int row, int col, int bank, T &value);
template <class T> bool SetSVData (BasicVar &var, int row, int col, int bank, T value);
template <class T> bool SetSVDataSite (BasicVar &var, UTL::SITE site, int row, int col, int bank, T value);

bool IsScalar (SV_CONFIG config)
{
    return( config == SV_SCALAR_S || config == SV_SCALAR_M);
}
bool IsSingleSite (SV_CONFIG config)
{
    return( config == SV_SCALAR_S
            || config == SV_ARRAY_S1D 
            || config ==  SV_ARRAY_S2D
            || config == SV_LIST_S 
            || config == SV_ARRAY_S3D );
}

bool IsMultiSite (SV_CONFIG config)
{
    return( config == SV_SCALAR_M
            || config == SV_ARRAY_M1D 
            || config ==  SV_ARRAY_M2D
            || config == SV_LIST_M 
            || config == SV_ARRAY_M3D );
}

bool IsEditableType (SV_TYPE type)
{
     return (
         type == SV_INT ||
         type == SV_UINT ||
         type == SV_FLOAT ||
         type == SV_BOOL ||
         type == SV_STRING ||
//         type == SV_PIN ||      // cannot edit pin types yet
//         type == SV_OBJECT ||   // object types not supported at all
         type == SV_ENUM //||     // enums only have editing by int values atm
//         type == SV_ARRAY_OF    // array_of is not supported
      );
}
////////////////////////////////////////////////////////////////////////////////////
// 
//                    F O R E V E R  R E N D E R E R  R E F  D A T A
// 
////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_DYNAMIC_CLASS( ForeverRendererRefData, wxSheetCellStringRendererRefData )

ForeverRendererRefData::ForeverRendererRefData( )
  : wxSheetCellStringRendererRefData()
{
}

bool ForeverRendererRefData::Copy(const ForeverRendererRefData& other)
{
  return wxSheetCellStringRendererRefData::Copy(other); 
}

// FYI when used, this type cell must be manually refreshed
// until it can be better integrated.
void ForeverRendererRefData::Draw(wxSheet& sheet, 
				  const wxSheetCellAttr& attr,
				  wxDC& dc, 
				  const wxRect& rect, 
				  const wxSheetCoords& coords, 
				  bool isSelected)
{
  //  printf ( " LtxcSheetRendererRefData::Draw()\n" );
  wxRect my_rect = rect;
  
  //get the label col width... dont need it...  sheet.GetRowLabelWidth()
  //get the scroll offset too 
  
  wxPoint where = sheet.GetGridOrigin (); 
  
  my_rect.SetX( where.x + 5 );  // change to left of the sheet
  
  wxSheetCellStringRendererRefData::Draw(sheet, attr, dc, my_rect, coords, isSelected);
}






















varAtlas::varAtlas( plot_element *var ) :
  m_var(var),          // what var are we operating on?
  m_expand(false),     // state of the +- control for arrays
  m_slicer(), // string used to define what indexes you want to see
  m_viewrow_srt(0),
  m_viewrow_stp(0),    // slicer total range after parsing
  m_indexes(),         // list of indexes from the results of slicer parsing
  m_max0(-1),          // cached dim 0 max
  m_max1(-1),          // cached dim 1 max
  m_max2(-1)           // cached dim 2 max
{
  // prepare slicer string, if empty, assume 1:1 with data
  ConfigureFromObject();
}



// get var it references.
plot_element *varAtlas::GetVar() const 
{ 
  return m_var; 
} 
int varAtlas::sortkey1() const
{ 
  return (int) GetSVConfig ();
}


void varAtlas::ConfigureFromObject()
{
  int wtf = GetMaxRows();
  // need to check the slicer expr vs the array  
  if ( m_slicer.IsEmpty() && m_indexes.size() == 0 )
    {
      wxString myslicer;
      GetDefaultSlicerString ( myslicer );
      SetSlicerString ( myslicer, false );
    }
    // 147944 hnalband 2013-05-22
    // Check the change of slicer for current varAtlas object(m_var).
  else
  {
	  BasicVar data = m_var->GetData(); 
	  if (m_var && data.Valid())
	  {
		  wxString myslicer;
		  GetDefaultSlicerString ( myslicer );
		  if (m_slicer.Cmp(myslicer) != 0) 
		  {
			  SetSlicerString(myslicer, false);
		  }
	  }
  }
 
}

// default string for slicer
void varAtlas::GetDefaultSlicerString ( wxString &defstr )  
{
  defstr = "";
  if (m_var)
    {
      SV_CONFIG cfg;
      SV_TYPE type;
      int ndim=0, count1=0, count2=0, count3=0;
      BasicVar data = m_var->GetData(); 
      if (data.Valid()) 
	{
  
	  if ( data.GetType() == SV_PIN && data.GetConfig() == SV_SCALAR_M ) //special cases 
	    {                                                      // PinM API inconsistent
	      m_max0=-1; // cached dim 0 max
	      m_max1=-1; // cached dim 1 max
	      m_max2=-1; // cached dim 2 max
	      defstr = "";
	      return;
	    }

	  if ( data.GetType() == SV_PIN && data.GetConfig() == SV_LIST_M ) //special cases 
	    {
	      m_max0=data.GetPinML().GetNumPins(); // cached dim 0 max
	      m_max1=-1; // cached dim 1 max
	      m_max2=-1; // cached dim 2 max
	      defstr = wxString::Format( "[0-%d]", m_max0 ); 
	      return;
	    }
	  
	  bool rval = false;
	  const UTL::SITE *sites = NULL;
	  int nsites = 0;
	  if ( GetSVSiteInfo (data, sites, nsites) ) // check to see if it is a multisite var
	    {
	      BasicVar siteVar;
	      if ( GetSiteVar ( data, sites[0], siteVar) )
		{
		  data = siteVar;
		}
	    }
	  if ( data.Valid() && GetVarSetup ( data, type, cfg, ndim, count1, count2, count3 ) )
	    { 
	      if ( ndim == 1 ) // 1D array or scalar!
		{
		  if ( cfg == SV_CONFIG_NONE || IsScalar(cfg))
		    {
		    }
		  else
		    {
		      defstr = wxString::Format( "[0-%d]", count1 ); 
		    }
		  m_max0=count1; // cached dim 0 max
		  m_max1=-1;     // cached dim 1 max
		  m_max2=-1;     // cached dim 2 max
		}
	      else if ( ndim == 2 ) // 2D array
		{
		  defstr = wxString::Format ( "[0-%d][0-%d]", count1, count2 ); 
		  m_max0=count1; // cached dim 0 max
		  m_max1=count2; // cached dim 1 max
		  m_max2=-1;     // cached dim 2 max
		}
	      else // 3D array and more?
		{
		  defstr = wxString::Format ( "[0-%d][0-%d][0-%d]", count1, count2, count3 ); 
		  m_max0=count1; // cached dim 0 max
		  m_max1=count2; // cached dim 1 max
		  m_max2=count3; // cached dim 2 max
		}
	    }
	}
    }
}

int varAtlas::GetDefaultMax() // default folded array max size
{
  int retval = 0;
  if (m_var)
    {
      SV_CONFIG cfg;
      SV_TYPE type;
      int ndim=0, count1=0, count2=0, count3=0;
      BasicVar data = m_var->GetData(); 
      if (data.Valid()) 
	{

	  if ( data.GetType() == SV_PIN && data.GetConfig() == SV_SCALAR_M ) // special cases 
	    {
	      m_max0=-1; // cached dim 0 max
	      m_max1=-1; // cached dim 1 max
	      m_max2=-1; // cached dim 2 max
	      return 1;
	    }
	  if ( data.GetType() == SV_PIN && data.GetConfig() == SV_LIST_M ) //special cases 
	    {
	      m_max0=data.GetPinML().GetNumPins(); // cached dim 0 max
	      m_max1=-1;     // cached dim 1 max
	      m_max2=-1;     // cached dim 2 max
	      return m_max0; 
	    }
	  
	  bool rval = false;
	  const UTL::SITE *sites = NULL;
	  int nsites = 0;
	  if ( GetSVSiteInfo (data, sites, nsites) ) // check to see if it is a multisite var
	    {
	      BasicVar siteVar;
	      if ( GetSiteVar ( data, sites[0], siteVar) )
		{
		  data = siteVar;
		}
	    }
	  if ( data.Valid() && GetVarSetup ( data, type, cfg, ndim, count1, count2, count3 ) )
	    {
	      if ( ndim == 1 ) // 1D array or scalar!
		{
		  if ( cfg == SV_CONFIG_NONE || IsScalar(cfg))
		    {
		      retval = 1;
		    }
		  else
		    {
		      retval = count1; 
		    }
		  m_max0=count1; // cached dim 0 max
		  m_max1=-1;     // cached dim 1 max
		  m_max2=-1;     // cached dim 2 max
		}
	      else if ( ndim == 2 ) // 2D array
		{
		  retval = count1 * count2; 
		  m_max0=count1; // cached dim 0 max
		  m_max1=count2; // cached dim 1 max
		  m_max2=-1;     // cached dim 2 max
		}
	      else // 3D array and more?
		{
		  retval = count1 * count2 * count3; 
		  m_max0=count1; // cached dim 0 max
		  m_max1=count2; // cached dim 1 max
		  m_max2=count3; // cached dim 2 max
		}
	    }
	}
    }
  return retval;
}

// return folded index based on 1-3D coordinate (-1 = no dimension )
int varAtlas::NToFolded ( int row, int col, int bank ) 
{
   if ( row < 0 && col < 0 && bank < 0 ) // there are no dimensions, its not valid
    return 0;
  else if ( row > -1 && col < 0 && bank < 0 ) // there are 1 dimensions, we are 1:1
    {
      return row;
     }
  else if ( row > -1 && col > -1 && bank < 0 ) // there are 2 dimmensions, use formuala
    {
      return ( row * m_max1 ) + col; 
    }
  else if ( row > -1 && col > -1 && bank > -1 ) // there are 3 dimmensions
    {					       
      return ( col * m_max1 ) + ( bank * m_max2 ) + row;
    }
  return 0;
}

// calc 1-3D coordinate based on folded index
int varAtlas::FoldedToN ( int folded, int &row, int &col, int &bank )   
{
  row = -1;  // default number of "rows"
  col = -1;  // default number of "columns"
  bank = -1; // default number of "banks"
  
  if ( m_max0 > -1 && m_max1 < 0 && m_max2 < 0 ) // there are 1 dimensions, we are 1:1
    {
      row = folded;  // rows
      return 0;
    }
   else if ( m_max0 > -1 && m_max1 > -1 && m_max2 < 0 ) 
    {  
      row = folded/m_max1;           // rows
      col = folded - (row*m_max1);   // columns
      return 0;
    }
  else if ( m_max0 > -1 && m_max1 > -1 && m_max2 > -1 ) // there are 3 dimmensions
    {
      row = folded - row*m_max1; // rows
      col = folded/m_max1;       // cols 
      bank = folded/m_max2;      // banks
      return 0;
    }
  
  return 1; // didnt convert squat.
}

void varAtlas::SetExpand( bool val ) 
{
  m_expand = val;
}

bool varAtlas::GetExpand() const  
{
  if( m_max0 == 1 && m_max1 < 0 && m_max2 < 0 ) // dont allow scalars to unexpand, looks ugly
    return false;

  if ( m_var && m_var->GetVar() ) 
    {
      BasicVar data = m_var->GetData(); 
      if (data.Valid() && data.GetType() == SV_PIN && data.GetConfig() == SV_SCALAR_M )
	return false; // dont allow PinM to expand
    }

  return m_expand; 
}

int varAtlas::GetMaxRows() const 
{
  if ( m_var == NULL ) return 0;
  if ( m_var && m_var->GetVar() == NULL ) return 0;
  if ( m_var && m_var->GetVar() ) 
    {
      BasicVar data = m_var->GetData(); 
      if (!data.Valid())
	return 0;
    }
  if ( GetExpand() ) 
    {
      return 1 + ( m_viewrow_stp - m_viewrow_srt ); 
    }

  return 1; 
}

int varAtlas::SetSlicerString ( const wxString &str, bool from_user )  // user entered slicer string
{
  m_slicer = str;
  // we'll need to know if its a 1D,2D, or 3D array, ideally... 
  // we can count the '[' and ']' chars in the base string...
  if ( !m_slicer.IsEmpty() )
    {
      int nn = 0;
      int obr = 0, cbr = 0;
      int dn = 0; // dimension counter
      vector <int> di0, di1, di2; // the indexes for 1-3 dimensions

      for ( nn=0; nn < str.Length(); nn++)
	{
	  if ( str.GetChar(nn) == '[' )  obr++;
	  if ( str.GetChar(nn) == ']' )  cbr++;
	}
       if ( obr > 0 && obr==cbr ) // we have at least a well formed syntax...
	{
	  m_indexes.clear(); // zap the array we are going forward!

	  wxArrayString tokens;   // tokenize the users input into indexes and index ranges
	  wxStringTokenizer tkz( m_slicer, wxT(",]["), wxTOKEN_RET_DELIMS );
	  while ( tkz.HasMoreTokens() )
	    {
	      tokens.Add(tkz.GetNextToken());
	    }
 
	  // unpack index, index ranges. index ranges will have a '-' in them
	  // we'll ignore 2D, 3D arrays for now...
	  for ( nn=0; nn<tokens.GetCount(); nn++)
	    {
	      if ( tokens[nn].Find('[') != wxNOT_FOUND) continue;  // do nothing
 	      else if ( tokens[nn].Find('-') == wxNOT_FOUND ) // its a single index
		{  
		  long idx = -1;
		  tokens[nn].Replace( ",", "" );
		  if ( tokens[nn].ToLong ( &idx ) && idx >= 0 )  // convert it to a number
		    {
		      if ( dn == 0 ) di0.push_back(idx);  // m_indexes.push_back(idx); // and stuff it in the index array
		      if ( dn == 1 ) di1.push_back(idx);
		      if ( dn == 2 ) di2.push_back(idx);
		    }
		  if ( tokens[nn].Find(']') != wxNOT_FOUND ) // found an end of dimension marker, inc 
		    {
		      dn++;
		    }
		}
	      else if ( tokens[nn].Find('-') != wxNOT_FOUND ) // its a single index
 		{
		  wxString srt = tokens[nn].BeforeFirst('-');
		  wxString stp = tokens[nn].AfterFirst('-');
		  srt.Replace( "[", "" );  // remove the braces (if necessary), or the ToLong method fails
		  stp.Replace( "]", "" );
		  stp.Replace( ",", "" );
		  long mm=0, srti=0, stpi = 0;
		  if ( srt.ToLong ( &srti ) && srti >= 0 )  // convert srt to a number
		    {
		      if ( stp.ToLong ( &stpi ) && stpi >= 0 )  // convert spt to a number
			{
			  if ( stpi != srti && stpi > srti ) // in sanity check
			    {
			      for ( mm=0; mm<(stpi - srti); mm++)
				{
				  if ( dn == 0 ) di0.push_back(mm+srti); // m_indexes.push_back(mm+srti);
				  if ( dn == 1 ) di1.push_back(mm+srti);
				  if ( dn == 2 ) di2.push_back(mm+srti);
				}
			    }
			}
		    }
		  if ( tokens[nn].Find(']') != wxNOT_FOUND ) // found an end of dimension marker, inc 
		    {
		      dn++;
		    }
		} 
	      else
		{
		  // fprintf ( stderr, "token[%d] = did not process `%s` d[%d]  \n", nn,tokens[nn].c_str(), dn   );	  
		}
 	    } // done process tokens
	  
	  //
	  // process indexes into folded indexes
	  // note for pairs processing, this order may need to be modified.
	  //
	  int ii = 0, jj = 0, kk = 0;
	  if ( dn == 1 ) // 1D array
	    {
 	      for ( ii=0; ii<di0.size(); ii++) // and fill the index array 1:1
		m_indexes.push_back ( NToFolded( di0[ii] ) ); 
	    }
	  else if ( dn == 2 ) // 2D array-- may require a different one for pairs mode
	    {
	      for ( jj=0; jj<di1.size(); jj++)
   	      	{
		  for ( ii=0; ii<di0.size(); ii++)
     		    m_indexes.push_back ( NToFolded( di0[ii], di1[jj] ) ); 
		}
	    }
	  else if ( dn == 3 ) // 3D array
	    {
	      for ( kk=0; kk<di2.size(); kk++)
    		{
		  for ( jj=0; jj<di1.size(); jj++)
    		    {
		      for ( ii=0; ii<di0.size(); ii++)
  			m_indexes.push_back ( NToFolded( di0[ii], di1[jj], di2[kk] ) ); 
 		    }
		}
	    }
	  
	  // fix the display
	  SetRowViewStart(0);
	  SetRowViewEnd ( m_indexes.size());
	  
	  if ( m_indexes.size() > 0 ) return 0;
	  else return 1;

	} // well formed syntax
    } // str not empty

 
  // fallback - make the array 1:1
  m_indexes.clear(); // zap the array we are going forward!
  wxString slice;
  GetDefaultSlicerString( slice ); // get a default slicer string
  int dmax = GetDefaultMax();
  SetRowViewEnd (dmax); // get a max folded index
  m_slicer = slice;     // blast in good string
  int nn = 0;
  for ( nn=m_viewrow_srt; nn<m_viewrow_stp; nn++) // and fill the index array 1:1
    m_indexes.push_back(nn);
  return 1;
}

int varAtlas::GetSlicerString ( wxString &str ) // string resulting from parsing
{
  str = m_slicer;
  return 0;
}

int varAtlas::GetSlicedIndex ( int idx )  // from slicer parsing
{
  if (idx >= 0 && idx < m_indexes.size() )
    return m_indexes[idx];

  return 0;
}

// in the event of a slice, this is the starting index to view under the main row
// by default this is 0
void varAtlas::SetRowViewStart( int val ) 
{
  m_viewrow_srt = val; 
}

// in the event of a slice, this is the ending index to view under the main row
// by default this is the max of the data
void varAtlas::SetRowViewEnd( int val ) 
{
  m_viewrow_stp = val;
}


SV_TYPE varAtlas::GetSVType() const 
{
  if (m_var)
    {
      BasicVar data =  m_var->GetData(); 
      if (data.Valid()) 
	{
	  return data.GetType();
	}
    }
  return SV_TYPE_NONE;
}

SV_CONFIG varAtlas::GetSVConfig() const 
{
  if (m_var)
    {
      BasicVar data =  m_var->GetData(); 
      if (data.Valid()) 
	{
	  return data.GetConfig();
	}
    }
  return SV_CONFIG_NONE;
}
 
PLOT_DISPLAY_TYPE varAtlas::GetFormat() const 
{
  if (m_var)
    {
      DAPlotDataConfig cfg = m_var->GetConfig();
      return cfg.Type;
    }
  return DEFAULT_PLOT_TYPE; 
}


void varAtlas::DebugDump()
{
  fprintf ( stderr, "varAtlas::DebugDump() 0x%tX\n", (uintptr_t)this );
  fprintf ( stderr, "var = 0x%tX  \n", (uintptr_t)m_var );  
  if ( m_var )
    {
      fprintf ( stderr, "name %s, valid= %s\n", m_var->getName().c_str(), m_var->HasValidData()? "T" : "F" );
    }
  fprintf ( stderr, "svconfig=%s, svtype=%s, format=%d\n", svConfigName(GetSVConfig()), svTypeName(GetSVType()), GetFormat());
  fprintf ( stderr, "maxrows=%d,  expand=%d \n", GetMaxRows(), GetExpand() );
  fprintf ( stderr, "View row srt=%d, stp=%d \n", m_viewrow_srt, m_viewrow_stp  );
  fprintf ( stderr, "\n" );
}


// =========================================================
//
//   RicherText -- the ltxc presentation text mode
//
// =========================================================

RicherText::RicherText (wxWindow* parent, wxWindowID id, 
			const wxPoint& pos, const wxSize& size,
			signed int style, 
			const wxString& name )
  : wxHtmlWindow(parent, id,  pos, size, style,  name),
    m_object(NULL),
    m_objtrans(0),
    m_atlas()   // array the vars are displayed in, sorted by scalar, SnD, MnD
{
  // dont need this wit the html widget
  //   //  change font to fixed width so it can do formatting with tabs, spaces
  //   wxFont fn = GetFont();  
  //   fn.SetFamily(wxFONTFAMILY_MODERN);
  //   SetFont( fn );
}

RicherText::~RicherText()
{
  m_object = NULL;
  SetPage( "" );  // needed to fix some spurrious crashes
}

   

flexiPanel *RicherText::SeekPanel()  // returns parent flexiPanel
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() );  
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
	return (flexiPanel *)seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}



void RicherText::SetPTObject ( plot_proxy_object *obj )
{ 
  m_object = obj; 
  m_objtrans = 0;
  ClearErrors();
  if ( m_object == NULL)
    {
      SetPage( "" );
    }
}

plot_proxy_object *RicherText::GetPTObject() const 
{ 
  return m_object; 
}

void RicherText::refreshView() // sync to changes in object
{ 
  ClearErrors();
  //  fprintf ( stderr, "RicherText::refreshView() m_object=0x%X \n", m_object );
  if (m_object && m_objtrans != m_object->GetDisplayTransaction() )   // and check the transaction count...
    {
      DAPlotConfig config =  m_object->GetConfig();
      DAPlotAxisConfig x_config = m_object->GetAxisConfig(X_PLOT_AXIS);
      DAPlotAxisConfig y_config = m_object->GetAxisConfig(Y_PLOT_AXIS);
      DAPlotAxisConfig z_config = m_object->GetAxisConfig(Z_PLOT_AXIS);

      wxString html;
      wxString title = config.Title.c_str();
      if ( title.Length() > 0)
	{
	  html.Append ( "<h1>" );
	  html.Append ( title ); 
	  html.Append  ("</h1>" );
	}
      wxString subtitle = config.SubTitle.c_str();
      if (subtitle.Length() > 0)
	{
	  html.Append ( "<h2>" );
	  html.Append ( subtitle ); 
	  html.Append ( "</h2>" );
	}
      if ( title.Length() > 0 || subtitle.Length() > 0 )
	{
      html.Append  ("<hr>" );
	}

      int nn=0;
      for ( nn=0; nn< m_object->NumVars(); nn++ )
	{
	  UTL::BasicVar var = m_object->GetData ( nn );
	  if (var.Valid() && var.GetType() == SV_STRING && var.GetConfig() == SV_SCALAR_S )
	    {
	      html.Append ( var.GetText() );  // accumulate strings in vars 
	    }
	}
      SetPage( html );
      m_objtrans = m_object->GetDisplayTransaction();
    }
  else if (m_object == NULL)
    {
      m_objtrans = 0;
    }
}


void RicherText::ClearErrors () // reset errors from this sheet's flexiPanel
{
    flexiPanel *panel = SeekPanel();
    if (panel)
        panel->ClearErrors();
}


void RicherText::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("RicherText::DebugDump() 0x%tX  %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_object=0x%tX, handle=%d, `%s` trans=%d"), 
		(uintptr_t)m_object, m_object?m_object->GetHandle():-1, 
		m_object?m_object->GetName().c_str():"(NULL)", m_objtrans );
} 


void RicherText::ForwardBack( bool goforward )
{
  if (goforward)
    {
      if ( HistoryCanForward() )
	HistoryForward();
    }
  else
    {
      if ( HistoryCanBack() )
	HistoryBack();
    }
}














// =========================================================
//
//  TextAdapter --  helper class for TextTable
//
// =========================================================
 

int TextAdapter::SSRowToCache(int ss_row)
{
  return ss_row+1;
}

int TextAdapter::SSColToCache(int ss_col)
{
  return ss_col+1; // +/- col, name col
}

int TextAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return cache_row-1;
}

int TextAdapter::CacheColToObj(int cache_col)
{
  return cache_col-1;
}



























// =========================================================
//
//  TextTable -- class for text displays in flexiPanels
//
// =========================================================

TextTable::TextTable( IdePlotView *iview, plot_proxy_object *iobj ) 
  : LTXSheetCacheTable(), 
    m_view(iview),
    m_site (NO_SITES),  // site to view   
    m_object (iobj),
    m_objtrans(0),
    m_atlas(),   // array the vars are displayed in, sorted by scalar, SnD, MnD
    m_fixed_font(true)
{
  CacheTableWx *cacheTable = new CacheTableWx();
  SetCacheTablePtr(cacheTable);

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
    {
      SetConfigAccess(frame->GetConfigAccess());
    }

  LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
  myattrp->SetGridTablePtr(this);
  SetAttrProvider( myattrp, true );

  TextAdapter *adapter = new TextAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);

  int nn = 0;
  SetUserColumnWidth( 0, 150 ); // make col 0 wider
  for ( nn=1; nn<1000; nn++)
    SetUserColumnWidth( nn, 150 );
}

/** TextTable destructor */
TextTable::~TextTable() 
{
  m_view = NULL;
  m_object = NULL;
}
   
void TextTable::SetPTObject ( plot_proxy_object *obj )
{
  m_object = obj; 
  m_objtrans = 0; 
  ClearErrors();
  if (m_object == NULL && !m_atlas.IsEmpty() )  
    m_atlas.Clear();
  PrepareVarAtlas();
  Rebuild();
}


// sort function to put the scalars at the beginning of the list
int vasort( varAtlas ***first, varAtlas ***second)
{
  return  (**first)->sortkey1() > (**second)->sortkey1(); 
}

void TextTable::ZapAtlas( void *elem_ptr )  // clear the text atlas
{
    if ( elem_ptr == NULL ) // do all entries
      m_atlas.Clear();
    else // do a specific plot_element/DAHandle*
      {
	int nn = 0;
	for ( nn=0; nn<m_atlas.GetCount(); nn++ )  
	  {
 	    if ( elem_ptr == m_atlas[nn]->GetVar()->GetVar() )
	      {
		varAtlas *item = m_atlas[nn];
		delete item;
		item = NULL;
		m_atlas.RemoveAt(nn);
	      }
	  }
      }
}

// this is a historical list of vars that have been requested for a text plot
// there may be some that are in the list but not visible.
void TextTable::PrepareVarAtlas( bool clear_list )  // vars changed in the PPO, recalc view array.
{
  ClearErrors();  // before we begin, clean out the error display in the flexiPanel
  plot_proxy_object *ppo = GetPTObject();  
  if ( ppo )
    {
      if (clear_list) 
	m_atlas.Clear();
      else
      {
          // verify that all of the vars in m_atlas still exist in the plot
          // 
          // go backwards so that removing elements doesn't bugger up the loop
          for (int atlasIdx = m_atlas.GetCount()-1; atlasIdx >= 0; atlasIdx-- ) 
          {   // search to see if this element is in the plot object somewhere
              if (ppo->GetVariableIndexByElement (m_atlas[atlasIdx]->GetVar()) == -1)
                  m_atlas.RemoveAt(atlasIdx);
          }
      }      
      bool found = false;
      int nn = 0, mm = 0;
      for ( nn=0; nn<ppo->NumVars(); nn++ )  // walk thru the ppo vars, 
	{
	  found = false;
	  for ( mm=0; mm< m_atlas.GetCount(); mm++) // check to see if this var is in database
	    {
	      if ( m_atlas[mm]->GetVar() == ppo->GetArrayVar(nn) )
		found = true; // its already in there
	    }
	  if ( found == false ) // not in database, add it 
	    {
	      m_atlas.Add ( new varAtlas( ppo->GetArrayVar(nn) ) );
	    }
	}
    }

  // kick them 
  int nn = 0;
  for ( nn=0; nn < m_atlas.GetCount(); nn++ )  
    m_atlas[nn]->ConfigureFromObject();
  
  // sort vars by scalar, and  S1D, S2D, M1D, M2D, Other
  if ( m_atlas.GetCount() > 0 )
    m_atlas.Sort(vasort);

  Rebuild(true); 
}


void TextTable::ApplyColumnWidths()
{
  wxArrayInt userColWidths = GetUserColumnWidths();
  int last_recorded_col = userColWidths.GetCount();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if(sheet == NULL){return;}
  sheet->BeginBatch();
  int num_cols = GetNumberCols();
  int col = 0;
  
  sheet->SetRowLabelWidth(15); // the row select column  

  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols && col < last_recorded_col; col++)
    {
      if(userColWidths[col] > -1)
	{
	  sheet->SetColWidth(col, userColWidths[col]);
	}
      else
	{
	  sheet->AutoSizeCol(col, false);
	}
    }
  
  // auto size what's left
  for( ; col < num_cols; col++)
    {
      sheet->AutoSizeCol(col, false);
    }
  
  sheet->EndBatch();
}

// get formatted variable name, scalars are unadorned, arrays
// have dimension descriptions
int TextTable::GetAtlasName ( int atlas_num, bool &isarray, wxString &string )  
{
 
  isarray = false;
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    {
      plot_element *varx = GetAtlasVar( atlas_num );
      if (varx)
	{
	  BasicVar data = varx->GetData(); 
	  if (data.Valid()) 
	    {
	      if ( data.GetType() == SV_PIN && data.GetConfig() == SV_SCALAR_M ) //special cases 
		{
		  isarray = false; // No dimensions! not an array
		  string = m_atlas[atlas_num]->GetVar()->getName();
		  return 0;
		}
	      
	      if ( data.GetType() == SV_PIN && data.GetConfig() == SV_LIST_M ) //special cases 
		{
		  isarray = true;
		  string = wxString::Format( "%s[0-%d]", 
					     m_atlas[atlas_num]->GetVar()->getName().c_str(), 
					     data.GetPinML().GetNumPins() ); 
		  return 0;
		}

	      bool rval = false;
	      const UTL::SITE *sites = NULL;
	      int nsites = 0;
	      if (GetSVSiteInfo (data, sites, nsites)) // check to see if it is a multisite var
		{
		  BasicVar siteVar;
		  if ( GetSiteVar (data, sites[0], siteVar) )
		    {
		      data = siteVar;
		    }
		}

	      SV_CONFIG cfg = SV_CONFIG_NONE;
              SV_TYPE type = SV_TYPE_NONE;
	      int ndim = 0;
	      int count1=0;
	      int count2=0;
	      int count3=0;
	      if ( GetVarSetup (data, type, cfg, ndim, count1, count2, count3 ) )
		{
                  isarray = true;

		      
                  if ( ndim == 0 ) // scalar ?
                    {
                      isarray = false; // No dimensions! not an array
                      string = m_atlas[atlas_num]->GetVar()->getName();
                    }
                  else if ( ndim == 1 ) // 1D array or scalar!
                    {
                      if ( cfg == SV_CONFIG_NONE || IsScalar (cfg) )
                        {
                          isarray = false; // an undefined or scalar, not an array
                          string = m_atlas[atlas_num]->GetVar()->getName();
                          m_atlas[atlas_num]->SetExpand( -1 );
                        }
                      else
                          string = wxString::Format( "%s[%d]", 
                                                      m_atlas[atlas_num]->GetVar()->getName().c_str(),
                                                      count1 );
                    }
                  else if ( ndim == 2 ) // 2D array
                    string = wxString::Format( "%s[%d][%d]", 
                                                m_atlas[atlas_num]->GetVar()->getName().c_str(),
                                                count2, count1 );
                  else // 3D array and more?
                    string = wxString::Format( "%s[%d][%d][%d]", 
                                                m_atlas[atlas_num]->GetVar()->getName().c_str(),
                                                count3, count2, count1 );
                }
	      else // fallback
		{
		  string = m_atlas[atlas_num]->GetVar()->getName();
		}  
	      return 0;
	    } // if (data.Valid()) 
          else
          {
              string = m_atlas[atlas_num]->GetVar()->getName();
              return 0;
	    }
	}  
    }
  string = "Unknown";
  return 1;
}

int TextTable::GetAtlasSummaryText ( DAPlotDataConfig cfg, BasicVar data, UTL::SITE site, wxString &string )
{
    if (data.Valid())
    {
        ostringstream summaryTxt;
        SV_CONFIG svcfg;
        SV_TYPE svtype;
        int ndim=-1, count1=-1, count2=-1, count3=-1;
        if (!GetVarSetup (data, svtype, svcfg, ndim, count1, count2, count3 ))
            return 0;
        if (ndim == 0 || (ndim == 1 && count1 < 8))
        {   // itemize values (note: ndim shouldn't really ever be 0)
            for (int idx = 0; idx < ((ndim == 0) ? 1 : count1); idx++)
            {
                if (idx > 0)
                    summaryTxt << ",";
                summaryTxt << formatElement (cfg, data, site, idx, 0, 0);
            }
        }
        else if (ndim == 1 || ndim == 2)
        {
            // display min..max
            summaryTxt << formatElement (cfg, data, site, SVDATA_MIN_VALUE, 0, 0);
            summaryTxt << "..";
            summaryTxt << formatElement (cfg, data, site, SVDATA_MAX_VALUE, 0, 0);
        }
        string = summaryTxt.str().c_str();
    }
    return 0;
}

int TextTable::GetAtlasSummaryString ( int atlas_num, int grid_col, wxString &string )
{
    if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() )
    {
        string = ""; // initialize return variable
        plot_element *varx = GetAtlasVar( atlas_num );
        if (varx)
        {
            BasicVar data = varx->GetData(); 
            if ( m_atlas[atlas_num]->GetSVType() == SV_OBJECT ) // not supported
                return 0;

            // if its an S var, only gen a string for column 1
            SV_CONFIG mycfg = m_atlas[atlas_num]->GetSVConfig();
            if ( IsSingleSite(mycfg) && grid_col != 1)
                return 0;

            // don't generate a string if the site is invalid
            IdePlotView *viewx = GetSVView();  
            int dsite = -1; // site 
            FlexiDataSource *mysites = NULL;
            if (viewx) mysites = viewx->GetSiteData();  // pointer to site data object
            if ( mysites ) dsite = mysites->GetNthSite ( grid_col );  // get the column's site for M vars
            if (!utl_Sites::ValidLoadedSite((UTL::SITE)dsite ))
                return 0;

            DAPlotDataConfig cfg = m_atlas[atlas_num]->GetVar()->GetConfig();
            return GetAtlasSummaryText (cfg, data, (UTL::SITE)dsite, string);
        }
    }
    string = "No SS";
    return 1;
}

int TextTable::GetAtlasSlicerString ( int atlas_num, wxString &string )
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    {
      return m_atlas[atlas_num]->GetSlicerString ( string );
    }
  return 1;
}

int TextTable::SetAtlasSlicerString ( int atlas_num, const wxString &string ) 
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    {
      return m_atlas[atlas_num]->SetSlicerString ( string, true );
    }
  return 1;
}

//folded index for x2D configurations as [x][y] for n.
int TextTable::GetAtlasIndexString ( int atlas_num, int foldedindex, wxString &string )
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    {
      int row = -1, col = -1, bank = -1;
      
      m_atlas[atlas_num]->FoldedToN ( m_atlas[atlas_num]->GetSlicedIndex(foldedindex), row, col, bank );
      if (row > -1 && col == -1 && bank == -1 ) 
	string = wxString::Format( "%s[%d] ", m_atlas[atlas_num]->GetVar()->getName().c_str(),row );
      else if (row > -1 && col > -1 && bank == -1 ) 
	string = wxString::Format( "%s[%d][%d] ",m_atlas[atlas_num]->GetVar()->getName().c_str(), col, row ); // NOTE: reversed row, col
      else if (row > -1 && col > -1 && bank > -1 ) 
	string = wxString::Format( "%s[%d][%d][%d] ", m_atlas[atlas_num]->GetVar()->getName().c_str(),row, col, bank );
      else
	string = wxString::Format( "%s[%d] ", m_atlas[atlas_num]->GetVar()->getName().c_str(), m_atlas[atlas_num]->GetSlicedIndex(foldedindex) );
      return 0;
    }
  return 1;
}

// was on the wxforum... 
void simp_hex_to_bin ( wxString &hexstr, wxString &binstr )
{
  wxString bins[16]=
    {"0000","0001","0010","0011","0100","0101","0110","0111","1000","1001","1010","1011","1100","1101","1110","1111"};
   
  binstr = "";
  
  int lhex = hexstr.Length();
  int value = 0;
  for (int x=0; x<lhex; x++)
    {
      sscanf((wxString)hexstr.GetChar(x) ,"%x", &value );
      binstr += bins[value];
    }
}

// SPR 146098 
//Singleton class contains the measurments values and units
class Measurments
{
    typedef std::map<char, short> Unit2CoeffMap;
    Unit2CoeffMap devidableUnit2CoeffMap_; // devidable units coeffs map K-kilo(*10^3), M-mega(*10^6), G-giga(*10^9),
                                                                      // T-tera(*10^12), P-peta(*10^15), E-exa(*10^18))
    Unit2CoeffMap multipliableUnit2CoeffMap_; // multipliable units coeffs map m-mili(/10^3), u-micro(/10^6), n-nano(/10^9),
                                                                            // p-pico(/10^12), f-femto(/10^15), a-atto(/10^18)
    std::vector < std::string > measurmentValues_; // Predifined measurment values

public:
    static const Measurments& instance()
    {
        static Measurments obj;
        return obj;
    }

    // check if unit is multipliable and get the coeff if yes.
    bool isMultipliable(const char unit, short& coeff) const
    {
        Unit2CoeffMap::const_iterator it = multipliableUnit2CoeffMap_.find(unit);
        if (it != multipliableUnit2CoeffMap_.end())
        {
            coeff = it->second;
            return true;
        }
        return false;
    }

    // check if unit is devidable and get the coeff if yes.
    bool isDevidable(const char unit, short& coeff) const
    {
        Unit2CoeffMap::const_iterator it = devidableUnit2CoeffMap_.find(unit);

        if (it != devidableUnit2CoeffMap_.end())
        {
            coeff = it->second;
            return true;
        }
        return false;
    }

    // check if unit is correct.
    bool isCorrectUnit(const std::string& unit) const
    {
        if (!unit.empty())
           if ( (multipliableUnit2CoeffMap_.end() != multipliableUnit2CoeffMap_.find(unit[0])) ||
                (devidableUnit2CoeffMap_.end() != devidableUnit2CoeffMap_.find(unit[0])) )
               if (std::find(measurmentValues_.begin(), measurmentValues_.end(), unit.substr(1)) != measurmentValues_.end())
                   return true;

        return false;
    }

private:

    Measurments()
    {
        multipliableUnit2CoeffMap_['m'] = 3;
        multipliableUnit2CoeffMap_['u'] = 6;
        multipliableUnit2CoeffMap_['n'] = 9;
        multipliableUnit2CoeffMap_['p'] = 12;
        multipliableUnit2CoeffMap_['f'] = 15;
        multipliableUnit2CoeffMap_['a'] = 18;

        devidableUnit2CoeffMap_['K'] = 3;
        devidableUnit2CoeffMap_['M'] = 6;
        devidableUnit2CoeffMap_['G'] = 9;
        devidableUnit2CoeffMap_['T'] = 12;
        devidableUnit2CoeffMap_['P'] = 15;
        devidableUnit2CoeffMap_['E'] = 18;
        
        measurmentValues_.push_back("V2");
        measurmentValues_.push_back("V");
        measurmentValues_.push_back("A2");
        measurmentValues_.push_back("A");
        measurmentValues_.push_back("Deg");
        measurmentValues_.push_back("Rad");
        measurmentValues_.push_back("Ohm");
        measurmentValues_.push_back("R");
        measurmentValues_.push_back("W");
        measurmentValues_.push_back("S2");
        measurmentValues_.push_back("s");
        measurmentValues_.push_back("S");
        measurmentValues_.push_back("Hz");
        measurmentValues_.push_back("H");
        measurmentValues_.push_back("Cel");
        measurmentValues_.push_back("C");
        measurmentValues_.push_back("Meter");
        measurmentValues_.push_back("Q");
        measurmentValues_.push_back("J");
        measurmentValues_.push_back("Inch");
        measurmentValues_.push_back("dBrnC0");
        measurmentValues_.push_back("dBm0p");
        measurmentValues_.push_back("dBm0C");
        measurmentValues_.push_back("dBm0");
        measurmentValues_.push_back("dBc");
        measurmentValues_.push_back("dBC");
        measurmentValues_.push_back("dBV");
        measurmentValues_.push_back("dBmV");
        measurmentValues_.push_back("dBuV");
        measurmentValues_.push_back("dBm");
        measurmentValues_.push_back("dB");
        measurmentValues_.push_back("%FC");
        measurmentValues_.push_back("%");
        measurmentValues_.push_back("ppm");
        measurmentValues_.push_back("octave");
        measurmentValues_.push_back("decade");
        measurmentValues_.push_back("Bits");
        measurmentValues_.push_back("LSB");
        measurmentValues_.push_back("FS");
        measurmentValues_.push_back("F");
        measurmentValues_.push_back("n_ratio");
        measurmentValues_.push_back("n_angle");
    }

    Measurments(const Measurments&);
    void operator=(const Measurments&);
};

// SPR 146098 
// wrapper class of Measurments class which gets User typed unit 
class UnitsSettings
{
    std::string unit_; // User typed unit

public:

    explicit UnitsSettings(const DAPlotDataConfig& cfg)
        : unit_(cfg.Units)
    {}

    // check if unit is multipliable and get the coeff if yes.
    bool isMultipliable(short& coeff) const
    {
        if (!unit_.empty())
            return Measurments::instance().isMultipliable(unit_[0], coeff);

        return false;
    }

    // check if unit is devidable and get the coeff if yes.
    bool isDevidable(short& coeff) const
    {
        if (!unit_.empty())
            return Measurments::instance().isDevidable(unit_[0], coeff);

        return false;
    }

    // check if unit is correct.
    bool isCorrectUnit() const
    {
        if (!unit_.empty())
            return Measurments::instance().isCorrectUnit(unit_);

        return false;
    }

private:

    UnitsSettings(const UnitsSettings&);
    void operator=(const UnitsSettings&);
};

// SPR 146098 Formatter function for int and unsigned int with Units checking.
// Also made static formatter function as there is no need to access class members.
template<class T>
wxString formatterWithUnitsCheck(const DAPlotDataConfig& cfg, T value)
{   
    short coeff;
    UnitsSettings settings(cfg);
    wxString rval;

    if (!settings.isCorrectUnit())
        return TextTable::formatter(cfg, rval, value);

    if (settings.isMultipliable(coeff)) // check Unit and get coeff.
    {
        double longValue = (double)value; // need for big values.

        for (short i = 0; i < coeff; ++i)
        {
            if (longValue < std::numeric_limits<double>::max() / 10)
                longValue *= 10;
            else
                return TextTable::formatter(cfg, rval, std::numeric_limits<double>::max());
        }

        if (longValue < (double)std::numeric_limits<T>::max()) // if the result value is small than max INT do casting.
        {
            value = (T)longValue;
            return TextTable::formatter(cfg, rval, value);
        }
        else
            return TextTable::formatter(cfg, rval, longValue);

    }
    else if (settings.isDevidable(coeff)) // check Unit and get coeff.
    {
        double longValue = (double)value;

        for (short i = 0; i < coeff; ++i)
        {
            longValue /= 10;
        }

        return TextTable::formatter(cfg, rval, longValue);
    }
    else
        rval = TextTable::formatter(cfg, rval, value);

    return rval;
}

// SPR 146098 Formatter function for double with Units checking.
// Also made static formatter function as there is no need to access class members.
wxString formatterWithUnitsCheck(const DAPlotDataConfig& cfg, double value)
{   
    short coeff;
    UnitsSettings settings(cfg);
    wxString rval;

    if (!settings.isCorrectUnit())
        return TextTable::formatter(cfg, rval, value);

    if (settings.isMultipliable(coeff)) // check Unit and get coeff.
    {
        for (short i = 0; i < coeff; ++i)
        {
            if (value < std::numeric_limits<double>::max() / 10)
                value *= 10;
            else
                return TextTable::formatter(cfg, rval, std::numeric_limits<double>::max());
        }

        rval = TextTable::formatter(cfg, rval, value);
    }
    else if (settings.isDevidable(coeff)) // check Unit and get coeff.
    {
        for (short i = 0; i < coeff; ++i)
            value /= 10;

        rval = TextTable::formatter(cfg, rval, value);
    }
    else
        rval = TextTable::formatter(cfg, rval, value);

    return rval;
}

wxString TextTable::formatElement ( DAPlotDataConfig cfg, BasicVar var, UTL::SITE site, int row, int col, int bank )
{
    wxString rval;
    try
    {
        if (!var.Valid())
            return "var invalid"; // SPR 146098. change throwing run time error to return statement 

        UTL::SV_TYPE type = var.GetType();

        if (type == SV_PIN)
        {
            rval = var.GetText();
        }
        else
        {
            switch (type)
            {
            case SV_INT:
            case SV_ENUM:
                {
                    int value;
                    GetSVDataSite (var, site, row, col, bank, value);
                    rval = formatterWithUnitsCheck(cfg, value); // SPR 146098. change formatter function to formatter function with unit checking

                    break;
                }
            case SV_UINT:
                {
                    unsigned int value;
                    GetSVDataSite (var, site, row, col, bank, value);
                    rval = formatterWithUnitsCheck(cfg, value); // SPR 146098. change formatter function to formatter function with unit checking
                    break;
                }
            case SV_FLOAT:
                {
                    double value;
                    GetSVDataSite (var, site, row, col, bank, value);
                    rval = formatterWithUnitsCheck(cfg, value); // SPR 146098. change formatter function to formatter function with unit checking
                    break;
                }
            case SV_BOOL:
                {
                    bool value;
                    GetSVDataSite (var, site, row, col, bank, value);
                    rval = formatter (cfg, rval, value);
                    break;
                }
            case SV_STRING:
                {
                    // Per site, an M is actually an S which will be std::string as well.
                    // See SPRs 161643 and 164271 for related bugs.
                    if (var.GetConfig() == SV_SCALAR_S || var.GetConfig() == SV_SCALAR_M)
                    {
                        std::string value;
                        GetSVDataSite (var, site, row, col, bank, value);
                        rval = formatter (cfg, rval, value);
                    }
                    else
                    {
                        UTL::StringS value;
                        GetSVDataSite (var, site, row, col, bank, value);
                        rval = formatter (cfg, rval, value);
                    }
                    break;
                }
                default :
                    throw std::runtime_error ("unknown var type");
            }
        }
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in GetSVData: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}
wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, int value )
{ 
  std::ostringstream int_stm;

  if ( how.Width > 0 ) // Fixed width value or 0 for auto (Def: From UIPlotDefaults )
    {
       int_stm.width(how.Width);
    }

  switch ( how.Type ) // PLOT_DISPLAY_TYPE
    {
    case BINARY_RADIX:               // Text: Binary integer / unsigned
      {
 	wxString bstr,hstr,xstr = "\%x";
	if (how.Width > 0)
	  {
	    int_stm.fill( '0' );
	    xstr =  "\%";
	    xstr.Append( wxString::Format( "%dx", how.Width ) );
	  }
	hstr = wxString::Format( xstr, value );
 	simp_hex_to_bin ( hstr, bstr );
	int_stm << bstr.c_str();
      }
      break;
    case OCTAL_RADIX:                // Text: Octal integer / unsigned
      int_stm << std::oct;
      break;
    case HEX_RADIX:                  // Text: Hexadecimal integer / unsigned
      if ( how.Width > 0 ) int_stm.fill( '0' );
      int_stm << std::hex;
      break;
      // case SCIENTIFIC_FORMAT:          // Text: Scientific float
      // case ENGINEERING_FORMAT:         // Text: Engineering format with units
      // case VARIABLE_WIDTH:            // Text: Variable width string
      // case FIXED_WIDTH:                // Text: Fixed width string
    case DECIMAL_RADIX:              // Text: Decimal integer / unsigned
    default : 
       int_stm << std::dec;
      break;
    }

  if ( how.Type != BINARY_RADIX )
    int_stm << value;
 
  if ( how.Type == BINARY_RADIX ) int_stm << "!b";   // for now, make these this way

  if ( how.Type == HEX_RADIX ) int_stm << "!h";   // for now, make these this way


  UnitsSettings settings(how);

  if ( !how.Units.empty() && settings.isCorrectUnit()) // SPR 146098. Added unit checking
    int_stm << how.Units;
  
  string = int_stm.str();
  return string;
}

wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, unsigned int value )
{ 
  std::ostringstream int_stm;

  if ( how.Width > 0 ) // Fixed width value or 0 for auto (Def: From UIPlotDefaults )
    {
       int_stm.width(how.Width); 
    }

  switch ( how.Type ) // PLOT_DISPLAY_TYPE
    {
    case BINARY_RADIX:               // Text: Binary integer / unsigned
      {
 	wxString bstr,hstr,xstr = "\%x";
	if (how.Width > 0)
	  {
	    int_stm.fill( '0' );
	    xstr =  "\%";
	    xstr.Append( wxString::Format( "%dx", how.Width ) );
	  }
	hstr = wxString::Format( xstr, value );
 	simp_hex_to_bin ( hstr, bstr );
	int_stm << bstr.c_str();
      }
      break;
    case OCTAL_RADIX:                // Text: Octal integer / unsigned
       int_stm << std::oct;
       break;
     case HEX_RADIX:                  // Text: Hexadecimal integer / unsigned
       if ( how.Width > 0 ) int_stm.fill( '0' );
       int_stm << std::hex;
       break;
      // case SCIENTIFIC_FORMAT:          // Text: Scientific float
      // case ENGINEERING_FORMAT:         // Text: Engineering format with units
      // case VARIABLE_WIDTH:            // Text: Variable width string
      // case FIXED_WIDTH:                // Text: Fixed width string
    case DECIMAL_RADIX:              // Text: Decimal integer / unsigned
    default : 
        int_stm << std::dec;
       break;
    }

  if ( how.Type != BINARY_RADIX )
    int_stm << value;

  if ( how.Type == BINARY_RADIX ) int_stm << "!b";   // for now, make these this way

  if ( how.Type == HEX_RADIX ) int_stm << "!h";   // for now, make these this way

  UnitsSettings settings(how);

  if ( !how.Units.empty() && settings.isCorrectUnit() )  // SPR 146098. Added unit checking
    int_stm << how.Units;
  
  string = int_stm.str();
  return string;
}

wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, double value  )
{ 
  std::ostringstream flt_stm;
  if ( how.Width > 0 ) // Fixed width value or 0 for auto (Def: From UIPlotDefaults )
    {
       flt_stm.width (how.Width); 
    }

  flt_stm.precision (how.Precision); // precision if applicable (Def:  From UIPlotDefaults )
   
  switch ( how.Type ) // PLOT_DISPLAY_TYPE
    {
//     case BINARY_RADIX:               // Text: Binary integer / unsigned
//     case OCTAL_RADIX:                // Text: Octal integer / unsigned
//        flt_stm << std::oct;
//        break;
//     case DECIMAL_RADIX:              // Text: Decimal integer / unsigned
//        flt_stm << std::dec;
//        break;
//     case HEX_RADIX:                  // Text: Hexadecimal integer / unsigned
//        flt_stm << std::hex;
//        break;
    case SCIENTIFIC_FORMAT:          // Text: Scientific float
      flt_stm.setf ( ios::scientific );
      break;
    default : 
    case ENGINEERING_FORMAT:         // Text: Engineering format with units
      flt_stm.setf ( ios::fixed | ios::showpoint );
      break;
      //case VARIABLE_WIDTH:            // Text: Variable width string
      //case FIXED_WIDTH:                // Text: Fixed width string
      //  break;
    }

  flt_stm << value;

  UnitsSettings settings(how);

  if ( !how.Units.empty() && settings.isCorrectUnit() )  // SPR 146098. Added unit checking
    flt_stm << how.Units;
  
  string = flt_stm.str();
  return string;
}

wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, bool value )
{
  std::ostringstream _stm;

  switch ( how.Type ) // PLOT_DISPLAY_TYPE
    {
    case VARIABLE_WIDTH: // Text: Variable width string
      _stm.setf ( ios::boolalpha );  // make the 0/1s be true/false
    default : 
      break;
    }

  _stm << value;

  UnitsSettings settings(how); // SPR 146098. Added unit checking
  if ( !how.Units.empty() && settings.isCorrectUnit()) // how.Units; // Unit string for axis (Def: "")
    _stm << how.Units;
  
  string = _stm.str();
  return string;
}

wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, StringS value )
{
    string = (const char *)value;
    return string;
}

wxString TextTable::formatter ( DAPlotDataConfig how, wxString &string, std::string value )
{
    string = value;
    return string;
}

int TextTable::GetAtlasDataString ( int atlas_num, int foldedindex, int coln, bool &issited, bool &isscalar, wxString &string )
{
    IdePlotView *viewx = GetSVView();  
    FlexiDataSource *mysites = NULL;
    if (viewx) mysites = viewx->GetSiteData();  // pointer to site data object
    //  IdeApplication *app = (IdeApplication *)wxTheApp;
    int sitex = -1;
    if ( mysites ) sitex = mysites->GetNthSite ( coln );

    issited = false;
    isscalar = false;

    if ( sitex < 1 || sitex > UTL::MAX_SUPPORTED_SITES )
    {
        string = "";
        return 1; // failed because of sites
    }

    if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() )
    {
        string = "";
        BasicVar var = m_atlas[atlas_num]->GetVar()->GetData();
        if ( var.Valid() )
        {
            SITE site = (SITE)sitex;
            int idx = m_atlas[atlas_num]->GetSlicedIndex(foldedindex); 
            int row = -1, col = -1, bank = -1;
            if (m_atlas[atlas_num]->FoldedToN ( m_atlas[atlas_num]->GetSlicedIndex(foldedindex), row, col, bank ) == 0)
            {
                SV_CONFIG config = var.GetConfig();
                isscalar = IsScalar(config);
                issited =  IsMultiSite(config);

                if (issited || coln == 1)
                    string = formatElement (m_atlas[atlas_num]->GetVar()->GetConfig(), var, site, row, col, bank);
            }
            return 0;
        }
    }
    string = "???";
    return 1; // failed because var is not in database
}


template <class T>
bool GetSVData (const BasicVar &var, int row, int col, int bank, T &value)
{
    bool rval = false;
    try
    {
        if ( var.GetType() != SV_PIN ) //special cases 
        {
            int ndim = 0, count1 = 0, count2 = 0, count3 = 0;
            UTL::SV_CONFIG cfg = UTL::SV_CONFIG_NONE;
            UTL::SV_TYPE type = UTL::SV_TYPE_NONE;
            if (!var.Valid() || !GetVarSetup(var,type,cfg,ndim,count1,count2,count3))
                throw std::runtime_error ("var invalid");

            const T *s=NULL, *e=NULL;
            UTL_SV_Helpers::GetPointers (var, s, e);

            if (row == SVDATA_MIN_VALUE)
            {
                const T * min_val = std::min_element (s, e);
                value = min_val ? *min_val : T();
            }
            else if (row == SVDATA_MAX_VALUE)
            {
                const T * max_val = std::max_element (s, e);
                value = max_val ? *max_val : T();
            }
            else
            {
                int index = 0;
                if (col != -1 && row != -1 && ndim == 2 && row < count1 && col < count2)
                    index = (col * count1) + row;
                else if (row != -1 && ndim == 1 && row < count1)
                    index = row;
                else if (ndim == 0)
                    index = 0;
                else
                    throw std::runtime_error ("SV does not match table configuration");

                if ((s + index) <= e)
                    value = s[index];
                else
                    throw std::runtime_error ("illegal index");
            }
            rval = true;
        }
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in GetSVData: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}

template <class T>
bool GetSVDataSite (const BasicVar &var, UTL::SITE site, int row, int col, int bank, T &value)
{
    bool rval = false;
    try
    {
        if (!var.Valid())
            throw runtime_error ("invalid var");

        SV_CONFIG config = var.GetConfig();
        SV_TYPE type = var.GetType();
        if ((config == SV_SCALAR_M && type != SV_PIN) || config == SV_ARRAY_M1D || config == SV_ARRAY_M2D ||
            config == SV_ARRAY_M3D || config == SV_LIST_M)
        {
            const utl_BasicVar *iVar =  UTL_SV_Helpers::GetPointer(var);
            const BasicVar *slaveVar = (iVar) ? iVar->GetSlaveVar(site) : NULL;
            if (slaveVar)
                rval = GetSVData (*slaveVar, row, col, bank, value);
            else
                throw runtime_error ("illegal site");
        }
        else
        {
            rval = GetSVData (var, row, col, bank, value);
        }
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in GetSVDataSite: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}


template <class T>
bool SetSVData (BasicVar &var, int row, int col, int bank, T value)
{
    bool rval = false;
    try
    {
        int ndim = 0, count1 = 0, count2 = 0, count3 = 0;
        UTL::SV_CONFIG cfg = UTL::SV_CONFIG_NONE;
        UTL::SV_TYPE type = UTL::SV_TYPE_NONE;
        if (!var.Valid() || !GetVarSetup(var,type,cfg,ndim,count1,count2,count3))
            throw std::runtime_error ("var invalid");

        T *s=NULL, *e=NULL;
        int index = 0;
        if (col != -1 && row != -1 && ndim == 2 && row < count1 && col < count2)
            index = (col * count1) + row;
        else if (row != -1 && ndim == 1 && row < count1)
            index = row;
        else if (ndim == 0)
            index = 0;
        else
            throw std::runtime_error ("SV does not match table configuration");

        UTL_SV_Helpers::GetPointers (var, s, e);
        if ((s + index) <= e)
            s[index] = value;
        else
            throw std::runtime_error ("illegal index");
        rval = true;
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in SetSVData: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}

template <class T>
bool SetSVDataSite (BasicVar &var, UTL::SITE site, int row, int col, int bank, T value)
{
    bool rval = false;
    try
    {
        if (!var.Valid())
            throw runtime_error ("invalid var");

        SV_CONFIG config = var.GetConfig();
        if (config == SV_SCALAR_M || config == SV_ARRAY_M1D || config == SV_ARRAY_M2D ||
            config == SV_ARRAY_M3D || config == SV_LIST_M)
        {
            utl_BasicVar *iVar =  UTL_SV_Helpers::GetPointer(var);
            BasicVar *slaveVar = (iVar) ? iVar->GetSlaveVar(site) : NULL;
            if (slaveVar)
                rval = SetSVData (*slaveVar, row, col, bank, value);
            else
                throw runtime_error ("illegal site");
        }
        else
        {
            rval = SetSVData (var, row, col, bank, value);
        }
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in SetSVDataSite: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}


//
// returns 0 on failure, 1 on success
//
bool TextTable::SetAtlasDataString ( int atlas_num, int foldedindex, int sheet_col, const wxString &str ) 
{
    bool rval = false;
    try
    {
        IdePlotView *viewx = GetSVView();  
        FlexiDataSource *mysites = NULL;
        if (viewx) mysites = viewx->GetSiteData();  // pointer to site data object
        UTL::SITE site = NO_SITES;
        if ( mysites ) site = (UTL::SITE)mysites->GetNthSite ( sheet_col );

        bool issited = false;
        bool isscalar = false;

        if ( site < 1 || site > UTL::MAX_SUPPORTED_SITES )
            throw std::runtime_error ("illegal site"); // failed because of sites

        if ( atlas_num < 0 || atlas_num >= m_atlas.GetCount() || m_atlas[atlas_num] == NULL )
            throw std::runtime_error ("invalid variable index"); // failed because of var index

        int base = 10;
        if ( str.Find( "!h" ) != wxNOT_FOUND ) base = 16; // use the base conversion abilities in wx...
        if ( str.Find( "!b" ) != wxNOT_FOUND ) base = 2;

        int row = -1, col = -1, bank = -1;
	m_atlas[atlas_num]->FoldedToN ( m_atlas[atlas_num]->GetSlicedIndex(foldedindex), row, col, bank );
        // get the basicvar, and start programming
        BasicVar var = m_atlas[atlas_num]->GetVar()->GetData();
        if ( !var.Valid() )
            throw runtime_error ("invalid BasicVar");

        bool varModified = false; // true if we successfully added our value to the SV
        switch (var.GetType())
        {
        case SV_BOOL: // does not implement SV_LIST_S, SV_LIST_M
            {
                bool value = boost::lexical_cast<bool>(str.c_str());
                varModified = SetSVDataSite (var, site, row, col, bank, value);
                break;
            }
        case SV_ENUM: // treat enums as ints for now
        case SV_INT:  
            {
                long value = TR_NO_INT;
                str.ToLong ( &value, base);
                varModified = SetSVDataSite (var, site, row, col, bank, (int)value);
                break;
            }
        case SV_UINT:
            {
                unsigned long value = TR_NO_INT;
                str.ToULong ( &value, base);
                varModified = SetSVDataSite (var, site, row, col, bank, (unsigned int)value);
                break;
            }

        case SV_FLOAT:
            {
                double value = TR_NO_FLOAT;
                str.ToDouble ( &value);
                varModified = SetSVDataSite (var, site, row, col, bank, value);
                break;
            }
        case SV_STRING:
            {
                // the primitive type for StringS is std::string, the primitive type for all
                // other String types is StringS.
                if (var.GetConfig() == SV_SCALAR_S)
                    varModified = SetSVDataSite (var, site, row, col, bank, string(str.c_str()));
                else
                    varModified = SetSVDataSite (var, site, row, col, bank, StringS(str.c_str()));
                break;
            }
        default: 
            throw std::runtime_error ("Cannot modify this SV type");
        }
        if (varModified)
        {
            m_atlas[atlas_num]->GetVar()->SetData(var);
            rval = true;
        }
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in TextTable::SetAtlasDataString: " << e.what();
        wxLogError (errmsg.str().c_str());
        rval = false;
    }

    return rval;
}

void TextTable::SetAtlasExpand ( int atlas_num, bool num ) 
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    m_atlas[atlas_num]->SetExpand(num);
}

bool TextTable::GetAtlasExpand( int atlas_num )
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    return m_atlas[atlas_num]->GetExpand();
  return 0;
}

// return var in atlas 
plot_element *TextTable::GetAtlasVar( int atlas_num )   
{
  if ( atlas_num >= 0 && atlas_num < m_atlas.GetCount() ) 
    return m_atlas[atlas_num]->GetVar();
  return NULL;
}

// which var are we in and which row 
int TextTable::InAtlas ( int rown, int &startingrow )  
{
  int rows = 0; // count up the rows in the atlas....
  int nn = 0, num = m_atlas.GetCount();
  for ( nn=0; nn<num; nn++ )
    {
      if ( m_atlas[nn]->GetMaxRows() != 0 ) // dont look at vars that are not in context...
	{ 
	  if ( rown >= rows && rown < rows + m_atlas[nn]->GetMaxRows() )
	    {
	      startingrow = rows;
	      return nn;
	    }
	}
      rows += m_atlas[nn]->GetMaxRows(); // next
    }
  return -1; // no var
}

void TextTable::ViewExpandAll()
{
  int nn = 0, num = m_atlas.GetCount();
  for ( nn=0; nn<num; nn++ )
    {
      SetAtlasExpand ( nn, true ); // the scalars really dont need this...
    }
  PrepareVarAtlas( false );
  GetView()->Refresh(); 
}

void TextTable::ViewCollapseAll()
{
  int nn = 0, num = m_atlas.GetCount();
  for ( nn=0; nn<num; nn++ )
    {
      SetAtlasExpand ( nn, false );
    }
  PrepareVarAtlas( false );
  GetView()->Refresh(); 
}
 
void TextTable::RefreshTable() 
{  
  PrepareVarAtlas( false );
   GetView()->Refresh(); // force redraw on grid???
}

void TextTable::Rebuild(bool redrawTable)
{
  ApplyColumnWidths();
  FlushCache();


  UpdateSheetRowsCols(wxSHEET_UpdateAll);		  
  
  if(redrawTable)
    {
      UnisonSheet *sheet = (UnisonSheet*)GetView();
      sheet->Refresh();

      // 140041 hnalband 2013-04-25
      // Recalc dimensions
      sheet->CalcWindowSizes();
    }
}

void TextTable::FlushCache()
{
  clearSpans();
  
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
    {
      cacheTable->Zap();
    }
}

void TextTable::clearSpans()  // clear all active spans
{
  if ( HasSpannedCells() )
    { 
      wxSheetSelection *spans = GetSpannedBlocks();
      if ( spans )
	{
	  int nn, num = sizeof (spans) / sizeof ( wxSheetSelection *);
	  for ( nn=0; nn<num; nn++)
	    {
	      spans[nn].Clear();
	    }
	  
	}
    }
}


int TextTable::GetNumberRows() 
{
  plot_proxy_object *myobj = GetPTObject();
  if ( myobj )
    {
      if ( myobj->NumVars() > 0 ) 
	{
	  int rows = 0; // count up the rows in the atlas....
	  int nn = 0, num = m_atlas.GetCount();
	  for ( nn=0; nn<num; nn++ )
	    {
	      rows += m_atlas[nn]->GetMaxRows();
	    }
	  return rows;
	}
    }
  return 0;
}

int TextTable::GetNumberCols() 
{
  int max_col = 10;

  IdePlotView *viewx = GetSVView();  
  FlexiDataSource *mysites = NULL;
  if (viewx) mysites = viewx->GetSiteData();  // pointer to site data object
  if ( mysites )
    { 
      max_col = 0;
      int nn = 0;
      wxString vsites;
      for ( nn=1; nn<mysites->GetNumberSites()+1; nn++)
	{
	  if ( mysites->GetPlotSite((SITE)nn) ) max_col++;
	}
      if ( max_col == 0 ) // dont be mean.
	max_col = 1;
    }
  return max_col + 1; // add one for the name column
}


void TextTable::SetValue( const wxSheetCoords& coords, const wxString &str ) 
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
  int cc = coords.GetCol();
  int rr = coords.GetRow();
  
  int myindex = -1, startingrow = -1;  // index of var in database, and its starting row.
  myindex = InAtlas ( rr, startingrow ); // check to see if there is a var segment on this row.
  
  wxString varname;
  bool arrayed = false;
  GetAtlasName ( myindex, arrayed, varname ); 
  if ( SetAtlasDataString ( myindex, (rr - startingrow - 1), cc, str ) == 1 ) // we made it thru
    {
      cacheTable->ZapCell (cc, rr); // redraw the relevant cell
      RefreshTable();  
    }

  if ( (rr-startingrow)-1 == -1 && arrayed ) // only set the slice on arrayed and expanded 
    {
      if ( GetAtlasExpand(myindex) )
	{
	  SetAtlasSlicerString( myindex, str );
	  RefreshTable();  
	}
    }
}

wxString TextTable::GetValue( const wxSheetCoords& coords ) 
{
  wxString mee = " ";
  TextAdapter * adapter = (TextAdapter *) GetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  wxSheet *sheet = GetView();
  
  // for the cell that is in edit mode, get the command line string
  if(IsEditMode(coords))
    return(GetString(coords));
  
  if( cacheTable && adapter ) // && (wxSheet::IsGridCell(coords) || (wxSheet::IsColLabelCell(coords)|| wxSheet::IsRowLabelCell(coords) )) )
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
	  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	  if ( cell == NULL )
	    {  // make cell is expected to work with the adapter, so send in the unconverted coordinates.
	      makeCell( coords.GetRow(), coords.GetCol() );
	      cell = cacheTable->GetCell( cache_row, cache_col );
	    }
	  
	  if(cell)
	    {
	      ev_ExprDisplayMode mode = getDisplayMode();
	      if(InCopyMode())
		{
		  mode = ev_ShowExpr; // override this
		}
	      return( wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
	    } 
	}
    }
  return(mee); 
}

// not used
wxSheetCellAttr TextTable::GetOrCreateAttr ( const wxSheetCoords &coords, wxSheetAttr_Type kind ) const
{
  wxFont fn = GetView()->GetFont(); // make the font smaller!! 
  int ps = fn.GetPointSize();
  fn.SetPointSize(ps - 3);

  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      aprov->GetAttr( coords, kind ).SetFont( fn );  // make the cell font smaller as per request
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

#define SMALLERFONT 2 // was 3

wxSheetCellAttr TextTable::GetAttr( const wxSheetCoords &coords, wxSheetAttr_Type kind ) 
{
  wxFont fn = GetView()->GetFont(); // make the font smaller!! 
  int ps = fn.GetPointSize();
  fn.SetPointSize(ps - SMALLERFONT );
  // fn.SetFamily ( wxFONTFAMILY_MODERN ); WARNING- this will not transform an existing font!
 
  wxFont myfn = wxFont( fn.GetPointSize(),   // create a refcounted new font to use
			wxFONTFAMILY_MODERN,
			wxFONTSTYLE_NORMAL,
			wxFONTWEIGHT_NORMAL );
  
  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      aprov->GetAttr(coords, kind).SetFont( myfn );  // make the cell font smaller as per request
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

// development -- turn off sheet editing until the entire system is in place
//#define NO_EDIT_SHEET_DATA  1

 
void TextTable::makeCell( int grid_row, int grid_col )  
{
  wxSheetCellBuilder builder(GetConfigAccess());
  CacheCellWx *cell = NULL;
  TextAdapter *adapter = GetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  const char **bitmap = NULL; // pointer to icon data if used
  bool myspan = false;

  if ( cacheTable == NULL || adapter == NULL ) return;

  IdePlotView *viewx = GetSVView();  
  //IdePlotDocument *ddoc = NULL;
  FlexiDataSource *mysites = NULL;
  if (viewx)
    {
      //ddoc = (IdePlotDocument*) viewx->GetDocument();
      mysites = viewx->GetSiteData();  // pointer to site data object
    }
  IdeApplication *app = (IdeApplication *)wxTheApp;

  int cache_row = adapter->SSRowToCache(grid_row);
  int cache_col = adapter->SSColToCache(grid_col);
  int obj_row = adapter->CacheRowToObj(cache_row);

  if( grid_col < -1 || grid_row < -1 ) return; // not in the sheet
 
  int dsite = -1; // site 
   
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
 
  if ( grid_row == -1 ) // do the header row -------------------------------------
    {
      if (grid_col == -1) 
	{
	  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup( "" ) )); // the corner cell - no text
	}
      else if (grid_col == 0) 
	{
	  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("Variable") ));  // var header cell
	}
      else
	{
	  if ( mysites ) dsite = mysites->GetNthSite ( grid_col );  // sites cells
	  // then the columns from app sites
	  if ( dsite > 0 && mysites )
	    {
	      wxString vsite = wxString::Format ( "Site %d %s", dsite, mysites->GetPlotSite((SITE)dsite)?"":"inactive" );
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup( vsite.c_str()) ));
	    }
	  else // something went wrong
	    {
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup( "...") ));
	    }
	}
    }
  else // do data area rows ------------------------------------------------------
    {
      int myindex = -1, startingrow = -1;  // index of var in database, and its starting row.
      myindex = InAtlas ( grid_row, startingrow ); // check to see if there is a var segment on this row.
      if ( grid_col == -1 ) //fast set, always blank
	{
	  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("") ));
	}
      else if ( grid_col == 0 && myindex > -1 ) // names of variables ------------------
	{
	  plot_element *varx = GetAtlasVar(myindex);
	  if ( varx )
	    {	
	      wxString varname;
	      bool arrayed = false;
	      GetAtlasName ( myindex, arrayed, varname ); 
	      if ( grid_row == startingrow ) // put the var name on the starting row
		{
 		  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(varname.c_str()) ));
		  builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
		  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
 		  if ( arrayed ) 
		    bitmap = GetAtlasExpand(myindex) ? sheet_tree_open : sheet_tree_close;
		}
	      else // its opened up array data, put in the array index(s) string
		{
		  wxString iname;
		  GetAtlasIndexString ( myindex, ( grid_row - startingrow) - 1, iname );
 		  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(iname.c_str()) ));
		  builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(1)); // left justify text
		  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
		  // builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
		}
	    }
 	}
      else if ( grid_col > 0 && myindex > -1 ) // data area of S and M variables  -----------------
	{
	  plot_element *varx = GetAtlasVar(myindex); 
	  if ( varx ) // do simp test to weed out possible exceptions, though it should never happen...
	    { 
	      wxString varstr; // string for var data cell
	      bool hassites = false; // does it have sites (M var)
	      bool hasscalar = false; // is it scalar (no arrays)
	      bool expanded = GetAtlasExpand(myindex); // expanded state for array row 
              bool editable = varx->GetVar()->Editable() && IsEditableType(varx->GetData().GetType());
	      bool row0 = ( grid_row == startingrow );
	      bool col1 = ( grid_col == 1 );
	      int got = GetAtlasDataString ( myindex, (grid_row - startingrow) - 1, grid_col, hassites, hasscalar, varstr);
	      if ( row0 && !hasscalar && !expanded ) // show array summary
		{
		  if ( ( col1 && !hassites) || hassites )
		    {
		      wxString astr;
		      if ( !GetAtlasSummaryString (myindex, grid_col, astr ) )
			builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(astr.c_str())));
		      else 
			builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("No Summary")));
		      
		      if (col1 && !hassites)
			{
			  int nc = GetNumberCols() - 1; 
			  const wxSheetBlock block( grid_row, grid_col, 1, nc );
			  SetCellSpan(block);  // and span this
			}
		    }
		  else // nada there, blank the string
		    {
			builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
		    }
		  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); // and you cant edit them -- makes them ro color
		}
	      else if ( row0 && col1 && !hasscalar && expanded ) // show array slice expr
		{
		  wxString slicer;
		  if ( !GetAtlasSlicerString ( myindex, slicer ) )
		    {
		      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(slicer.c_str())));
		      int nc = GetNumberCols() - 1; 
		      const wxSheetBlock block( grid_row, grid_col, 1, nc );
		      SetCellSpan(block);  // and span this
		    }
                  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
		}
	      else if ( row0 && !col1 && !hasscalar && expanded ) // cells after the slice expr
		{
		  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
		  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
		}
	      else  
		{
		  if ( col1 ) // exception 1st column
		    {
		      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(varstr.c_str())));
 		      if (hasscalar) // should need no further action...
			{
			  // only has one row
			  // scalar M var has data across sites
			  // scalar S var data always goes in the 1st column only ( doesnt matter what site it is )
			  if ( row0 && !hassites && grid_col == 1 ) 
			    {
			      int nc = GetNumberCols() - 1; 
			      const wxSheetBlock block( grid_row, grid_col, 1, nc );
			      SetCellSpan(block);  // span this
			      // myspan = true;
			    }
   			}
		      else //it is an array 
			{
 			}
                      if (!editable)
		      builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
		    }
		  else // other site 2..n columns
		    {
 		      if (hasscalar) 
			{
			  // scalar M var data follows sites
			  if (!hassites) // scalar S var, does not have data in other columns, gray out
			    {
			      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
			      //builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
			      // builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
			    }
			  else
			    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(varstr.c_str())));
  			}
		      else // arrayed data 
			{
 			  // expanded MS arrays put data in cols  
			  if ( !expanded ) // && !hassites ) // unexpanded MS arrays have no data in other cols
			    {
			      //builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
			      // builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
			      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
			    }
  			  else
 			    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(varstr.c_str())));
 			}
                      if (!editable)
		      builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
		    }
		  
		}
	    }
	  else // make it unused for now
	    {
 	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup( "" ) ));
	      builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
	    }
	}
    }
  cell = builder.MakeCacheCell();
  if (cell )
    cacheTable->SetCell(cell, cache_row, cache_col);
  
  if(cell && bitmap != NULL)
    {
      SheetTechCell *sheetTech = cell->GetSheetTechHandler();
      if(sheetTech == NULL){ return; /*we're done here*/}
      
      wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
      if(attr == NULL || !attr->HasRenderer()){ return; /*we're done here*/ }
      
      LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
      if(renderer)
	{
	  renderer->set_bitmap(bitmap);
	  renderer->set_offset(20);
	  attr->SetRenderer( renderer);
	}
    }
  if ( myspan )  // 6/1 put in custom Forever cell
    {
      SheetTechCell *sheetTech = cell->GetSheetTechHandler();
      if(sheetTech == NULL){ return; /*we're done here*/}
      
      wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
      if(attr == NULL || !attr->HasRenderer()){ return; /*we're done here*/ }
      
      ForeverRendererRefData *renderer = new ForeverRendererRefData;
      if(renderer)
	{
	  attr->SetRenderer( renderer );
	}
    }
}

void TextTable::ClearErrors () // reset errors from this sheet's flexiPanel
{
    TextSheet *sheet = (TextSheet*)GetView();
    flexiPanel *panel = (sheet) ? sheet->SeekPanel() : NULL;
    if (panel)
        panel->ClearErrors();
}

void TextTable::refreshView()   // look at object see if we need to refresh data
{
//   fprintf (stderr, "TextTable::refreshView() %X t=%d, lt=%d\n", 
//   	   m_object, (m_object) ? m_object->GetDisplayTransaction() : -1,  m_objtrans  );
  if (m_object && m_objtrans != m_object->GetDisplayTransaction() )   // and check the transaction count...
    {
      RefreshTable();
      m_objtrans = m_object->GetDisplayTransaction();
    }
  else if (m_object == NULL)
    {
      m_objtrans = 0;
    }
}

void TextTable::DebugDump ( const wxString &mess )
{
  wxLogMessage( wxT("TextTable::DebugDump() 0x%tX  %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_object=0x%tX, handle=%d, `%s` trans=%d"), 
		(uintptr_t)m_object, m_object?m_object->GetHandle():-1,  m_object?m_object->GetName().c_str():"(NULL)", m_objtrans );
  
} 














// =========================================================
//
//   TextSheet -- spreadsheet display of text mode plots 
//
// =========================================================
IMPLEMENT_CLASS( TextSheet, UnisonSheet )

BEGIN_EVENT_TABLE ( TextSheet, UnisonSheet )
  EVT_SHEET_CELL_LEFT_DOWN(wxID_ANY, TextSheet::OnSheetLeftClickEvent )
END_EVENT_TABLE ()


TextSheet::TextSheet(wxWindow *parent, 
		     wxWindowID id,
		     const wxPoint& pos,
		     const wxSize& size,
		     signed int style,
		     const wxString& name) 
  : UnisonSheet (parent,id,pos,size,style,name)
{
}

TextSheet::~TextSheet()
{
}

void TextSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  if( eventWindow == NULL ) return; 
  
  wxMenu menu;
  menu.Append( IDE_POPUP_SV_CLEAR, _T("Clear"));
  menu.Append( IDE_POPUP_SV_COPY, _T("Copy"));
  eventWindow->PopupMenu(&menu, pos.x, pos.y);
}


// gives back coords in sheet terms, need to convert to object terms
void TextSheet::OnSheetLeftClickEvent(wxSheetEvent& event) 
{
  TextTable* txtTable = (TextTable*)GetTable(); 
  if ( txtTable )
    {
      int myvar = -1, start = -1;
      myvar = txtTable->InAtlas ( event.GetCoords().GetRow(), start );
      if ( event.GetCoords().GetCol() == 0 && myvar > -1 && HasMouseCursorMode(LTX_CURSOR_HAND) ) // name of var
	{
	  int got = txtTable->GetAtlasExpand(myvar);
	  if ( got == -1 ) return; // we dont toggle scalars
	  if ( got == 0 ) got = 1; // toggle it
	  else  got = 0;
	  txtTable->SetAtlasExpand( myvar, got );
	  txtTable->PrepareVarAtlas( false );
	}
    }
}


flexiPanel *TextSheet::SeekPanel()  // returns parent flexiPanel
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() );  
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
	return (flexiPanel *)seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}






















