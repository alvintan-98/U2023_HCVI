// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Shery Ittoop
// Module: ss_datalog.cxx
// Created: Mar  13, 2001
// Description:
//     The datalog dialog box, with tabbed contents
//     EVX datalog installed

#include <tool_frames.hxx>
#include "util/ltx_trans_path.h"
#include "classlib/hstring.hxx"
#include "xclasslib/file_select.hxx"
#include "ss_streams_classes.hxx"
#include <Xm/PanedW.h>
#include <Xm/SeparatoG.h>
#include <Xm/Text.h>
#include <Xm/Frame.h>
#include <Xm/DialogS.h>

#include "include/ltxprint.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"
#include <program.hxx>
#include <streams.hxx>
#include <info.hxx>
#include <help.hxx>
#include <iostream>
#include <boost/algorithm/string/predicate.hpp>
#define MIN_COLS           1
#define MAX_VISIBLE_COLS   4

#define EXP_DISPLAY_MODE   0
#define VAL_DISPLAY_MODE   1

#define DEFAULT_MODE "Immediate"
#define DEFAULT_EXPR_STRING "(Default)"
#define DEFAULT_FILE_FREQ   "DlogFreq:Lot"
#define DEFAULT_SAMP_FREQ   "1"

typedef enum {
   RowDlogIndex = -1,
   RowDlogMethod,
   RowDlogMode,
   RowDlogType,
   RowEnableExp,
   RowSampleFreq, 
   RowTestID,
   RowFileFreq,
   RowDestinationStart,
   RowPrimaryFile,
   RowPrinterDest,
   RowDataviewerDest,
   RowSocketDest,
   RowAttributesStart,
   RowAttribute0,
   RowMax
} RowOrder;

static datalog_frame *dlog_table = NULL;
static Widget datalog_box = NULL;
static char* selected_dlogfunc = NULL;
static char* selected_printer = NULL;
static char* selected_dataviewer = NULL;
static SimpleInput* dv_name_input=NULL;
static char dv_client[MAXPATHLEN];
static SimpleInput* socket_name_input=NULL;
static Widget socket_path_input = NULL;
static Widget FSDialog = NULL;
static const char* default_name = "DataViewerDefault";
static EV_IO_TYPE input_io_type;
static Boolean ignore_value_change;

static Boolean unique_name(void* data, char* test);
static void client_name_verify(Widget,XtPointer, XmTextVerifyPtr);
static void file_ok(Widget, datalog_frame*, XmFileSelectionBoxCallbackStruct*);
static void new_client_name(void*,char*);

 
static void do_file_browse(Widget, XtPointer, XtPointer);

static const char * RowLabelList[] = {
       " ",
       " Datalog Method",
       " Mode",
       " Type",
       " Enable Expression ",
       " Sample Frequency ",
       " Test ID Filter",
       " File Frequency",
       " Destinations: ",
       "    File",
       "    Printer ",
       "    Dataviewer ",
       "    Socket "
       " Attributes: "
};

static const char * IndexStrings[] = {
       "Dlog0", "Dlog1", "Dlog2", "Dlog3", "Dlog4",
       "Dlog5", "Dlog6", "Dlog7", "Dlog8", "Dlog9"
};
 
enum DatalogButton {
      DatalogOK,
      DatalogApply,
      DatalogDismiss
};

// Contents of context-sensitive menu created in app_frame constructor
typedef enum {
         ContextDestinationLabel,  // 0
         ContextSep1,              // 1
         ContextNewDataviewer,     // 2
         ContextDfltDataviewer,    // 3
         ContextDataviewer,        // 4
         ContextPrinter,           // 5
         ContextSocket,            // 6
         ContextSocketPath,        // 7
         ContextRemove,            // 8
         ContextSep2,              // 9
         ContextEventLabel,        // 10
         ContextEndTest,           // 11
         ContextEndDevice          // 12
} ContextButton;  // For Destination Multimenu


static char stm_contents[1024];


int convertRowId(int row)
{
    // if this is a unison session OR the row is < the DlogType row, then 
    // the row matches the id so, just return it.    
#ifdef UNUSED_CADENCE
    if(g_session_type != EVX_CADENCE_SESSION_TYPE || row < RowDlogType)
    {
        return row;
    }
    // if this is an envision session AND the row >= to DlogType row, then
    // we need to bump the id since there is no RowDlogType in envision
    return row + 1;
#else
    return row;
#endif // UNUSED_CADENCE
}

int getAttributeRow()
{
#ifdef UNUSED_CADENCE
    if(g_session_type != EVX_CADENCE_SESSION_TYPE)
    {
        return RowAttribute0;
    }
    return RowAttribute0 - 1;
#else
    return RowAttribute0;
#endif // UNUSED_CADENCE
}

const char *getDefaultDlogFile()
{
#ifdef UNUSED_CADENCE
    return (g_session_type != EVX_CADENCE_SESSION_TYPE ?
            "${LTXHOME}/testers/${LTX_TESTER}/dlog/${ObjName}_${LotId}_${SublotId}_${WaferId}_${LotStartTime}${ILQASuffix}" : 
            "${LTXHOME}/testers/${LTX_TESTER}/dlog/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}");
#else
    return "${LTXHOME}/testers/${LTX_TESTER}/dlog/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}${ILQASuffix}";
#endif // UNUSED_CADENCE
}

 


// -h- const char* get_clean_name( const char * )
// support function to take apart printer#flush and just return 
// the printer name, if it has 'filename' remove the '' parts
const char* get_clean_name( const char *pstr)
{
  if ( pstr && pstr[0] != '\0' )
    {
      int len=0, nn=0;
      static char printer[2048];
      memset ( printer, '\0', sizeof(printer)); 
      
      if ( pstr[0] == '\'' )
	{
	  strcpy ( printer, &pstr[1] );  // copy string
	}
      else 
	strcpy ( printer, pstr );  // copy string
      
      len = strlen (printer);
      
      for ( nn=0; nn<len; nn++) // chop it, if necessary
	{
	  if ( printer[nn] == '#' ) printer[nn] = '\0';
	  if ( printer[nn] == '\'' ) printer[nn] = '\0';
	}

      return (const char *)printer;
    }
  return NULL;
}

//SPR162322
// -h- const char* get_clean_name1( const char * )
// support function to take apart printer#flush and just return 
// the printer name, if it has 'filename' remove the '' parts
const char* get_clean_name1( const char *pstr)
{
  if ( pstr && pstr[0] != '\0' )
    {
      int len=0, nn=0;
      static char printer[2048];
      memset ( printer, '\0', 2048 ); 
      
      if ( pstr[0] == '\'' )
	{
	  strcpy ( printer, &pstr[1] );  // copy string
	}
      else 
	strcpy ( printer, pstr );  // copy string
      
      len = strlen (printer);
      
      for ( nn=0; nn<len; nn++) // chop it, if necessary
	{
	  if ( printer[nn] == '#' ) printer[nn] = '\0';
	  if ( printer[nn] == '\'' ) printer[nn] = '\0';
	}

      return (const char *)printer;
    }
  return NULL;
}

// -h-  EV_IO_FLUSH get_printer_flush(const char * )
// support function to take apart printer#flush and just return the native flush type 
EV_IO_FLUSH get_printer_flush(const char *pstr)
{
  if ( pstr && pstr[0] != '\0' )
    {
      int nn = 0, len =0;
      len = strlen (pstr);
      for ( nn=0; nn<len; nn++ )
	if ( pstr[nn] == '#' ) break;
      
      if ( nn != len-1 ) // we found a '#' ...
	{
	  nn++; // get past '#'
	  if ( strcmp ( &pstr[nn], "End Of Test" ) == 0 ) return EV_IO_FLUSH_TEST;
	  if ( strcmp ( &pstr[nn], "None" ) == 0 ) return EV_IO_FLUSH_DUT;
	  if ( strcmp ( &pstr[nn], "End Of Wafer" ) == 0 ) return EV_IO_FLUSH_WAFER;
	  if ( strcmp ( &pstr[nn], "" ) == 0 ) return EV_IO_FLUSH_END;
	}
    }
  return EV_IO_FLUSH_END; // default return
}

// -h- long unsigned int dlog_to_enum ( int )
// support function to convert column to dlog bit field
unsigned int dlog_to_enum ( int num )  
{
  if ( num == 0 ) return DLUSER0;
  if ( num == 1 ) return DLUSER1;
  if ( num == 2 ) return DLUSER2;
  if ( num == 3 ) return DLUSER3;
  if ( num == 4 ) return DLUSER4;
  if ( num == 5 ) return DLUSER5;
  if ( num == 6 ) return DLUSER6;
  if ( num == 7 ) return DLUSER7;
  if ( num == 8 ) return DLUSER8;
  if ( num == 9 ) return DLUSER9;
  return DFLT_STRM;
}



// -h- column_datalog::column_datalog()
// a cache to collect user changes
column_datalog::column_datalog() :
  dlog_num(-1)
{
    set_num_dl_attributes(0);
}

column_datalog::~column_datalog()
{
}

int column_datalog::get_num_rows() const
{
    return (getAttributeRow() + num_dl_attributes);
}

// -h- void column_datalog::set_dlog_num ( int ) 
// which dlogN it is, where N = 0..9
void column_datalog::set_dlog_num ( int num )
{
  dlog_num = num;
}    

// -h- int column_datalog::get_dlog_num()
// returns which dlogN it is.
int column_datalog::get_dlog_num()
{
  return dlog_num;
}    

// -h- void column_datalog::change_string ( int, char * )
// User enters a new value, flags is set, the string is cached.
void column_datalog::change_string ( int row, char *str )
{
  set_string ( row, str, VAL_DISPLAY_MODE ); // set both value and expr string caches
  set_string ( row, str, EXP_DISPLAY_MODE );
  set_flag ( row, EVM_FLAG_USER ); // mark that the user has changed this value
}

std::string column_datalog::getDataLogMethodName()
{
    return e_strings[0];
}

// -h- void column_datalog::set_string ( int, char *, int ) 
// the system sets the string without setting the user changed flag
void column_datalog::set_string ( int row, const char *str, int dmode ) 
{
  if ( row >= 0 && row < get_num_rows() ) // in range?
    {

      if ( dmode == VAL_DISPLAY_MODE )
	{
          v_strings[row] = (str) ? str : std::string();
	}
      if ( dmode == EXP_DISPLAY_MODE )
	{
          e_strings[row] = (str) ? str : std::string();
	}
    }
}

// -h- void column_datalog::set_flag ( int, char )  
// flag control for the rows in the upper part of the sheet
// 'N' = nothing has touched the string yet.
// 'U' = the user has changed the string, to be propagated on Apply or Ok
// 'D' = the system datalog has provided this string, user can override it// 0 == system value
// 'E' = an evxio client has provided this string, user can override it
// NOTE : we are using flag[6] for the (invisible) socketpath
void column_datalog::set_flag ( int row, char flagx )  
{
  if ( row >=0 && row < (int)flags.size() ) // in range?
    {
      flags[row] = flagx;
    }
}

// -h- const char *column_datalog::get_string ( int, int )    
// return string for the row, fully cached, will return the user
// changed value or a system value, depending on conditions.
const char *column_datalog::get_string ( int row, int dmode )   
{
  int col = get_dlog_num(); // note we need a lookup for DlogN
  
  if ( col > -1 && row == RowDlogIndex ) // we have a valid dlog
    {
      if (col == 0) return "Dlog0";
      if (col == 1) return "Dlog1";
      if (col == 2) return "Dlog2";
      if (col == 3) return "Dlog3";
      if (col == 4) return "Dlog4";
      if (col == 5) return "Dlog5";
      if (col == 6) return "Dlog6";
      if (col == 7) return "Dlog7";
      if (col == 8) return "Dlog8";
      if (col == 9) return "Dlog9";
    }

  int rowId = convertRowId(row);
  if ( row >= -1 && row < get_num_rows() && col > -1 ) // in range?
    {
      if ( get_flag(row) == EVM_FLAG_NONE     // this data has not been changed
	   || get_flag(row) == EVM_FLAG_DLOG  // so use existing values from the system
	   || get_flag(row) == EVM_FLAG_EVXIO 
	   ) 
	{
	  if ( col > -1 ) // we have a valid dlog
	    {
	      switch ( rowId )
		{
		case RowDlogIndex:  // i.e. DlogN 
		  break;
		case RowDlogMethod: // Datalog Method - it hides in either the imm or buff exprs!
		  {
		    if ( get_str(row,dmode) ) return get_str(row,dmode); // fast cache
		    
		    const char *buf = program->getDatalogString(col, DL_BUFF_COL, dmode);
		    if ( buf && buf[0] != '\0' ) 
		      set_string ( row, buf, dmode );
		    const char *imm = program->getDatalogString(col, DL_IMM_COL, dmode );
 		    if ( imm && imm[0] != '\0' ) 
		      set_string (row, imm, dmode);
		    
		    return get_str(row,dmode); // fast cache
		  }
		case RowDlogMode: // Mode 
		  {
		    if ( get_str(row,dmode) ) return get_str(row,dmode); // fast cache
		    
		    const char *buf = program->getDatalogString(col, DL_BUFF_COL, dmode );
		    if ( buf && buf[0] != '\0' ) 
		      set_string ( row, "Buffered",dmode ); 
		    const char *imm = program->getDatalogString(col, DL_IMM_COL, dmode );
 		    if ( imm && imm[0] != '\0' ) 
		      set_string ( row, "Immediate",dmode );
		    
		    return get_str( row,dmode ); // fast cache
		  }
          case RowDlogType: // Type  
             {
               if ( get_str(row,dmode) ) return get_str(row,dmode); // fast cache

               const char *buf = program->getDatalogType(col);
               if ( buf && buf[0] != '\0' ) 
                 set_string ( row, buf,dmode ); 
               else
                   set_string ( row, "Production",dmode ); 

               return get_str( row,dmode ); // fast cache
		  }
		case RowEnableExp:  // Enable Expression
		  {
		    if ( get_str( row,dmode ) ) return get_str( row,dmode ); // fast cache
		    const char *ena = program->getDatalogString(col, DL_EXP_COL, dmode );
		    if ( ena == NULL || (ena && ena[0] == '\0') ) 
		      set_string ( row, DEFAULT_EXPR_STRING,dmode ); ///pffft this is a GREAT idea ... NOT
		    else set_string ( row, (char*)ena,dmode  );
		    
		    return get_str( row,dmode ); // fast cache
		  }
		case RowSampleFreq: // Sample Frequency
		  {
		    if ( get_str( row,dmode ) ) return get_str( row,dmode ); // fast cache
		    set_string ( row, program->getSampleFreqForStream (col),dmode  );
		    return get_str( row,dmode ); // fast cache
		  }
		case RowTestID:     // Test ID Filter
		  {
		    if ( get_str( row,dmode) ) return get_str( row,dmode ); // fast cache
		    set_string ( row, program->getTestIdForStream(col, dmode),dmode );
		    return get_str(row,dmode ); // fast cache
		  }
		case RowFileFreq:   // File Frequency
		  {
		    if ( get_str( row,dmode ) ) return get_str( row,dmode ); // fast cache
		    set_string (  row, program->getDatalogFileFreq(col, dmode),dmode );
		    return get_str( row,dmode ); // fast cache
		  }
		
		case RowDestinationStart: return NULL; // Destinations label - yields no data
		  
		  // the next section is the evxio routing of datalog selections 
		case RowPrimaryFile: // File
		  {
            int vmode = VAL_DISPLAY_MODE; // 118491 02-21-2008 AE - fake it out
		    if ( get_str( row,vmode ) ) return get_str( row,vmode ); // fast cache
		    set_string ( row, program->getDatalogFileDestination(col, vmode),vmode );
		    return get_str( row,vmode ); // fast cache

		  }
		case RowPrinterDest: // Printer
		  return get_str( row,dmode ); // fast cache
		case RowDataviewerDest: // Dataviewers
		  return get_str( row,dmode ); // fast cache
		case RowSocketDest: // Socket
		  return get_str( row,dmode ); // fast cache
              case RowAttributesStart: return NULL; // Destinations label - yields no data
              default:
                    {
                        int vmode = VAL_DISPLAY_MODE; // 118491 02-21-2008 AE - fake it out
                        if ( get_str( row,vmode ) ) return get_str( row, vmode ); // fast cache
                        int attribute = row - getAttributeRow();
                        if (attribute < num_dl_attributes)
                        {
                            set_string( row, program->getDlogAttributeString(col, attribute) , vmode );
                            return get_str( row, vmode );
                        }
                        return NULL;
                    }
		} 
	    }
	  // else we are an empty row
	}
      else // the data has been changed by the user
	{
	  if ( row >= 0 && row < (int)v_strings.size() )
	    {
	      if (rowId == RowDestinationStart || rowId == RowAttributesStart ) // dont use this slot as a string
		return NULL;
	      
	      return v_strings[row].c_str(); // return changed string, only uses value string until comitted
	    }
	}
    } // else row out of range
  return NULL;
}

// -h- const char *column_datalog::get_socketpath() 
// get_string wont return this, so make an exception method.
const char *column_datalog::get_socketpath()
{
  return get_str(RowDestinationStart, VAL_DISPLAY_MODE);
}

// -h- const char *column_datalog::get_str ( int, int ) 
// return string for the row -- for internal use only.
const char *column_datalog::get_str ( int row, int dmode )
{
    const char *rval = NULL;
  if ( row >= 0 ) // in range?
    {
      /// RowDestinationStart is the socketpath...
      if (dmode == VAL_DISPLAY_MODE && row < (int)v_strings.size() && !v_strings[row].empty())  // value mode, user changed cache
	rval = v_strings[row].c_str();
      if (dmode == EXP_DISPLAY_MODE  && row < (int)e_strings.size() && !e_strings[row].empty())  // expr mode cache
	rval = e_strings[row].c_str();
  }
  return rval;
}

// -h- char column_datalog::get_flag ( int )
// get the flag state for the row
// NOTE: we are using RowDestinationStart as the
// flag for the state of the socketpath string
char column_datalog::get_flag ( int row )
{
  if ( row >=0 && row < (int)flags.size() ) // in range?
    {
      return flags[row];
    }
  return (char)0;
}

