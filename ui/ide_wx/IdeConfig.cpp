//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeFrame.cpp
// Created: Mar 7, 2007
// Description:
//   app globals and persistance  
#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif

#ifndef TREELISTCTRL_H
#endif


#ifndef IDECONFIG_H
#endif
#include "guibuilder.h"  // add in VG
#include <wx/tokenzr.h>
#include <wx/propgrid/advprops.h>
#include <wx/propgrid/propdev.h>

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(appAtoms);

IdeAtom::IdeAtom ( const wxString &cname, int voltl, const wxString &defvalue ) 
  : m_name (cname),
    m_volitle (voltl),
    m_native_type(wxConfigBase::Type_String),
    m_native_long(0),
    m_native_double(0.0),
    m_native_bool(false),
    m_native_string(defvalue),
    m_edit_long (0),
    m_edit_double(0.0), 
    m_edit_bool (false),
    m_edit_string (defvalue)
{
}

IdeAtom::IdeAtom ( const wxString &cname, int voltl, signed int defvalue ) 
  : m_name (cname),
    m_volitle (voltl),
    m_native_type(wxConfigBase::Type_Integer),
    m_native_long(defvalue),
    m_native_double(0.0),
    m_native_bool(false),
    m_native_string(),
    m_edit_long (defvalue),
    m_edit_double(0.0), 
    m_edit_bool (false),
    m_edit_string (){
}
 
IdeAtom::IdeAtom ( const wxString &cname, int voltl, double defvalue ) 
  : m_name (cname),
    m_volitle (voltl),
    m_native_type(wxConfigBase::Type_Float),
    m_native_long(0),
    m_native_double(defvalue),
    m_native_bool(false),
    m_native_string(),
    m_edit_long (0),
    m_edit_double(defvalue), 
    m_edit_bool (false),
    m_edit_string ()
{
}

IdeAtom::IdeAtom ( const wxString &cname, int voltl, bool defvalue ) 
  : m_name (cname),
    m_volitle (voltl),
    m_native_type(wxConfigBase::Type_Boolean),
    m_native_long(0),
    m_native_double(0.0),
    m_native_bool(defvalue),
    m_native_string(),
    m_edit_long (0),
    m_edit_double(0.0), 
    m_edit_bool (defvalue),
    m_edit_string ()
{
}

IdeAtom::IdeAtom ( const wxString &cname, int voltl, wxConfigBase::EntryType dtype ) 
  : m_name (cname),
    m_volitle (voltl),
    m_native_type(dtype),
    m_native_long(0),
    m_native_double(0.0),
    m_native_bool(false),
    m_native_string(),
    m_edit_long (0),
    m_edit_double(0.0), 
    m_edit_bool (false),
    m_edit_string()
{
}

IdeAtom::~IdeAtom() { }


void IdeAtom::MapAction()  // copy real values into edit values
{
  switch ( GetType() )
    {
    case wxConfigBase::Type_String : m_edit_string = m_native_string; break;
    case wxConfigBase::Type_Integer : m_edit_long = m_native_long; break; 
    case wxConfigBase::Type_Float : m_edit_double = m_native_double; break; 
    case wxConfigBase::Type_Boolean : m_edit_bool = m_native_bool; break; 
    default:
      break;
    }      
}

void IdeAtom::OkAction()  // move edit value into real value 
{
  switch ( GetType() )
    {
    case wxConfigBase::Type_String : m_native_string = m_edit_string; break;
    case wxConfigBase::Type_Integer : m_native_long = m_edit_long; break; 
    case wxConfigBase::Type_Float : m_native_double = m_edit_double; break; 
    case wxConfigBase::Type_Boolean : m_native_bool = m_edit_bool; break; 
    default:
      break;
    }      
}

IdeSettings::IdeSettings( ) 
  : pfConfig(NULL),
    m_atoms(),
   m_transaction_count(0)
{ 
  init();
}

IdeSettings::IdeSettings (const wxString& appName, 
			  const wxString& ,
			  const wxString& , 
			  const wxString& ) 
  : pfConfig(NULL),
    m_atoms(),
   m_transaction_count(0)
{ 
  //load up the settings database with default values
  init();

  // Specify the file name explicitly. Of course, calling Set() is 
  // optional and you only must do it if you want to later retrieve 
  // this pointer with Get() (like we do in the destructor). 
  pfConfig = new wxFileConfig( appName ); 
  // wxConfigBase::Set(pfConfig);
  if (pfConfig)
    {
      wxConfigBase::EntryType dtype = wxConfigBase::Type_Unknown; 
      signed int native_long = 0;
      double native_double = 0.0;
      bool native_bool = false;
      wxString native_string;

	  // variables used for backward compability
	  bool useTV = true;
	  wxString debuggerChoicesDummy = wxEmptyString;// this variable is not used
	  // Variable used to init Debugger Choice for the first time using UseTotalView value
	  bool updateDebuggerChoice = (pfConfig->Read( "/App/Program/UseTotalView", &useTV )) &&
								 !(pfConfig->Read("/App/Program/DebuggerChoice[ARRAY]", &debuggerChoicesDummy));

      int nn = 0, num = Num();
      for ( nn=0; nn< num; nn++ )
	  {
	    dtype = IsOk(nn); ///< does this index exist, and what is its type
	    switch (dtype)
	    {
	    case wxConfigBase::Type_String :
		{
		  if ( pfConfig->Read( GetName(nn), &native_string ) )
          {
			SetString ( GetName(nn), native_string );
          }
		  if(GetName(nn).Cmp("/App/Program/DebuggerChoice[ARRAY]") == 0 && updateDebuggerChoice)
		  {
			  wxString tmp = "TotalView";
			  SetChoice(GetName(nn), tmp);
		  }
		}
	      break;
	    case wxConfigBase::Type_Integer :
	      if ( pfConfig->Read( GetName(nn), &native_long ) )
			SetLong ( GetName(nn), native_long );
	      break;
	    case wxConfigBase::Type_Float :
	      if ( pfConfig->Read( GetName(nn), &native_double ) )
			SetDouble ( GetName(nn), native_double );
	      break;
	    case wxConfigBase::Type_Boolean :
	      if ( pfConfig->Read( GetName(nn), &native_bool ) )
			SetBool ( GetName(nn), native_bool );
	      break;
	    default:
	      break;
	    }
	  } 
    }
}

IdeSettings::~IdeSettings () 
{
    UpdateFile();
    if (pfConfig)
    {
        delete pfConfig;
        pfConfig = nullptr;
    }
}

void IdeSettings::UpdateFile()
{
    if (pfConfig)
    {
        int nn = 0, num = Num();
        for (nn = 0; nn < num; nn++)
            WriteAtom(pfConfig, nn);
        /*
            This is needed because, in the documentation, it states the following:

            virtual bool wxFileConfig::Flush(bool bCurrentOnly = false)
                "Permanently writes all changes (otherwise, they're only written from object's destructor)"
        */
        pfConfig->Flush();
    }
}