// -h- void column_datalog::clear_flags()
// clears all the flags, resets all strings back to NULL.
void column_datalog::clear_flags()
{
    fill (v_strings.begin(), v_strings.end(), std::string());
    fill (e_strings.begin(), e_strings.end(), std::string());
    fill (flags.begin(), flags.end(), EVM_FLAG_NONE);
}

void column_datalog::set_num_dl_attributes(int value)
{
    num_dl_attributes = value;
    int size = get_num_rows();
    v_strings.resize (size);
    e_strings.resize (size);
    flags.resize (size, EVM_FLAG_NONE);
}

// -h- column_datalog::apply_changes()
// walks all the rows and sends the changed values on to 
// the datalog and evxio routing
void column_datalog::apply_changes()
{
  int dlogn = get_dlog_num(); // note we need a lookup for DlogN
  if ( dlogn < 0 ) return;

  if ( flags[RowDlogMethod] == EVM_FLAG_USER ) // the method has been changed
    {
       if ( get_str(RowDlogMethod, VAL_DISPLAY_MODE) == NULL ) // we removed the method
	{
	  program->setDatalogString( dlogn, DL_BUFF_COL, NULL ); // reset all values
	  program->setDatalogString( dlogn, DL_IMM_COL, NULL );
      program->setDatalogType( dlogn, NULL);
	  program->setDatalogString( dlogn, DL_EXP_COL, NULL );
	  program->setSampleFreqForStream( dlogn, NULL ); 
	  program->setTestIdForStream( dlogn, NULL ); 
	  program->setDatalogFileFreq( dlogn, NULL ); 
	  program->setDatalogFileDestination(dlogn, NULL );
	  set_dlog_num (-1); // and blind the data source
          set_num_dl_attributes (0);
	}
      else // put in the new method 
	{
	  if ( flags[RowDlogMode] == EVM_FLAG_USER ) //check if immediate/buffered has changed
	    {
	      const char *way = get_string(RowDlogMode, VAL_DISPLAY_MODE);
 	      if (way && (way[0] == 'I' || way[0] == 'i') ) // either its an IMM or else we default to buffered
		{ 
		  program->setDatalogString( dlogn, DL_IMM_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
		  program->setDatalogString( dlogn, DL_BUFF_COL, NULL );
 		}
	      else
		{
		  program->setDatalogString( dlogn, DL_BUFF_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
		  program->setDatalogString( dlogn, DL_IMM_COL, NULL );
		}
	    }	  
	  else // follow the old setting, if any
	    {
	      const char *buf = program->getDatalogString( dlogn, DL_BUFF_COL, VAL_DISPLAY_MODE );
	      if ( buf && buf[0] != '\0' ) // not empty, were set to "BUFFERED"
		program->setDatalogString( dlogn, DL_BUFF_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
	      const char *imm = program->getDatalogString( dlogn, DL_IMM_COL, VAL_DISPLAY_MODE );
	      if ( imm && imm[0] != '\0' )  // not empty, were set to "IMMEDIATE"
		program->setDatalogString( dlogn, DL_IMM_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
	    }
          set_num_dl_attributes (program->getNumDatalogAttributes ( dlogn ));
      }
    }
  

  // note that the RowDlogMethod name is fetched via get_string() instead of get_str()
  // because the user may not have change the method, just the mode, and get_str
  // only returns the changed string.
  if ( flags[RowDlogMode] == EVM_FLAG_USER ) //check if immediate/buffered has changed
    {
      const char *way = get_str(RowDlogMode, VAL_DISPLAY_MODE);     
      if ( way && (way[0] == 'I' || way[0] == 'i') ) // either its an IMM or else we default to buffered
	{  // set the new string before nulling old one, else no work.
	  program->setDatalogString( dlogn, DL_IMM_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
	  program->setDatalogString( dlogn, DL_BUFF_COL, NULL ); 
 	}
      else
	{
	  program->setDatalogString( dlogn, DL_BUFF_COL, get_string(RowDlogMethod, VAL_DISPLAY_MODE) );
	  program->setDatalogString( dlogn, DL_IMM_COL, NULL );
  	}
    }	  
  
  if ( flags[RowDlogType] == EVM_FLAG_USER )
  {
      program->setDatalogType(dlogn, get_str(RowDlogType, VAL_DISPLAY_MODE));
  }
  
  if ( flags[RowEnableExp] == EVM_FLAG_USER ) // the RowEnable has changed
    {
      const char *ena = get_str(RowEnableExp, VAL_DISPLAY_MODE);
      if ( ena && ena[0] != '\0' )
	{
	  if ( strcmp ( ena, DEFAULT_EXPR_STRING ) == 0 ) // DO NOT PASS THIS ONTO A REAL EXPR!
	    program->setDatalogString( dlogn, DL_EXP_COL, NULL ); // pass it NULL instead.
	  else 
	    program->setDatalogString( dlogn, DL_EXP_COL, get_str(RowEnableExp, VAL_DISPLAY_MODE) );
	}
    }

  if ( flags[RowSampleFreq] == EVM_FLAG_USER ) // the Sample Freq has changed
    {
      program->setSampleFreqForStream( dlogn, get_str( RowSampleFreq, VAL_DISPLAY_MODE ) ); 
    }
  
  if ( flags[RowTestID] == EVM_FLAG_USER ) // the TestID has changed
    {
      program->setTestIdForStream( dlogn, get_str( RowTestID, VAL_DISPLAY_MODE ) ); 
    }
  
  if ( flags[RowFileFreq] == EVM_FLAG_USER ) // the File Freq has changed
    {
      program->setDatalogFileFreq( dlogn, get_str( RowFileFreq, VAL_DISPLAY_MODE) ); 
    }

  if ( flags[RowPrimaryFile] == EVM_FLAG_USER ) // the Primary File has changed
    {
      program->setDatalogFileDestination(dlogn, get_str( RowPrimaryFile, VAL_DISPLAY_MODE ) );
    }
  for (int row = getAttributeRow(); row < get_num_rows(); row++)
  {
      if ( row < (int)flags.size() && flags[row] == EVM_FLAG_USER ) // Dlog attribute has changed
      {
            try
            {
                std::string stringValue = get_str (row, VAL_DISPLAY_MODE); // possible exception thrown here
                std::string attribValue = stringValue.substr (stringValue.find_last_of (':'));
                int attribIndex = row-getAttributeRow();
                if (attribIndex < num_dl_attributes)
                {
                    if (attribValue == ":Enabled")
                        program->setDlogAttribute ( dlogn, attribIndex, true);
                    else if (attribValue == ":Disabled")
                        program->setDlogAttribute ( dlogn, attribIndex, false);
                }
            }
            catch ( ... )
            {
            }
      }
  }
  clear_flags(); // wipe the flags and string caches

  // look at the evxio routing -- doing this in CommitChangedValues()
  //   if ( flags[RowPrinterDest] == EVM_FLAG_USER ) // the Printer has changed
  //   if ( flags[RowDataviewerDest] == EVM_FLAG_USER ) // the Dataviewer has changed
  //   if ( flags[RowSocketDest] == EVM_FLAG_USER ) // the Socket has changed
}


// -h- int column_datalog::has_change()
// returns true if any data in this column has changed.
int column_datalog::has_change()
{
  for (int nn = 0; nn < (int)flags.size(); nn++)
    if ( flags[nn] == EVM_FLAG_USER ) return True;
  return False;
}

struct RowOrderNIOType {
      RowOrderNIOType( RowOrder the_order, EV_IO_TYPE the_type )
         : my_order( the_order ),
           my_type( the_type )
      {}

      RowOrder    my_order;
      EV_IO_TYPE  my_type;
};

RowOrderNIOType rowOrderIOType[] = { RowOrderNIOType( RowPrimaryFile, EV_IO_TYPE_FILE ),
                                     RowOrderNIOType( RowPrinterDest, EV_IO_TYPE_PRINTER ),
                                     RowOrderNIOType( RowDataviewerDest, EV_IO_TYPE_DATAVIEWER ),
                                     RowOrderNIOType( RowSocketDest, EV_IO_TYPE_SOCKET ),
                                     RowOrderNIOType( RowDlogIndex, EV_IO_TYPE_BEGIN ) }; // must be last item

bool column_datalog::unload( int the_dlog_row )
{
   for( int ii = 0; rowOrderIOType[ii].my_order != RowDlogIndex; ii++ )
   {
      const char* str = get_string( rowOrderIOType[ii].my_order );
      if( dlog_table && str && str[0] )
         dlog_table->add_client_list( EVM_REMOVE_CLIENTS,
                                      str,
                                      rowOrderIOType[ii].my_type,
                                      EV_IO_FLUSH_BEGIN,
                                      dlog_to_enum( the_dlog_row ),
                                      ( ( rowOrderIOType[ii].my_order == RowSocketDest )
                                        ? get_socketpath()
                                        : NULL ));
   }
   clear_flags();
   return true;
}

//------------------------------------------------------------------------------
// -h- datalog_frame::buttons_sensitive ()
// have conditions changed? do button shading
void datalog_frame::buttons_sensitive ()
{
  Boolean haschange = False;
  
   // spreadsheet changes?
  for ( int nn=0; nn < NUM_DLS; nn++ )
      if ( dlogs[nn].has_change() )
          haschange = True;

  // toggle changes?
  if ( testsummary_flag) haschange = True;
  if ( funcfail_flag) haschange = True;
  if ( scanfail_flag) haschange = True;
  if ( haschange == True ) modified_program = True; // everything ends up in the testprog

  // OK button : Turns on if changed need to be applied.
  if ( b_box->children[0] )
    XtSetSensitive( b_box->children[0], haschange );

  // Apply button : Turns on if changes need to be applied.      
  if ( b_box->children[1] ) 
    XtSetSensitive( b_box->children[1], haschange );

  // if we gray the dismiss, we cant abort the operation once its started.
  // if ( b_box->children[3] ) XtSetSensitive( b_box->children[3], !haschange ); //dismiss
}


// -h- datalog_frame::UpdateClientList()
// Update the local client list to reflect any changes in the evxio client table...
void datalog_frame::UpdateClientList()
{
  char clientName[MAX_CLIENT_NAME+1];
  EV_IO_TYPE io_type;
  EV_IO_FLUSH io_flush;
  EVXA_ULONG streams = 0;
  char socket_cmd[MAXPATHLEN];
  EVXAStatus status;
  int NumClients = testhead->getNumClients();
  int nn=0, ii=0;
  int dlog=0; // 101434

  clear_client_list(EVM_REMOTE_CLIENTS); // clear it, we'll fill it again
  
   for ( nn = 0; nn<NumClients; nn++)  // examine clients in evxio-land
    {
      testhead->clearStatus();
      memset( clientName, 0, MAX_CLIENT_NAME ); // clear name
      status = testhead->getClient(nn,
				   clientName, 
				   &io_type,
				   &io_flush,
				   &streams,
				   socket_cmd);
      
      if (status != EVXA::OK)
	{
	  errMgr->issue(ERR_ERROR,
			"Getting information about client %d of %d :"
			" \n %s", nn+1, NumClients, 
			testhead->getStatusBuffer());
	  testhead->clearStatus();
	}
      else
	{
	  for ( dlog=0; dlog<NUM_DLS; dlog++ ) //  101434 see what dlogs this client is attached to.
	    {
	      if ( streams & dlog_to_enum(dlog) )
		{
		  if ( io_type == EV_IO_TYPE_FILE ) // go fetch the real expression for the filename
		    {
		      strcpy ( clientName, program->getDatalogFileDestination( dlog, EVX_SHOW_EXPRESSION ) );
		    }
		  
		  add_client_list( EVM_REMOTE_CLIENTS, clientName, io_type, io_flush, streams, socket_cmd );
		  
/********	   
fprintf ( stderr, "read evxio, Client %d=%s\n", nn, clientName );
fprintf ( stderr, "\tIOT=0x%x %s\n", io_type, ioilizer(io_type) );
fprintf ( stderr, "\tIOF=0x%x %s\n", io_flush, flushilizer(io_flush) );
fprintf ( stderr, "\tstreams=0x%x %s\n", streams, streamilizer(streams));
fprintf ( stderr, "\tsock=`%s`\n", socket_cmd );
********/
		  
		  //decode out stream for DLUSER0-DLUSER9
		  init_edlog ( dlog, io_type, io_flush, clientName, socket_cmd );
		}
	    }
	}
    }
}


// -h- void datalog_frame::UpdateToggleButtons()
// called during map function, transfers values from the system 
// to the toggles (and text) in the datalog dialog box
void datalog_frame::UpdateToggleButtons()
{
  if (FuncFailCount == NULL || TestSummaryToggle == NULL || ScanFailCount == NULL) return;

  const char *option_expr = program->getExpression("TestProgData.CollectTestSummaryInfo", EVX_SHOW_VALUE);
  if (option_expr && strcmp(option_expr, "TRUE") == 0)
    XmToggleButtonSetState( TestSummaryToggle,True,False);
  else
    XmToggleButtonSetState( TestSummaryToggle,False,False);
  
  // this text widget ALWAYS fires off it's callback when it gets it's data set. So
  // we have to remove the callback, and reinstall after were done setting the data.
  if (program->getFunctionFailcount() )
    {
      XtRemoveCallback( FuncFailCount, XmNvalueChangedCallback,
			(XtCallbackProc)datalog_frame::do_options_changed_cb, (XtPointer)dlog_table); 
      XmTextFieldSetString( FuncFailCount, (char*)program->getFunctionFailcount() );
      XtAddCallback ( FuncFailCount, XmNvalueChangedCallback,
		      (XtCallbackProc)datalog_frame::do_options_changed_cb,(XtPointer)dlog_table);
    }

  if (program->getScanFailcount() )
    {
      XtRemoveCallback( ScanFailCount, XmNvalueChangedCallback,
			(XtCallbackProc)datalog_frame::do_options_changed_cb, (XtPointer)dlog_table); 
      XmTextFieldSetString( ScanFailCount, (char*)program->getScanFailcount() );
      XtAddCallback ( ScanFailCount, XmNvalueChangedCallback,
		      (XtCallbackProc)datalog_frame::do_options_changed_cb,(XtPointer)dlog_table);
    }
}


// -h- void datalog_frame::CommitToggleButtons()
// examines the state of the datalog dialog box toggles and
// propagates them into the system if changed.
void datalog_frame::CommitToggleButtons()
{
  // none of the buttons were changed.
  if (!(testsummary_flag || funcfail_flag || scanfail_flag))
     return;
  else
    modified_program = True;

  const char *value = "";
  EVXAStatus stat;
  Boolean TestSummaryInfo = False;
  
  if (funcfail_flag) // did button change ??? (dont care which state ...)
  {
     value = (const char*)XmTextFieldGetString(FuncFailCount);
     stat = program->setFunctionFailcount(value);
     XtFree ((char*)value);
     funcfail_flag = False; // reset flag
  }

  if (scanfail_flag) // did button change ??? (dont care which state ...)
  {
     value = (const char*)XmTextFieldGetString(ScanFailCount);
     stat = program->setScanFailcount(value);
     XtFree ((char*)value);
     scanfail_flag = False; // reset flag
  }

  if (testsummary_flag)
    {
      TestSummaryInfo = XmToggleButtonGetState(TestSummaryToggle);
      if (TestSummaryInfo == True)
        stat = program->setExpression("TestProgData.CollectTestSummaryInfo", "TRUE");
      else stat = program->setExpression("TestProgData.CollectTestSummaryInfo", "FALSE");
      testsummary_flag = False;
    }
}

// -h- void datalog_frame::unload() 
// clear clients and datalog setup on test prog unload.
void datalog_frame::unload() 
{
  const char* gotstr = NULL;
  int nn=0, ii=0, rclient=0;
  int jj=0, reused = False, xclient = -1;
  EVXAStatus status;
  unsigned int streamx = 0;
  
  clear_client_list(EVM_REMOVE_CLIENTS);
  
  // sift thru spreadsheet and see whats there to remove
  for ( nn=0; nn<NUM_DLS; nn++ ) // check all dlogs
     dlogs[nn].unload( nn );
  
  // count up usages
  for ( rclient=0; rclient <NUM_CLIENTS; rclient++ ) // find number of clients to unset
    if ( remove[rclient].name == NULL ) break; // found 1st unused slot
 
  for ( nn=0; nn<rclient; nn++ ) // loop thru clients and remove them.
    {
      testhead->clearStatus(); // see if the client exists
      xclient = testhead->checkForClient ( (char*)get_clean_name(remove[nn].name), remove[nn].iot );
      status = testhead->getStatus();
      if ( xclient != 0 && status == EVXA::OK ) // its there ( and we got good status )
	{
	  testhead->clearStatus(); // clear status, and send a 0 to the routing... 
	  status = testhead->setStreams ( (char*)get_clean_name(remove[nn].name), remove[nn].iot, 0 ); 
	  if ( status == EVXA::OK ) // disabled client
	    {
	      if ( remove[nn].iot != EV_IO_TYPE_FILE ) // exception for file iotype, it is handled elsewhere
		{
		  program->clearStatus(); // remove the offending client
		  status = program->delClient((char*)get_clean_name(remove[nn].name), remove[nn].iot ); 
		  if ( status != EVXA::OK ) // the client didnt want to go... 
		    {
		      errMgr->issue(ERR_ERROR,
				    "Closing client \"%s\":\n   %s",
				    remove[nn].name,
				    program->getStatusBuffer());
		    }
		}
	    }
	}
    }

  // oh great, this function gets called twice on program unload...
  // we'll gate this to avoid more traffic in evxa land.
  if (rclient > 0 )
    for ( nn=0; nn<NUM_DLS; nn++ ) // set datalog info back to nominal settings
      {
	program->setDatalogString( nn, DL_BUFF_COL, NULL ); // reset all values
	program->setDatalogString( nn, DL_IMM_COL, NULL );
	program->setDatalogString( nn, DL_EXP_COL, NULL );
	program->setSampleFreqForStream( nn, NULL ); 
	program->setTestIdForStream( nn, NULL ); 
	program->setDatalogFileFreq( nn, NULL ); 
	program->setDatalogFileDestination(nn, NULL );
      }

}

#define MESSSZ 32   // make strings more persistant 149678
// -h- Boolean datalog_frame::CommitChangedValues()
// this gets called when the user presses Ok or Apply in
// the Datalog Setup dialog box
Boolean datalog_frame::CommitChangedValues()
{
  const char* tmpStr = NULL;
  //  Begin nag
  int row = 0,col = 0;
  Boolean flag = False;
  char label1[MESSSZ];
  char label2[MESSSZ];
  int numCol = getAppCols();
  char buf[MESSSZ];
  char* new_name=NULL;

  memset( label1, 0, sizeof(label1));  // init strings 149678
  memset( label2, 0, sizeof(label2));
  memset( buf, 0, sizeof(buf));
  sprintf ( label1, "%s", "OK"); // make strings more persistant 149678
  sprintf ( label2, "%s", "Cancel");

  for ( col = 0; col< numCol-1; col++)
  {
    for (row = RowPrimaryFile; row <= RowSocketDest; row++)
    {
      tmpStr = (const char*) get_object_string(row, col, VAL_DISPLAY_MODE, 1);
      if (tmpStr && strlen(tmpStr))
        flag = True;
	}
    if (!flag)
    {
      tmpStr = (const char*)get_object_string( RowDlogMethod, col, VAL_DISPLAY_MODE, 1); 
      if (tmpStr && strlen(tmpStr) && !boost::algorithm::ends_with(tmpStr,":Stream"))
      {
          sprintf(buf, "Dlog%d", col);  // make message clearer 101434 VG
          HString msg = "Missing Destinations";
          msg += "\n\n";
          msg += "No Destinations are defined for ";
          msg += buf;
          msg += "\n";
          msg += "Commit changes anyway?\n";
          
          const char *p = errMgr->question(ERR_WARNING,
                     label1,    // option 1
                     label2,    // option 2
                    NULL,      // option 3
                     label2,    // default
                     (char*) msg.data());
          
        if (strcmp(p, label2) == 0)
        {
          raise_if_managed(datalog_box);
          return False;
        }
      }
      
    }
      flag = False;
    }
  // end nag  

  
  // COLLECT CLIENT INFO FROM SPREADSHEET
  
  const char* gotstr = NULL;
  int nn=0, ii=0, rclient=0, nclient=0, dclient=0;
  
  clear_client_list(EVM_LOCAL_CLIENTS); // clear the local client list, were recollecting the info
  
  // sift thru spreadsheet and see what clients the user has specified
  for ( nn=0; nn<NUM_DLS; nn++ ) // check all dlogs
     for( int ii = 0; rowOrderIOType[ii].my_order != RowDlogIndex; ii++ )
     {      
        const char* astr = dlogs[nn].get_string( rowOrderIOType[ii].my_order );
        if( astr && astr[0] )
           add_client_list( EVM_LOCAL_CLIENTS,
                            astr,
                            rowOrderIOType[ii].my_type,
                            EV_IO_FLUSH_BEGIN,
                            dlog_to_enum( nn ),
                            ( ( rowOrderIOType[ii].my_order == RowSocketDest )
                              ? dlogs[nn].get_socketpath()
                              : NULL ));
      
     }
  
  // count up usages
  for ( nclient=0; nclient <NUM_CLIENTS; nclient++ ) // find number of local clients
    if ( local[nclient].name == NULL ) break; // found 1st unused slot

  for ( dclient=0; dclient <NUM_CLIENTS; dclient++ ) // find number of clients to unset
    if ( remove[dclient].name == NULL ) break; // found 1st unused slot
  
  int jj=0, reused = False, xclient = -1;
  EVXAStatus status;
  unsigned int streamx = 0;



  // TURN OFF CLIENT ENABLE FOR CLEARED DESTINATIONS
  // Note : EVM_REMOVE_CLIENTS was built up while operating the spreadsheet
  
  static char ptr[2048];  //SPR162322 
  memset ( ptr, '\0', 2048 ); 
  for ( nn=0; nn<dclient; nn++ ) // loop thru clients to delete.
    {
      testhead->clearStatus(); // see if the client exists
      xclient = testhead->checkForClient ( (char*)get_clean_name(remove[nn].name), remove[nn].iot );
      status = testhead->getStatus();
      if ( xclient != 0 && status == EVXA::OK ) // its there ( and we got good status )
	{
	  testhead->clearStatus();  // get the routing for this destination
	  streamx = testhead->getStreams( (char*)get_clean_name(remove[nn].name), remove[nn].iot );
	  status = testhead->getStatus();
	  if ( status == EVXA::OK ) // client is still there, and we have its stream attachments
	    {
	      streamx &= ~remove[nn].streams; // AND out the current dlogN
	      testhead->clearStatus(); // send the new routing data back at the destination
	      status = testhead->setStreams ( (char*)get_clean_name(remove[nn].name), remove[nn].iot, streamx ); 
	      if ( status == EVXA::OK ) // we were able to write back the current stream settings to the client
		{
		  if (streamx == 0) // BTW: all streams referencing this are off, so remove the client
		    { 
		      strcpy ( ptr, get_clean_name(remove[nn].name));  //SPR162322
		      // check the pending clients, if it is going to be referenced, dont remove it.
		      if ( seek_client_list(EVM_LOCAL_CLIENTS, ptr, remove[nn].iot ) == False )  //SPR162322
			{
			  if ( remove[nn].iot != EV_IO_TYPE_FILE ) //exception for file iotype, it is handled elsewhere
			    {
			      program->clearStatus();  // remove the offending client
			      status = program->delClient((char*)get_clean_name(remove[nn].name), remove[nn].iot ); 
			      if ( status != EVXA::OK ) // the client didnt want to go... 
				{
				  errMgr->issue(ERR_ERROR,
						"Deleting client \"%s\":\n   %s",
						remove[nn].name,
						program->getStatusBuffer());
				}
			    }
			}
		    }
		}
	    }
	} 
    }
  
  

  /// UPDATE CHANGED DATALOG CONDITIONS  ( including primary file expr )
  int new_max_num_dl_attributes = 0;
  for ( nn=0; nn<NUM_DLS; nn++ )
  {
      if (dlogs[nn].has_change() )
          dlogs[nn].apply_changes();
      new_max_num_dl_attributes = (new_max_num_dl_attributes < dlogs[nn].get_num_dl_attributes()) ? dlogs[nn].get_num_dl_attributes() : new_max_num_dl_attributes;
  }
    if (max_num_dl_attributes != new_max_num_dl_attributes)
    {
        // number of rows changed, we have to resize the table
        max_num_dl_attributes = new_max_num_dl_attributes;
        setAppRows( get_num_rows()-1 ); // remove 1 for the correct num of attrs, 148275, VG
	setLocalRows( get_num_rows() ); 
        x_configure_scrollbar ( getVsb(), getLocalRows(),
                                 get_num_rows()-1, // slider size of the scrollbar
                                 1, // step size ( arrow clicked size )
                                 get_num_rows()-1);
     }
  
  // WALK WANTED SPREADSHEET CLIENTS
  
  for ( nn=0; nn<nclient; nn++ ) // loop thru clients the user specified
    {
      testhead->clearStatus(); // check to see if the target client exists
      xclient = testhead->checkForClient ( (char*)get_clean_name(local[nn].name), local[nn].iot );
      status = testhead->getStatus();
      if ( xclient == 0 && status == EVXA::OK ) // make sure its not there already
	{
	  if ( strlen (get_clean_name(local[nn].name)) > 0 ) // is there a real destination name?
	    {
	      program->clearStatus();  // add this client for this dlogN
	      
              // The datalogger handles the opening and closing of files...just
              // do this for printers, sockets, etc...
	      if (local[nn].iot != EV_IO_TYPE_FILE)  // exception for files                
	      // handle printer, dv and sockets
                {
                  status = program->addClient( (char*) get_clean_name(local[nn].name),
                                               local[nn].iot,
                                               (local[nn].iot==EV_IO_TYPE_PRINTER)  // exception for printer
                                               ? get_printer_flush( local[nn].name) // has other flush types
                                               : EV_IO_FLUSH_BEGIN, // all other clients ues this 
                                               local[nn].streams,
                                               local[nn].other,
                                               local[nn].name,
                                               new_name);
                  
                  if ((status != EVXA::OK))
                    {
                      // This is just a placeholder... we need to fix the checkForClient call
                      // above...because for some reason it passes when the client already
                      // exists.
                      if(!strstr(program->getStatusBuffer(), "client already exists"))
                        errMgr->issue(ERR_ERROR,
                                      "Adding client \"%s\":\n   %s",
                                      get_clean_name(local[nn].name),
                                      program->getStatusBuffer());
                    }		  
                }
	    }
	  // else its a empty string or a "#" from the file expr being jammed...
 	}
      else // the client already exists, just set the enable on it ( or it got bad status... )
	{
	  testhead->clearStatus();  // get the routing for this destination
	  streamx = testhead->getStreams( (char*)get_clean_name(local[nn].name), local[nn].iot );
	  status = testhead->getStatus();
	  if (status == EVXA::OK)
	    {
	      if ( local[nn].iot == EV_IO_TYPE_PRINTER) // printer exception ...
		{ // stupid printer doesnt have an API to change its flush type while its running,
		  // so if the user changed the flush type, we have to kill the current client and 
		  // start it back up with the right type. 
		  int qq = 0;
		  for ( qq=0; qq<NUM_CLIENTS; qq++ ) // loop thru last known existing clients 
		    {
		      if ( remote[qq].name == NULL ) break;
		      if ( strcmp ( get_clean_name(remote[qq].name), get_clean_name(local[nn].name ) ) == 0 
			   && remote[qq].iot == local[nn].iot ) // found it in list of known system clients
			{
			  // compare flush, if not equal, we have to fiX0r it
			  if ( get_printer_flush( remote[qq].name) != get_printer_flush(local[nn].name) )
			    {
			      program->clearStatus();   //snuff printer specification
			      status = program->delClient( (char*)get_clean_name(local[nn].name),
							   local[nn].iot );
			      if (status !=  EVXA::OK)
				errMgr->issue(ERR_ERROR,
					      "Deleting client \"%s\":\n   %s",
					      get_clean_name(local[nn].name),
					      testhead->getStatusBuffer());
			      program->clearStatus();  //and respawn with new flush type
			      status = program->addClient( (char*) get_clean_name(local[nn].name),
							   local[nn].iot,
							   get_printer_flush(local[nn].name),
							   local[nn].streams | streamx, // merge streams
							   local[nn].other,
                                                           local[nn].name,
                                                           new_name);
			      if (status != EVXA::OK)
				{
				  errMgr->issue(ERR_ERROR,
						"Respawn client \"%s\":\n   %s",
						get_clean_name(local[nn].name),
						program->getStatusBuffer());
				}		  
			    }
			  break; // and break out
			}
		    }		  
		}

	      if ( ! (streamx & local[nn].streams) ) // check to see that its not already set set for this client
		{                                    // to save some connection thrashing
		  streamx |= local[nn].streams;  // OR in this dlogN
		  testhead->clearStatus();       // send the new connection data back to the client
		  status =testhead->setStreams((char*)get_clean_name(local[nn].name), local[nn].iot, streamx );
		  if (status != EVXA::OK)
		    {
		      errMgr->issue(ERR_ERROR,
				    "Setting client \"%s\":\n   %s",
				    get_clean_name(local[nn].name),
				    testhead->getStatusBuffer());
		    }
		}
	    }
	}
    }

   // tell evxio that new datalog entries have been selected.
   program->setDatalogString(-1, -1, "EXEC_OUTPUT_CHANGE"); 
   
   CommitToggleButtons();
   
   return True;
}

// -h- void datalog_frame::do_spreadsheet_apply(Widget, datalog_frame*, XtPointer)
// user presses the apply button
void datalog_frame::do_spreadsheet_apply(Widget, datalog_frame* tab, XtPointer)
{
  if (tab && tab->CommitChangedValues())   
  {
      tab->resync_data();         // fix columns that are not data bearing
      tab->Update();            // UpdateClientList() and UpdateToggleButtons()
      tab->update();            // make the new values displayable in the spreadsheet
      tab->draw_list();
  }
  tab->buttons_sensitive(); 

  if (tab)
    {  // 148615 VG sb fixer after apply
      int mxattr=0;  // max number of attrs for the datalog columns
      for (int dlog_idx = 0; dlog_idx < NUM_DLS; dlog_idx++)
	{
	  int attrs = program->getNumDatalogAttributes(dlog_idx);
	  if (attrs>mxattr ) mxattr = attrs;  // capture highest attr number
	}
      tab->setLocalRows( mxattr + getAttributeRow() ); // set the sheet local rows 
      x_configure_scrollbar ( tab->getVsb(), tab->getLocalRows(),
			      tab->getCreatedRows()-2, // slider size of the scrollbar
			      1, // step size ( arrow clicked size )
			      tab->getCreatedRows()-2); // page size
    } 
}

// -h- void datalog_frame::do_spreadsheet_ok(Widget, datalog_frame* , XtPointer)
// user presses the ok button
void datalog_frame::do_spreadsheet_ok(Widget, datalog_frame* tab, XtPointer)
{
  if (tab && tab->CommitChangedValues()) // if user wants to edit destination allow.
    {
      tab->cancel_user_entries(); // clear all user entered data, it will get remapped
      XtUnmanageChild( datalog_box );
    }
}

// -h- void datalog_frame::do_spreadsheet_help(Widget, datalog_frame *, XtPointer )
// user presses the help button
void datalog_frame::do_spreadsheet_help(Widget, datalog_frame *, XtPointer call_data)
{
   XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *)call_data;
   Widget parent = datalog_box;
   char help_file[MAXPATHLEN];
   strcpy (help_file,
           ltx_transform_path("/ltx/help/optool/optool_datalog.hlp"));
   ShowHelpFile(parent, help_file, cbs->event);
}

// -h- void datalog_frame::cancel_user_entries()
// action when dismiss is pressed.
// clears all user entered data, it will get recached on map.
void datalog_frame::cancel_user_entries()  
{  
  for ( int nn=0; nn < NUM_DLS; nn++ )
      dlogs[nn].clear_flags();
}

// -h- void datalog_frame::do_spreadsheet_dismiss(Widget, datalog_frame *, XtPointer)
// user presses the help button
void datalog_frame::do_spreadsheet_dismiss(Widget, datalog_frame *tab, XtPointer)
{
  if (tab)
    tab->cancel_user_entries(); // clear all user entered data!!
  
  if (datalog_box)
    XtUnmanageChild((Widget)datalog_box );
}

// -h- void datalog_frame::do_CmdLine_callback(Widget, datalog_frame *, XtPointer)
// user enters data, then presses return
void datalog_frame::do_CmdLine_callback(Widget CmdTxt, datalog_frame *tab, XtPointer)
{
  char *ExpData = XmTextGetString(CmdTxt);
  int row = tab->getSelectRow();  // returns select obj row
  int col = tab->getSelectCol();  // returns select obj col
  tab->set_object_string(row,col, ExpData );
  if (ExpData)
    XtFree((char*)ExpData);
}

// -h- void datalog_frame::do_options_changed_cb(Widget, datalog_frame *, XtPointer )
// mark that there has been activity on this widget/function
void datalog_frame::do_options_changed_cb(Widget w, datalog_frame *tab, XtPointer )
{
  if ( tab )
    {
      if (w == tab->TestSummaryToggle)
	tab->testsummary_flag = True;
      if (w == tab->FuncFailCount) // text widget
	tab->funcfail_flag = True;
      if (w == tab->ScanFailCount) // text widget
	tab->scanfail_flag = True;

      tab->buttons_sensitive(); 
    } 
}

// -h- void datalog_frame::do_ChangeDisplay_callback(Widget, datalog_frame *, XtPointer)
// user changes Value/expression option menu
void datalog_frame::do_ChangeDisplay_callback(Widget w, datalog_frame *tab, XtPointer)
{
  int display_mode = EXP_DISPLAY_MODE;
  
  if ( strcmp ( XtName(w), "Expression" ) == 0 )
    display_mode = EXP_DISPLAY_MODE; 
  else if ( strcmp ( XtName(w), "Value" ) == 0 )
    display_mode =VAL_DISPLAY_MODE ; 
  
  tab->setExprDisplay( display_mode );
  tab->update();
  tab->draw_list();
}

// -h- int datalog_frame::MakePrinterList(int )
// gets list of printers for printer dialog box
// Modified this function for LTXun23019
int datalog_frame::MakePrinterList(int )
{
   if (NumPrinters <= 0)
       NumPrinters = ltxprint_printers(&PrinterList);
   int count = NumPrinters;

   for (int i = 0; i < NumPrinters; ++i)
   {
     // if (Clienthead.find(PrinterList[i], EV_IO_TYPE_PRINTER))
          --count;
   }
   return count;
}

// -h- Boolean datalog_frame::IsPresent(char *, EV_IO_TYPE, int )
// check for specified client in last known remote list
Boolean datalog_frame::IsPresent(char *name, EV_IO_TYPE iot, int col)
{
  int rclients = 0; // check in last known remote list

  if ( name == NULL ) return False; 

  for ( rclients=0; rclients<NUM_CLIENTS; rclients++) // find next unused slot 
    {
      if ( remote[rclients].name == NULL ) break;
      else
	{
	  if ( ( strcmp (name, remote[rclients].name )== 0 )
	       && ( remote[rclients].iot == iot )
	       && ( remote[rclients].streams & dlog_to_enum (col) ))
	    return True;
	}
    }
  return(False);
}


// -h- void datalog_frame::AddDefaultDataviewer()
// Adds default named dataviewer to seleced cell
// LTXun24884: use the same title for dataviewer as changed by LTXun14948
void datalog_frame::AddDefaultDataviewer()
{
  int curr_head = 0;
      
  testhead->clearStatus();
  curr_head = testhead->getHead();

  // LTXun24884: use the same title for dataviewer as changed by LTXun14948
  char tester_name[TESTER_NAME_LEN];
  memset( tester_name, 0, sizeof( tester_name ));
  snprintf(tester_name, TESTER_NAME_LEN, "%s", getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "null");

  char host[HOST_NAME_LEN];
  memset( host, 0, sizeof( host ));
  gethostname(host, HOST_NAME_LEN);

  sprintf(dv_client, "%s:%s:%s:%s:head_%d", default_name, 
                                           tester_name, 
                                           host, 
                                           pid_string,
                                           curr_head);

  int row = getSelectRow();
  int col = getSelectCol();

  // if there is something here, put it in the remove list
  const char *CurrVal = get_object_string(row, col, EXP_DISPLAY_MODE, 1);
  if (CurrVal && strlen(CurrVal))
    add_client_list( EVM_REMOVE_CLIENTS, 
		     CurrVal, 
		     EV_IO_TYPE_DATAVIEWER,
		     EV_IO_FLUSH_BEGIN,
		     dlog_to_enum (col),
		     NULL );
  
  set_object_string( row, col, dv_client );
  
  resync_data();
  draw_list();
  
  Widget CmdLine = getCmd();
  CurrVal =(const char*)get_object_string(row,col, EXP_DISPLAY_MODE, 1); 
  XmTextSetString(CmdLine,(char *) (CurrVal?CurrVal:"" ));
}

// -h- void datalog_frame::AddNewDataviewer(datalog_frame* , XEvent* )
// spawns new dataviewer prompt dialog box
void datalog_frame::AddNewDataviewer(datalog_frame* tab, XEvent* event)
{
  // Separated from post_dialog because there is no IO_TYPE for new dataviewer
  Widget parent = datalog_box;
  char *initial_input = NULL;

  int row = tab->getSelectRow();
  int col = tab->getSelectCol();
  initial_input = NULL;
  if (dv_name_input == NULL)
    {
      dv_name_input = new SimpleInput(parent,
				      "UniqueDataviewerName",
				      "Name:",
				      new_client_name,
				      tab,
				      initial_input,
				      (XtCallbackProc) client_name_verify,
				      event,
				      False);
      dv_name_input->validateProc(unique_name,tab);
      input_io_type = EV_IO_TYPE_DATAVIEWER;
    }
  dv_name_input->display();
}

// -h- void datalog_frame::post_dialog(EV_IO_TYPE, datalog_frame*, XEvent*)
// spawns dialog for printers, dataviewers, files and sockets. 
void datalog_frame::post_dialog(EV_IO_TYPE io_type, datalog_frame* tab, XEvent* event)
{
  Widget shell_child = NULL;
  char *initial_input = NULL;
  EvxioClient *client = NULL;
  Widget parent = datalog_box;
  
  if (!tab) return;
  
  int row = tab->getSelectRow();
  int col = tab->getSelectCol();
  initial_input = (char*)tab->get_object_string(row, col, VAL_DISPLAY_MODE, 1);

   if (io_type == EV_IO_TYPE_PRINTER)
     {
       if (PrinterDialog == NULL)
	 {
	   PrinterDialog = CreateDialogShell(parent, event,
					     "IOStreamsPrinter");
	   ButtonBox* p_box = new ButtonBox(PrinterDialog);
	   p_box->addButton("Ok", NULL,
			    (XtCallbackProc)Printer_ok_callback, (XtPointer) tab, true);
	   p_box->addButton("Cancel", NULL,
			    (XtCallbackProc)Printer_cancel_callback, (XtPointer)PrinterDialog);
	   XtVaSetValues(PrinterDialog, XmNdefaultButton,
			 p_box->defaultButton, NULL);
	   
	   printer_slist = new SList(PrinterDialog, "Printer:", Printer_selected,
				     (XtPointer) NULL);
	   XtVaSetValues(printer_slist->wMain,
			 XmNleftAttachment, XmATTACH_FORM,
			 XmNleftOffset, 5,
			 XmNrightAttachment, XmATTACH_FORM,
			 XmNrightOffset, 5,
			 NULL);
	   XtAddCallback(printer_slist->wList, XmNdefaultActionCallback,
			 (XtCallbackProc) Printer_ok_callback, (XtPointer) this);
	   
	   XtVaCreateManagedWidget(const_cast<char*>("separator"),
				   xmSeparatorGadgetClass, PrinterDialog,
				   XmNleftAttachment, XmATTACH_FORM,
				   XmNrightAttachment, XmATTACH_FORM,
				   XmNtopAttachment, XmATTACH_WIDGET,
				   XmNtopWidget, printer_slist->wMain,
				   XmNtopOffset, 10,
				   XmNbottomAttachment, XmATTACH_WIDGET,
				   XmNbottomWidget, p_box->wBox,
				   NULL);
	   input_io_type = EV_IO_TYPE_PRINTER;
	   // input_dialog_in_progress = True;
	 }
       MakePrinterList(col);
       printer_slist->setItems(NumPrinters, PrinterList);
       char *default_printer = ltxprint_default_printer();
       int initial_choice = -1;
       for (int i = 0; i < NumPrinters; ++i)
	 {
	   // remove any printers that are already clients.  If the default
	   // printer is still in the list, make it the initial choice,
	   // otherwise make the first remaining element the initial choice.
	   //   if (tab->Match(PrinterList[i], EV_IO_TYPE_PRINTER))

	   // -- this is a really nice theory when you have real time printer instantiation, but 
	   // now the dialog defers client creation until you hit OK/Apply, and the above scenerio
	   // is no longer valid.

// 	   if (tab->IsPresent(PrinterList[i], EV_IO_TYPE_PRINTER, col))
// 	     printer_slist->deleteItem(PrinterList[i]);
// 	   else 
	     if (initial_choice == -1
		 || strcmp(PrinterList[i], default_printer) == 0)
	       initial_choice = i;
	 }
       
       if (initial_choice >= 0 && initial_choice < NumPrinters)
         {
           printer_slist->selectItem(PrinterList[initial_choice], True);
           printer_slist->addItem( "DefaultPrinter", 1 );
         }
       
       shell_child = PrinterDialog;
     }
   else if (io_type == EV_IO_TYPE_DATAVIEWER)
     {
       static Widget ok_btn = NULL;
       if (DataviewerDialog == NULL)
	 {
	   DataviewerDialog = CreateDialogShell(parent, event,
						"IOStreamsDataviewer");
	   ButtonBox* d_box = new ButtonBox(DataviewerDialog);
	   ok_btn = d_box->addButton("Ok", NULL,
				     (XtCallbackProc)Dataviewer_ok_callback, (XtPointer) tab, true);
	   
	   d_box->addButton("Cancel", NULL,
			    (XtCallbackProc)Printer_cancel_callback, (XtPointer)DataviewerDialog);
	   XtVaSetValues(DataviewerDialog, XmNdefaultButton,
			 d_box->defaultButton, NULL);
	   
	   dataviewer_slist = new SList(DataviewerDialog, "Dataviewer:", Dataviewer_selected,
					(XtPointer) NULL);
	   XtVaSetValues(dataviewer_slist->wMain,
			 XmNleftAttachment, XmATTACH_FORM,
			 XmNleftOffset, 5,
			 XmNrightAttachment, XmATTACH_FORM,
			 XmNrightOffset, 5,
			 NULL);
	   XtAddCallback(dataviewer_slist->wList, XmNdefaultActionCallback,
			 (XtCallbackProc) Dataviewer_ok_callback, (XtPointer) this);
	   
	   XtVaCreateManagedWidget("separator",
				   xmSeparatorGadgetClass, DataviewerDialog,
				   XmNleftAttachment, XmATTACH_FORM,
				   XmNrightAttachment, XmATTACH_FORM,
				   XmNtopAttachment, XmATTACH_WIDGET,
				   XmNtopWidget, dataviewer_slist->wMain,
				   XmNtopOffset, 10,
				   XmNbottomAttachment, XmATTACH_WIDGET,
				   XmNbottomWidget, d_box->wBox,
				   NULL);
	   input_io_type = EV_IO_TYPE_DATAVIEWER;
	 }
       
       Boolean clients_found = False;
       Boolean current_found = False;
       
       const char* curr_val = tab->get_object_string(row,col, VAL_DISPLAY_MODE,1); 
       
       dataviewer_slist->setItems(0, (char **)NULL);

       char cname[MAX_CLIENT_NAME+1];  // rumage thru testhead for DVs 
       EV_IO_TYPE iot;
       EV_IO_FLUSH iof;
       EVXA_ULONG streams = 0;
       EVXAStatus status;

       int nn=0, num = testhead->getNumClients();
       for (nn=0; nn<num; nn++ )
       {

	 testhead->clearStatus();
	 status = testhead->getClient(nn, cname, &iot, &iof, &streams );
	 if (status == EVXA::OK && iot == EV_IO_TYPE_DATAVIEWER )
	 {
	   dataviewer_slist->addItemAlphabetically(cname); // add dv to list
	   clients_found = True;
	   
	   // If the current cell value is in the list, select it initially...
	   if (!current_found
	       && curr_val
	       && strcmp(curr_val, cname) == 0)
	     {                    
	       current_found = True;
	       dataviewer_slist->selectItem(cname, True);
	     }
	 }
	 else testhead->clearStatus();
       }
       
       if (clients_found)
	 {
	   XtSetSensitive(ok_btn, True);
	   
	   // if there are valid clients in the list, but none of them match
	   // the current cell value, select the first item in the list...
	   if (!current_found)
	     dataviewer_slist->selectItem(1, True);
	 }
       else
	 XtSetSensitive(ok_btn, False);
       
       shell_child = DataviewerDialog;
     }
   else if (io_type == EV_IO_TYPE_SOCKET)
     {
       if (socket_name_input == NULL)
	 {
	   socket_name_input = new SimpleInput(parent,
					       "UniqueSocketName",
					       "Name:",
					       new_client_name,
					       tab,
					       initial_input,
					       (XtCallbackProc) client_name_verify,
					       event,
					       False);
	   socket_name_input->validateProc(unique_name,tab);
	   input_io_type = EV_IO_TYPE_SOCKET;
	 }
       socket_name_input->display();
       return;
     }
   else if (io_type == EV_IO_TYPE_BEGIN)
     {
       if (socket_path_input == NULL)
	 {
	   socket_path_input = CreateFileSelectionDialog(parent,
							 "SocketPath",
							 (XtCallbackProc)file_ok,
							 (XtPointer)tab);
	 }
       
       if (client && client->getSocketCmd())
	 {
	   char path[MAXPATHLEN];
	   strcpy(path, client->getSocketCmd());
	   
	   char* p = strrchr(path, '/');
	   if (p)
	     {
	       *p = '\0';
	       HString dir = path;
	       dir += "/*";
	       XmString xm_dirmask = XmStringCreateSimple((char*)dir.data());
	       XmFileSelectionDoSearch(socket_path_input, xm_dirmask);
	       XmStringFree(xm_dirmask);
	       XmString str = XmStringCreateSimple(p+1);
	       Widget list = XmFileSelectionBoxGetChild(socket_path_input,
							XmDIALOG_LIST);
	       XmListSelectItem(list, str, True);
	       XmListSetItem(list, str);
	       XmStringFree(str);
	     }
	 }
       
       input_io_type = EV_IO_TYPE_BEGIN;
       shell_child = socket_path_input;
       setFileSelectOkSensitive(shell_child);
     }
   else
     return;

   if  (shell_child)
     if (!raise_if_managed(shell_child))
       XtManageChild(shell_child);
}

// -h- void datalog_frame::do_enable_menu(Widget, XtPointer, XtPointer)
// enable popup menu callback
void datalog_frame::do_enable_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      switch ( MenuItem) 
	{
	case 2:
	  tab->set_object_string(row, col,"Dlog:FilterOn"); 
	  break;
	case 3: 
	  tab->set_object_string(row, col,"Dlog:FailOnly"); 
	  break;
	case 4:
	  tab->set_object_string(row, col,"Dlog:FilterOff");
	  break;
	case 5: 
	  tab->set_object_string(row, col, DEFAULT_EXPR_STRING); 
	  break;
	}
      const char* CurrVal =(const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE,1); 
      XmTextSetString(CmdLine,(char *) (CurrVal?CurrVal:"" ));

      tab->resync_data();
      tab->draw_list();
    }
}

// -h- void datalog_frame::do_file_freq_menu(Widget, XtPointer, XtPointer)
// file frequency popup menu callback
void datalog_frame::do_file_freq_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      
      switch ( MenuItem)
	{
	case 2: 
	  tab->set_object_string(row, col,"DlogFreq:Session"); 
	  break;
	case 3:
	  tab->set_object_string(row, col,"DlogFreq:Lot"); 
	  break;
	case 4: 
	  tab->set_object_string(row, col,"DlogFreq:SubLot");
	  break;
	case 5:
	  tab->set_object_string(row, col,"DlogFreq:Wafer"); 
	  break;
	}
      const char* CurrVal =(const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE,1);
      XmTextSetString(CmdLine,(char *)(CurrVal?CurrVal:"") );
      tab->resync_data();
      tab->draw_list();
    }
}  

// -h- void datalog_frame::do_file_dest_menu(Widget, XtPointer, XtPointer)
// file popup menu callback
void datalog_frame::do_file_dest_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client);
  char Buffer[MAXPATHLEN];
  const char* ext = "dat";
  
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  int row = tab->getSelectRow();
  int col = tab->getSelectCol();
  Widget CmdLine = tab->getCmd();
  
  // look at the type of datalog for the column, to determine the default file's extention.
  const char *CurrVal = tab->get_object_string(RowDlogMethod,col, EXP_DISPLAY_MODE,1);
  if (CurrVal)
      {
      if (strstr(CurrVal, "ASCII") || strstr(CurrVal, "Ascii"))
          ext = "txt";
      else if (strstr(CurrVal, "STDF"))
          ext = "std";
      else if (strstr(CurrVal, "File"))
          ext = "ritdb";
      }
  
  switch ( MenuItem) 
    {
    case 2: // Default
      sprintf(Buffer,"'%s.%s'", getDefaultDlogFile(), ext);
      tab->set_object_string(row, col, Buffer);
      break;
    case 3: // Browse 
      do_file_browse(datalog_box,tab,NULL);
      break;
    case 4: // Clear
      tab->add_client_list( EVM_REMOVE_CLIENTS,  // save off what we are removing
			    tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1), 
			    EV_IO_TYPE_FILE,
			    EV_IO_FLUSH_BEGIN,
			    dlog_to_enum (col),
			    NULL );
      tab->set_object_string(row, col, "" ); 
      break;
    }
  CurrVal = (const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1);
  XmTextSetString(CmdLine,(char *)(CurrVal ? CurrVal: "") );
  tab->draw_list();
}