void IdeSettings::init()
{
  _configAccess.SetSettings(this);
  m_color_strings.Empty();
  m_color_index.Empty();
  wxString debuggerChoice = wxString::Format ( "{TotalView}[0]");

  ObtainLong ("/Aui/Toolbar/view", 0, 0 );

  /////////////////// begin toolbar defaults ///////////////////
  ObtainBool ("/Toolbars/Standard/Show", 0, false );
  ObtainLong ("/Toolbars/Standard/Position", 0, 0 );
  ObtainLong ("/Toolbars/Standard/Row", 0, 0 );

  ObtainBool ("/Toolbars/Files/Show", 0, false);
  ObtainLong ("/Toolbars/Files/Position", 0, 0 );
  ObtainLong ("/Toolbars/Files/Row", 0, 0 );

  ObtainBool ("/Toolbars/Object/Show", 0, true );
  ObtainLong ("/Toolbars/Object/Position", 0, 3 );
  ObtainLong ("/Toolbars/Object/Row", 0, 0 );

  ObtainBool ("/Toolbars/Build/Show", 0, false );
  ObtainLong ("/Toolbars/Build/Position", 0, 0 );
  ObtainLong ("/Toolbars/Build/Row", 0, 0 );

  ObtainBool ("/Toolbars/Debug/Show", 0, true );
  ObtainLong ("/Toolbars/Debug/Position", 0, 2 );
  ObtainLong ("/Toolbars/Debug/Row", 0, 0 );

  ObtainBool ("/Toolbars/Test/Show", 0, true );
  ObtainLong ("/Toolbars/Test/Position", 0, 1 );
  ObtainLong ("/Toolbars/Test/Row", 0, 0 );

  ObtainBool ("/Toolbars/Help/Show", 0, false );
  ObtainLong ("/Toolbars/Help/Position", 0, 0 );
  ObtainLong ("/Toolbars/Help/Row", 0, 0 );

  ObtainBool ("/Toolbars/Find/Show", 0, true );
  ObtainLong ("/Toolbars/Find/Position", 0, 0 );
  ObtainLong ("/Toolbars/Find/Row", 0, 0 );

  ObtainBool ("/Toolbars/Code/Show", 0, false );
  ObtainLong ("/Toolbars/Code/Position", 0, 0 );
  ObtainLong ("/Toolbars/Code/Row", 0, 0 );

#if 0
  ObtainBool ("/Toolbars/All/Show", 0, false );
  ObtainLong ("/Toolbars/All/Position", 0, 0 );
  ObtainLong ("/Toolbars/All/Row", 0, 0 );
#endif
  /////////////////// end toolbar defaults ///////////////////

  ObtainBool ("/Appearance/ToolTips/Enable", 0, true);
  ObtainLong ("/Appearance/ToolTips/Delay", 0, 1000); // some where on the web I found that the default is 1 second
                                                      // knowing this is necessary b/c there is no get tooltip delay

  ObtainLong( "/Appearance/Geometry/width", 0, wxDefaultCoord);
  ObtainLong( "/Appearance/Geometry/height", 0, wxDefaultCoord);
  ObtainLong( "/Appearance/Geometry/x", 0, wxDefaultCoord);
  ObtainLong( "/Appearance/Geometry/y", 0, wxDefaultCoord);

  ObtainString("/Appearance/Layout/default1", 0,"" );


  ObtainBool ("/Browser/AutoExternalEditor", 0, true);
  ObtainBool ("/Browser/AutoInternalEditor", 0, true);
  ObtainBool ("/Browser/AutoDelete", 0, false);
  ObtainBool ("/Browser/AutoCompile", 0, false);
  ObtainString("/Browser/Appearance/Focused1", 0, "Files");
  ObtainString ( "/Browser/File Browser/ExternalReferenceColor[COLOR]", 0,"#0000FF" );
  m_color_strings.Add("/Browser/File Browser/ExternalReferenceColor[COLOR]"); 
  m_color_index.Add(EX_BWSR_EXT_REF_FG_COLOR);

  ObtainLong ( "/ConfigDialog/x", 0, -1 );
  ObtainLong ( "/ConfigDialog/y", 0, -1 );
  ObtainLong ( "/ConfigDialog/w", 0, -1 );
  ObtainLong ( "/ConfigDialog/h", 0, -1 );
  ObtainLong ( "/ConfigDialog/col0", 0, -1 );
  ObtainLong ( "/ConfigDialog/col1", 0, -1 );
  ObtainLong ( "/ConfigDialog/col2", 0, -1 );

  ObtainLong ("/Internal/DocMgr/Debug", 0, 0 );
  ObtainBool ("/Internal/DocMgr/Timestamp", 0, false);
  ObtainLong ("/Internal/DocMgr/StartUpDelay", 0, 0 );
  ObtainLong ("/Internal/DocMgr/ExitTimeout", 0, 106000 );
  ObtainLong ("/Internal/DocMgr/Sync1Timeout", 0, 666660 );
  ObtainLong ("/Internal/DocMgr/Sync2Timeout", 0, 666660 );
  ObtainLong ("/Internal/DocMgr/ProcessInterval", 0, 100 );
  ObtainLong ("/Internal/DocMgr/StackLevels", 0, 16 );
  ObtainLong ("/Internal/DocMgr/FrameDebug", 0, 0 );        //125695
  ObtainLong ("/Internal/DocMgr/StcDebug", 0, 0 );
  ObtainLong ("/Internal/DocMgr/DebugdocDebug", 0, 0 );
  ObtainLong ("/Internal/DocMgr/ProciDebug", 0, 0 );    // 125621
  ObtainLong ("/Internal/DocMgr/ClientMessageDebug", 0, 0 );    // 131473
  ObtainBool ("/Internal/Plotter/ShowRenderTime", 0, false);

  ObtainBool ("/Aui/AddPageSelect", 0, true );
  ObtainLong ( "/App/Program/DebugToolTimeout", 0, 1000 );  // 147474 user configurable suspend mode time in milliseconds

  ObtainBool   ( "/App/Program/CompilerAutoScroll", 0, true );
  ObtainBool   ( "/App/Program/CompilerAutosave", 0, false );
  ObtainBool   ( "/App/Program/OkToReload", 0, false );
  ObtainBool   ( "/App/Program/BreakpointsAutosave", 0, false ); // 125933
  ObtainBool   ( "/App/Program/BreakpointsAutoload", 0, false ); // 125933
  ObtainString ( "/App/Program/BreakpointsFile", 0, "" ); // 125933
  ObtainString ( "/App/Program/HtmlViewer", 0, "" ); // 126465
  ObtainString ( "/App/Program/PdfViewer", 0, "" ); // 126465
  ObtainString ( "/App/DoxygenCmd", 0, "doxygen Doxyfile" );
  ObtainString ( "/App/SourceHeaderFilter", 0, "*.c;*.cxx;*.cpp;*.cc;*.h;*.hxx;*.hpp;*.hh" ); // hnalband: SPR156507 - was "*.cpp;*.cxx;*.h;*.hxx".
  ObtainString ( "/App/SourceFilter", 0, "*.c;*.cxx;*.cpp;*.cc" ); // hnalband: SPR156507 - was "*.cpp;*.cxx".
  ObtainString ( "/App/HeaderFilter", 0, "*.h;*.hxx;*.hpp;*.hh" ); // hnalband: SPR156507 - was "*.h;*.hxx"".
  ObtainString ( "/App/HtmlFilter", 0, "*.htm*" ); // "*.html" );
  ObtainString ( "/App/AllFilter", 0, "*" );
  ObtainLong ( "/App/FileHistoryView", 1, 1 ); // how file names are displayed 0=file,1=shortpath,2=path
//  ObtainLong ( "/App/DisplayView", 1, 0 ); // how expressions are displayed 0=val,1=expr,2=mr,3=mv
  ObtainBool ( "/App/AutostartDebugger", 0, true ); // 123340
  ObtainLong ( "/App/DebuggerTimeout", 0, 2); // MEM 2009-05-01 for exiting IDE w/ running debugger
  ObtainBool ( "/App/DebuggerLog", 0, false ); //1-25 debugger i/o logging 

  ObtainLong ( "/TestEditor/ColumnWidth/Minimum", 0, 90);
  ObtainLong ( "/TestEditor/ColumnWidth/Maximum", 0, 150);
  ObtainLong ( "/TestEditor/DoubleClick", 0, 500);

  ObtainBool("/TestEditor/SetupObjects/Expanded", 0, true);
// 145634 vsargsya 2013_11_07
  ObtainDouble("/TestEditor/Setup/Height", 0, 0.15);
  ObtainDouble("/TestEditor/Port/Height", 0, 0.85);

  ObtainBool("/TestEditor/TagName", 0, false);
  ObtainBool ("/TestEditor/MakeLocalAsk", 0, false);

  ObtainString ( "/TestEditor/BinColor/binColor0[COLOR]", 0,"#00FF00" );
  m_color_strings.Add("/TestEditor/BinColor/binColor0[COLOR]"); 
  m_color_index.Add(EX_BIN_COLOR_0);

  ObtainString ( "/TestEditor/BinColor/binColor1[COLOR]", 0,"#FFFF00" );
  m_color_strings.Add("/TestEditor/BinColor/binColor1[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_1);

  ObtainString ( "/TestEditor/BinColor/binColor2[COLOR]", 0,"#FF0000" );
  m_color_strings.Add("/TestEditor/BinColor/binColor2[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_2 );

  ObtainString ( "/TestEditor/BinColor/binColor3[COLOR]", 0,"#0000FF" );
  m_color_strings.Add("/TestEditor/BinColor/binColor3[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_3 );

  ObtainString ( "/TestEditor/BinColor/binColor4[COLOR]", 0,"#B9B200" );
  m_color_strings.Add("/TestEditor/BinColor/binColor4[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_4 );

  ObtainString ( "/TestEditor/BinColor/binColor5[COLOR]", 0,"#B6273A" );
  m_color_strings.Add("/TestEditor/BinColor/binColor5[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_5 );

  ObtainString ( "/TestEditor/BinColor/binColor6[COLOR]", 0,"#1F4987" );
  m_color_strings.Add("/TestEditor/BinColor/binColor6[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_6 );

  ObtainString ( "/TestEditor/BinColor/binColor7[COLOR]", 0,"#009300" );
  m_color_strings.Add( "/TestEditor/BinColor/binColor7[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_7 );

  ObtainString ( "/TestEditor/BinColor/binColor8[COLOR]", 0,"#FF00B6" );
  m_color_strings.Add("/TestEditor/BinColor/binColor8[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_8 );

  ObtainString ( "/TestEditor/BinColor/binColor9[COLOR]", 0,"#3A97C1" );
  m_color_strings.Add("/TestEditor/BinColor/binColor9[COLOR]");
  m_color_index.Add( EX_BIN_COLOR_9 );

  ObtainString ( "/TestEditor/BlockColor/outputArgText[COLOR]", 0,"#008B8B" );
  m_color_strings.Add("/TestEditor/BlockColor/outputArgText[COLOR]");
  m_color_index.Add( EX_OUTPUT_ARG_TEXT_COLOR );

  ObtainString ( "/TestEditor/BlockColor/referenceArgText[COLOR]", 0,"#1F00FF" );
  m_color_strings.Add("/TestEditor/BlockColor/referenceArgText[COLOR]");
  m_color_index.Add( EX_EXPR_OUTPUT_REF_COLOR );

  ObtainString ( "/TestEditor/BlockColor/inputArgText[COLOR]", 0,"#000080" );
  m_color_strings.Add("/TestEditor/BlockColor/inputArgText[COLOR]");
  m_color_index.Add( EX_INPUT_ARG_TEST_COLOR );

  ObtainString ( "/TestEditor/BlockColor/blockHeader[COLOR]", 0,"#DBECFC" );
  m_color_strings.Add("/TestEditor/BlockColor/blockHeader[COLOR]");
  m_color_index.Add( EX_BLOCK_HEADER_COLOR );

  ObtainString ( "/TestEditor/BlockColor/parameterDark[COLOR]", 0,"#B0B0B0" );
  m_color_strings.Add( "/TestEditor/BlockColor/parameterDark[COLOR]");
  m_color_index.Add( EX_PARAMETER_DARK_COLOR );

  ObtainString ( "/TestEditor/BlockColor/parameterLight[COLOR]", 0,"#D0D0D0" );
  m_color_strings.Add("/TestEditor/BlockColor/parameterLight[COLOR]");
  m_color_index.Add( EX_PARAMETER_LIGHT_COLOR );

  ObtainString ( "/TestEditor/BlockColor/portSelect[COLOR]", 0,"#FFFF00" );
   m_color_strings.Add("/TestEditor/BlockColor/portSelect[COLOR]");
   m_color_index.Add( EX_PORT_SELECT_COLOR );

  ObtainString ( "/TestEditor/BlockColor/badStatusColor[COLOR]", 0, "#F3AE00" );
  m_color_strings.Add("/TestEditor/BlockColor/badStatusColor[COLOR]");
  m_color_index.Add( EX_BAD_STATUS_COLOR );

  ObtainString ( "/TestEditor/BlockColor/inputOutOfContextColor[COLOR]", 0, "#E4D4D4" );
  m_color_strings.Add("/TestEditor/BlockColor/inputOutOfContextColor[COLOR]");
  m_color_index.Add( EX_IN_OUT_OF_CONTEXT_COLOR );

  ObtainString ( "/TestEditor/BlockColor/inheritColor[COLOR]", 0, "#008621" );
  m_color_strings.Add("/TestEditor/BlockColor/inheritColor[COLOR]");
  m_color_index.Add( EX_INHERITED_COLOR );

  // 144853 2012-09-26
  ObtainString ( "/TestEditor/BlockColor/outputOutOfContextColor[COLOR]", 0, "#E4D4D4" );
   m_color_strings.Add("/TestEditor/BlockColor/outputOutOfContextColor[COLOR]");
   m_color_index.Add( EX_OUT_OUT_OF_CONTEXT_COLOR );

   ObtainString ( "/TestEditor/BlockColor/wrapColor[COLOR]", 0, "#2FBBF7" );
  m_color_strings.Add("/TestEditor/BlockColor/wrapColor[COLOR]");
  m_color_index.Add( EX_WRAP_COLOR );

  ObtainString ( "/TestEditor/BlockColor/nestedColor[COLOR]", 0, "#AE4BF5" );
  m_color_strings.Add("/TestEditor/BlockColor/nestedColor[COLOR]");
  m_color_index.Add( EX_NESTED_OBJECT_COLOR );

  // The following colors are for result color for each column
  ObtainString("/TestEditor/ResultColor/resultFailColor[COLOR]",  0,"#FF0000");
  m_color_strings.Add("/TestEditor/ResultColor/resultFailColor[COLOR]");
  m_color_index.Add( EX_RESULT_FAIL_COLOR );

  ObtainString("/TestEditor/ResultColor/resultPassColor[COLOR]", 0, "#00FF00");
  m_color_strings.Add("/TestEditor/ResultColor/resultPassColor[COLOR]");
  m_color_index.Add( EX_RESULT_PASS_COLOR );

  ObtainString("/TestEditor/ResultColor/resultDeviceSetupFailColor[COLOR]", 0,"#FFA500");
  m_color_strings.Add("/TestEditor/ResultColor/resultDeviceSetupFailColor[COLOR]");
  m_color_index.Add( EX_RESULT_DUT_SETUP_FAIL_COLOR );

  ObtainString("/TestEditor/ResultColor/resultParamFailColor[COLOR]",0,  "#FF00FF");
  m_color_strings.Add("/TestEditor/ResultColor/resultParamFailColor[COLOR]");
  m_color_index.Add( EX_RESULT_PARAM_FAIL_COLOR );
    
  ObtainString("/TestEditor/ResultColor/resultSearchFailColor[COLOR]",0,  "#0000FF");
  m_color_strings.Add("/TestEditor/ResultColor/resultSearchFailColor[COLOR]");
  m_color_index.Add( EX_RESULT_SEARCH_FAIL_COLOR );
  
  ObtainString("/TestEditor/ResultColor/resultTimeOutColor[COLOR]",0,  "#0000FFFFFFFF");
  m_color_strings.Add("/TestEditor/ResultColor/resultTimeOutColor[COLOR]");
  m_color_index.Add( EX_RESULT_TIME_OUT_FAIL_COLOR );
  
  ObtainString("/TestEditor/ResultColor/resultNoTestColor[COLOR]", 0, "#FFFFFF");
  m_color_strings.Add("/TestEditor/ResultColor/resultNoTestColor[COLOR]");
  m_color_index.Add( EX_RESULT_NO_TEST_COLOR );

  ObtainString("/TestEditor/ResultColor/repairableResultColor[COLOR]", 0, "#C9C851");
  m_color_strings.Add("/TestEditor/ResultColor/repairableResultColor[COLOR]");
  m_color_index.Add( EX_RESULT_REPAIR_COLOR );

  ObtainString("/TestEditor/ResultColor/resultFlowSimOffColor[COLOR]", 0, "#C0C0C0");
  m_color_strings.Add("/TestEditor/ResultColor/resultFlowSimOffColor[COLOR]");
  m_color_index.Add( EX_RESULT_FLOW_SIM_OFF_COLOR );
  
  ObtainString ( "/TestEditor/IdeColor/readOnlyColor[COLOR]", 0, "#B6AEA6" );
  m_color_strings.Add("/TestEditor/IdeColor/readOnlyColor[COLOR]");
  m_color_index.Add( EX_READ_ONLY_COLOR );

  ObtainString ( "/TestEditor/IdeColor/insensitiveFontColor[COLOR]", 0, "#909090" );
  m_color_strings.Add("/TestEditor/IdeColor/insensitiveFontColor[COLOR]");
  m_color_index.Add( EX_INSENSITIVE_FONT_COLOR );

  ObtainString ( "/TestEditor/IdeColor/arrayOfColor[COLOR]", 0, "#178162" );
  m_color_strings.Add("/TestEditor/IdeColor/arrayOfColor[COLOR]");
  m_color_index.Add( EX_ARRAY_OF_COLOR );

  // STC settings 
  ObtainBool ("/TextEditor/LineNumbers", 0, false );  // show line numbers -- in view menu
//  ObtainLong ("/TextEditor/LineNumWidth", 0, 31 );  // how wide the line number column is -- not needed (135062)
  ObtainLong ("/TextEditor/FontSize", 0, 11 );  // default font size
  ObtainString ( "/TextEditor/FontName", 0, "mono" ); // font "face" name: mono,Arial others?
  ObtainString ( "/TextEditor/TooltipForeground[COLOR]", 0, "BLACK" ); 
//  index  = m_color_strings.Add("/TextEditor/TooltipForeground[COLOR]"); /// TODO: TooltipForeground do these need to be added to color map?
  ObtainString ( "/TextEditor/TooltipBackground[COLOR]", 0, "YELLOW" );
//  index  = m_color_strings.Add("/TextEditor/TooltipBackground[COLOR]");/// TODO: TooltipBackground do these need to be added to color map?

  ObtainLong ("/TextEditor/DwellTime", 0, 1275 );  // hover or dwell time
  ObtainLong ("/TextEditor/DwellDuration", 0, 0 );  // Dwell duration in ms, 0 = off, 1000 = 1 second, etc
  ObtainLong ("/TextEditor/IndentWidth", 0, 4 );  // stc::SetIndent(numchars)
  ObtainLong ("/TextEditor/TabWidth", 0, 4 );  // stc::SetTabWidth(tabWidth) 
  ObtainLong ("/TextEditor/MouseWheelLines", 0, 4 );  // Lines to scroll with the mousewheel 135807
  ObtainBool ("/TextEditor/UseTabs", 0, false );  //  stc::SetUseTabs(useTabs) and SetTabIndents(tabIndents) 
  ObtainBool ("/TextEditor/EOLVisible", 0, false );  //end of line marker stc::SetViewEOL(visible)
  ObtainBool ("/TextEditor/WSVisible", 0, false );  // stc::SetViewWhiteSpace
  ObtainBool ("/TextEditor/WordWrap", 0, false );  // stc::SetWrapMode(mode)
  ObtainBool ("/TextEditor/BraceMatch", 0, true );  // 125664
  ObtainBool ("/TextEditor/EnableCodeFolding", 0, false );  // 125664
  ObtainLong ("/TextEditor/FoldingStyle", 0, 0 );           // 136539
  ObtainBool ("/TextEditor/FoldWhitespace", 0, false );  // 136539
  ObtainBool ("/TextEditor/HighlightMatchingElements", 0, true );  // 135807
  ObtainString ( "/TextEditor/HighlightMatchColor[COLOR]", 0, "#06006B" ); //135807 Dark blue
  ObtainString ( "/TextEditor/BackgroundColor[COLOR]", 0, "WHITE" ); //default bkgnd color = white
  ObtainLong ("/TextEditor/TypeAheadDelay", 0, 500 );  // delay for type-ahead help 135509
  ObtainLong ("/TextEditor/M2PasteMode", 0, 0 );  // mode to change m2 paste abilities 0=on,1=off,2=timed
  ObtainBool   ("/TextEditor/EnableCursorLine", 0, true );            // 140941 Cursor line visible?
  ObtainString ("/TextEditor/CursorLineColor[COLOR]", 0, "#8A9EC3" ); // 140941 Light blue/gray
  ObtainLong   ("/TextEditor/CursorLineAlpha", 0, 40 );               // 140941 Line transparency (0=transparent 255=solid)


  ObtainString ( "/TextEditor/SyntaxHilight/DefaultColor[COLOR]", 0, "#000000" ); //125804
  m_color_strings.Add("/TextEditor/SyntaxHilight/DefaultColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_DEF);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentColor[COLOR]", 0, "#808080" ); // gray
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentColor[COLOR]"); 
  m_color_index.Add( EX_STCSH_CMT);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentLineColor[COLOR]", 0, "#707070" ); // gray
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentLineColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CMTL);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentDocColor[COLOR]", 0, "#808080" ); // gray
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentDocColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CMTD);
  ObtainString ( "/TextEditor/SyntaxHilight/NumberColor[COLOR]", 0, "#556B2F" ); //DARK OLIVE GREEN 
  m_color_strings.Add("/TextEditor/SyntaxHilight/NumberColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_NUM);
  ObtainString ( "/TextEditor/SyntaxHilight/WordColor[COLOR]", 0, "#191970" ); // MIDNIGHT BLUE
  m_color_strings.Add("/TextEditor/SyntaxHilight/WordColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_WRD);
  ObtainString ( "/TextEditor/SyntaxHilight/StringColor[COLOR]", 0, "#2F4F4F" ); //DARK SLATE GREY
  m_color_strings.Add("/TextEditor/SyntaxHilight/StringColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_STR);
  ObtainString ( "/TextEditor/SyntaxHilight/CharacterColor[COLOR]", 0, "#8A2BE2" ); //BLUE VIOLET
  m_color_strings.Add("/TextEditor/SyntaxHilight/CharacterColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CHR);
  ObtainString ( "/TextEditor/SyntaxHilight/UuidColor[COLOR]", 0, "#9932CC" ); //DARK ORCHID
  m_color_strings.Add("/TextEditor/SyntaxHilight/UuidColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_UU);
  ObtainString ( "/TextEditor/SyntaxHilight/PreprocessorColor[COLOR]", 0, "#800000" ); // MAROON
  m_color_strings.Add("/TextEditor/SyntaxHilight/PreprocessorColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_PRE);
  ObtainString ( "/TextEditor/SyntaxHilight/OperatorColor[COLOR]", 0, "#000080" ); // navy
  m_color_strings.Add("/TextEditor/SyntaxHilight/OperatorColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_OP);
  ObtainString ( "/TextEditor/SyntaxHilight/IdentifierColor[COLOR]", 0, "#000000" ); //black
  m_color_strings.Add("/TextEditor/SyntaxHilight/IdentifierColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_ID);
  ObtainString ( "/TextEditor/SyntaxHilight/StringEOLColor[COLOR]", 0, "#A9A9A9" ); //DARK GREY
  m_color_strings.Add("/TextEditor/SyntaxHilight/StringEOLColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_EOL);
  ObtainString ( "/TextEditor/SyntaxHilight/VerbatimColor[COLOR]", 0, "#5F9EA0" ); //CADET BLUE
  m_color_strings.Add("/TextEditor/SyntaxHilight/VerbatimColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_VRB);
  ObtainString ( "/TextEditor/SyntaxHilight/RegexColor[COLOR]", 0, "#FF7F50" ); // CORAL
  m_color_strings.Add("/TextEditor/SyntaxHilight/RegexColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_REG);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentLDocColor[COLOR]", 0, "#F0E68C" ); //KHAKI
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentLDocColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CLD);
  ObtainString ( "/TextEditor/SyntaxHilight/Word2Color[COLOR]", 0, "#7B68EE" ); //MEDIUM SLATE BLUE
  m_color_strings.Add("/TextEditor/SyntaxHilight/Word2Color[COLOR]"); 
  m_color_index.Add(EX_STCSH_WRD2);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentDKeyColor[COLOR]", 0, "#DDA0DD" ); //PLUM 
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentDKeyColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CDK);
  ObtainString ( "/TextEditor/SyntaxHilight/CommentDKErrColor[COLOR]", 0, "#8B0000" ); //darkRed
  m_color_strings.Add("/TextEditor/SyntaxHilight/CommentDKErrColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_CDKE);
  ObtainString ( "/TextEditor/SyntaxHilight/GlobalClassColor[COLOR]", 0, "#228B22" ); //FOREST GREEN 
  m_color_strings.Add("/TextEditor/SyntaxHilight/GlobalClassColor[COLOR]"); 
  m_color_index.Add(EX_STCSH_GLBC);

  // SVEditor site colors 125804
  ObtainString ( "/SVEditor/SiteColors/Site1Color[COLOR]", 0, "#000080" ); // site 1 NAVY 
  m_color_strings.Add("/SVEditor/SiteColors/Site1Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR1);
  ObtainString ( "/SVEditor/SiteColors/Site2Color[COLOR]", 0, "#FF2222" );  // site 2 RED
  m_color_strings.Add("/SVEditor/SiteColors/Site2Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR2);
  ObtainString ( "/SVEditor/SiteColors/Site3Color[COLOR]", 0, "#00ff00" ); // site 3 GREEN
  m_color_strings.Add("/SVEditor/SiteColors/Site3Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR3);
  ObtainString ( "/SVEditor/SiteColors/Site4Color[COLOR]", 0, "#DAA520" ); // site 4 GOLDENROD 
  m_color_strings.Add("/SVEditor/SiteColors/Site4Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR4);
  ObtainString ( "/SVEditor/SiteColors/Site5Color[COLOR]", 0, "#0000ff" ); // site 5 BLUE
  m_color_strings.Add("/SVEditor/SiteColors/Site5Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR5);
  ObtainString ( "/SVEditor/SiteColors/Site6Color[COLOR]", 0, "#FFA500" ); // site 6 ORANGE
  m_color_strings.Add("/SVEditor/SiteColors/Site6Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR6);
  ObtainString ( "/SVEditor/SiteColors/Site7Color[COLOR]", 0, "#800000" ); // site 7  MAROON
  m_color_strings.Add("/SVEditor/SiteColors/Site7Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR7);
  ObtainString ( "/SVEditor/SiteColors/Site8Color[COLOR]", 0, "#2F4F4F" ); // site 8 DARK SLATE GREY
  m_color_strings.Add("/SVEditor/SiteColors/Site8Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR8);
  ObtainString ( "/SVEditor/SiteColors/Site9Color[COLOR]", 0, "#006400" ); // site 9 DARK GREEN
  m_color_strings.Add("/SVEditor/SiteColors/Site9Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR9);
  ObtainString ( "/SVEditor/SiteColors/Site10Color[COLOR]", 0, "#48D1CC" ); // site 10 MEDIUM TURQUOISE
  m_color_strings.Add("/SVEditor/SiteColors/Site10Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR10);
  ObtainString ( "/SVEditor/SiteColors/Site11Color[COLOR]", 0, "#FF00FF" ); // site 11 MAGENTA
  m_color_strings.Add("/SVEditor/SiteColors/Site11Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR11);
  ObtainString ( "/SVEditor/SiteColors/Site12Color[COLOR]", 0, "#9932CC" ); //  site 12 DARK ORCHID
  m_color_strings.Add("/SVEditor/SiteColors/Site12Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR12);
  ObtainString ( "/SVEditor/SiteColors/Site13Color[COLOR]", 0, "#B0C4DE" ); // site 13 LIGHT STEEL BLUE
  m_color_strings.Add("/SVEditor/SiteColors/Site13Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR13);
  ObtainString ( "/SVEditor/SiteColors/Site14Color[COLOR]", 0, "#CD5C5C" ); // site 14 INDIAN RED
  m_color_strings.Add("/SVEditor/SiteColors/Site14Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR14);
  ObtainString ( "/SVEditor/SiteColors/Site15Color[COLOR]", 0, "#800080" ); //  site 15 PURPLE
  m_color_strings.Add("/SVEditor/SiteColors/Site15Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR16);
  ObtainString ( "/SVEditor/SiteColors/Site16Color[COLOR]", 0, "#D2B48C" ); // site 16 TAN
  m_color_strings.Add("/SVEditor/SiteColors/Site16Color[COLOR]"); 
  m_color_index.Add(EX_SV_COLOR16);

  //126103 menu entry accelerators
  // note - cascade, check and radio buttons do not have accelerators
  ObtainString ( "/Menu/File Accelerators/Close", 0, "Ctrl+W" ); 
  ObtainString ( "/Menu/File Accelerators/Close All", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Revert", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Save", 0, "Ctrl+S" ); 
  ObtainString ( "/Menu/File Accelerators/Save As...", 0, "Ctrl+Shift+S" ); 
  ObtainString ( "/Menu/File Accelerators/Import Binary...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Export...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Clone...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Rename...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Delete...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/ScreenShot", 0, "Shift+F12" ); 
  ObtainString ( "/Menu/File Accelerators/Print Setup...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Print Preview...", 0, "" ); 
  ObtainString ( "/Menu/File Accelerators/Print...", 0, "Ctrl+P" ); 
  ObtainString ( "/Menu/File Accelerators/Exit", 0, "Alt+F4" ); 
  ObtainString ( "/Menu/Edit Accelerators/Undo", 0, "Ctrl+Z" ); 
  ObtainString ( "/Menu/Edit Accelerators/Redo", 0, "Ctrl+Y" ); 
  ObtainString ( "/Menu/Edit Accelerators/Cut", 0, "Ctrl+X" ); 
  ObtainString ( "/Menu/Edit Accelerators/Cut Line", 0, "Ctrl+K" ); 
  ObtainString ( "/Menu/Edit Accelerators/Copy", 0, "Ctrl+C" ); 
  ObtainString ( "/Menu/Edit Accelerators/Copy Line", 0, "Ctrl+F1" ); 
  ObtainString ( "/Menu/Edit Accelerators/Duplicate Line", 0, "Ctrl+D" ); 
  ObtainString ( "/Menu/Edit Accelerators/Paste", 0, "Ctrl+V" ); 
  ObtainString ( "/Menu/Edit Accelerators/Cut Rectangle", 0, "Ctrl+Shift+X" );
  ObtainString ( "/Menu/Edit Accelerators/Copy Rectangle", 0, "Ctrl+Shift+C" );
  ObtainString ( "/Menu/Edit Accelerators/Paste Rectangle", 0, "Ctrl+Shift+V" );
  ObtainString ( "/Menu/Edit Accelerators/Select All", 0, "Ctrl+A" ); 
  ObtainString ( "/Menu/Search Accelerators/Find in files...", 0, "Ctrl+I" ); 
  ObtainString ( "/Menu/Search Accelerators/Find...", 0, "Ctrl+F" ); 
  ObtainString ( "/Menu/Search Accelerators/Find Again", 0, "Ctrl+G" ); 
  ObtainString ( "/Menu/Search Accelerators/Find Selection Next", 0, "Ctrl+H" ); 
  ObtainString ( "/Menu/Search Accelerators/Find Selection Prev", 0, "Ctrl+Shift+H" ); 
  ObtainString ( "/Menu/Search Accelerators/Replace...", 0, "Ctrl+R" ); 
  ObtainString ( "/Menu/Search Accelerators/Goto Line...", 0, "Ctrl+L" ); 
  ObtainString ( "/Menu/View Accelerators/Forward", 0, "" ); 
  ObtainString ( "/Menu/View Accelerators/Back", 0, "" ); 
  ObtainString ( "/Menu/View Accelerators/Zoom In", 0, "Ctrl+=" ); 
  ObtainString ( "/Menu/View Accelerators/Zoom Out", 0, "Ctrl+-" ); 
  ObtainString ("/Menu/View Accelerators/Expand All",  0,"" );  
  ObtainString ("/Menu/View Accelerators/Collapse All", 0, "" );  
  ObtainString ( "/Menu/View Accelerators/Next Editor", 0, "Ctrl+H" ); 
  ObtainString ( "/Menu/View Accelerators/Previous Editor", 0, "Ctrl+J" ); 
  ObtainString ( "/Menu/Build Accelerators/Build", 0, "F7" ); 
  ObtainString ( "/Menu/Build Accelerators/Force", 0, "" );
  ObtainString ( "/Menu/Build Accelerators/Cancel", 0, "" );
  ObtainString ( "/Menu/Build Accelerators/Reload", 0, "Ctrl+F7" );
  ObtainString ( "/Menu/Debug Accelerators/Start", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Quit", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Breakpoints", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Stop", 0, "F2" ); 
  ObtainString ( "/Menu/Debug Accelerators/Run or Continue", 0, "F6" ); 
  ObtainString ( "/Menu/Debug Accelerators/Next Line", 0, "Ctrl+F5" ); 
  ObtainString ( "/Menu/Debug Accelerators/Step Into", 0, "F5" ); 
  ObtainString ( "/Menu/Debug Accelerators/Step Out", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Stack Up", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Stack Down", 0, "" ); 
  ObtainString ( "/Menu/Debug Accelerators/Print Value...", 0, "F11" ); 
  ObtainString ( "/Menu/Debug Accelerators/Move Execution Pointer", 0, "F3" ); 
  ObtainString ( "/Menu/Debug Accelerators/Run to Line", 0, "F1" ); 
  ObtainString ( "/Menu/Debug Accelerators/Active Line", 0, "" );
  ObtainString ( "/Menu/Debug Accelerators/Debug Log", 0, "" );
  ObtainString ( "/Menu/Debug Accelerators/Immediate", 0, "" );
  ObtainString ( "/Menu/Debug/TestGroup Method", 0, "" );
  ObtainString ( "/Menu/Test Accelerators/Parameter Check", 0, "" ); 
  ObtainString ( "/Menu/Test Accelerators/Initialize", 0, "" ); 
  ObtainString ( "/Menu/Test Accelerators/Resume", 0, "" ); 
  ObtainString ( "/Menu/Test Accelerators/Reset", 0, "" ); 
  ObtainString ( "/Menu/Test Accelerators/Execute", 0, "" ); 
  ObtainString ( "/Menu/Test Accelerators/StartTestProgram", 0, "F9" ); 
  ObtainString ( "/Menu/Options Accelerators/Configure Ide...", 0, "" ); 
  ObtainString ( "/Menu/Options Accelerators/Configure Menus...", 0, "" ); 
  ObtainString ( "/Menu/Help Accelerators/Test Tool Help...", 0, "" ); 
  ObtainString ( "/Menu/Help Accelerators/Unison Help...", 0, "" ); 
  ObtainString ( "/Menu/Help Accelerators/What's This?", 0, "Shift+F1" ); 
  ObtainString ( "/Menu/Help Accelerators/Key Definitions...", 0, "" ); 
  ObtainString ( "/Menu/Help Accelerators/About Test Tool...", 0, "" ); 
  ObtainString ( "/Menu/New Accelerators/File...", 0, "" ); 
  ObtainString ( "/Menu/New Accelerators/Object...", 0, "" ); 
  ObtainString ( "/Menu/Open Accelerators/File...", 0, "" ); 
  ObtainString ( "/Menu/Open Accelerators/Object...", 0, "" ); 
  ObtainString ( "/Menu/Source Editors Accelerators/New...", 0, "" ); 
  ObtainString ( "/Menu/Source Editors Accelerators/Open...", 0, "" ); 
  ObtainString ( "/Menu/FunctionCall Editors Accelerators/New...", 0, "" ); 
  ObtainString ( "/Menu/FunctionCall Editors Accelerators/Open...", 0, "" ); 
  ObtainString ( "/Menu/Test Editors Accelerators/New...", 0, "" ); 
  ObtainString ( "/Menu/Test Editors Accelerators/Open...", 0, "" ); 
  ObtainString ( "/Menu/Application Library Accelerators/New...", 0, "" ); 
  ObtainString ( "/Menu/Application Library Accelerators/Open...", 0, "" ); 
  ObtainBool   ( "/Guided Programming/Enabled", 0, true);
  ObtainBool   ( "/Guided Programming/Enable #include files parsing", 0, true);
  ObtainBool   ( "/Guided Programming/ToolTips Enabled", 0, true);
  ObtainLong   ( "/Guided Programming/ToolTips Timeout", 0, 300);
  ObtainBool   ( "/Guided Programming/List Tips Enabled", 0, true);
  ObtainString ( "/Guided Programming/Completion key combination", 0, "Ctrl+Space" ); 
  ObtainBool   ( "/Guided Programming/Complete on completion key only", 0, false);

}

void IdeSettings::operator=(IdeSettings& other)
{
  int nn = 0, num = other.Num();
  for ( nn=0; nn< num; nn++ )
  {
	wxString name = other.GetName(nn);
	wxConfigBase::EntryType dtype = IsOk(name);
	if(dtype == other.IsOk(name))
	{
	   switch(dtype)
	   {
		 case wxConfigBase::Type_Boolean:
		   {
			  bool defaultValue = other.GetBool(name);
			  ChangeBool(name, defaultValue);
			  SetBool(name, defaultValue);
		   }
		   break;
		 case wxConfigBase::Type_Float:
		   {
			 double defaultValue = other.GetDouble(name);
			 ChangeDouble(name, defaultValue);
			 SetDouble(name, defaultValue);
		   }
		   break;
		 case wxConfigBase::Type_Integer:
		   {
			signed int defaultValue = other.GetLong(name);
			ChangeLong(name, defaultValue);
			SetLong(name, defaultValue);
		   }
		   break;
		 case wxConfigBase::Type_String:
		   {
			 wxString defaultValue = other.GetString(name);
			 ChangeString(name, defaultValue);
			 SetString(name, defaultValue);
			}
		   break;
	   }
	}
  }

}

int IdeSettings::NameToIndex ( const wxString& atomName ) 
{
  if ( m_atoms.IsEmpty() || atomName == wxEmptyString ) return -1;

  size_t nn = 0, num = m_atoms.GetCount();
  for ( nn=0; nn<num; nn++ ) 
    {
      if ( m_atoms[nn].GetName().Cmp (atomName) == 0 )
	     return nn;
    }

  return -1;
}
int IdeSettings::Num()
{
  if ( !m_atoms.IsEmpty() ) return m_atoms.GetCount();
  return 0;
}


int IdeSettings::ObtainString ( const wxString &name, int vtl, const wxString &str ) 
{
  int index = NameToIndex(name);
  if ( index < 0 )
    {
      m_atoms.Add( new IdeAtom (name,vtl,str) );
    }
  else
    m_atoms[index].SetString(str);

  return 0;
}

int IdeSettings::ObtainLong ( const wxString &name, int vtl, signed int lval )
{
  int index = NameToIndex(name);
  if ( index < 0 )
    {
      m_atoms.Add( new IdeAtom (name,vtl,lval) );
    }
  else
    m_atoms[index].SetLong (lval);

  return 0;
}

int IdeSettings::ObtainDouble ( const wxString &name, int vtl, double dval)
{
  int index = NameToIndex(name);
  if ( index < 0 )
    {
      m_atoms.Add( new IdeAtom (name,vtl, dval) );
    }
  else
    m_atoms[index].SetDouble (dval);

  return 0;
}

int IdeSettings::ObtainBool ( const wxString &name, int vtl, bool bval)
{
  int index = NameToIndex(name);
  if ( index < 0 )
    {
      m_atoms.Add( new IdeAtom (name,vtl,bval) );
    }
  else
    m_atoms[index].SetBool (bval);

  return 0;
}

wxConfigBase::EntryType IdeSettings::IsOk (const wxString &name ) ///< does this setting exist, and what is its type
{
  int index = NameToIndex(name);
  if ( index >= 0 && index < Num() )
    {
      return m_atoms[index].GetType();
    }
  return wxConfigBase::Type_Unknown; 
}

wxConfigBase::EntryType IdeSettings::IsOk ( int nn ) ///< does this index exist, and what is its type
{
  if ( nn >= 0 && nn < Num() )
    {
      return m_atoms[nn].GetType();
    }

  return wxConfigBase::Type_Unknown; 
}
  
void IdeSettings::WriteAtom( wxFileConfig *wfc, int nn )  ///< write element to config file
{
  if (wfc && nn >= 0 )  // same bat time...
    {
      switch (m_atoms[nn].GetType() )
	{
	case wxConfigBase::Type_String :
	  wfc->Write( m_atoms[nn].GetName(), m_atoms[nn].GetString());
	  break;
	case wxConfigBase::Type_Integer :
	  wfc->Write( m_atoms[nn].GetName(), m_atoms[nn].GetLong());
 	  break;
	case wxConfigBase::Type_Float :
	  wfc->Write( m_atoms[nn].GetName(), m_atoms[nn].GetDouble());
 	  break;
	case wxConfigBase::Type_Boolean :
	  wfc->Write( m_atoms[nn].GetName(), m_atoms[nn].GetBool());
 	  break;
	default:
	  break;
	}
    }
}

wxString IdeSettings::GetName ( int nn ) ///< return name
{
  if ( nn >= 0 && nn < Num() )
    {
      return m_atoms[nn].GetName();
    }

  return wxEmptyString;
}

void IdeSettings::SetString ( const wxString &name, const wxString &sval )  ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetString (sval);
}

void IdeSettings::SetLong ( const wxString &name, signed int lval )  ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetLong (lval);
}

void IdeSettings::SetDouble ( const wxString &name, double dval ) ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetDouble(dval);
}

void IdeSettings::SetBool ( const wxString &name, bool bval ) ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetBool (bval);
}

void IdeSettings::SetChoice( const wxString &name, const wxString &sval ) ///< Select string from string array
{
	wxString original = GetString(name);
	wxString array = original.AfterFirst('{').BeforeLast('}');
	wxStringTokenizer tkz(array, ",");
	wxArrayString choices;
	int i = 4; // This size take into account space for the following symbols {}[]
	int selected = -1;
	int index = 0;
	while(tkz.HasMoreTokens())
	{
		wxString token = tkz.GetNextToken();
		choices.Add(token);
		if(sval.IsSameAs(token))
		{
			selected = index;
		}
		index++;
	}

	if(selected < choices.Count() && selected >= 0)
	{
		// Allocate size, for some efficiency
		wxString tmpChoice("{");
		int num_choices = choices.Count();
		for(int i = 0; i < num_choices; i++)
		{
			tmpChoice.Append(choices.Item(i));
			if(i < num_choices - 1)
			{
				tmpChoice.Append(",");
			}
		}
		tmpChoice.Append("}");

		tmpChoice.Append("[");
		tmpChoice.Append(wxString::Format("%d",selected));
		tmpChoice.Append("]");

		SetString(name, tmpChoice);
	}
}

wxString IdeSettings::GetString ( const wxString &name )  ///< returns a string setting
{
  int index = NameToIndex(name);
  if ( index > -1 )
    return m_atoms[index].GetString();
  return wxEmptyString;
}

signed int IdeSettings::GetLong ( const wxString &name )  ///< returns a long setting
{
  int index = NameToIndex(name);
  if ( index > -1 )
    return m_atoms[index].GetLong();
  return 0;
}

double IdeSettings::GetDouble ( const wxString &name )  ///< returns a double setting
{
  int index = NameToIndex(name);
  if ( index > -1 )
    return  m_atoms[index].GetDouble();
  return 0.0;
}

bool IdeSettings::GetBool ( const wxString &name ) ///< returns a bool setting
{
  int index = NameToIndex(name);
  if ( index > -1 )
    return  m_atoms[index].GetBool();
  return false;
}

wxString IdeSettings::GetChoiceString( const wxString& name) ///< returns a string suitable for wxColor
{
	wxString original = GetString(name);
	wxString array = original.AfterFirst('{').BeforeLast('}');
	wxStringTokenizer tkz(array, ",");
	wxArrayString choices;
	int i = 0;
	while(tkz.HasMoreTokens())
	{
		choices.Add(tkz.GetNextToken());
	}

	int selected = 0;
	wxString selectedStr = original.AfterLast('}').After('[').Before(']');
	if(!selectedStr.IsEmpty())
	{
		long tmp = 0;
		if(selectedStr.ToLong(&tmp))
		{
			selected = tmp;
		}
	}

	if(selected < choices.Count())
	{
		return choices[selected];
	}

	return wxEmptyString;
}

wxString IdeSettings::GetColorString( const wxString& name) ///< returns a string suitable for wxColor
{
  wxString original = GetString(name);
  if(!original.IsEmpty() && original.StartsWith(wxT("(")))
  {
	// we assume that the string is of the form "(r,g,b)" and add the prefix
	wxString rgb = wxT("RGB") + original;
	return rgb;
  }
  return original;
}

wxString IdeSettings::GetAnyString ( const wxString &name )  ///< returns any type setting as a string
{
  int index = NameToIndex(name);
  if ( index > -1 )
    {
      switch ( m_atoms[index].GetType() )
	{
	case wxConfigBase::Type_String : return m_atoms[index].GetString();
	case wxConfigBase::Type_Integer :
	  {
	    wxString stackme1st;
	    stackme1st= wxString::Format("%d", m_atoms[index].GetLong() );
	    return stackme1st;
	  }
	case wxConfigBase::Type_Float :
	  {
	    wxString stackme;
	    stackme= wxString::Format("%g", m_atoms[index].GetDouble() );
	    return stackme;
	  }
	case wxConfigBase::Type_Boolean : 
	  // MEM 2009-03-14 changed back to return False if false since that's how the v1.4  propertygrid works
	  if ( m_atoms[index].GetBool() ) return "True";
	  else return "False";
	default:
	  
	   return "Bad String";
	}      
    }  
  return wxEmptyString;
}


wxString IdeSettings::LookupColorName(int number)
{
  int color_index = m_color_index.Index(number);
  if(color_index == wxNOT_FOUND || color_index >= m_color_strings.GetCount())
  {
    return wxEmptyString;
  }
  return m_color_strings[color_index];
}

/// config dialog API


void IdeSettings::MapAction()  // open config dialog
{
  if ( m_atoms.IsEmpty() ) return;

  size_t nn = 0, num = m_atoms.GetCount();
  for ( nn=0; nn<num; nn++ ) 
      m_atoms[nn].MapAction(); 
}

void IdeSettings::OkAction()   // ok in config dialog
{
  if ( m_atoms.IsEmpty() ) return;
  
  size_t nn = 0, num = m_atoms.GetCount();
  for ( nn=0; nn<num; nn++ ) 
    m_atoms[nn].OkAction(); 
  m_transaction_count++; // keeping it simple for now, everytime we go through this even if they didn't change anything.
}

void IdeSettings::ChangeString ( const wxString &name, const wxString &sval )  ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetEditString (sval);
}

void IdeSettings::ChangeLong ( const wxString &name, signed int lval )  ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetEditLong (lval);
}

void IdeSettings::ChangeDouble ( const wxString &name, double dval ) ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetEditDouble(dval);
}

void IdeSettings::ChangeBool ( const wxString &name, bool bval ) ///< change setting value
{
  int index = NameToIndex(name);
  if ( index > -1 )
    m_atoms[index].SetEditBool (bval);
}



// 129372 post process colors from xdefaults 
void IdeSettings::postProcessXColors ( Display *dpy )
{
  if (dpy)
    {
      // walk the list color specs
      int nn = 0;
      char *option = NULL;
      wxString real_name;
      int index = 0;

      XrmDatabase applicationDB;
      char *str_type[20];
      XrmValue value;
      
      // since the TestTool will not process XGetDefault requests
      // properly ( maybe its a wxWidgets thing ), plan B is going
      // after the app-defaults file directly for now. This means
      // a local app-defaults file will not be searched. VG

      wxString CustomerDir;
      wxGetEnv(wxT("CUSTOMER_DIR"), &CustomerDir ); 
      CustomerDir += "/../common/app-defaults/TestTool";
      
      if (  applicationDB = XrmGetFileDatabase( CustomerDir.c_str() )) 
	{
	  for ( nn=0; nn<m_color_strings.GetCount(); nn++) // only look for colors
	    {
	      real_name = m_color_strings[nn].BeforeFirst( '[' ); // get the base resource name
	      real_name = real_name.AfterLast( '/' );
	      if (XrmGetResource(applicationDB,  // and check the resource file
				 real_name.c_str(),
				 real_name.c_str(),
				 str_type, &value) == True)
		{
		  wxString got (value.addr, (int) value.size); // raw data
		  wxColor convert (got);  // convert it to what the proppanel needs
		  wxString color_string = convert.GetAsString(wxC2S_CSS_SYNTAX);
		  ChangeString ( m_color_strings[nn], color_string ); // and insert change
		  index = NameToIndex( m_color_strings[nn] );
		  m_atoms[index].OkAction(); 
		  m_transaction_count++; 
		}
	    }
	  //  OkAction(); // and hammer out changes
	}
      CustomerDir.Clear();
    }
}



#include <wx/settings.h>
BEGIN_EVENT_TABLE (LTXTreeCtrl, wxTreeCtrl)
EVT_TREE_SEL_CHANGED(wxID_ANY, LTXTreeCtrl::OnSelection)
END_EVENT_TABLE ()


LTXTreeCtrl::LTXTreeCtrl(wxWindow *parent, wxWindowID id,const wxPoint& pos,
               const wxSize& size,signed int style,const wxValidator& validator,
               const wxString& name)
: wxTreeCtrl(parent, id, pos, size, style, validator, name)
{
}


void LTXTreeCtrl::OnSelection(wxTreeEvent& event)
{
  // Can instruct event processor that we wish to ignore this event
  // (treat as if the event table entry had not been found): this must be done
  // to allow the event processing by the base classes (calling event.Skip()
  // is the analog of calling the base class version of a virtual function)
  event.Skip();
}

BEGIN_EVENT_TABLE (UnisonPreferences, wxDialog)
EVT_PG_CHANGED(wxID_ANY, UnisonPreferences::OnPropertyGridChange)
EVT_PG_CHANGING(wxID_ANY, UnisonPreferences::OnPropertyGridChanging)
END_EVENT_TABLE ()

UnisonPreferences::UnisonPreferences(IdeFrame *parent, wxWindowID id,const wxString& title, const wxPoint& pos, 
							   const wxSize& size, signed int style, const wxString& name)
: wxDialog(parent, id, title, pos, size, style, name), m_propGrid(NULL)
{

  wxGuiBuilder gbr(           
			"    V{                                     "
			"       $1+,1                               "
			"        H{ [_CANCEL_]['Reset']:resetDefaults[_APPLY_]:applySettings [_OK_]:onOk }.0a "
			"     }                                     " );

   wxButton *resetDefaults = NULL;
   wxButton *applySettings = NULL;
   wxButton *onOk = nullptr;

   m_propGrid = new UnisonPref( this );
   gbr << wxGbWindowStub(1, m_propGrid );
   gbr << wxGbButton("resetDefaults", &resetDefaults);	// the dialog's reset button
   gbr << wxGbButton("applySettings", &applySettings);	// the dialog's apply button
   gbr << wxGbButton("onOk", &onOk);


   if( gbr.Build(this, wxID_ANY))
   {
	   SetSizer( gbr.GetSizer());
	   //   "map" function ...

	   if (resetDefaults) resetDefaults->Connect(resetDefaults->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, 
										wxCommandEventHandler (UnisonPreferences::OnReset), NULL, this );
	   if (applySettings) applySettings->Connect(applySettings->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, 
										 wxCommandEventHandler (UnisonPreferences::OnApply), NULL, this );
	   if (onOk) onOk->Connect(onOk->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, 
										 wxCommandEventHandler (UnisonPreferences::OnOk), NULL, this );

	  signed int def_x = -1, def_y = -1, def_w = 430, def_h = 300;
	  signed int col0_w = -1, col1_w = -1, col2_w = -1;
	  if ( parent->GetSettings()->IsOk ("/ConfigDialog/x") == wxConfigBase::Type_Integer )
		def_x = parent->GetSettings()->GetLong ( "/ConfigDialog/x" );
	  if ( parent->GetSettings()->IsOk ("/ConfigDialog/y") == wxConfigBase::Type_Integer )
		def_y = parent->GetSettings()->GetLong ( "/ConfigDialog/y" );
	  if ( parent->GetSettings()->IsOk ("/ConfigDialog/w") == wxConfigBase::Type_Integer )
		def_w = parent->GetSettings()->GetLong ( "/ConfigDialog/w" );
	  if ( parent->GetSettings()->IsOk ("/ConfigDialog/h") == wxConfigBase::Type_Integer )
		def_h = parent->GetSettings()->GetLong ( "/ConfigDialog/h" );

	  SetSize (def_x, def_y, def_w,def_h);  //no.  dlg->GetClientSize() );
      SetMinSize(wxSize(430, 300));
      Centre(); 

	  parent->GetSettings()->MapAction();

	  m_propGrid->FillPreferences(parent->GetSettings());

	//
	// end "map" function ...
	//
  }
}
void UnisonPreferences::OnReset(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
	int answer = wxMessageBox(wxT("Reset the preferences to factory defaults?"),
							  wxT("Confirm"), wxYES_NO, this);

	if(answer == wxYES)
	{
	  IdeFrame * frame = (IdeFrame*)GetParent();
	  if(frame == NULL)
	  {
		return;
	  }
	  IdeSettings * settings = frame->GetSettings();
	  if(settings == NULL){return;}
	
	  IdeSettings freshSettings;
	  *settings = freshSettings;
	  settings->MapAction();
      settings->IncrementTransactionCount();
	  m_propGrid->ResyncPreferences(settings);
	  m_propGrid->RefreshGrid();	
	}
  }
}
void UnisonPreferences::OnApply(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
	IdeFrame * frame = (IdeFrame*)GetParent();
	if(frame == NULL)
	{
	  return;
	}
	IdeSettings * settings = frame->GetSettings();
	if(settings == NULL){return;}

	settings->OkAction();
	m_propGrid->ResyncPreferences(settings);
	m_propGrid->RefreshGrid();
    settings->UpdateFile();
  frame->ConfigToolbars();

    if(frame->GetDocManager())
    {
      frame->GetDocManager()->UpdateAllViews((wxObject*)exVIEW_REASON_CONFIG_ANY);
    }
  }
}

void UnisonPreferences::OnOk(wxCommandEvent& event)
{
  wxWindow* eventobject = (wxWindow*)event.GetEventObject();
  if (eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    IdeFrame* frame = (IdeFrame*)GetParent();
    if (frame == nullptr)
      return;
    IdeSettings* settings = frame->GetSettings();
    if (settings == NULL)
      return;

    settings->OkAction();
    settings->UpdateFile();
  }
  EndModal(wxID_OK);
}

void UnisonPreferences::OnPropertyGridChange(wxPropertyGridEvent& event)
{
  wxPGProperty * prop = event.GetProperty();

  if(prop == NULL)
  {
	return;
  }

  IdeFrame * frame = (IdeFrame*)GetParent();
  if(frame == NULL)
  {
	return;
  }

  wxString name = prop->GetName();

  //if this is a sub property, then the name will be <property>.end_name
  name.Replace(".", "/", true);

  wxVariant variant =  prop->GetValue();

 // fprintf(stderr, "UnisonPreferences::OnPropertyGridChange(%s)\n", name.c_str());
  IdeSettings * settings = frame->GetSettings();
  if(settings && !variant.IsNull())
  {
	  wxConfigBase::EntryType dtype = settings->IsOk(name);
	  switch(dtype)
	  {
		  case wxConfigBase::Type_Boolean:
		  {
			if ( wxPGIsVariantType(variant, bool) )
			{	
			  settings->ChangeBool( name, variant.GetBool() );
			}
		  }
		  break;
		case wxConfigBase::Type_Float:
		  {
			  if ( wxPGIsVariantType(variant, double) )
			  {	
				settings->ChangeDouble( name, variant.GetDouble() );
			  }
			}
	   break;
		case wxConfigBase::Type_Integer:
		  {
			 if ( wxPGIsVariantType(variant, long) )
			 {	
			   settings->ChangeLong( name, variant.GetLong() );
			 }
		   }

		  break;
		case wxConfigBase::Type_String:
		  {
			if ( wxPGIsVariantType(variant, string) )
			{
			  settings->ChangeString(name, variant.GetString());
			}
			else
			{
			  /// TODO: this is just a simple parsing b/c all I have right now is colour.
			  /// this will need to be expanded when we want to have other things such as
			  /// dates or colour properties based upon combo boxes.
			  wxString label = name.Before('[');
			  wxString type = name.After('[').Before(']'); // Used to indicate is it Color or Array(ComboBox), SPR 148834

			  if(!label.IsEmpty() && type.Cmp("COLOR") != wxNOT_FOUND)
			  {
				// don't seem to be able to get this any other way. Note that the 
				// string will come back as "(r,g,b)" which isn't accepted directly by wxColour.
				// In order to use this string, you must prepend it with RGB like thus RGV(r,g,b). 
				wxString color_string = prop->GetValueAsString();
				settings->ChangeString(name, color_string);
			  }
			  else if(!label.IsEmpty() && (type.Cmp("ARRAY") != wxNOT_FOUND)) // TM SPR161846 added else to avoid corrupting config file
			  {
				wxString choiceString = "{";
				wxPGChoices ch = prop->GetChoices();
				int selected = -1;
				wxString selectedText = event.GetPropertyValueAsString();
				for(int i = 0; i < ch.GetCount(); i++)
				{
					wxString tmp = ch.GetLabel(i);
					if(tmp.Cmp(selectedText) != wxNOT_FOUND)
						selected = i;

					choiceString += tmp;
					if(i < ch.GetCount() - 1)
						choiceString += ",";
				}
				choiceString += "}";
				if(selected >= 0)
				{
					choiceString += wxString::Format("[%d]", selected);
				}
				settings->ChangeString(name, choiceString);
			  }
			}
		  }
     	  break;
	  }
  }
}
void UnisonPreferences::OnPropertyGridChanging(wxPropertyGridEvent& event)
{
  wxPGProperty * prop = event.GetProperty();

  if(prop == NULL)
  {
	return;
  }

}

void UnisonPref::ResyncPreferences(IdeSettings * settings)
{
  if(settings == NULL){return;}
  wxConfigBase::EntryType dtype = wxConfigBase::Type_Unknown; 

  wxPropertyGridIterator it;

  for(it = GetIterator(wxPG_ITERATE_ALL);
	   !it.AtEnd();
	   it++)
  {
	wxPGProperty * prop = *it;
	if(prop)
	{
	  wxString name = prop->GetName();

      //if this is a sub property, then the name will be <property>.end_name
      name.Replace(".", "/", true);

	  wxConfigBase::EntryType dtype = settings->IsOk(name);
	  if(dtype != wxConfigBase::Type_Unknown)
	  {
		wxString value = settings->GetAnyString(name);
		if(dtype == wxConfigBase::Type_String)
		{
		  /// TODO: this is just a simple parsing b/c all I have right now is colour.
		  /// this will need to be expanded when we want to have other things such as
		  /// dates or colour properties based upon combo boxes.
		  wxString label = name.Before('[');
		  wxString type = name.After('[').Before(']'); // Used to indicate is it Color or Array(ComboBox), SPR 148834

		  if(!label.IsEmpty() && type.Cmp("COLOR") != wxNOT_FOUND)
		  {
			wxColour theColour;

			// this will work if the value string is a known colour string
			theColour.Set(value);

			// If we've been here before, then the string will is probably "(r,g,b)" which isn't 
			// accepted directly by wxColour. In order to use this string, you must prepend it 
			// with RGB like thus RGV(r,g,b). 

			if(!theColour.Ok())
			{
			  value = wxT("RGB") + value;
			}
		  }
		}
		prop->SetValueFromString(value);
        prop->RecreateEditor();
		RefreshProperty(prop);
	  }
	}
  }
}

void UnisonPref::FillPreferences(IdeSettings * settings)
{
  if(settings == NULL){return;}

  wxConfigBase::EntryType dtype = wxConfigBase::Type_Unknown; 
  wxArrayPGProperty createdProperties;

  int num_settings = settings->Num();
  for(int ii = 0; ii < num_settings; ii++)
  {
	wxPGProperty* category = NULL;
	wxString configString = settings->GetName(ii);
	wxConfigBase::EntryType dtype = settings->IsOk(configString);

	if(!configString.IsEmpty() && dtype != wxConfigBase::Type_Unknown)
	{
	  wxString path;
	  wxPGProperty* prop = NULL;

	  wxStringTokenizer tokens(configString, "/");

	  while(tokens.HasMoreTokens())
	  {
		  wxString cs = tokens.GetNextToken();

		  // if we have more tokens, then this is a property
		  if(!cs.IsEmpty() && tokens.HasMoreTokens())
		  {
			if(category == NULL)
			{
			  /** Appends property to the list. wxPropertyGrid assumes ownership of the object.
				  Becomes child of most recently added category.
				  - wxPropertyGrid takes the ownership of the property pointer.
				  - If appending a category with name identical to a category already in the
					wxPropertyGrid, then newly created category is deleted, and most recently
					added category (under which properties are appended) is set to the one with
					same name. This allows easier adding of items to same categories in multiple
					passes.
				  - Does not automatically redraw the control, so you may need to call Refresh
					when calling this function after control has been shown for the first time.
			  */
			  category = Append( new wxPropertyCategory(cs, wxPG_LABEL) );
			  Collapse(category);
              createdProperties.Add(category);

			  path += wxT("/");
			  path += cs;
			}
			else 
			{			    
			  path += wxT("/");
			  path += cs;

			  prop = GetPropertyByName( path );
			  if(prop == NULL)
			  {
				/** Appends property to the list. wxPropertyGrid assumes ownership of the object.
					Becomes child of most recently added category.
					- wxPropertyGrid takes the ownership of the property pointer.
					- If appending a category with name identical to a category already in the
					  wxPropertyGrid, then newly created category is deleted, and most recently
					  added category (under which properties are appended) is set to the one with
					  same name. This allows easier adding of items to same categories in multiple
					  passes.
					- Does not automatically redraw the control, so you may need to call Refresh
					  when calling this function after control has been shown for the first time.
				*/
			   prop = Append( new wxCustomProperty(cs,path) );
               createdProperties.Add(prop);
			   Collapse(prop);
			  }
			}
		  }
		  else if(!cs.IsEmpty())
		  {
			wxPGProperty * whereProp = prop?prop:category;
            wxString subName = (whereProp == prop) ? cs : configString;
            wxPGProperty *appendedProp = NULL;

			// this is a leaf
			if(whereProp)
			{
			  switch(dtype)
			  {
				case wxConfigBase::Type_Boolean:
                  appendedProp = AppendIn( whereProp, new wxBoolProperty(cs,subName,settings->GetBool(configString)) );
				break;
				case wxConfigBase::Type_Float:
				  appendedProp = AppendIn( whereProp, new wxFloatProperty(cs,subName,settings->GetDouble(configString)) );
				break;
				case wxConfigBase::Type_Integer:
				  appendedProp = AppendIn( whereProp, new wxIntProperty(cs,subName,settings->GetLong(configString)) );
				break;
				case wxConfigBase::Type_String:
				{
				  /// TODO: this is just a simple parsing b/c all I have right now is colour.
				  /// this will need to be expanded when we want to have other things such as
				  /// dates or colour properties based upon combo boxes.
                  /// It is possible to add a [FILE:<some info for a wxFileProperty -- is this an RC2 thing?]
                  wxString label = cs.Before('[');
				  wxString type = cs.After('[').Before(']'); // Used to indicate is it Color or Array(ComboBox), SPR 148834
				  wxString value = settings->GetString(configString);

				  if(!label.IsEmpty() && type.Cmp("COLOR") != wxNOT_FOUND)
				  {
					wxColour theColour;

					// this will work if the value string is a known colour string
					theColour.Set(value);

					// If we've been here before, then the string will is probably "(r,g,b)" which isn't 
					// accepted directly by wxColour. In order to use this string, you must prepend it 
					// with RGB like thus RGV(r,g,b). 

					if(!theColour.Ok())
					{
					  wxString rgb = wxT("RGB") + value;
					  theColour.Set(rgb);
					}

					// if the colour is not ok, it will be set to white
					
					// label == what is displayed, configString == name
					appendedProp = AppendIn( whereProp,new wxColourProperty(label.c_str(),subName, theColour) );
				  }
				  else if(!label.IsEmpty() && type.Cmp("ARRAY") != wxNOT_FOUND)
				  {
					// ComboBox is defined as following string "{array,elements}[selected_element]"
					wxString array = value.AfterFirst('{').BeforeLast('}');
					wxStringTokenizer tkz(array, ",");
					wxPGChoices choices;
					int i = 0;
					while(tkz.HasMoreTokens())
					{
						choices.Add(tkz.GetNextToken(), i++);
					}

					int selected = 0;
					wxString selectedStr = value.AfterLast('}').After('[').Before(']');
					if(!selectedStr.IsEmpty())
					{
						long tmp = 0;
						if(selectedStr.ToLong(&tmp))
						{
							selected = tmp;
						}
					}
					wxEnumProperty* pr = new wxEnumProperty(label.c_str(),subName, choices);
					pr->SetValueFromInt(selected);

					appendedProp = AppendIn( whereProp, pr);
				  }
				  else
				  {
					appendedProp = AppendIn( whereProp, new wxStringProperty(cs,subName,value) );
				  }
				}
				break;
			  }
			}
            if(appendedProp)
            {
              createdProperties.Add(appendedProp);
            }
		  }
	  }
	}
  }

  SetExpandedProperties( createdProperties, false);
}

bool make_config_options_dialog(IdeFrame *parent )
{	   
  int before = parent->GetSettings()->GetTransactionCount();
  UnisonPreferences dlg( parent, wxID_ANY, wxT("Preferences"), wxDefaultPosition, 
					  wxDefaultSize,wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );

  int returncode = wxID_ANY;
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    returncode = dlg.ShowModal();
  }
  wxSize xsize = dlg.GetSize();
  wxPoint xpos = dlg.GetPosition();

  parent->GetSettings()->ObtainLong ("/ConfigDialog/x", 0, xpos.x );
  parent->GetSettings()->ObtainLong ("/ConfigDialog/y", 0, xpos.y );
  parent->GetSettings()->ObtainLong ("/ConfigDialog/w", 0, xsize.GetWidth() );
  parent->GetSettings()->ObtainLong ("/ConfigDialog/h", 0, xsize.GetHeight() );
  bool hasChanged = (before != parent->GetSettings()->GetTransactionCount());
  if (hasChanged)
  {
      parent->GetSettings()->UpdateFile();
  }

  if ( returncode == wxID_CANCEL || returncode == wxID_ANY )
  {
    return hasChanged;
  }
  else if ( returncode == wxID_OK )
  {
    parent->GetSettings()->OkAction();
  }
    return hasChanged;
}


wxColour IdeConfigAccess::GetColor(int number)
{
  if(number <= EX_MAX_NAMED_COLOR_IDX)
  {
    return get_named_color(number);
  }

  IdeSettings * settings = GetSettings();
  if(settings)
  {
    // get the name of the color string stored at this index. We first normalize
    // the index by subtracting the named colors since we don't add them to this list   
    wxString colorName = settings->LookupColorName(number);
    wxString colorString = settings->GetColorString(colorName);
    if(!colorString.IsEmpty())
    {
      return wxColour(colorString);
    }
  }
  return get_named_color(number); // return the default color
}




// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