// -h- void datalog_frame::do_dlog_attribute_menu(Widget, XtPointer, XtPointer)
// file frequency popup menu callback
void datalog_frame::do_dlog_attribute_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab)
    {
      char AttribName[256] = { '\0' };
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      const char* CurrVal =(const char*) tab->get_object_string(row, col, VAL_DISPLAY_MODE,1);
      std::string curr = (CurrVal) ? CurrVal : std::string();
      if (curr.empty())
          return;
      std::string NewValue = curr.substr (0, curr.find_last_of (':'));
      Widget CmdLine = tab->getCmd();
      
      switch ( MenuItem)
      {
      case 2: NewValue += ":Enabled"; break;
      case 3: NewValue += ":Disabled"; break;
      }
      tab->set_object_string(row, col, NewValue.c_str()); 
      XmTextSetString(CmdLine, (char *)NewValue.c_str());
      tab->resync_data();
      tab->draw_list();
    }
}  

// -h- void datalog_frame::set_flush( EV_IO_FLUSH)
// changes the flush value for a (cached) spreadsheet view of printer
void datalog_frame::set_flush( EV_IO_FLUSH iof )
{
  const char* orig_str = NULL;
  char Buffer[128];
  
  int row = getSelectRow();
  int col = getSelectCol();
  int len = 0, nn = 0, clear = 0;

  orig_str = get_object_string(row, col, EXP_DISPLAY_MODE, 1); // get the original string   
  if (orig_str) 
    {
      strcpy ( Buffer, orig_str );  // copy string
      len = strlen ( Buffer); 
      for ( nn=0; nn<len; nn++ ) // find the '#' and clear after it
	{
	  if ( clear == 1 ) Buffer[nn] = '\0'; // clear remaining part of the string
	  if ( Buffer[nn] == '#' ) clear = 1; // found it
 	}
      
      switch (iof) // factor in flushing...
	{
	case EV_IO_FLUSH_TEST:
	  strcat ( Buffer, "End Of Test" ); 
	  break;
	  //     case EV_IO_FLUSH_LOT: 
	  //       strcat ( Buffer, "End Of Lot" );
	  //       break;  
	case EV_IO_FLUSH_DUT:
	  strcat ( Buffer,"None" );  
	  break;
	case EV_IO_FLUSH_WAFER:
	  strcat ( Buffer,"End Of Wafer" ); 
	  break;
	case EV_IO_FLUSH_END:
	default :
	  break;
	}
      
      if ( strcmp ( Buffer, orig_str ) != 0 ) // are our strings different ???
	{
	  set_object_string(row,col,Buffer);    // if so, pass them on to the object
	}
      draw_list();
    }
}


// -h- void datalog_frame::do_printer_dest_menu(Widget, XtPointer, XtPointer)
// printer popup menu callback
void datalog_frame::do_printer_dest_menu(Widget widget, XtPointer client, XtPointer cbx)
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  XmAnyCallbackStruct* cbs = (XmAnyCallbackStruct*)cbx;
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab && cbs )
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      
      switch (MenuItem)
	{
	case 2: // Printer
	  tab->post_dialog(EV_IO_TYPE_PRINTER, tab, cbs->event);
	  break;
	case 3: // Clear
	  tab->add_client_list( EVM_REMOVE_CLIENTS,  // save off what we are removing
				get_clean_name(tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1)), 
				EV_IO_TYPE_PRINTER,
				EV_IO_FLUSH_BEGIN,
				dlog_to_enum (col),
				NULL );
	  tab->set_object_string(row, col, "" ); // tab->RemoveStream();	  
	  if (CmdLine )
	    XmTextSetString( CmdLine, const_cast<char*>(""));
	  break;
	case 6: // End of Test
	  tab->set_flush(EV_IO_FLUSH_TEST );
	  break;
	case 7: // None
	  tab->set_flush(EV_IO_FLUSH_DUT );
	  break;
	default:
	  break;
	}
      if (MenuItem != 2)
	{
	  tab->update();
	  tab->draw_list();
	}
    }
}

// -h- void datalog_frame::do_dv_dest_menu(Widget, XtPointer, XtPointer ) 
// dataviewer popup menu callback
void datalog_frame::do_dv_dest_menu(Widget widget, XtPointer client, XtPointer cbx) 
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  XmAnyCallbackStruct* cbs = (XmAnyCallbackStruct*)cbx;
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if (tab && cbs)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      switch (MenuItem)
	{
	case 2: // New...
	  tab->AddNewDataviewer(tab, cbs->event);
	  break;
	case 3: // Default
	  tab->AddDefaultDataviewer();
	  break;
	case 4: // Select...
	  tab->post_dialog(EV_IO_TYPE_DATAVIEWER, tab, cbs->event);
	  break;
	case 5: // Clear
	  tab->add_client_list( EVM_REMOVE_CLIENTS,  // save off what we are removing
				tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1), 
				EV_IO_TYPE_DATAVIEWER,
				EV_IO_FLUSH_BEGIN,
				dlog_to_enum (col),
				NULL );
	  tab->set_object_string(row, col, "" ); //tab->RemoveStream();
	  tab->update();
	  tab->draw_list();
	  if (CmdLine )
	    XmTextSetString( CmdLine, const_cast<char*>(""));
	  break;
	default:
	  break;
	}
    }
}

// -h- void datalog_frame::do_socket_dest_menu(Widget, XtPointer, XtPointer ) 
// socket popup menu callback
void datalog_frame::do_socket_dest_menu(Widget widget, XtPointer client, XtPointer cbx) 
{
  intptr_t  MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  XmAnyCallbackStruct* cbs = (XmAnyCallbackStruct*)cbx;
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if (tab && cbs)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      
      switch (MenuItem)
	{
	case 2: // Socket...
	  tab->post_dialog(EV_IO_TYPE_SOCKET, tab, cbs->event);
	  break;
	case 3: // Socket Path...
	  tab->post_dialog(EV_IO_TYPE_BEGIN, tab, cbs->event);
	  break;
	case 4: // Clear
	  tab->add_client_list( EVM_REMOVE_CLIENTS,  // save off what we are removing
				tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1), 
				EV_IO_TYPE_SOCKET,
				EV_IO_FLUSH_BEGIN,
				dlog_to_enum (col),
				NULL );
	  tab->set_object_string(row, col, "" ); //tab->RemoveStream();
	  tab->update();
	  tab->draw_list();
	  if (CmdLine )
	    XmTextSetString( CmdLine, const_cast<char*>(""));
	  break;
	default:
	  break;
	}
    }
}

// -h- void datalog_frame::do_format_menu(Widget, XtPointer, XtPointer)
//  popup menu callback
void datalog_frame::do_format_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab)
    {
      Widget CmdLine = tab->getCmd(); 
      int col = tab->getSelectCol();
      switch ( MenuItem) 
	{
	case 2:  // find...
	  tab->DlogMethodsDialog();
	  break;
	case 3: // clear 
	  tab->clear_col_datalog( col ); 
	  if (CmdLine )
	    XmTextSetString( CmdLine, const_cast<char*>(""));
	  tab->resync_data();
	  tab->draw_list();
	  break;
	}
    }
}

void datalog_frame::do_type_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab )
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      switch ( MenuItem) 
	{
	case 2:
	  tab->set_object_string(row, col, "Production"); 
	  break;
	case 3: 
	  tab->set_object_string(row, col, "Inline QA" ); 
	  break;
	}
      Widget CmdLine = tab->getCmd();
      const char* CurrVal = (const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1);
      XmTextSetString(CmdLine,(char *)(CurrVal?CurrVal:"") );
      tab->resync_data();
      tab->draw_list();
    }
}
// -h- void datalog_frame::do_mode_menu(Widget, XtPointer, XtPointer)
//  popup menu callback
void datalog_frame::do_mode_menu(Widget widget, XtPointer client, XtPointer)
{
  intptr_t MenuItem = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  datalog_frame *tab = (datalog_frame *) evm_get_info_pointer ( widget ); 
  if ( tab )
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      switch ( MenuItem) 
	{
	case 2:
	  tab->set_object_string(row, col, "Immediate"); 
	  break;
	case 3: 
	  tab->set_object_string(row, col, "Buffered" ); 
	  break;
	}
      Widget CmdLine = tab->getCmd();
      const char* CurrVal = (const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1);
      XmTextSetString(CmdLine,(char *)(CurrVal?CurrVal:"") );
      tab->resync_data();
      tab->draw_list();
    }
}


// -h- void datalog_frame::Update()
// general update method
void datalog_frame::Update()
{
   UpdateClientList();
   UpdateToggleButtons();
}

// -h- void datalog_frame::FillDefaultValues(int )
// installs default values in a newly defined column
void datalog_frame::FillDefaultValues(int tablecol)
{
  set_object_string(RowDlogMode,tablecol,DEFAULT_MODE);
  set_object_string(RowEnableExp,tablecol,DEFAULT_EXPR_STRING);
  set_object_string(RowFileFreq, tablecol,DEFAULT_FILE_FREQ);
  set_object_string(RowSampleFreq, tablecol,DEFAULT_SAMP_FREQ);
}

// -h- void datalog_frame::Method_ok_callback(Widget, datalog_frame*, XtPointer)
// ok from find datalog method dialog box
void datalog_frame::Method_ok_callback(Widget, datalog_frame* tab, XtPointer)
{
  if (tab)
    {
      Widget CmdLine = tab->getCmd();
      int row = RowDlogMethod;
      int col = tab->getSelectCol();
      tab->set_object_string(row, col, selected_dlogfunc ); 
      XmTextSetString(CmdLine,(char *)(selected_dlogfunc?selected_dlogfunc:""));
      tab->resync_data();
      tab->draw_list();
      tab->FillDefaultValues(col);
      XtUnmanageChild(tab->getMethodWidget());
    }
}

// -h- void datalog_frame::Method_cancel_callback(Widget, XtPointer, XtPointer)
// cancel from find datalog method dialog box
void datalog_frame::Method_cancel_callback(Widget, XtPointer widget, XtPointer)
{
  XtUnmanageChild((Widget)widget);
}

// -h- void datalog_frame::DlogMethod_selected(char *, void*)
// method dialog box internal function
void datalog_frame::DlogMethod_selected(char *selection, void*)
{
  if (selected_dlogfunc)
    XtFree( selected_dlogfunc);
  selected_dlogfunc = XtNewString(selection);
}

// -h- void datalog_frame::Printer_selected(char *, void*)
// printer dialog box internal function
void datalog_frame::Printer_selected(char *selection, void*)
{
  if (selected_printer)
    XtFree( selected_printer);
  selected_printer = XtNewString(selection);
}

// -h- void datalog_frame::Printer_cancel_callback(Widget, XtPointer, XtPointer)
// cancel from printer dialog box
void datalog_frame::Printer_cancel_callback(Widget, XtPointer widget, XtPointer)
{
  XtUnmanageChild((Widget)widget);
}

// -h- void datalog_frame::Printer_ok_callback(Widget, datalog_frame*, XtPointer)
// ok from printer dialog box
void datalog_frame::Printer_ok_callback(Widget, datalog_frame* tab, XtPointer)
{
  if ( tab)
    {
      char Buffer[128];
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      int go_update = False;

      // if there is something here, put it in the remove list
      const char* orig_str = tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1);
      if (orig_str && strlen(orig_str))
	tab->add_client_list( EVM_REMOVE_CLIENTS, 
			      orig_str, 
			      EV_IO_TYPE_PRINTER,
			      EV_IO_FLUSH_BEGIN,
			      dlog_to_enum (col),
			      NULL );
      
       if ( orig_str == NULL || strlen(orig_str) == 0) // if its empty, just insert new printer+default flushing
	{
	  sprintf ( Buffer, "%s#End Of Test", selected_printer );
	  go_update = True;
	}
      else
	{
	  int len=0, nn=0;
	  strcpy ( Buffer, orig_str );  // copy string
	  len = strlen ( Buffer );      // get its length
	  for ( nn=0; nn<len; nn++ )    // find the '#' and chop
	    if ( Buffer[nn] == '#' ) 
	      Buffer[nn] = '\0'; // chop string

	  // if its different than the old printer, set it + old flush
 	  if ( strcmp ( selected_printer, Buffer ) != 0 )
	    {
	      strcpy ( Buffer, selected_printer ); // copy the string
	      len = strlen ( orig_str ); // orig string len
	      for ( nn=0; nn<len; nn++ ) 
		{
		  if (orig_str[nn] == '#' ) // start appending
		    {
		      strcat ( Buffer, &orig_str[nn] );
		      go_update = True; // yes we want this value
		      break;
		    }
		}
	    }
	  // if its the same as the old printer, ignore it
 	}
      
      if ( go_update)
	{
	  Widget CmdLine = tab->getCmd();
	  tab->set_object_string(row,col,Buffer); 
	  tab->resync_data();
	  tab->update();
	  tab->draw_list();
	  const char *CurrVal =(const char*) tab->get_object_string(row, col, EXP_DISPLAY_MODE,1);
	  XmTextSetString(CmdLine,(char *)(CurrVal?CurrVal:"") );
	}
      XtUnmanageChild(tab->getPListWidget());
    }
}

// -h- void datalog_frame::Dataviewer_ok_callback(Widget, datalog_frame*, XtPointer)
// ok from dataviewer dialog box
void datalog_frame::Dataviewer_ok_callback(Widget, datalog_frame* tab, XtPointer)
{
  if ( tab)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();
      Widget CmdLine = tab->getCmd();
      tab->set_object_string(row,col, selected_dataviewer); 
      tab->update();
      tab->draw_list();
      const char* CurrVal =(const char*) tab->get_object_string(row,col, EXP_DISPLAY_MODE,1);
      XmTextSetString(CmdLine,(char *)(CurrVal?CurrVal:"") );
    }
  XtUnmanageChild(tab->getDListWidget());
}

// -h- void datalog_frame::Dataviewer_selected(char *, void*)
// dataviewer dialog box internal function
void datalog_frame::Dataviewer_selected(char *selection, void*)
{
  if (selected_dataviewer)
    XtFree( selected_dataviewer);
  selected_dataviewer = XtNewString(selection);
}

Widget datalog_frame::getMethodWidget(){return (ssDlogFunc);};

Widget datalog_frame::getPListWidget(){return (PrinterDialog);};

Widget datalog_frame::getDListWidget(){return (DataviewerDialog);};

// -h- static void file_ok(Widget, datalog_frame *,
//                    XmFileSelectionBoxCallbackStruct*)
// ok from file dialog box
static void file_ok(Widget dialog,datalog_frame *tab,
                    XmFileSelectionBoxCallbackStruct* call_data)
{
  XtUnmanageChild(dialog);
  char Buffer[MAXPATHLEN];
  int row = tab->getSelectRow();
  int col = tab->getSelectCol();
  
  if (call_data->reason == XmCR_CANCEL)
    return;

  char* text = NULL;
  
  if (XmStringGetLtoR(call_data->value, XmSTRING_DEFAULT_CHARSET, &text))
    {
      if (row == RowPrimaryFile)
        {
	  sprintf(Buffer,"'%s'",text);

	  // if there is something here, put it in the remove list
          const char *old_file = tab->get_object_string(row, col, EXP_DISPLAY_MODE, 1);
	  if (old_file && strlen(old_file))
	    tab->add_client_list( EVM_REMOVE_CLIENTS, 
			     old_file,
			     EV_IO_TYPE_FILE,
			     EV_IO_FLUSH_BEGIN,
			     dlog_to_enum (col),
			     NULL );

	  tab->set_object_string(RowPrimaryFile,col,Buffer);
        }
      else if (row == RowSocketDest)
        {
	  // To be consistent with the behavior of the Setup I/O Streams
	  // dialog, we want to leave the socket NAME in the cell and store
	  // the path to the socket application in the client object so it
	  // can be passed along when we call addClient...

	  tab->set_object_string( RowDestinationStart, col, text); // set the super secret socket path value
        }
      if ( text ) XtFree ( text );
      tab->update();
      tab->draw_list();
    }
}


// -h- static void new_client_name(void*, char*)
// ok from file, dataviewer and socket dialog boxes
static void new_client_name(void* pointer, char* name)
{
  datalog_frame* tab = (datalog_frame*)pointer; 
  
  if (name && tab)
    {
      int row = tab->getSelectRow();
      int col = tab->getSelectCol();

      const char *old_client_name = tab->get_object_string(row, col,  EXP_DISPLAY_MODE, 1);
      if (old_client_name && strlen(old_client_name)) // if existed
	{
	  EV_IO_TYPE row_iot = EV_IO_TYPE_PRINTER;
	  if ( row == RowPrinterDest ) row_iot = EV_IO_TYPE_PRINTER;
	  if ( row == RowPrimaryFile ) row_iot = EV_IO_TYPE_FILE;
	  if ( row == RowDataviewerDest ) row_iot = EV_IO_TYPE_DATAVIEWER;
	  if ( row == RowSocketDest ) row_iot = EV_IO_TYPE_SOCKET;
	  tab->add_client_list( EVM_REMOVE_CLIENTS, 
				old_client_name,
				row_iot,
				EV_IO_FLUSH_BEGIN,
				dlog_to_enum (col),
				NULL );
	}
      tab->set_object_string(row,col,name );
      
      tab->resync_data();
      tab->draw_list();
      
      Widget CmdLine = tab->getCmd();
      const char* CurrVal =(const char*) tab->get_object_string(row,col, EXP_DISPLAY_MODE,1); 
      XmTextSetString(CmdLine,(char *) (CurrVal?CurrVal:"" ));
    }
  
  if (input_io_type == EV_IO_TYPE_DATAVIEWER)   // once youre done, null the pointers!  
    dv_name_input = NULL;                       // or else it crashes the next time thru!
  else if (input_io_type == EV_IO_TYPE_SOCKET)  // in ->display(); great design.
    socket_name_input = NULL;
  else if (input_io_type == EV_IO_TYPE_BEGIN)
    socket_path_input = NULL;
}

// -h- static void client_name_verify(Widget, XtPointer, XmTextVerifyPtr )
// internal dialog box function
static void client_name_verify(Widget w, XtPointer, XmTextVerifyPtr cbs)
{
  if (cbs->text->ptr)
    {
      for (int i = 0; i < cbs->text->length; ++i)
	{
	  char c = cbs->text->ptr[i];
	  if (isgraph(c))
            continue;
	  cbs->doit = False;
	  XBell(XtDisplay(w), 50);
	  return;
	}
    }
}

// -h- static Boolean unique_name(void*, char*)
// internal dialog box function
static Boolean unique_name(void* data, char* test)
{
  datalog_frame* tab = (datalog_frame*) data;
  int row = tab->getSelectRow();
  int col = tab->getSelectCol();
  return (!tab->IsPresent(test,input_io_type,col));
}

// -h- void datalog_frame::DlogMethodsDialog()
// spawn datalog methods dialog box
void datalog_frame::DlogMethodsDialog()
{
  Widget dlogshell_child;
  if (ssDlogFunc == NULL)
    {
      ssDlogFunc = CreateDialogShell(datalog_box, NULL,
				     "Datalog Functions");
      ButtonBox* m_box = new ButtonBox(ssDlogFunc);
      m_box->addButton("Ok", NULL,
		       (XtCallbackProc)Method_ok_callback, (XtPointer)this, true);
      m_box->addButton("Cancel", NULL,
		       (XtCallbackProc)Method_cancel_callback,(XtPointer)ssDlogFunc);
      XtVaSetValues(ssDlogFunc, XmNdefaultButton,
		    m_box->defaultButton, NULL);
      dlogfunc_slist = new SList(ssDlogFunc, "Functions:", DlogMethod_selected,
				 (XtPointer) NULL);
      XtVaSetValues(dlogfunc_slist->wMain,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNleftOffset, 5,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNrightOffset, 5,
		    NULL);
      XtAddCallback(dlogfunc_slist->wList, XmNdefaultActionCallback,
		    (XtCallbackProc) Method_ok_callback, (XtPointer) this);
      XtVaCreateManagedWidget("separator",
			      xmSeparatorGadgetClass, ssDlogFunc,
			      XmNleftAttachment, XmATTACH_FORM,
			      XmNrightAttachment, XmATTACH_FORM,
			      XmNtopAttachment, XmATTACH_WIDGET,
			      XmNtopWidget, dlogfunc_slist->wMain,
			      XmNtopOffset, 10,
			      XmNbottomAttachment, XmATTACH_WIDGET,
			      XmNbottomWidget, m_box->wBox,
			      NULL);
      int numf = program->getNumDatalogFormats();
      dlogfunc_slist->setItems(0, (char**)0);
      if ( numf == 0 )
	dlogfunc_slist->addItemAlphabetically("DlogFunction1");
      for (int num=0; num<numf; num++ )
	dlogfunc_slist->addItemAlphabetically(program->getDatalogFormat(num));
    }
  else // need to get the list everytime it is brought up, 148615 VG
    {
      dlogfunc_slist->setItems(0, (char**)0); // clear the list , in a back-handed way
      int numf = program->getNumDatalogFormats(); // build list
      if (  numf == 0 ) dlogfunc_slist->addItemAlphabetically("DlogFunction1");
      else
	{
	  for (int num=0; num<numf; num++ )
	    dlogfunc_slist->addItemAlphabetically(program->getDatalogFormat(num));
	}
    }

  dlogshell_child = ssDlogFunc;
  if (!raise_if_managed(dlogshell_child))
    XtManageChild(dlogshell_child);
}

// -h- void show_datalog_box()
// creates or shows the datalog dialog box
void show_datalog_box() // keys to the datalog city.
{
  if ( datalog_box == NULL )
    {
      int nargs = 0;
      Arg wargs[11];
      
      PrintTimeMessage("Creating Datalog dialogbox\n" );
      datalog_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
				      "DatalogSetup");
      
      XtVaSetValues(datalog_box, XmNheight, 670,
                    XmNwidth, 800,
                    NULL);
      
      Widget mpopup = XmCreatePulldownMenu ( datalog_box, const_cast<char*>("exprPopup"), wargs, 0);
      Widget buttonx1 = XtVaCreateManagedWidget ( "Expression",  xmPushButtonWidgetClass, mpopup, NULL );
      Widget buttonx2 = XtVaCreateManagedWidget ( "Value",  xmPushButtonWidgetClass, mpopup, NULL );
      
      XmString xmstr = XmStringCreateLtoR(const_cast<char*>("Display"), XmSTRING_DEFAULT_CHARSET);
      nargs = 0;
      XtSetArg ( wargs[nargs], XmNsubMenuId,        mpopup ); nargs++;
      XtSetArg ( wargs[nargs], XmNtopAttachment,    XmATTACH_FORM ); nargs++;
      XtSetArg ( wargs[nargs], XmNtopOffset,        5 ); nargs++;
      XtSetArg ( wargs[nargs], XmNbottomAttachment, XmATTACH_NONE ); nargs++;
      XtSetArg ( wargs[nargs], XmNrightAttachment,  XmATTACH_FORM ); nargs++;
      XtSetArg ( wargs[nargs], XmNrightOffset,        5 ); nargs++;
      XtSetArg ( wargs[nargs], XmNleftAttachment,   XmATTACH_NONE ); nargs++;
      XtSetArg ( wargs[nargs], XmNadjustLast,       False ); nargs++;
      XtSetArg ( wargs[nargs], XmNlabelString,      xmstr );  nargs++;
      Widget OptionWidget = XmCreateOptionMenu(datalog_box, const_cast<char*>("exprOption"), wargs, nargs );
      nargs++;
      XtManageChild ( OptionWidget );
      XmStringFree( xmstr );
      xmstr = NULL;
      Widget CmdLineWidget = XtVaCreateManagedWidget("commandLine",
						     xmTextFieldWidgetClass, datalog_box,
						     XmNtopAttachment, XmATTACH_FORM,
						     XmNleftAttachment, XmATTACH_FORM,
						     XmNrightAttachment, XmATTACH_WIDGET,
						     XmNtopOffset, 5,
						     XmNleftOffset, 5,
						     XmNrightWidget, OptionWidget,
						     NULL);

      Widget isw = XtVaCreateManagedWidget("iWindow",
					   xmScrolledWindowWidgetClass,
					   datalog_box,
					   XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					   XmNscrollBarDisplayPolicy, XmSTATIC,
					   XmNvisualPolicy,  XmVARIABLE,
					   XmNtopWidget, CmdLineWidget,
					   XmNtopAttachment, XmATTACH_WIDGET,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   //  XmNbottomWidget, frame, 
					   XmNtopOffset, 5,
					   XmNleftOffset, 5,
					   XmNrightOffset, 5,
					   XmNshadowThickness, 2,
					   NULL);
      
      Widget ivs = XtVaCreateManagedWidget("ivScrollbar",
					   xmScrollBarWidgetClass, isw,
					   XmNorientation, XmVERTICAL,
					   NULL);
      Widget ihs = XtVaCreateManagedWidget("ihScrollbar",
					   xmScrollBarWidgetClass, isw,
					   XmNorientation, XmHORIZONTAL,
					   NULL);
      Widget ida = XtVaCreateManagedWidget("iDrawingArea",
					   xmDrawnButtonWidgetClass, isw,
					   XmNmarginHeight, 0,
					   XmNmarginWidth, 0,
					   XmNshadowThickness, 0,
					   XmNwidth, 840,
					   XmNheight, 400,
					   NULL);

      if (gcm == NULL )
	create_support_objects( datalog_box );
      
      dlog_table = new datalog_frame ( gcm, ida, ivs, ihs, CmdLineWidget, OptionWidget );
      
      dlog_table->b_box = new ButtonBox( datalog_box );
       
      Widget frame = 
	XtVaCreateManagedWidget("options_frame",
				xmFrameWidgetClass, datalog_box,
				XmNbottomAttachment, XmATTACH_WIDGET,
				XmNbottomWidget, dlog_table->b_box->wBox,
				XmNbottomOffset, 5,
				XmNleftAttachment, XmATTACH_FORM,
				XmNleftOffset, 5,
				XmNrightAttachment, XmATTACH_FORM,
				XmNrightOffset, 5,
				NULL);
      
      XtVaCreateManagedWidget("Options",
			      xmLabelWidgetClass, frame,
			      XmNchildType, XmFRAME_TITLE_CHILD,
			      NULL);
      
      Widget form = XtVaCreateManagedWidget("options_form",
					    xmFormWidgetClass, frame,
					    NULL);
      
      XtAddCallback (CmdLineWidget, XmNactivateCallback, (XtCallbackProc)datalog_frame::do_CmdLine_callback,(XtPointer)dlog_table );
      XtAddCallback(buttonx1, XmNactivateCallback, (XtCallbackProc)datalog_frame:: do_ChangeDisplay_callback, (XtPointer)dlog_table );
      XtAddCallback(buttonx2, XmNactivateCallback,  (XtCallbackProc) datalog_frame::do_ChangeDisplay_callback, (XtPointer)dlog_table );
     
      
      dlog_table->TestSummaryToggle =
	XtVaCreateManagedWidget("Collect test summary information",
				xmToggleButtonWidgetClass, form,
				XmNnavigationType, XmTAB_GROUP,
				XmNleftAttachment, XmATTACH_POSITION,
				XmNleftPosition, 4,
				XmNtopAttachment, XmATTACH_FORM,
				XmNtopOffset, 5,
 				NULL);
      
      XtAddCallback ( dlog_table->TestSummaryToggle, XmNvalueChangedCallback,
		     (XtCallbackProc)datalog_frame::do_options_changed_cb,(XtPointer)dlog_table);
      
      Widget fcLabel = 
	XtVaCreateManagedWidget("Functional Fail Count:",
				xmLabelWidgetClass, form,
				XmNleftAttachment, XmATTACH_WIDGET,
				XmNleftWidget, dlog_table->TestSummaryToggle,
				XmNleftOffset, 10,
				XmNmarginWidth, 5,
 				XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
 				XmNtopWidget, dlog_table->TestSummaryToggle,
 				XmNtopOffset, 5,
 				NULL );
      
      dlog_table->FuncFailCount = 
	XtVaCreateManagedWidget("failCount", 
				xmTextFieldWidgetClass, form,
				XmNleftAttachment, XmATTACH_WIDGET,
				XmNleftWidget, fcLabel,
				XmNleftOffset, 4,
				XmNrightAttachment, XmATTACH_NONE,
				XmNbottomAttachment, XmATTACH_FORM,
				XmNbottomOffset, 10,
				XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
				XmNtopWidget, fcLabel,
				XmNtopOffset, -5,
                XmNcolumns,	12,
				NULL);
      
      XtAddCallback ( dlog_table->FuncFailCount, XmNvalueChangedCallback,
		     (XtCallbackProc)datalog_frame::do_options_changed_cb,(XtPointer)dlog_table);
      
      Widget scLabel = 
	XtVaCreateManagedWidget("Scan Fail Count:",
				xmLabelWidgetClass, form,
				XmNleftAttachment, XmATTACH_WIDGET,
				XmNleftWidget, dlog_table->FuncFailCount,
				XmNleftOffset, 10,
				XmNmarginWidth, 5,
 				XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
 				XmNtopWidget, dlog_table->TestSummaryToggle,
 				XmNtopOffset, 5,
 				NULL );
      
      dlog_table->ScanFailCount = 
	XtVaCreateManagedWidget("scanFailCount", 
				xmTextFieldWidgetClass, form,
				XmNleftAttachment, XmATTACH_WIDGET,
				XmNleftWidget, scLabel,
				XmNleftOffset, 4,
				XmNrightAttachment, XmATTACH_NONE,
				XmNbottomAttachment, XmATTACH_FORM,
				XmNbottomOffset, 10,
				XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
				XmNtopWidget, scLabel,
				XmNtopOffset, -5,
                XmNcolumns,	12,
				NULL);
      
      XtAddCallback ( dlog_table->ScanFailCount, XmNvalueChangedCallback,
		     (XtCallbackProc)datalog_frame::do_options_changed_cb,(XtPointer)dlog_table);
      
      XtVaSetValues(datalog_box, XmNdefaultButton, CmdLineWidget, NULL);
      XtVaSetValues( isw, XmNbottomWidget, frame, NULL);
      					  
      dlog_table->b_box->addButton("Ok", NULL,
		       (XtCallbackProc)datalog_frame::do_spreadsheet_ok,
		       dlog_table, true);
      dlog_table->b_box->addButton("Apply", NULL,
		       (XtCallbackProc)datalog_frame::do_spreadsheet_apply,
		       (XtPointer)dlog_table);
      
      dlog_table->b_box->addButton("Help", NULL,
		       (XtCallbackProc)datalog_frame::do_spreadsheet_help,
		       (XtPointer)dlog_table);
      
      dlog_table->b_box->addButton(" Dismiss ", NULL,
		       (XtCallbackProc)datalog_frame::do_spreadsheet_dismiss,
		       (XtPointer) dlog_table);
      
      XtAddCallback( datalog_box, XmNmapCallback,
		     (XtCallbackProc) datalog_frame::map_callback,
		     (XtPointer)dlog_table );
      
      //   constrainShellSize(b_box->wBox, ShellMaxHeight);

      XSync(XtDisplay(datalog_box), False); // required to guarentee mapping !!

      dlog_table->Update();
    }
  else if (raise_if_managed(datalog_box))
    return;
  
  XtManageChild(datalog_box);
}

// -h- static void do_file_browse(Widget, XtPointer, XtPointer)
// internal file dialog method
static void do_file_browse(Widget, XtPointer data, XtPointer)
{
  datalog_frame *tab = (datalog_frame*) data;
   if (FSDialog == NULL)
   {
      FSDialog = CreateFileSelectionDialog( datalog_box,
                                             "Datalog",
                                             (XtCallbackProc)file_ok,
                                             (XtPointer)tab);
   }
   setFileSelectOkSensitive(FSDialog); 

   if (!raise_if_managed(FSDialog))
       XtManageChild(FSDialog);
}

// -h- void dlogsetup_loadstatus()
// function that updates the dtatlog dialog box.
void dlogsetup_loadstatus()
{
  if (datalog_box && XtIsManaged(datalog_box))
    if (dlog_table)
      {
	dlog_table->update();
	dlog_table->draw_list();
      }
}

// -h- void release_memory_for_datalog_box()
// destory the dialog box
void release_memory_for_datalog_box()
{
  if (dlog_table) delete dlog_table;
  dlog_table = 0;
}

// -h- void unload_datalog_box()
// called when test program is unloaded
// Note: empirical data suggests that this is acutally called twice.
void unload_datalog_box()
{
  if (datalog_box && XtIsManaged(datalog_box))
    XtUnmanageChild(datalog_box);
  if (dlog_table)
  {
    dlog_table->unload();
  }
}




// ######     #    #######    #            #######  #####
// #     #   # #      #      # #    #      #     # #     #
// #     #  #   #     #     #   #   #      #     # #
// #     # #     #    #    #     #  #      #     # #  ####
// #     # #######    #    #######  #      #     # #     #
// #     # #     #    #    #     #  #      #     # #     #
// ######  #     #    #    #     #  ###### #######  #####


// -h- datalog_frame::datalog_frame ( Gcm *, Widget, Widget, Widget, Widget, Widget )
// datalog spreadsheet constructor
datalog_frame::datalog_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd, Widget omb ) :
  vScroll(vsb),    // id of vert scrollbar widget
  hScroll(hsb),    // id of horizontal scrollbar widget
  dArea(da),       // id of drawing area widget
  cmdline(cmd),
  eDisplay(omb),
  menu_control(NULL),
  max_num_dl_attributes(0)
{
  Dimension wi=0, hi=0;
  cmdline = cmd;
  eDisplay = omb;
  
  NumPrinters = -1;
  NumDataviewers = -1;
  ssDlogFunc = NULL; 
  PrinterDialog = NULL; 
  DataviewerDialog = NULL; 
  dlogfunc_slist= NULL;
  printer_slist= NULL;
  dataviewer_slist= NULL;
  funcfail_flag = False;
  scanfail_flag = False;
  testsummary_flag = False;
  PrinterList = NULL; 
  
  for ( int nn=0; nn< NUM_CLIENTS; nn++ )
    {
      remote[nn].name = NULL;              // name of the client
      remote[nn].iot = EV_IO_TYPE_BEGIN;   // type of client
      remote[nn].iof = EV_IO_FLUSH_BEGIN;  // flush type
      remote[nn].streams = 0;              // which sources are hooked up
      remote[nn].other = NULL;             // socketpath, etc.
      remote[nn].status = 0;               // information about when it was aquired.
      local[nn].name = NULL;               // name of the client
      local[nn].iot = EV_IO_TYPE_BEGIN;    // type of client
      local[nn].iof = EV_IO_FLUSH_BEGIN;   // flush type
      local[nn].streams = 0;               // which sources are hooked up
      local[nn].other = NULL;              // socketpath, etc.
      local[nn].status = 0; // information about when it was aquired. 0=none, 1=sys, 2=user
      remove[nn].name = NULL;              // name of the client
      remove[nn].iot = EV_IO_TYPE_BEGIN;   // type of client
      remove[nn].iof = EV_IO_FLUSH_BEGIN;  // flush type
      remove[nn].streams = 0;              // which sources are hooked up
      remove[nn].other = NULL;             // socketpath, etc.
      remove[nn].status = 0; // information about when it was aquired. 0=none, 1=sys, 2=user
    }

  if ( getDa() )
    {
      XtVaGetValues ( getDa(), XmNfontList, &wfontlist, XtNwidth, &wi, XtNheight, &hi, NULL );
      local_coord = new iCOORD;
      if (local_coord)
	{
	  local_coord->swid = XtWindow(getDa());
	  local_coord->setScaling ( 1.0, 1.0 );     // scaling
	  local_coord->setLimits ( 0, 0, 1024, 1024 );  // viewport origin
	  local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
	  local_coord->setViewportExtents ( 1024, 1024 );  // viewport origin
	}
    }
  setBgoPointers ( local_coord, lgcm, None );
  if ( getVsb() )
    {
      XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc) scroll_vert, (XtPointer)this );
      XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc) scroll_vert, (XtPointer)this );
    }
  if ( getHsb() )
    {
      XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc) scroll_horz,(XtPointer)this );
      XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc) scroll_horz,(XtPointer)this );
    }
  if( getCmd())
    XtAddCallback ( getCmd(), XmNactivateCallback, (XtCallbackProc)datalog_frame::change_text,(XtPointer)this );
  if ( getDa())
    XtAddEventHandler ( getDa(), ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
			 | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
			 | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
			 (XtEventHandler)datalog_frame::x_events, (XtPointer)this );

  init_menus();
   
  setHeight ( -1, 27 );
  setWidth ( -1, wi/4 );
  setWidth ( 0, (wi - getWidth (-1) )/3 );
  setWidth ( 1, getWidth (0) );
  setWidth ( 2, getWidth (0) );
  setWidth ( 3, getWidth (0) );
  setWidth ( 4, getWidth (0) );
  setWidth ( 5, getWidth (0) );
  setWidth ( 6, getWidth (0) );
  setWidth ( 7, getWidth (0) );
  setWidth ( 8, getWidth (0) );
  setWidth ( 9, getWidth (0) );
  setWidth ( 10, getWidth (0) );
  setAppSelect( -2, -2 );
  setMoveDirection ( MOVE_DIR_DOWN );

  //
  // figure out how many rows this is going to have
  for (int dlog_idx = 0; dlog_idx < NUM_DLS; dlog_idx++)
  {
      int num_dl_attributes = program->getNumDatalogAttributes(dlog_idx);
      dlogs[dlog_idx].set_num_dl_attributes(num_dl_attributes);
      max_num_dl_attributes = (max_num_dl_attributes < num_dl_attributes) ? num_dl_attributes : max_num_dl_attributes;
  }
  setAppCols( NUM_DLS );
  setLocalCols( NUM_DLS );
  setAppRows( get_num_rows() );
  setLocalRows( get_num_rows() );
  
  x_configure_scrollbar ( getVsb(), getLocalRows(),
			  get_num_rows()-1, // slider size of the scrollbar
			  1, // step size ( arrow clicked size )
			  1);
  x_configure_scrollbar ( getHsb(), getLocalCols(), // maximum value of the scrollbar
			  2, // slider size of the scrollbar
			  1, // step size ( arrow clicked size )
			  1 ); // page increment size of scrollbar
}

// -h- datalog_frame::~datalog_frame()
// spreadsheet destructor
datalog_frame::~datalog_frame() // destructor, clean up everything
{
  if (NumPrinters > 0 && PrinterList != NULL)
    {
      for (int i = 0; i < NumPrinters; i++)
	if (PrinterList[i] != NULL)
	  free(PrinterList[i]); // PrinterList[i] is allocated by strdup
      free(PrinterList);
    }
  
  if (b_box)
    delete b_box;
  
  ssDlogFunc = NULL;
  wfontlist = NULL;
  if (menu_control){  delete menu_control; menu_control = NULL; }
  if (local_coord) delete local_coord;
  
  clear_client_list(EVM_REMOTE_CLIENTS);
  clear_client_list(EVM_LOCAL_CLIENTS);
  clear_client_list(EVM_REMOVE_CLIENTS);
  
  for ( int nn=0; nn< NUM_DLS; nn++ )
    dlogs[nn].clear_flags();
}

int datalog_frame::get_num_rows() const
{
    return (getAttributeRow() + max_num_dl_attributes);
}
// -h- void datalog_frame::clear_client_list( int )
// clear client proxy list
void datalog_frame::clear_client_list( int which )
{
  int nn = 0;
  if ( which == EVM_REMOTE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++ )
	{
	  if ( remote[nn].name )
	    free ( (char*)remote[nn].name );
	  remote[nn].name = NULL;              // name of the client
	  remote[nn].iot = EV_IO_TYPE_BEGIN;   // type of client
	  remote[nn].iof = EV_IO_FLUSH_BEGIN;  // flush type
	  remote[nn].streams = 0;              // which sources are hooked up
	  if ( remote[nn].other )
	    free ( (char*)remote[nn].other );
	  remote[nn].other = NULL;             // socketpath, etc.
	  remote[nn].status = 0;               // information about when it was aquired.      
	}
    } 
  else if ( which == EVM_LOCAL_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++ )
	{      
	  if ( local[nn].name )
	    free ( (char*) local[nn].name );
	  local[nn].name = NULL;              // name of the client
	  local[nn].iot = EV_IO_TYPE_BEGIN;   // type of client
	  local[nn].iof = EV_IO_FLUSH_BEGIN;  // flush type
	  local[nn].streams = 0;              // which sources are hooked up
	  if ( local[nn].other )
	    free ( (char*) local[nn].other );
	  local[nn].other = NULL;             // socketpath, etc.
	  local[nn].status = 0;               // information about when it was aquired.
	}
    }
  else if ( which == EVM_REMOVE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++ )
	{      
	  if ( remove[nn].name )
	    free ( (char*) remove[nn].name );
	  remove[nn].name = NULL;              // name of the client
	  remove[nn].iot = EV_IO_TYPE_BEGIN;   // type of client
	  remove[nn].iof = EV_IO_FLUSH_BEGIN;  // flush type
	  remove[nn].streams = 0;              // which sources are hooked up
	  if ( remove[nn].other )
	    free ( (char*) remove[nn].other );
	  remove[nn].other = NULL;             // socketpath, etc.
	  remove[nn].status = 0;               // information about when it was aquired.
	}
    }
}

// -h- int datalog_frame::seek_client_list( int, const char *, EV_IO_TYPE  )
// is the requested name/type present in one of the 3 lists of clients
int datalog_frame::seek_client_list( int which, const char *name, EV_IO_TYPE iot )
{
  if ( name == NULL ) return False;
  int nn = 0;
  if ( which == EVM_REMOTE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	{
	  if ( remote[nn].name == NULL ) break;
	  if ( get_clean_name(remote[nn].name) && get_clean_name1(name) )  //SPR162322
	    if ( strcmp ( get_clean_name(remote[nn].name), get_clean_name1(name) ) == 0 
		 && remote[nn].iot == iot )
	      return True;
 	}
    }
  else if ( which == EVM_LOCAL_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	{
	  if ( local[nn].name == NULL ) break;
	  if ( get_clean_name(local[nn].name) && get_clean_name1(name))  //SPR162322
	    if ( strcmp ( get_clean_name(local[nn].name), get_clean_name1(name) ) == 0 
		 && local[nn].iot == iot )
	      return True;
  	}
    }
  else if ( which == EVM_REMOVE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	{
	  if ( remove[nn].name == NULL ) break;
	  if ( get_clean_name(remove[nn].name) && get_clean_name1(name) )  //SPR162322
	    if ( strcmp ( get_clean_name(remove[nn].name), get_clean_name1(name) ) == 0 
		 && remove[nn].iot == iot )
	      return True;
  	}
    }
  return False;
} 

// -h- void datalog_frame::add_client_list( int, const char *,
// 		      EV_IO_TYPE, EV_IO_FLUSH,
// 		      long unsigned int, const char * ) 
// adds a client description into one of the client lists
void datalog_frame::add_client_list( int which, const char *name,
		      EV_IO_TYPE iot, EV_IO_FLUSH iof,
		      unsigned int strm, const char *sok ) 
{
  int nn = 0;
  if ( which == EVM_REMOTE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	if ( remote[nn].name == NULL ) break;

      if ( name && name[0] != '\0' ) 
	{
	  remote[nn].name=strdup(name);
	  remote[nn].iot = iot;
	  remote[nn].iof = iof;
	  remote[nn].streams = strm;
	  if ( sok ) remote[nn].other = strdup(sok);
	  remote[nn].status = 1;
	}
    } 
  else if ( which == EVM_LOCAL_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	if ( local[nn].name == NULL ) break;
      
      if ( name && name[0] != '\0' ) 
	{
	  local[nn].name = strdup (name);
	  local[nn].iot = iot;
	  local[nn].iof = iof;
	  local[nn].streams = strm;
	  if ( sok ) local[nn].other = strdup(sok);
	  local[nn].status = 2;
	}
    }
  else if ( which == EVM_REMOVE_CLIENTS )
    {
      for ( nn=0; nn<NUM_CLIENTS; nn++) // find next unused slot 
	if ( remove[nn].name == NULL ) break;

      if ( name && name[0] != '\0' ) 
	{
	  remove[nn].name = strdup (name); 
	  remove[nn].iot = iot;
	  remove[nn].iof = iof;
	  remove[nn].streams = strm;
	  if ( sok ) remove[nn].other = strdup(sok); 
	  remove[nn].status = 16;
	}
    }
}

// -h- void datalog_frame::resync_data()
// used in map callback to resync program data into column_datalog dlogs
void datalog_frame::resync_data()
{
  char *ibuff0 = NULL;
  char *iimm0 = NULL;
  
  for ( int nn=0; nn< NUM_DLS; nn++ )
    {
      iimm0 = strdup(program->getDatalogString(nn, DL_IMM_COL, 0 ));
      ibuff0 = strdup(program->getDatalogString(nn, DL_BUFF_COL, 0 ));
      
      if ( ibuff0 != NULL && ibuff0[0]!= '\0' )
	{
	  dlogs[nn].set_dlog_num (nn);
	}
      else if ( iimm0 != NULL && iimm0[0]!= '\0' )
	{
	  dlogs[nn].set_dlog_num (nn);
	}
      else
	{
	  if ( dlogs[nn].has_change() == False ) // nothing there
	    {
	      dlogs[nn].set_dlog_num (-1);
	    }
	  else // were building a virtual dlog
	    {
	      dlogs[nn].set_dlog_num (nn);
	    }
 	}
      
      if ( iimm0 ) { free (iimm0); iimm0 = NULL; }
      if ( ibuff0 ) { free (ibuff0); ibuff0 = NULL; }
    }

  update();
}

// -h- void datalog_frame::setWindowExtents ( int, int, int )
// spreadsheet internal method 
void datalog_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       if ( dArea && XtWindow(dArea) > 0 )
	 draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

// -h- void datalog_frame::clearWindow()
// spreadsheet internal method 
void datalog_frame::clearWindow()
{
  if ( local_coord->getSwid() == 0 ) // window id was not valid on creation!
      local_coord->setSwid ( XtWindow(getDa()) ); // try to re-install.
  if ( dArea && XtWindow(dArea) > 0 )
     XClearWindow ( XtDisplay(getDa()), XtWindow(getDa() ) );
}

// -h- bgo_frame* datalog_frame::userCreateBgo()
// spreadsheet internal method, the bgo factory...
bgo_frame* datalog_frame::userCreateBgo()
{
  opBgo *return_bgo = new opBgo ( local_coord, local_gcm, wfontlist);
  return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

// -h- void datalog_frame::simpleConnect()
// spreadsheet internal method - maps text to cells
void datalog_frame::simpleConnect()
{
  int arow = -1 , acol = -1, count = 0;  
  for ( count=0; count<cache_length; count++ ) 
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) 
	  {
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, get_editable(arow, acol) );
	    bgo_cache[count]->setName ( (char*)get_object_string(arow, acol, expr_display, SITE_1) );
	  }
    }    
}

// -h- int datalog_frame::get_editable ( int, int )
// spreadsheet internal method - is cell editable?
int datalog_frame::get_editable ( int row, int col )
{
  if ( row == ROW_M1 ) return 8;

  int rowId = convertRowId(row);
  if ( rowId == RowDestinationStart ) return 8; // destinations
  if ( rowId == RowAttributesStart ) return 8; // Attributes

  if ( col < COL_0 || row < ROW_M1 ) return 8;  // needed for traversal checks...
  if ( col >= getLocalCols() ) return 6; 
  if ( row >= getLocalRows() ) return 6; 
  if ( col>= 0 && col <NUM_DLS ) // if no object gray all but row 0
    if (dlogs[col].get_dlog_num() == -1 && row != 0 ) return 6;

  int dest_num = row == RowPrimaryFile ? 100 : row == RowPrinterDest ? 101 : row == RowDataviewerDest ? 102 : row == RowSocketDest ? 103 : -1;
  if ( dest_num > 0 )
    {
      const char *string = program->getDatalogString(col, dest_num, VAL_DISPLAY_MODE);
      if ( string != NULL && strcmp(string, "disabled") == 0 )
        {
            dlogs[col].change_string ( row, (char *)"");
            return 6;
        }
    }

  return 0;
}

// -h- const char *datalog_frame::get_object_string( int, int, int, int )
// spreadsheet internal method - returns user strings
const char *datalog_frame::get_object_string( int row, int col, int dxmode, int /* site */  )
{
    int rowId = convertRowId(row);

    if (col == COL_M1)
    {
           if ( rowId == RowDlogMethod )  return ("Datalog Method");
      else if ( rowId == RowDlogMode )  return ("Mode");
      else if ( rowId == RowDlogType )  return ("Type");
      else if ( rowId == RowEnableExp )  return ("Enable Expression");
      else if ( rowId == RowSampleFreq )  return ("Sample Frequency");
      else if ( rowId == RowTestID )  return ("Test ID Filter");
      else if ( rowId == RowFileFreq )  return ("File Frequency");
      else if ( rowId == RowDestinationStart )  return ("Destinations");
      else if ( rowId == RowPrimaryFile )  return ("  File");
      else if ( rowId == RowPrinterDest )  return ("  Printer");
      else if ( rowId == RowDataviewerDest )  return ("  DataViewer");
      else if ( rowId == RowSocketDest ) return ("  Socket");
      else if ( rowId == RowAttributesStart  ) return ("Attributes");
    }
  else
  {
    if ( col >= 0 && col < NUM_DLS ) // get data
	return dlogs[col].get_string ( row, dxmode ); 
  }

  return ( "" );
}

// -h- void datalog_frame::set_object_string( int, int, const char * )
// spreadsheet internal method - sets user strings
void datalog_frame::set_object_string( int row, int col, const char *str )
{
  if ( col >= 0 && col < NUM_DLS ) // get data
    if ( row >= 0 && row < get_num_rows() )
      {
	dlogs[col].change_string ( row, (char*)str );
      } 
  update();
  buttons_sensitive(); 
}

// -h- void datalog_frame::clear_col_datalog ( int  )   
// for user clearing of a dlog column
void datalog_frame::clear_col_datalog ( int col )   
{
  if ( col >= 0 && col < NUM_DLS ) // get data
  {
     for( int ii = 0; rowOrderIOType[ii].my_order != RowDlogIndex; ii++ )
     {      
        const char* astr = dlogs[col].get_string( rowOrderIOType[ii].my_order );
        if( astr && astr[0] )
           add_client_list( EVM_REMOVE_CLIENTS,
                            astr,
                            rowOrderIOType[ii].my_type,
                            EV_IO_FLUSH_BEGIN,
                            dlog_to_enum( col ),
                            ( ( rowOrderIOType[ii].my_order == RowSocketDest )
                              ? dlogs[col].get_socketpath()
                              : NULL ));
      
     }
	
      dlogs[col].clear_flags();  // clear out the holder 
      for (int row = RowDlogMethod; row < dlogs[col].get_num_rows(); row++)
          if (row != RowDestinationStart && row != RowAttributesStart)
              dlogs[col].set_flag(row, EVM_FLAG_USER); // retag it as user requested empty
    }
  resync_data();
  buttons_sensitive ();
}

// -h- int datalog_frame::selectNextCell( int )
// spreadsheet internal method
// performs function to move the selected cell 9-9-93 VG
int datalog_frame::selectNextCell( int do_update )
{
  int move_return = False;
  if ( move_direction != MOVE_DIR_NONE ) // invoke cursor movement if its suppose to be moving
    {
      int new_row = -1;
      int new_col = -1;
      int row = getSelectRow();  // returns select obj row
      int col = getSelectCol();  // returns select obj col
      if ( move_direction == MOVE_DIR_DOWN  ) // move down
	{
	  if ( row+1 == getAppRows() )// if its at the end, wrap it to the 1st row
	    new_row = 0;
	  else 
	    new_row = row+1;

	  // if its read only, skip it too.
	  if ( get_editable (new_row, col) > 0 ) // read only
	    {
	      while ( new_row != getAppRows() ) // scan to the end
		{
		  if ( get_editable (new_row, col) == 0 ) break; // found editable
		  new_row ++; // inc rows 
		}
	    }
	  // else just increment it.
	  
	  new_col = col;
	}
      else if ( move_direction == MOVE_DIR_RIGHT ) // move right
	{  
	  new_row = row;
	  new_col = col+1; 
        }
      else if ( move_direction == MOVE_DIR_LEFT  ) // move left
        {
            new_row = row;
            new_col = col-1; 
        }
      else if ( move_direction == MOVE_DIR_UP ) // move up
        {
	  new_row = row-1;
	  new_col = col; 
        }
      setAppSelect( new_row, new_col );
      move_return = True;
    }

  if ( do_update == True )
    {
      update();
      iCOORD *cx = get_coord(); 
      if ( cx )
	if ( cx->swid > 0 )
	  draw_list();
    }
  return ( move_return ); 
}


// -h- datalog_frame::DragCancel()
// spreadsheet internal method
void datalog_frame::DragCancel()
{
}

// -h- int datalog_frame::DragStart ( int, int, int ) 
// spreadsheet internal method
// user drag and drop 1-6-94 VG
int datalog_frame::DragStart ( int xpos, int ypos, int modifier_key ) 
{
  bgo_frame *selectedBgo = NULL;
  
  setDropStatus( False );
  selectedBgo = findBgo ( xpos, ypos );
  if ( selectedBgo ) {
    int row = selectedBgo->getAppRow();
    int col = selectedBgo->getAppCol();
    if ( row >= 0 )
      if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
	{
	  if ( modifier_key & ControlMask ) {
	    local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
	  }
	  else {
	    local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
	  }
	  setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
	  setDropStatus( True );
	}
  }
  return ( getDropStatus() );
}

// -h- void datalog_frame::DropSiteUpdate ( int, int, int )
// spreadsheet internal method
// user drag and drop 1-6-94 VG
void datalog_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key )
{
  bgo_frame *selectedBgo = NULL;
  
  if ( getDropStatus() == True ) {
    XUndefineCursor( local_gcm->get_display(), local_coord->swid );
    XFlush( local_gcm->get_display() );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      int udrag_row = getDragSource(EV_DRAG_ROW);
      int udrag_col = getDragSource(EV_DRAG_COL);

      if ( row == -1 || col == -1 )
	{
	  setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	  setDropStatus ( False );
	  return;
	}
      if ( (row == udrag_row) && (col == udrag_col) )  // doh!
	{
	  setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	  setDropStatus ( False );
	  return;
	}
      if ( modifier_key & ControlMask )
	{  // copy
	  set_object_string( row, col, get_object_string(udrag_row, udrag_col, EXP_DISPLAY_MODE,SITE_1) );
	}
      else 
	{  // move
	  set_object_string( row, col, get_object_string(udrag_row, udrag_col, EXP_DISPLAY_MODE,SITE_1) );
	  set_object_string( udrag_row, udrag_col, "" );
	}
      
    }
    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
    setDropStatus ( False );
    update();
    draw_list();
  }
}

// -h- void datalog_frame::init_edlog ( int, EV_IO_TYPE, EV_IO_FLUSH, 
//				 const char*, const char* )
// transfer evxio client information into the database for the 
// spreadsheet on map, which will be used until an OK or apply is pressed.
void datalog_frame::init_edlog ( int dnum, EV_IO_TYPE iot, EV_IO_FLUSH iof, 
				 const char* name1, const char*sockpath )
{
  if ( dnum >= 0 && dnum < NUM_DLS )
    {
      switch ( iot )
	{
	case EV_IO_TYPE_FILE:
	  {
	    dlogs[dnum].set_string ( RowPrimaryFile, name1, EXP_DISPLAY_MODE );
	    dlogs[dnum].set_string ( RowPrimaryFile, get_clean_name(name1), VAL_DISPLAY_MODE );
	    dlogs[dnum].set_flag ( RowPrimaryFile, EVM_FLAG_NONE ); // EVM_FLAG_EVXIO );
	  }
	break;
	case EV_IO_TYPE_DATAVIEWER:
	  {
	    dlogs[dnum].set_string ( RowDataviewerDest, name1,EXP_DISPLAY_MODE );
	    dlogs[dnum].set_string ( RowDataviewerDest, name1,VAL_DISPLAY_MODE );
	    dlogs[dnum].set_flag ( RowDataviewerDest, EVM_FLAG_NONE ); // EVM_FLAG_EVXIO );
	  }
	break;
	case EV_IO_TYPE_PRINTER:  
	  {
	    char iprint[1024];
	    switch (iof) // factor in flushing...
	      {
	      case EV_IO_FLUSH_TEST:
		sprintf( iprint,"%s#End Of Test", name1 ); 
		break;
		//case EV_IO_FLUSH_LOT: sprintf( iprint,"%s#End Of Lot", name1 ); break;  
	      case EV_IO_FLUSH_DUT:
		sprintf( iprint,"%s#None", name1 );  
		break;
	      case EV_IO_FLUSH_WAFER:
		sprintf( iprint,"%s#End Of Wafer", name1 ); 
		break;
	      case EV_IO_FLUSH_END:
	      default :
		sprintf( iprint,"%s#", name1 );  
		break;
	      }
	    dlogs[dnum].set_string ( RowPrinterDest, iprint, EXP_DISPLAY_MODE );
	    dlogs[dnum].set_string ( RowPrinterDest, iprint, VAL_DISPLAY_MODE );
	    dlogs[dnum].set_flag ( RowPrinterDest, EVM_FLAG_NONE ); // EVM_FLAG_EVXIO );
	  }
	break;
	case EV_IO_TYPE_SOCKET:
	  {
	    dlogs[dnum].set_string ( RowSocketDest, name1,EXP_DISPLAY_MODE );
	    dlogs[dnum].set_string ( RowSocketDest, name1,VAL_DISPLAY_MODE );
	    dlogs[dnum].set_flag ( RowSocketDest, EVM_FLAG_NONE ); // EVM_FLAG_EVXIO );
	    dlogs[dnum].set_string ( RowDestinationStart, sockpath, VAL_DISPLAY_MODE );
	    dlogs[dnum].set_flag ( RowDestinationStart, EVM_FLAG_NONE ); // EVM_FLAG_EVXIO );
	  }
	break;
	case EV_IO_TYPE_BEGIN :
	case EV_IO_TYPE_XTERM :
	case EV_IO_TYPE_UTLI :
	case EV_IO_TYPE_USOCKET :
	case EV_IO_TYPE_EMACS :
	case EV_IO_TYPE_TLI :
	case EV_IO_TYPE_STREAM :
	case EV_IO_TYPE_END :
	  break; // no actions for these
	}
    }
}

// -h- void datalog_frame::change_text(Widget, XtPointer, XtPointer)
// spreadsheet internal method - command line handling
void datalog_frame::change_text(Widget text_widget, XtPointer client, XtPointer)
{
  datalog_frame *frame = (datalog_frame *)client; 
  char *new_data = XmTextFieldGetString(text_widget);
  int row = frame->getSelectRow();
  int col = frame->getSelectCol();
  frame->set_object_string ( row, col, new_data ); 
  
  if ( frame->selectNextCell() )
    {
      bgo_frame *selectedBgo = frame->getSelectedBgo();
      if ( selectedBgo ) 
	{
	  if ( row != frame->getSelectRow() )
	    row = frame->getSelectRow();
	  if ( col != frame->getSelectCol() )
	    col = frame->getSelectCol();
	  XmTextFieldSetString( text_widget, (char*)frame->get_object_string(row, col, EXP_DISPLAY_MODE, SITE_1) );
	}
    }
  frame->update();
  iCOORD *cx = frame->get_coord(); 
  if (cx)
    if ( cx->swid > 0 )
      frame->draw_list();

  frame->buttons_sensitive ();

  if ( new_data ) XtFree (new_data);
}


// -h- void datalog_frame::init_menus()
// initialize the multimenu for the different columns
void datalog_frame::init_menus() 
{
  menu_control = new evm_multimenu ( getDa(), 12 );
  menu_control->set_info_pointer ( (XtPointer)this );
  
  menu_control->add_menu ( 0,  "immbuff" , (XtCallbackProc)datalog_frame::do_format_menu );
  menu_control->add_menu_entry( 0, XmTITLE  ); // User datalog formatting Functions
  menu_control->add_menu_entry( 0, XmSEPARATOR );
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // Find...
  menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // clear
  
  menu_control->add_menu ( 1, "ModeMenu" , (XtCallbackProc)datalog_frame::do_mode_menu );
  menu_control->add_menu_entry( 1, XmTITLE  );
  menu_control->add_menu_entry( 1, XmSEPARATOR );
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // Immediate
  menu_control->add_menu_entry( 1, XmPUSHBUTTON );  // Buffered
  
  menu_control->add_menu ( 2, "enableexp" , (XtCallbackProc)datalog_frame::do_enable_menu );
  menu_control->add_menu_entry( 2, XmTITLE  );     // enable
  menu_control->add_menu_entry( 2, XmSEPARATOR );
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // Dlog:FilterOn
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // Dlog:FailOnly
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // Dlog:FilterOff
  menu_control->add_menu_entry( 2, XmPUSHBUTTON );  // clear
  
  menu_control->add_menu ( 3, "DefaultMenu" , NULL);
  menu_control->add_menu_entry( 3, XmTITLE  ); 
  
  menu_control->add_menu ( 4, "NoSelectMenu" , NULL);
  menu_control->add_menu_entry( 4, XmTITLE  ); 
  
  menu_control->add_menu ( 5, "FileFreqMenu" , (XtCallbackProc)datalog_frame::do_file_freq_menu );
  menu_control->add_menu_entry( 5, XmTITLE  );     // enable
  menu_control->add_menu_entry( 5, XmSEPARATOR );
  menu_control->add_menu_entry( 5, XmPUSHBUTTON );  // DlogFreq:Session
  menu_control->add_menu_entry( 5, XmPUSHBUTTON );  // DlogFreq:Lot
  menu_control->add_menu_entry( 5, XmPUSHBUTTON );  // DlogFreq:Sublot
  menu_control->add_menu_entry( 5, XmPUSHBUTTON );  // DlogFreq:Wafer
  
  menu_control->add_menu ( 6, "FileDestMenu" , (XtCallbackProc)datalog_frame::do_file_dest_menu );
  menu_control->add_menu_entry( 6, XmTITLE  );     // enable
  menu_control->add_menu_entry( 6, XmSEPARATOR );
  menu_control->add_menu_entry( 6, XmPUSHBUTTON );  // Default File
  menu_control->add_menu_entry( 6, XmPUSHBUTTON );  // Browse
  menu_control->add_menu_entry( 6, XmPUSHBUTTON );  // Clear
  
  menu_control->add_menu ( 7, "PrinterDestMenu", (XtCallbackProc)datalog_frame::do_printer_dest_menu );
  menu_control->add_menu_entry( 7, XmTITLE);      //  0 - Output Destination ContextLabel1
  menu_control->add_menu_entry( 7, XmSEPARATOR);  //  1 - separator
  menu_control->add_menu_entry( 7, XmPUSHBUTTON); //  2 - Printer   
  menu_control->add_menu_entry( 7, XmPUSHBUTTON); //  3 - Clear  
  menu_control->add_menu_entry( 7, XmSEPARATOR);  //  4 - separator 
  menu_control->add_menu_entry( 7, XmTITLE);      //  5 - Output Event   
  menu_control->add_menu_entry( 7, XmPUSHBUTTON); //  6 - End of Test ContextEndTest
  menu_control->add_menu_entry( 7, XmPUSHBUTTON); //  7 - None
  
  menu_control->add_menu ( 8, "DvDestMenu", (XtCallbackProc)datalog_frame::do_dv_dest_menu );
  menu_control->add_menu_entry( 8, XmTITLE);      //  0 - Output Destination ContextLabel1
  menu_control->add_menu_entry( 8, XmSEPARATOR);  //  1 - separator 
  menu_control->add_menu_entry( 8, XmPUSHBUTTON); //  2 - New...
  menu_control->add_menu_entry( 8, XmPUSHBUTTON); //  3 - Default 
  menu_control->add_menu_entry( 8, XmPUSHBUTTON); //  4 - Select...
  menu_control->add_menu_entry( 8, XmPUSHBUTTON); //  5 - Clear
  
  menu_control->add_menu ( 9, "SocketDestMenu", (XtCallbackProc)datalog_frame::do_socket_dest_menu );
  menu_control->add_menu_entry( 9, XmTITLE);      //  0 - Output Destination ContextLabel1
  menu_control->add_menu_entry( 9, XmSEPARATOR);  //  1 - separator 
  menu_control->add_menu_entry( 9, XmPUSHBUTTON); //  2 - Socket      
  menu_control->add_menu_entry( 9, XmPUSHBUTTON); //  3 - Socket Path  
  menu_control->add_menu_entry( 9, XmPUSHBUTTON); //  4 - Clear  
                                                  // 
  menu_control->add_menu ( 10, "DlogAttributeMenu" , (XtCallbackProc)datalog_frame::do_dlog_attribute_menu );
  menu_control->add_menu_entry( 10, XmTITLE  );     // Attribute Name
  menu_control->add_menu_entry( 10, XmSEPARATOR );
  menu_control->add_menu_entry( 10, XmPUSHBUTTON );  // AttributeName : True
  menu_control->add_menu_entry( 10, XmPUSHBUTTON );  // AttributeName : False

  menu_control->add_menu ( 11, "TypeMenu" , (XtCallbackProc)datalog_frame::do_type_menu );
  menu_control->add_menu_entry( 11, XmTITLE  );
  menu_control->add_menu_entry( 11, XmSEPARATOR );
  menu_control->add_menu_entry( 11, XmPUSHBUTTON );  // Production
  menu_control->add_menu_entry( 11, XmPUSHBUTTON );  // Inline QA

}   

// -h- void datalog_frame::map_callback ( Widget, XtPointer, XtPointer )
// actions that occur when the datalog dialog box is mapped (viewed)
void datalog_frame::map_callback ( Widget, XtPointer client_data, XtPointer )
{
  datalog_frame *frame = ( datalog_frame *)client_data;
  if (frame)
    { 
      Dimension width=0, height=0;
      XtVaGetValues ( frame->getDa(), XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
      frame->setWindowExtents ( width, height ); // get the current size of the sheet window

      frame->clear_client_list (EVM_REMOTE_CLIENTS); // clear all these, we'll be filling them 
      frame->clear_client_list (EVM_LOCAL_CLIENTS);  // while the dialog is up, closing.
      frame->clear_client_list (EVM_REMOVE_CLIENTS);

      frame->UpdateClientList();    // look at the testheads client database, make a copy of it
      frame->resync_data();         // fix columns that are not data bearing
      frame->UpdateToggleButtons(); // make the toggles and text match the current system values
      frame->update();              // make the new values displayable in the spreadsheet
      
      // 157212 MEM 03/03/2015 When the swid is first cached, the window may not yet be realiized.
      // If it is not realized, then it will be 0 and the draw_list will cause an XLib Bad Window error.
      // clearWindow will actually go out and get the window id now that everything is available.
      if ( frame->get_coord() && frame->get_coord()->getSwid() == 0 )
      {
          frame->clearWindow();
      }
      frame->draw_list();

      int row = frame->getSelectRow();  // re-select selected cell
      int col = frame->getSelectCol();
      Widget CmdLine = frame->getCmd();
      const char* CurrVal = (const char*) frame->get_object_string(row,col, EXP_DISPLAY_MODE,1); 
      XmTextSetString(CmdLine,(char *) (CurrVal?CurrVal:"" ));
      frame->buttons_sensitive ();

      int mxattr=0; // 148615 VG sb fixer on map, perhaps load 
      for (int dlog_idx = 0; dlog_idx < NUM_DLS; dlog_idx++)
	{
	  int attrs = program->getNumDatalogAttributes(dlog_idx);
	  if (attrs>mxattr ) mxattr = attrs;
	}
      frame->setLocalRows( mxattr + getAttributeRow() );
      x_configure_scrollbar (  frame->getVsb(), frame->getLocalRows(),
			       frame->getCreatedRows()-2, // slider size of the scrollbar
			       1, // step size ( arrow clicked size )
			       frame->getCreatedRows()-2);
    }
}

// -h- void datalog_frame::x_events ( Widget, XtPointer, XEvent * )
// spreadsheet internal method - handles mouse events
void datalog_frame::x_events ( Widget widget, XtPointer client, XEvent *event )
{
  static int first_expose = False;
  static Time oldtime;
  datalog_frame *frame = (datalog_frame *)client; 
  bgo_frame *lastTh = NULL;
  bgo_frame *selectedBgo = NULL;
  int row = -2, col = -2;
  
  switch ( event->type ) 
    {
    case Expose :
      if ( first_expose == False )
        {
	  Dimension width = 0, height = 0;   // window extents
	  XtVaGetValues ( widget, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
	  frame->clearWindow();
	  frame->setWindowExtents ( width, height );
	  frame->update();
	  first_expose = True;
        }
       while ( XCheckWindowEvent( XtDisplay(widget), XtWindow (widget), ExposureMask, event) ) 
	 ;  // compress expose    
       frame->draw_list();
      break;
    case ButtonPress :
      if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
	{
	  lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
	  if ( lastTh )
	    {
	      lastTh->setSelect(0);
	      lastTh->show();
	    }

	  selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
	  if ( selectedBgo )
	    {
	      row = selectedBgo->getAppRow();
	      col = selectedBgo->getAppCol();
	      frame->setAppSelect ( row, col );
	      selectedBgo->setSelect(1);
	      selectedBgo->show();
	      if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) 
		{
		  selectedBgo->setSelect(1);
		  selectedBgo->show(); // sets selected row, col
		  XmTextFieldSetString( frame->getCmd(), 
					(char*)frame->get_object_string ( row, col, EXP_DISPLAY_MODE,1 ) ); 
		  frame->setAppSelect(row, col);
		  evm_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );		  
		}
	    }
	  else // clicked somewhere not editable or there is no bgo there
	    {
	      frame->setAppSelect ( -2,-2 );
	      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") ); 
	      evm_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );		  
	    }

	  if ( event->xbutton.button == 3 )
	    {
	      row = frame->getSelectRow();
	      col = frame->getSelectCol();
	      evm_multimenu *menu = frame->get_menu();
	      if ( menu ) 
		{
              int rowId = convertRowId(row);

		  if ( col < 0 ) // in the title column
		    menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		  else if ( frame->get_editable(row,col) == 0 )
		    {
		      if ( rowId == RowDlogMethod ) menu->popup_menu ( 0, (XButtonPressedEvent*)event );
		      if ( rowId == RowDlogMode ) menu->popup_menu ( 1, (XButtonPressedEvent*)event );
		      if ( rowId == RowEnableExp ) menu->popup_menu ( 2, (XButtonPressedEvent*)event );
		      if ( rowId == RowSampleFreq ) menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		      if ( rowId == RowTestID ) menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		      if ( rowId == RowFileFreq ) menu->popup_menu ( 5, (XButtonPressedEvent*)event );
		      if ( rowId == RowDestinationStart ) menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		      if ( rowId == RowPrimaryFile ) menu->popup_menu ( 6, (XButtonPressedEvent*)event );
              if ( rowId == RowDlogType ) menu->popup_menu ( 11, (XButtonPressedEvent*)event );

		      if ( rowId == RowPrinterDest )
			{
			  // needs preconditioning, if there is no text in row 8, grey out menu entries 5,6,7
			  const char *what = frame->get_object_string(  row, col, EXP_DISPLAY_MODE,1 );
			  if (what && what[0] != '\0' ) // has contents
			    {
			      menu->enable_menu_entry ( 7, 5 );  
			      menu->enable_menu_entry ( 7, 6 );  
			      menu->enable_menu_entry ( 7, 7 );  
 			    }
			  else // empty
			    {
			      menu->disable_menu_entry ( 7, 5 );
			      menu->disable_menu_entry ( 7, 6 );
			      menu->disable_menu_entry ( 7, 7 );
			    }
			  menu->popup_menu ( 7, (XButtonPressedEvent*)event );
			}
		      if ( rowId == RowDataviewerDest ) menu->popup_menu ( 8, (XButtonPressedEvent*)event );
		      if ( rowId == RowSocketDest )
			{
			  // needs preconditioning, if there is no text in row 10, grey out menu entry 3
			  const char *what = frame->get_object_string( row, col, EXP_DISPLAY_MODE,1 );
			  if (what && what[0] != '\0' ) // has contents
			    menu->enable_menu_entry ( 9, 3 );  
			  else // empty
			    menu->disable_menu_entry ( 9, 3 );
			  menu->popup_menu ( 9, (XButtonPressedEvent*)event );
			}
                      else if (rowId >= getAttributeRow())
                      {
                          menu->popup_menu ( 10, (XButtonPressedEvent*)event );
                      }
		    }
		  else // an empty column, make it find the datalog method
		    {
		      if ( rowId >= RowDlogMethod && rowId < RowMax ) 
			{
			  if (rowId == RowDestinationStart)
			    {
			      if ( frame->get_editable(row-1,col) == 0 ) // valid col
				menu->popup_menu ( -1, (XButtonPressedEvent*)event );
			      else
				menu->popup_menu ( 0, (XButtonPressedEvent*)event );
			    }
			  else
			    menu->popup_menu ( 0, (XButtonPressedEvent*)event );
			}
		      else 
			menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		    }
		}
	    }
	}
      if ( event->xbutton.button == 2 ) 
	{
	  int dnd = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  if ( dnd == False ) // cant drag anything, lets try resizing it !
	    {
	      XRectangle Rc[1];
	      Rc[0].x = Rc[0].y = 0;
	      Rc[0].width = Rc[0].height = 32000;
	      Gcm *gcmx = frame->get_gcm();
	      XSetClipRectangles( gcmx->get_display(), (GC)gcmx->get_GC(5), 0, 0, Rc, 1, Unsorted );
	      frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	    }
	}
       oldtime = event->xbutton.time;
      break;

    case ConfigureNotify :
      frame->setWindowExtents( event->xconfigure.width, event->xconfigure.height);
      frame->update();
      if (frame->getVsb())
	x_configure_scrollbar ( frame->getVsb(), frame->getLocalRows(),
				frame->getCreatedRows()-2, // slider size of the scrollbar
				1,  // step size ( arrow clicked size )
				frame->getCreatedRows()-2 );  // page increment size of scrollbar
      if (frame->getHsb())
	x_configure_scrollbar (  frame->getHsb(), frame->getLocalCols(),
				   frame->getCreatedCols()-2, // slider size of the scrollbar
				   1,  // step size ( arrow clicked size )
				   frame->getCreatedCols()-2 );  // page increment size of scrollbar
      break;

    case LeaveNotify :
      frame->DragCancel();
      frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      break;

    case ButtonRelease:
      if ( event->xbutton.button == 2  )
	{
	  frame->DropSiteUpdate( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  frame->stopDragArea( event->xbutton.x, event->xbutton.y );
	}
      break;
    case MotionNotify:
      if ( event->xmotion.state & Button2Mask )
	frame->motionDragArea( event->xmotion.x, event->xmotion.y );
      break;
    }  
}






// -h- void datalog_frame::scroll_horz ( Widget, XtPointer, XmScrollBarCallbackStruct * )
// spreadsheet internal method
void datalog_frame::scroll_horz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    datalog_frame *frame = (datalog_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

// -h- void datalog_frame::scroll_vert ( Widget, XtPointer, XmScrollBarCallbackStruct * )
// spreadsheet internal method
void datalog_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    datalog_frame *frame = (datalog_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

void update_datalog_setup()  // utility to update the contents, 148615  VG
{
  if (datalog_box && XtIsManaged(datalog_box))
    {
      PrintTimeMessage("Datalog dialogbox updating\n" );
      XtCallCallbacks ( datalog_box, XmNmapCallback, NULL );
      if (dlog_table) // and force layout and redraw
	{
	  dlog_table->update();
	  dlog_table->draw_list();
	}
    }
}
