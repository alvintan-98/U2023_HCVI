/////////////////////////////////////////////////////////////////////////////
// Name:         
// Purpose:     tags browsers for project, file 
// Author:      Val Greene
// Modified by:
// Copyright:   (c) LTX Corporation 
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////
 
// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#include <wx/setup.h>

#ifndef IDEIDS_H 
#endif


#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif

#ifndef IDETAGS_H
#endif
#ifndef APPLIBEDITOR_H
#include <AppLibEditor.h>
#endif
#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif

#include "IdeStcEditor.h"

#include <boost/algorithm/string.hpp>
#include "GetVisibleObjectPointers.h"

using namespace std;
//   m_tree = new wxTreeCtrl( this, ID_Tree,
//                                 wxDefaultPosition, wxDefaultSize,
//                                 wxTR_HAS_BUTTONS );
//   int size = 15;
//   // Make an image list containing small icons
//   wxImageList *images = new wxImageList(size, size, true);
//   // should correspond to TreeCtrlIcon_xxx enum
//   wxBusyCursor wait;
//   wxIcon icons[5];
//   icons[0] = wxIcon(icon1_xpm);
//   icons[1] = wxIcon(icon2_xpm);
//   icons[2] = wxIcon(icon3_xpm);
//   icons[3] = wxIcon(icon4_xpm);
//   icons[4] = wxIcon(icon5_xpm);
//   int sizeOrig = icons[0].GetWidth();
//   for ( size_t i = 0; i < WXSIZEOF(icons); i++ )
//     {
//       if ( size == sizeOrig )
//         {
// 	  images->Add(icons[i]);
//         }
//       else
//         {
// 	      images->Add(wxBitmap(wxBitmap(icons[i]).ConvertToImage().Rescale(size, size)));
//         }
//     }
//   m_tree->AssignImageList(images);
//   //  m_html->ReadCustomization(wxConfig::Get());
//   m_mgr.AddPane( m_tree, wxAuiPaneInfo().Name(wxT("Tree")).Caption(wxT("Class Browser"))
// 		 .Hide().MaximizeButton(true).MinimizeButton(true) );
//   // ok its show time. pick where you want to see the things.
//   m_mgr.GetPane(wxT("Tree")).Show().Center();
//   load_tag_file (wxT(wxTheApp->argv[1]) );  // m_html->LoadFile( loading ); 
// void BlankFrame::OnDoTag(wxCommandEvent& WXUNUSED(event))
// {
//   wxBusyCursor wait_for_me;
//   // execute ctags in the cwd, gen the tags file.
//   //  wxShell ("/net/metal/val/unison/bin/ctags -R --extra=+q  --excmd=p --fields=+fkns -h \".h.hxx\" *.cxx *.cpp " );
//   wxShell ("/net/metal/val/unison/bin/ctags -R --excmd=p --fields=+fkns -h \".h.hxx\" *.cxx *.cpp " );
// }

#ifdef DEBUGSPAM
void load_tag_file ( wxTreeListCtrl *m_tree, 
		     const wxString &fname,
		     const wxString &rname)
{
  int ii = 0;
  tagFileInfo info;
  tagEntry entry;
  wxString fileline;
  wxString l_empty;
  wxString l_classname;
  wxString l_structname;
  wxString l_refname;
  wxTreeItemId nodex; 
  wxTreeItemId rootx; 
  wxTreeItemId workitem; 
  
  tagFile *const file = tagsOpen ( fname.c_str(), &info);
  if (file == NULL)
    {
#ifdef DEBUG_SPAM
     char szError[1024];
     wxLogMessage( wxT("Cannot open tag file %s : %s"),
		    strerror_r (info.status.error_number, szError, 1024), fname.c_str());
#endif
    }
  else
    {
      wxBusyCursor wait_for_me;
      
      if (m_tree->GetCount() > 0 )
	m_tree->DeleteRoot(); // AllItems(); // clear the tree
      
#ifdef DEBUG_SPAM
      wxLogMessage( wxT("opened tag file %s"), fname.c_str());
#endif
      rootx = m_tree->AddRoot ( rname );
      m_tree->PrependItem(rootx, "variables"); //, TFolder, TFolderSelected );
      m_tree->PrependItem(rootx, "defines"); //, TFolder, TFolderSelected );
      m_tree->PrependItem(rootx, "structs"); //, TFolder, TFolderSelected);
      m_tree->PrependItem(rootx, "functions"); //, TFolder, TFolderSelected); // predefines
      
      while (tagsNext (file, &entry) == TagSuccess) // we have a tag
	{
	  l_classname = l_empty;
	  l_structname = l_empty;
	  l_refname = l_empty;
	  for (ii = 0;  ii < entry.fields.count; ++ii) // read the extension fields
	    {	      
	      if ( strcmp( entry.fields.list[ii].key, "class" ) == 0 )
		l_classname = entry.fields.list[ii].value; // then it goes in the entry.fields.list[ii].value folder
	      else if ( strcmp( entry.fields.list[ii].key, "struct") == 0 )
		l_structname = entry.fields.list[ii].value; // then it goes in the "struct" folder as entry.fields.list[ii].value
	      else if ( strcmp( entry.fields.list[ii].key, "typeref") == 0 ) // what about "typeref" ...
		l_refname = entry.fields.list[ii].value; // then it goes in the "struct" folder as entry.fields.list[ii].value
#ifdef DEBUG_SPAM
	      else  wxLogMessage( wxT("unhandled entry field %s:%s"),
				  entry.fields.list[ii].key, entry.fields.list[ii].value ); 
#endif
	    }
	  
	  if ( strcmp ( entry.kind, "d") == 0 )  // then it is a define, are there defines in structs???
	    {
	      if ( l_classname.IsNull() && l_structname.IsNull() && l_refname.IsNull() )
		{
		  nodex = rootx;
		  nodex= get_toplevel_item (m_tree, "defines", nodex );
		  if ( nodex != rootx ) // found the folder
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name); //, TFile, TFileSelected );
		      m_tree->SetItemText (workitem, 1, fileline ); 
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		    } 
		}
	      else if ( !l_classname.IsNull()) // put it in the class folder
		{
		  nodex = rootx;
		  nodex = get_toplevel_item (m_tree, l_classname, nodex );
		  if ( nodex == rootx ) // class folder not created yet, do it
		    {
 		      nodex = m_tree->PrependItem(rootx, l_classname);//, TFolder, TFolderSelected); // make class folder off root
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		  else 
		  {
			workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		        fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		        m_tree->SetItemText (workitem, 1, fileline ); 
		   }
		}
#ifdef DEBUG_SPAM
	      else  wxLogMessage( wxT("unhandled `d` kind %s"), entry.name ); 	      
#endif
	    }

	  if ( strcmp ( entry.kind, "v") == 0 ) //  variable, it goes in the variable folder in structs???
	    {
	      if ( l_classname.IsNull() && l_structname.IsNull() && l_refname.IsNull() ) 
		{
		  nodex = rootx;
		  nodex= get_toplevel_item (m_tree, "variables", nodex );
		  if ( nodex != rootx ) // found the folder
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected);
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		}
	      else if ( !l_classname.IsNull()) // put it in the class folder
		{
		  nodex = rootx;
		  nodex = get_toplevel_item (m_tree, l_classname, nodex );
		  if ( nodex == rootx ) // class folder not created yet, do it
		    {
		      nodex = m_tree->PrependItem(rootx, l_classname);//, TFolder, TFolderSelected); // make class folder off root
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		  else 
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    }
		}
#ifdef DEBUG_SPAM
	      else  wxLogMessage( wxT("unhandled `v` kind %s"), entry.name ); 
#endif
	    }

	  if ( strcmp ( entry.kind, "f") == 0 ) // function
	    {
	      if ( l_classname.IsNull() && l_structname.IsNull()  && l_refname.IsNull()) // not in a class, it goes into the "variables" folder
		{
		  nodex = rootx;
		  nodex= get_toplevel_item (m_tree, "functions", nodex );
		  if ( nodex != rootx ) // found the folder
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected);
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		}
	      else if ( !l_classname.IsNull() )// put it in the class folder
		{
		  nodex = rootx;
		  nodex = get_toplevel_item (m_tree, l_classname, nodex );
		  if ( nodex == rootx ) // class folder not created yet, do it
		    {
		      nodex = m_tree->PrependItem(rootx, l_classname);//, TFolder, TFolderSelected); // make class folder off root
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		  else m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		}
	      else if ( !l_structname.IsNull() ) // put it in the class folder
		{
		  nodex = rootx;
		  nodex = get_toplevel_item (m_tree, l_structname, nodex );
		  if ( nodex == rootx ) // class folder not created yet, do it
		    {
		      nodex = m_tree->PrependItem(rootx, l_classname);//, TFolder, TFolderSelected); // make class folder off root
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		  else 
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    }
		}
#ifdef DEBUG_SPAM
	      else 
		{
		    wxLogMessage( wxT("unhandled `f` kind %s"), entry.name ); 
		}
#endif
	    }

	  if ( strcmp ( entry.kind, "m") == 0 ) // struct thing?
	    {
	       if ( !l_structname.IsNull() ) // put it in the class folder
		{
		  nodex = rootx;
		  nodex = get_toplevel_item (m_tree, l_structname, nodex );
		  if ( nodex == rootx ) // class folder not created yet, do it
		    {
		      nodex = get_toplevel_item (m_tree, "structs", nodex ); // get structs folder
		      nodex = m_tree->PrependItem(nodex, l_structname);//, TFolder, TFolderSelected); // make struct folder off "structs"
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    } 
		  else
		    {
		      workitem = m_tree->PrependItem(nodex, entry.name);//, TFile, TFileSelected); // stuff in class folder
		      fileline.Format ( "%s:%ld:", entry.file?entry.file:"?", entry.address.lineNumber);
		      m_tree->SetItemText (workitem, 1, fileline ); 
		    }
		}
#ifdef DEBUG_SPAM
	      else  wxLogMessage( wxT("unhandled `m` kind %s"), entry.name ); 
#endif
	    }
	  m_tree->Expand( rootx );
	}
      tagsClose (file);
    }
}
#endif


#include <wx/dirdlg.h>
#include <wx/tokenzr.h>


grep_engine::grep_engine ( IdeFileResults *ifr, const wxString&search_str ) 
  : m_search (search_str),
    m_output(ifr)
{
}


/// ok, this is a slow grep, but a faster search can be added
/// later as an optimization.
void grep_engine::grep_file ( const wxString & filename ) 
{
  int line = 1, matches = 0;
  char line_buffer[4096];
  FILE *infile = fopen( filename.c_str(), "r");
  if( infile)
  {
    while( fgets ( line_buffer, 4096, infile ) )
    {
      if( strstr(line_buffer, m_search.c_str() ) )  // search line
      {
        if(m_output)
        { 
          wxString outme = wxString::Format ( "%s:%d: %s", filename.c_str(), line, line_buffer );
          m_output->OnAppendItemText ( outme );
        }
      }
      line++;
    }
    fclose (infile);
  }
}


// class wxDirTraverserSimp: public wxDirTraverser     
// wxArrayString& m_files; 
// wxArrayString& m_exts; 
   
wxDirTraverserSimp::wxDirTraverserSimp(grep_engine * grepper, const wxString &exts) 
  :   m_grepper(grepper), m_exts()
{
  // convert exts into a str arry for isFileQualified() method
  m_exts.Clear();
  wxStringTokenizer tkz( exts, wxT(" ;,"));
  while ( tkz.HasMoreTokens() ) 
    { 
      wxString token = tkz.GetNextToken(); 
      m_exts.Add( token );
    } 
}

wxDirTraverseResult wxDirTraverserSimp::OnFile(const wxString& filename) 
{ 
  if(IsFileQualified (filename))
  {
    if(m_grepper)
    {
      m_grepper->grep_file(filename);
    }
  }
  return(wxDIR_CONTINUE); 
}

wxDirTraverseResult wxDirTraverserSimp::OnDir(const wxString& WXUNUSED(dirname)) 
{ 
  return wxDIR_CONTINUE; 
}

int wxDirTraverserSimp::IsFileQualified(const wxString& filename) // does it have the right .ext 
{
  if ( m_exts.IsEmpty() ) return 1; // no extentions, all are qualified
  wxString ext;
  wxSplitPath(filename, NULL, NULL, &ext);

  if(!ext.IsEmpty())
  {
    int nn = 0;
    for ( nn=0; nn<(int)m_exts.Count(); nn++)
      if ( strcmp(ext, m_exts[nn]) == 0) return 1;  // yes it do
  }
  
  return 0;
}





IMPLEMENT_CLASS ( fifdialog, wxDialog)

BEGIN_EVENT_TABLE ( fifdialog, wxDialog  )
  EVT_BUTTON ( IDE_FIF_BROWSE, fifdialog::OnButton )
  EVT_RADIOBUTTON ( wxID_ANY, fifdialog::OnRadio )
  
//  EVT_CHECKBOX ( wxID_ANY, fifdialog::OnCheck )
//   EVT_TEXT ( wxID_ANY, fifdialog::OnText )
//  EVT_TEXT_ENTER ( wxID_ANY, fifdialog::OnText )
END_EVENT_TABLE() 

fifdialog::fifdialog(wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, 
                     const wxSize& size, signed int style, const wxString& name) 
  : wxDialog ( parent,id,title,pos,size,style,name )
{
  wxTextCtrl *m_search = NULL, *m_dir_path = NULL, *m_file_types = NULL; 
  wxCheckBox *m_subdirs = NULL;  
  wxRadioButton *m_applib_radio = NULL, *m_fs_radio = NULL;
  wxButton *m_browse = NULL;
  wxString gbfString =    "V{                                              "
                          " 	  H{ 'String' [--------]+,1:search }+          "
                          "     V{"
                          "        V'Search'{%w.0a<                           "
                          "           (.) 'Application Libraries'.b+:applib_radio  "
                          " 		      ( ) 'File system'.b+:fs_radio            "
                          "        }+                                         "
                          "        H{ 'Starting at' [----------]+,1:dir_path ['Browse...']:browse }+ "
                          "        H{ <spc:20,0> [ ] 'Check Subdirectories':subdirs }.lrb>     "
                          "		     H{ 'File Types' [-'h;hxx;c;cpp;cxx'-]+,1:file_types }+         "
                          "     }+,1                                                        "
                          "     <hdiv>+                                                     "
                          "		  H{ [_CANCEL_] [_OK_] }                                      "
                          "}+                                                               ";

  wxGuiBuilder gbf(gbfString);

  gbf << wxGbTextCtrl("search", &m_search, IDE_FIF_SEARCH );
  gbf << wxGbRadioButton("applib_radio", &m_applib_radio, IDE_FIF_APPLIB_RADIO );
  gbf << wxGbRadioButton("fs_radio", &m_fs_radio, IDE_FIF_FS_RADIO );
  gbf << wxGbTextCtrl("dir_path", &m_dir_path, IDE_FIF_DIR_PATH );
  gbf << wxGbButton("browse", &m_browse, IDE_FIF_BROWSE );
  gbf << wxGbCheckBox("subdirs", &m_subdirs, IDE_FIF_SUBDIR ); 
  gbf << wxGbTextCtrl("file_types", &m_file_types, IDE_FIF_FILE_TYPES );

  if( gbf.Build(this, wxID_ANY))
  {
    SetSizer(gbf.GetSizer());
    SetMinSize ( wxSize(350,350) ); 
    Centre(); 

    m_search->SetWindowStyle(wxTE_PROCESS_ENTER);
    m_search->Connect(m_search->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
                     wxCommandEventHandler (fifdialog::OnEnterKeyText), NULL, this );

    // if app lib is the default radio button, then these have to be disabled
    if (m_dir_path) m_dir_path->Enable( false);
    if (m_browse) m_browse->Enable( false);
    if (m_subdirs) m_subdirs->Enable(false);
  }
}

void fifdialog::OnEnterKeyText(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    wxTextCtrl * textControl = (wxTextCtrl*)eventobject;
    wxString path = textControl->GetValue();

    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}

void fifdialog::OnButton( wxCommandEvent & ) 
{
  //   wxString dirHome ;
  //   wxGetHomeDir(&dirHome); 
  wxString cwd = ::wxGetCwd();  // bring up dir selection dialog

  UnisonFrame * topFrame = UnisonGetFrame();
  if(topFrame)
  {
    cwd = topFrame->GetLastDirectory();
  }

  wxGenericDirDialog ddir(this,"Select A Directory", cwd, wxDD_DEFAULT_STYLE|wxDD_DIR_MUST_EXIST );
  SharedMemory::reverse_lock reverseShmLock;
  if (ddir.ShowModal() == wxID_OK)
    {
      wxTextCtrl *dirtxt = ( wxTextCtrl *)FindWindowById (IDE_FIF_DIR_PATH );
      if (dirtxt)
	       dirtxt->SetValue( ddir.GetPath());
    }

   if(topFrame)
   {
     topFrame->SetLastDirectory(ddir.GetPath());
   }
}
 
void fifdialog::OnRadio(wxCommandEvent &event ) 
{
  wxTextCtrl *dirtxt = ( wxTextCtrl *)FindWindowById (IDE_FIF_DIR_PATH );
  wxButton *dirbut = ( wxButton *)FindWindowById (IDE_FIF_BROWSE );
  wxCheckBox *chk = ( wxCheckBox *)FindWindowById (IDE_FIF_SUBDIR );
//   wxLogMessage( wxT("fifdialog::OnRadio() id = %d, ctrls = %x %x %x "),
// 		event.GetId(), dirtxt, dirbut, chk ); 

  if(event.GetId() == IDE_FIF_APPLIB_RADIO )  // do project files
    {
      if (dirtxt) dirtxt->Enable( false);
      if (dirbut) dirbut->Enable( false);
      if (chk) chk->Enable(false);
    }
  else if (event.GetId() == IDE_FIF_FS_RADIO ) // do filesystem
    {
      if (dirtxt) dirtxt->Enable(true);
      if (dirbut) dirbut->Enable(true);
      if (chk) chk->Enable(true);
    }
}
 
void make_find_in_files_dialog(IdeFrame *parent)
{    
  fifdialog *dlg = ( fifdialog *)wxWindow::FindWindowById (IDE_FIFDIALOG );

  // + Means expand the control / sizer
  // ',' + digit Means grow with a proportion size, 1=<>, 2=v^, 3=both?
  // <  Align sizer or window to the left
  // >  Align sizer or window to the right 
  // _  Align sizer or window to the bottom
  // ^  Align sizer or window to the top
  // |  Align sizer or window centered, vertically
  // -  Align sizer or window centered, horizontally
  // '%w' {SIZERFLAGS} default window sizer flags are altered for the sizer it is in only!
  // '%s' {SIZERFLAGS} The default sizer flags are altered for the sizer it is in only! 
  // '#' [ {QUOTED_TEXT} ] [ {SIZERFLAGS} ] '=' {SIZER}  panel 
  // 'T{' [ {PANEL}+ ] '}' [ {SIZERFLAGS} ] wxNotebook is a collection of panels, each having a sizer.
  // '$'{NUMBER} [ {SIZERFLAGS} ] window substitute for controls not in guibuilder
  // .tlrb  = border on top, left, right, bottom  a=all, number in front of .[ablrt] = width
  // []:token = get handle to control

  // so they don't have to reenter
  ewDocManager *docManager = parent->GetDocManager();
  if(docManager == NULL){return;}

  if(dlg == NULL)
  {
    dlg = new fifdialog ( parent, IDE_FIFDIALOG, wxT("Find in Files"),
                          wxDefaultPosition, wxDefaultSize,
                          wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  }

  if(dlg)
  {
    wxTextCtrl *dir_path = ( wxTextCtrl *)wxWindow::FindWindowById (IDE_FIF_DIR_PATH );
    // for now this will follow the global last directory
    if(dir_path && !parent->GetLastDirectory().IsEmpty())
    {
      dir_path->ChangeValue(parent->GetLastDirectory());
    }

    wxTextCtrl *searchCtrl = (wxTextCtrl*)wxWindow::FindWindowById(IDE_FIF_SEARCH);
    if(searchCtrl)
    {
      // If text is highlighted in code doc, search for it (as long as not multi-line)
      ewView * cview = docManager->GetCurrentView();
      if ( cview )
      {
        ewDocument*cdoc = cview->GetDocument();
        if (cdoc)
        {
          IdeStcDocument *stcd = dynamic_cast<IdeStcDocument*>(cdoc);
          if (stcd)
          {
            IdeStcView *viewx = (IdeStcView *)cview;
            if ( viewx->GetEditor() ) // get a view
            {
              StcWindow *l_stc = viewx->GetEditor(); // get the stc
              if (l_stc)
              {
                wxString selectedText(l_stc->GetSelectedText());
                if ((!selectedText.IsEmpty())
                  && ( selectedText.Find('\n') == wxNOT_FOUND ) )
                    searchCtrl->SetValue(selectedText);
              }
            }
          }
        }
      }
      searchCtrl->SetFocus();
    }
    bool done = false;
    SharedMemory::reverse_lock reverseShmLock;
    while(!done)
    {
      if( dlg->ShowModal() == wxID_OK )
      {
        wxTextCtrl *search_ctrl = ( wxTextCtrl *)wxWindow::FindWindowById (IDE_FIF_SEARCH );
        if(search_ctrl && search_ctrl->GetValue().IsEmpty())
        {
          continue;
        }
        done = true;

        dlg->Refresh();
        dlg->Update();

        wxTextCtrl *file_types = ( wxTextCtrl *)wxWindow::FindWindowById (IDE_FIF_FILE_TYPES );

        FindInFilesDocument *findDoc = (FindInFilesDocument *)docManager->FindDocument("FindInFiles", ewDOCVIEW_SERVICE );
        if(findDoc == NULL) // create and initialize the service
        {
          findDoc = (FindInFilesDocument *) docManager->CreateService( "FindInFiles", wxDOC_SILENT, 0 );
          findDoc->SetFrame( parent ); 
        }
        if(findDoc == NULL)
        {
          return;
        }

        FindInFilesView * view = (FindInFilesView*)findDoc->GetFirstView();
        if(view == NULL || view->GetEditor() == NULL)
        {
          return;
        }

        IdeFileResults * results = (IdeFileResults*)view->GetEditor();
        results->ClearList();

        view->ChangeAuiTitle ( wxT("Search in files...") );
        parent->startPulseTimer();

        parent->Refresh();
        parent->Update();

        CancelDialog cancelDialog(parent, wxID_ANY, wxString(wxT("Find in Subdirectories")), 
                                 wxString(wxT("Searching...")),wxDefaultPosition, wxSize(300, 100), 
                                 wxDEFAULT_DIALOG_STYLE);

        cancelDialog.SetModal(false);
        cancelDialog.Show(true);

        // where to put the results and what to look for
        grep_engine grepper(results, search_ctrl->GetValue());

        // are we doing the 
        wxRadioButton *mode_radio = ( wxRadioButton *)wxWindow::FindWindowById (IDE_FIF_APPLIB_RADIO );  
        wxLogMessage( wxT("find in files, search for `%s`"), search_ctrl->GetValue().c_str() ); 
        if( mode_radio->GetValue() )
        {
          globalAppLibCache.SearchFiles (&grepper, &cancelDialog);
        }
        else 
        {
          wxCheckBox *subdirs_ck = ( wxCheckBox *)wxWindow::FindWindowById (IDE_FIF_SUBDIR );
  
          wxLogMessage( wxT("use file system starting at `%s` "), dir_path->GetValue().c_str() ); 
          wxLogMessage( wxT("Subdirs `%s` "), subdirs_ck->GetValue() ? "Yes" : "No" );

          if( subdirs_ck->GetValue() ) // go into subdirectories
          {
            wxDirTraverserSimp traverser(&grepper, file_types->GetValue()); 
            wxDir dirs(dir_path->GetValue()); 

            findDoc->Traverse(dirs, traverser, &cancelDialog); 
          }
          else
          { // just get files in that directory
            wxDirTraverserSimp traverser(&grepper, file_types->GetValue()); 
            wxDir dirs(dir_path->GetValue()); 
  
            wxLogMessage( wxT("file types `%s` "), file_types->GetValue().c_str() ); 
            findDoc->CheckDirectory(dirs, traverser, &cancelDialog);
          }
        }

        // close the dialog if not alreay closed
        cancelDialog.Show(false);

        // turn off the cylon timer
        parent->stopPulseTimer();

        IdeStatusBar* sob = (IdeStatusBar*)wxWindow::FindWindowById(IDE_IDESTATUSBAR);  
        if (sob) 
        {
          // get rid of the cylon
            sob->SetValue(0);
        }
     
        if(view)
        {
          view->ChangeAuiTitle ( wxT("Search Finished") );
        }
      }
      else
      {
        // user clicked cancel so let them be done.
        done = true;
      }
    }
  }
}


ApplicationFileDatabase::ApplicationFileDatabase (TagFileCache which_arg)
{
    which = which_arg;
    m_databaseFileName = GetFileName ();
}

void ApplicationFileDatabase::OpenDatabaseFile ()
{
    if (!m_databaseFile.IsOpened())            // open if it isn't already opened
	if (!m_databaseFile.Open (m_databaseFileName)) // failed, may need to create it?
	    m_databaseFile.Create(m_databaseFileName); // create it
}

void ApplicationFileDatabase::ClearSearchFiles() // clears the database of files to search
{
    if (!m_databaseFile.IsOpened())            // open if it isn't already opened
	m_databaseFile.Open (m_databaseFileName);

    if ( m_databaseFile.IsOpened())
	m_databaseFile.Clear(); // clear the lines
}

void ApplicationFileDatabase::AddSearchFile ( const wxString &pathname ) 
{
    if (!m_databaseFile.IsOpened())            // open if it isn't already opened
	if (!m_databaseFile.Open (m_databaseFileName)) // failed, may need to create it?
	    m_databaseFile.Create(m_databaseFileName); // create it

    if ( m_databaseFile.IsOpened() ) // should be open now
    {
      m_databaseFile.AddLine(pathname); // append this pathname
    }
}

void ApplicationFileDatabase::CloseDatabaseFile ()
{
    if (m_databaseFile.IsOpened())
    {
	m_databaseFile.Write();
	m_databaseFile.Close();
    }
}

wxString ApplicationFileDatabase::GetFileName ()
{
    if (which == UnisonFilesCache)
	// embed user id in files, in case more than 1 user is on the system.
        return wxString::Format ( "/tmp/UnisonCustomerDir_%d.files", getuid() );
    else if (which == ApplicationFilesCache)
        return wxString::Format ( "/tmp/UserApplication_%d.files", getuid() );
    else if (which == AllFilesCache)
        return wxString::Format ( "/tmp/AllApplication_%d.files", getuid() );
    return "";  // else

}

// MEM 2009-04-17 125276 
extern wxString ConvertFilePath(UTL_ApplicationLibrary * alo, wxString& originalString, bool convertToRelative);
extern wxString getLoadFromPath( UTL_ApplicationLibrary * alo ) ;


// calling function is responsible for setting the semaphore before call this
void ApplicationFileDatabase::GenerateDatabase ()
{
    OpenDatabaseFile();
    ClearSearchFiles();

    if (which == UnisonFilesCache || which == AllFilesCache)
    {

	wxString CustomerDir;
	wxArrayString srcDirs;
	srcDirs.Add ("/unison/ltx/include/");
	srcDirs.Add ("/unison/ltx/methods/");
	srcDirs.Add ("/idrivers/");
	wxGetEnv(wxT("CUSTOMER_DIR"), &CustomerDir ); 
	wxString filespec = "*.h";
	for (int dirIdx = 0; dirIdx < srcDirs.GetCount(); dirIdx++)
	{
	    wxArrayString files;
	    wxString dirname = CustomerDir + srcDirs[dirIdx];
	    size_t numf = wxDir::GetAllFiles ( dirname, &files, filespec, wxDIR_FILES | wxDIR_DIRS);
	    for (int fileIdx = 0; fileIdx < numf; fileIdx++)
	    {
		AddSearchFile (files[fileIdx]);
	    }
	}
    }

    if (which == ApplicationFilesCache || which == AllFilesCache)
    {

	// generate list of files in the application libraries and store in a file for use
	// by ctags and cscope
    
	// get num of alos... 
	int num = TR_GetNumOfNames( EV_APPL_LIB, NULL, NULL, TRUE );
	if( num > 0 )
	{
      std::vector<BaseSymbol*> objList = GetVisibleObjectPointers(EV_APPL_LIB);
      UTL_ApplicationLibrary *my_alo = NULL;
	    for (int naol=0; naol<objList.size(); naol++)
	    {
		my_alo = (UTL_ApplicationLibrary *) objList[naol];
		wxFileName defaultALOPath;
		defaultALOPath.Assign(getLoadFromPath(my_alo));
	    
		int ff = 0, max_group_files = my_alo->getNumSourceFiles(); // source files
		for(ff = 0; ff < max_group_files; ff++)
		{
		    EV_RefString srcRefString = my_alo->getSourceFileFullname(ff, false); // get it from can-o-worms
		    if(!srcRefString.isEmpty())
		    {
			wxString sourceFilename = srcRefString.getSafeString();		
			AddSearchFile ( ConvertFilePath(my_alo, sourceFilename, false) );
		    }
		}
		max_group_files = my_alo->getNumIncludeFiles(); // include files
		for(ff = 0; ff < max_group_files; ff++)
		{
		    // do NOT add 2nd arg false, else your include paths will be borked. VG
		    EV_RefString incRefString = my_alo->getIncludeFileFullname(ff); // get it
		    if(!incRefString.isEmpty())
		    {
			wxString includeFilename = incRefString.getSafeString();		
			AddSearchFile ( ConvertFilePath(my_alo, includeFilename, false) );
		    }
		}
	    }
	}
    }
    CloseDatabaseFile();
}

//==============================================================================
//
// cscope engine introduction 9/9/2008 VG
//
// issues :
//  x-How to make it use our filelist -- use the -i <name> option
//  How to control the include files it looks at... still an issue
//  x-The generated list sometimes contains duplicate <file>:<line> numbers,
//      but sometimes the content is different ( has comment, doenst have content)
//      -- it was because the string container wasnt getting filled.
//
//==============================================================================

cscope_engine::cscope_engine() /// cscope_engine constructor
  : m_reffile(),  // engine cscope.out pathname 
    m_cscope(),   // pathname to cscope executable
    m_command(),  // commandto send
    m_result()   // result line after transforming
{
  // embed user id in files, in case more than 1 user is on the system.
  SetCscopeRefFile ( wxString::Format ( "/tmp/cscope_%d.out", getuid() ) );

  // find cscope program in the release
  const char *cscope_prg = tr_find_file(getenv("PATH")?:"", "cscope" );
  if (cscope_prg)
    {
      SetCscopeProgram ( cscope_prg );
    }
  else // fallback to ...
    {
      SetCscopeProgram ( "cscope" );
    }

  //wxLogMessage( wxT("cscope prg = `%s` "), m_cscope.c_str() ); 
  //wxLogMessage( wxT("ref file   = `%s` "), m_reffile.c_str() ); 
  //wxLogMessage( wxT("db file    = `%s` "), m_database.c_str() ); 
}

cscope_engine::~cscope_engine() /// cscope_engine destructor
{
}

/// convert cscope information ordering into file:line formatting
/// A utility function to format the command to send to cscope based on the mode and the string to evaluate.
const wxString &cscope_engine::GenerateCommand ( int mode, const wxString &pattern ) 
{
  ApplicationFileDatabase unisonDb(ApplicationFileDatabase::AllFilesCache); // generate file of TP paths to search
  m_command = wxString::Format ( "%s -L -k -f %s -i %s -%d %s", 
				 m_cscope.c_str(), 
				 m_reffile.c_str(), 
				 unisonDb.GetFileName().c_str(),
				 mode,
				 pattern.c_str() );

  return m_command;
}
 

// utility methods


/// Sets the path name for the reference file
void cscope_engine::SetCscopeRefFile ( const wxString &pathname )
{
  m_reffile = pathname;
}

///Sets the path name for the cscope program, which is located in the release.
void cscope_engine::SetCscopeProgram ( const wxString &pathname )
{
  m_cscope = pathname;
}


// generic text services for crawling thru unison source code 

/// get the pathname for a file, 0=fail, 1=success
int cscope_engine::GetPathForFile ( const wxString &file, wxString &path ) 
{
  path.Clear(); // clear the pathname, if not already done.
  if (!m_cscope.IsEmpty() ) 
    {
      wxArrayString output;      
      wxString databasefile = wxString::Format ( "/tmp/cscope_serv_%d.files", getuid() );      

      // generate file of TP paths to search, should we be getting the semaphore for this?
      ApplicationFileDatabase unisonDb(ApplicationFileDatabase::AllFilesCache);
      
      // build command to execute 
      wxString cmd = wxString::Format ( "%s -L -k -f %s -i %s -7 %s", 
					m_cscope.c_str(), 
					databasefile.c_str(),
					unisonDb.GetFileName().c_str(),
					file.c_str() );
      
      int got = -1;
      // studipo wxExecute is FLAKI in wxGTK, use this instead (from forum)
      // http://wxforum.shadonet.com/viewtopic.php?t=20145
      FILE *fp = NULL;
      char line[1024];
      memset(line, 0, sizeof(line));
      fp = popen( cmd.c_str(), "r");
      if ( fp )
	{
	  while ( fgets( line, sizeof(line), fp))
	    {
	      output.Add(wxString(line, wxConvUTF8));
	      memset(line, 0, sizeof(line));
	    }
	  pclose(fp);
	  got = 0;
	}      

      if ( got == 0 ) // the cscope operation worked
	{ 
	  if ( output.GetCount() > 0 ) // we have something to operate on
	    {
	      // parse the (1st) line for the line number
	      // cscope out may have more lines depending on input conditions
	      int count=0;
	      wxArrayString tokens; 
	      wxStringTokenizer tkz( output[0], wxT(" \n"));
	      while ( tkz.HasMoreTokens() )
		{
		  tokens.Add(tkz.GetNextToken());
		  count++;
		}
	      
	      // the sequence for the output of cscope is (should be) 
	      // token 0 = pathname
	      // token 1 = search term
	      // token 2 = line number
	      // token 3-n = the function prototype contents

	      path = tokens[0];
 	    }
	  // remove our temp files ...
	  wxRemoveFile(databasefile);
	  return 1;
	}
      wxRemoveFile(databasefile);
    }
   return 0;
}

/// get the pathname for a function, 0=fail, 1=success
int cscope_engine::GetPathForFunction ( const wxString &func, wxString &path ) 
{
  path.Clear(); // clear the pathname, if not already done.
  if (!m_cscope.IsEmpty() ) 
    {
      wxArrayString output;
      
      wxString databasefile = wxString::Format ( "/tmp/cscope_serv_%d.files", getuid() );      

      // should we be getting the semaphore for this?
      ApplicationFileDatabase unisonDb(ApplicationFileDatabase::AllFilesCache);
      
      // build command to execute 
      wxString cmd = wxString::Format ( "%s -L -k -f %s -i %s -1 %s", 
					m_cscope.c_str(), 
					databasefile.c_str(),
					unisonDb.GetFileName().c_str(), // searchfiles.c_str(),
					func.c_str() );
      int got = -1;
      // studipo wxExecute is FLAKI in wxGTK, use this instead (from forum)
      // http://wxforum.shadonet.com/viewtopic.php?t=20145
      FILE *fp = NULL;
      char line[1024];
      memset(line, 0, sizeof(line));
      fp = popen( cmd.c_str(), "r");
      if ( fp )
	{
	  while ( fgets( line, sizeof(line), fp))
	    {
	      output.Add(wxString(line, wxConvUTF8));
	      memset(line, 0, sizeof(line));
	    }
	  pclose(fp);
	  got = 0;
	}      

      if ( got == 0 ) // the cscope operation worked
	{ 
	  if ( output.GetCount() > 0 ) // we have something to operate on
	    {
	      // parse the (1st) line for the line number, the 
	      // cscope out may have more lines depending on input conditions
	      int count=0;
	      wxArrayString tokens; 
	      wxStringTokenizer tkz( output[0], wxT(" \n"));
	      while ( tkz.HasMoreTokens() )
		{
		  tokens.Add(tkz.GetNextToken());
		  count++;
		}
	      
	      // the sequence for the output of cscope is (should be) 
	      // token 0 = pathname
	      // token 1 = search term
	      // token 2 = line number
	      // token 3-n = the function prototype contents

	      path = tokens[0] + ":" + tokens[2];// simp conversion 
 	    }
	  // remove our temp files ...
	  wxRemoveFile(databasefile);
	  return 1; // we are good
	}
      wxRemoveFile(databasefile);
    }
   return 0;
} 






//==============================================================================
//
// ctags engine
//
//==============================================================================

ctags_engine::ctags_engine() 
  : m_reffile(), // engine ctags.out pathname 
    m_ctags(),   // pathname to ctags executable
    m_command()  // commandto send
{
  // embed user id in files, in case more than 1 user is on the system.
  SetCtagsRefFile ( wxString::Format ( "/tmp/ctags_%d.out", getuid() ) );

  // find ctags program in the release
  const char *ctags_prg = tr_find_file(getenv("PATH")?:"", "ctags" );
  if (ctags_prg)
    {
      SetCtagsProgram ( ctags_prg );
    }
  else // fallback to ...
    {
      SetCtagsProgram ( "ctags" );
    }

  //wxLogMessage( wxT("ctags prg = `%s` "), m_ctags.c_str() ); 
  //wxLogMessage( wxT("ref file   = `%s` "), m_reffile.c_str() ); 
  //wxLogMessage( wxT("db file    = `%s` "), m_database.c_str() ); 
}

ctags_engine::~ctags_engine()
{
}


const wxString &ctags_engine::GenerateCommand ( ) 
{
  ApplicationFileDatabase unisonDb(ApplicationFileDatabase::ApplicationFilesCache);
  m_command = wxString::Format ( "%s  -R -n --extras=+f --fields=+fksaizmnt -L %s -f %s", 
				 m_ctags.c_str(), 
				 unisonDb.GetFileName().c_str(),
				 m_reffile.c_str());
  return m_command;
}



void ctags_engine::SetCtagsRefFile ( const wxString &pathname )
{
  m_reffile = pathname;
}

void ctags_engine::SetCtagsProgram ( const wxString &pathname )
{
  m_ctags = pathname;
}



// =======================================================================
//  f1 to contextual help 126465 8-20-09 VG
// =======================================================================

#include <limits.h>
#include <string.h>

static char *LeftTrim(char *pString)
{
    int nLen = strlen(pString);
    size_t nPos = strspn(pString, " ");
    if ( (int)nPos > nLen || nPos == 0 )
        return pString;
    memmove( pString, pString + nPos, nLen - nPos);
    pString[nLen-nPos] = 0;
    return pString;
}

static void trimWhiteSpace(char *string)
{
   string = LeftTrim(string);
}
  
adhoc_db_record::adhoc_db_record () :
  m_kind(),    // member kind ( variable|function|typedef|enumeration|enumvalue )
  m_attr(),    // member additional attr
  m_name(),    // member name
  m_type(),    // member type
  m_ancfile(), // member anchorfile
  m_anchor(),  // member anchor
  m_args()     // member arguments
{
}

adhoc_db_record::~adhoc_db_record ()
{
} 

adhoc_db_record::adhoc_db_record ( const adhoc_db_record &other ) : // copy constructor
  m_kind(other.m_kind),       // member kind ( variable|function|typedef|enumeration|enumvalue )
  m_attr(other.m_attr),       // member additional attr
  m_name(other.m_name),       // member name
  m_type(other.m_type),       // member type
  m_ancfile(other.m_ancfile), // member anchorfile
  m_anchor(other.m_anchor),   // member anchor
  m_args(other.m_args)        // member arguments
{
}

const adhoc_db_record& adhoc_db_record::operator= (const adhoc_db_record &other ) // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.

  // Deallocate, allocate new space, copy values...
   m_kind = other.m_kind;
   m_attr = other.m_attr;
   m_name = other.m_name;
   m_type = other.m_type;
   m_ancfile = other.m_ancfile;
   m_anchor = other.m_anchor;
   m_args = other.m_args;
   return *this;
}

void adhoc_db_record::ToText(std::string &str) 
{
  str.append ( " Key1=" );
  str.append ( m_name );
  str.append ( " k=" );
  str.append ( m_kind );
  str.append ( " t=" );
  str.append ( m_type );
  // str.append ( " a=" );
  // str.append ( m_attr );
  str.append ( " a=" );
  str.append ( m_args );
  // str.append ( " f=" );
  // str.append (m_ancfile );
  str.append (  " "  );
}

  
adhoc_db_compound::adhoc_db_compound() :
  m_name(),  // name
  m_kind(),  // kind ( group|class|struct|file? )
  m_file(),  // filename
  m_class(), // class name
  m_member() // member information
{
}

adhoc_db_compound::~adhoc_db_compound()
{
}

adhoc_db_compound::adhoc_db_compound( const adhoc_db_compound &other ) :
  m_name(other.m_name),    // name
  m_kind(other.m_kind),    // kind ( group|class|struct|file? )
  m_file(other.m_file),    // filename
  m_class(other.m_file),   // class name
  m_member(other.m_member) // member information
{
}

const adhoc_db_compound& adhoc_db_compound::operator= (const adhoc_db_compound &other ) // assign operator 
{
  // Check for self-assignment!
  if (this == &other) // Same object?
    return *this;     // Yes, so skip assignment, and just return *this.
  m_name = other.m_name;
  m_kind = other.m_kind;
  m_file = other.m_file;
  m_class = other.m_class;
  m_member = other.m_member;
  return *this;
}

void adhoc_db_compound::ToText(std::string &str) 
{
  //  str.assign ( "[");
  //  str.append (m_member.get_name() );
  //  str.append ( "] n=" );
  str.assign ( "Key2=");
  str.append ( m_name );
  str.append ( " k=" );
  str.append ( m_kind );
  str.append ( " c=" );
  str.append ( m_class );
  m_member.ToText ( str );
  str.append ( "\n" );
}

doxy_engine::doxy_engine( const std::string &filename ) :
  m_handler(NULL),
  m_filename (filename),
  m_records()
{
}

doxy_engine::~doxy_engine()
{
  if (m_handler) delete m_handler;
  m_handler = NULL;
}

int doxy_engine::Init() // follows the herd for initing
{
  return FromXml ( m_filename );
}

void doxy_engine::output_records()
{
  FILE *fp = fopen ( "doxy-data.txt", "w" );
  if (fp)
    {
      //  int nn = 0;
      // walk the tags, print list
      std::vector<adhoc_db_compound>::iterator iter;
      for(iter = m_records.begin(); iter!= m_records.end(); ++iter)
	{
	  std::string str;
	  iter->ToText(str);
	  // printf ("[%04d] %s", nn++, str.c_str()?str.c_str():"NULL" );
	  fprintf (fp, "%s", str.c_str() );
	}
      fclose (fp);
    }
}

int doxy_engine::FromXml ( const std::string &filename ) // read xmlfile
{
  int debugme = 0;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame) // get user programs from config 126465
    debugme = frame->GetSettings()->GetLong("/Internal/DocMgr/DebugdocDebug");
  
  if (debugme > 0) 
    wxLogMessage( wxT("DEBUG doxy_engine::FromXml(%s) entry"), filename.c_str() );
  
  m_handler = new unpakHandler( this );
  
  // Arbitrary-sized buffer for holding a block of the file while we're parsing.
  
  // Create and initialise an instance of the parser.
  XMLParser parser(m_handler);
  if (!parser.Create( NULL, NULL ) ) // yo! this wasn't in the help! create parser here... VG
    {
      if (debugme > 0) 
	wxLogMessage( wxT("DEBUG doxy_engine::FromXml() parser creation failed"));
      return false; 
    }
  parser.EnableElementHandler();
  parser.EnableCharacterDataHandler();
  m_handler->SetParser ( parser.XML_GetParser() ); // so we can call some parser methods in the handler
  
  // Load the XML file.
  FILE* fh = fopen(m_filename.c_str(), "r");
  if ( fh )
    {
      // printf ( "doxy_engine::FromXml(%s) is opened\n", m_filename.c_str() );
      
#if 1
      char *readstr = NULL;
      bool atEnd = false;
      size_t nRead = 0;
      char line[LINE_MAX];
      while (!atEnd)
        {
	  // Read a block from the XML file and pass it to the parser.
	  // nRead = fread(buf, 1, XMLBUFSIZ, fh); -- buggy at max, change to fgets
	  // note this is LOTS slower than the block read...
	  readstr = fgets (line, LINE_MAX, fh); // read line by line
	  atEnd = feof(fh);
	  if (readstr) nRead = strlen(line);
	  else nRead = 0;
	  // printf ( "doxy_engine::FromXml() read %d %s [%s]\n", nRead, atEnd?"at end":"go", line );
	  parser.Parse( line, nRead, atEnd );
        }
#else
      
      char buf[LINE_MAX];
      bool atEnd = false;
      size_t nRead = 0;
      while (!atEnd)
	{
	  // Read a block from the XML file and pass it to the parser.
	  nRead = fread(buf, 1, LINE_MAX, fh);
	  atEnd = feof(fh);
	  if ( parser.Parse(buf, nRead, atEnd) )
	    ;// printf ( "doxy_engine::FromXml(%s) parsed %d bytes %s\n",m_filename.c_str(), nRead, atEnd?"at end":"go"  );
	  else printf ( "doxy_engine::FromXml() parse failed for %s\n", (char*)parser.GetErrorString() );
	}
      
#endif
      
      fclose(fh);
      // printf ( "doxy_engine::FromXml(%s) done\n",m_filename.c_str()  );
    }
    else 
      {
	if (debugme > 0) 
	  wxLogMessage( wxT("DEBUG doxy_engine::FromXml() Can not open file `%s` for reading."),m_filename.c_str() );
	return false;
      }
  delete m_handler;
  m_handler = NULL;
  
  if (debugme > 127 )
    {
      wxLogMessage( wxT("DEBUG doxy_engine::FromXml() writing database to doxy-data.txt...")  );
      output_records();
    }

  return true;
}

void doxy_engine::add_record ( adhoc_db_compound *rec ) 
{
  m_records.push_back ( *rec );
}

 
 
// #define AVAR  'V' //variable
// #define AFUNC 'F' //function
// #define ATDEF 'T' //typedef
// #define ANENM 'E' //enumeration
// #define ANEVL 'L' //enumvalue
// #define AGRP  'G' //group
// #define ACLS  'C' //class
// #define ASTR  'S' //struct
// #define AFIL  'I' //file
// #define AUKN  '?' //file
 
char doxy_engine::WhatIsIt ( const std::string &beforew, 
			     const std::string &beforesep, 
			     const std::string &word, 
			     const std::string &aftersep,
			     const std::string &afterw )
{

  char bguess = AUKN, aguess = AUKN, guess = AUKN;

  //wxLogMessage( wxT("doxy_engine::WhatIsIt( `%s`, `%s`, `%s`, `%s`, `%s`)"),
  //beforew.c_str(), beforesep.c_str(), word.c_str(), aftersep.c_str(), afterw.c_str() );
  
  if (! beforesep.empty() ) // guess how tall I am...
    {
      if ( beforesep.compare ("::") == 0 ) bguess = AFUNC; // could be a (public)(struct) variable too.
      else if ( beforesep.compare (".") == 0 ) bguess = AFUNC; // could be a (public)(struct) variable too.
      else if ( beforesep.compare ("->") == 0 ) bguess = AFUNC; // could be a (public)(struct) variable too.
      else if ( beforesep.compare ("(") == 0 ) bguess = AVAR; // though it could be a class,struct too
      else if ( beforesep.compare (",") == 0 ) bguess = AVAR; 
    }
  //else wxLogMessage( wxT("%s indicates a class, function, variable"), word.c_str() );

  if ( !aftersep.empty() ) // guess how tall I am...
    {
      if ( aftersep.compare (".") == 0 ) aguess = ACLS;
      else if ( aftersep.compare ("->") == 0 ) aguess = ACLS;
      else if ( aftersep.compare ("(") == 0 ) aguess = AFUNC;
      else if ( aftersep.compare (")") == 0 ) aguess = AVAR; 
      else if ( aftersep.compare (",") == 0 ) aguess = AVAR;
      else if ( aftersep.compare (");") == 0 ) aguess = AVAR;
      else if ( aftersep.compare ("=") == 0 ) aguess = AVAR;
      //else wxLogMessage( wxT("`%s %s` n is uncategorized"), word.c_str(), aftersep.c_str() );
    }
  
  if (bguess != AUKN || aguess != AUKN) // start guessing.
    {
      if ( bguess == AUKN ) guess = aguess;
      else if ( aguess == AUKN ) guess = bguess;
      else if ( aguess == bguess ) guess = aguess;
    }
  //wxLogMessage( wxT("doxy_engine::WhatIsIt %c|%s|%c = %c"), bguess, word.c_str(), aguess, guess );
  return guess;
}  


// unalias the freeking VI vs UTL_VI words return 
// true if it converted, false if not.
// problem : sometimes the namespace is prepended
// on the type name like UTL::UTL_TIME -- how do we deal
// with that! and they often point at very different things.
// sheet.
// Note from 130279... the words in this list are related
// to items found in the user include directory, and are not
// otherwise listed as a group anywhere. If you need to discover
// them you must do a manual search for them. Good luck.
int doxy_engine::unalias_uwords ( const std::string &inword, std::string &outword ) 
{
  outword = inword; // make the initial assignment
  if ( inword.compare("DIGITAL" ) == 0 ) { outword = "UTL_DIGITAL"; return true; }
  if ( inword.compare("VI") == 0 ) { outword  = "UTL_VI"; return true; }
  if ( inword.compare("DEBUG") == 0 ) { outword  = "UTL_DEBUG"; return true; } // UTL::UTL_DEBUG
  if ( inword.compare("CONV") == 0 ) { outword  = "UTL_CONV"; return true; }
  if ( inword.compare("ERR") == 0 ) { outword  = "UTL_ERR"; return true; }
  if ( inword.compare("IO") == 0 ) { outword  = "UTL_IO"; return true; }
  if ( inword.compare("TIME") == 0 ) { outword  = "UTL_TIME"; return true; } // UTL::UTL_TIME
  if ( inword.compare("RF") == 0 ) { outword  = "UTL_RF"; return true; } 
  if ( inword.compare("CBIT") == 0 ) { outword  = "UTL_CBIT"; return true; }   //130279 add more modules
  if ( inword.compare("CPMU") == 0 ) { outword  = "UTL_CPMU"; return true; } 
  if ( inword.compare("DCTEST") == 0 ) { outword  = "UTL_DCTEST"; return true; } 
  if ( inword.compare("DMM") == 0 ) { outword  = "UTL_DMM"; return true; } 
  if ( inword.compare("DSP") == 0 ) { outword  = "UTL_DSP"; return true; } 
  if ( inword.compare("EVM") == 0 ) { outword  = "UTL_EVM"; return true; } 
  if ( inword.compare("GPIB") == 0 ) { outword  = "UTL_GPIB"; return true; } 
  if ( inword.compare("SYS") == 0 ) { outword  = "UTL_SYS"; return true; } 
  if ( inword.compare("SEQ") == 0 ) { outword  = "UTL_SEQ"; return true; } 
  if ( inword.compare("TMU") == 0 ) { outword  = "UTL_TMU"; return true; } 
  if ( inword.compare("MATH") == 0 ) { outword  = "UTL_MATH"; return true; } 
  if ( inword.compare("CODEC") == 0 ) { outword  = "UTL_CODEC"; return true; } 
  if ( inword.compare("ADC") == 0 ) { outword  = "UTL_ADC"; return true; } 
  if ( inword.compare("DAC") == 0 ) { outword  = "UTL_DAC"; return true; } 
  if ( inword.compare("FAPROC") == 0 ) { outword  = "UTL_FAPROC"; return true; }  
  if ( inword.compare("DLOG") == 0 ) { outword  = "UTL_DLOG"; return true; } 
  if ( inword.compare("AWAV") == 0 ) { outword  = "UTL_AWAV"; return true; }  

  return false;
}

int doxy_engine::unalias_uwords2 ( const std::string &inword, std::string &outword ) 
{
  outword = inword; // make the initial assignment
  if ( inword.compare("DIGITAL" ) == 0 ) { outword = "UTL::UTL_DIGITAL"; return true; }
  if ( inword.compare("VI") == 0 ) { outword  = "UTL::UTL_VI"; return true; }
  if ( inword.compare("DEBUG") == 0 ) { outword  = "UTL::UTL_DEBUG"; return true; } 
  if ( inword.compare("CONV") == 0 ) { outword  = "UTL::UTL_CONV"; return true; }
  if ( inword.compare("ERR") == 0 ) { outword  = "UTL::UTL_ERR"; return true; }
  if ( inword.compare("IO") == 0 ) { outword  = "UTL::UTL_IO"; return true; }
  if ( inword.compare("TIME") == 0 ) { outword  = "UTL::UTL_TIME"; return true; } 
  if ( inword.compare("RF") == 0 ) { outword  = "UTL::UTL_RF"; return true; } 
  if ( inword.compare("CBIT") == 0 ) { outword  = "UTL::UTL_CBIT"; return true; }   //130279 add more modules
  if ( inword.compare("CPMU") == 0 ) { outword  = "UTL::UTL_CPMU"; return true; } 
  if ( inword.compare("DCTEST") == 0 ) { outword  = "UTL::UTL_DCTEST"; return true; } 
  if ( inword.compare("DMM") == 0 ) { outword  = "UTL::UTL_DMM"; return true; } 
  if ( inword.compare("DSP") == 0 ) { outword  = "UTL::UTL_DSP"; return true; } 
  if ( inword.compare("GPIB") == 0 ) { outword  = "UTL::UTL_GPIB"; return true; } 
  if ( inword.compare("EVM") == 0 ) { outword  = "UTL::UTL_EVM"; return true; } 
  if ( inword.compare("SYS") == 0 ) { outword  = "UTL::UTL_SYS"; return true; } 
  if ( inword.compare("SEQ") == 0 ) { outword  = "UTL::UTL_SEQ"; return true; } 
  if ( inword.compare("TMU") == 0 ) { outword  = "UTL::UTL_TMU"; return true; } 
  if ( inword.compare("MATH") == 0 ) { outword  = "UTL::UTL_MATH"; return true; } 
  if ( inword.compare("CODEC") == 0 ) { outword  = "UTL::UTL_CODEC"; return true; } 
  if ( inword.compare("ADC") == 0 ) { outword  = "UTL::UTL_ADC"; return true; } 
  if ( inword.compare("DAC") == 0 ) { outword  = "UTL::UTL_DAC"; return true; } 
  if ( inword.compare("FAPROC") == 0 ) { outword  = "UTL::UTL_FAPROC"; return true; }  
  if ( inword.compare("DLOG") == 0 ) { outword  = "UTL::UTL_DLOG"; return true; } 
  if ( inword.compare("AWAV") == 0 ) { outword  = "UTL::UTL_AWAV"; return true; }  
  return false;
}

int doxy_engine::FindMyString ( const std::string &token, char guess, 
				const std::string &context, std::string &linkname ) 
{
  int nn = 0;   // walk the tags, fell the joy
  //wxLogMessage( wxT("doxy_engine::FindMyString(`%s`,`%c`,`%s`)"), token.c_str(), guess, context.c_str());
  std::vector<adhoc_db_compound> results; 
  std::vector<adhoc_db_compound> finalists; 
  std::vector<adhoc_db_compound>::iterator iter;
  for(iter = m_records.begin(); iter!= m_records.end(); ++iter)
    {
      if ( token.compare( iter->get_token() ) == 0 ) // we found one...
	{
	  // we matched the first key ... lets go deeper
	  // if the guess is F check the member kind for "function".
          // and we'll need to check the context string -- this will work
	  // as long as its one of the mangled unison types. Other type 
	  // classes will be ignored, unless their type is idenitifed and 
	  // covered for.
	  results.push_back ( *iter );
	  nn++;
	}
      
      std::string str;
      if ( unalias_uwords( iter->get_token(), str ) )
	if ( token.compare(str) == 0 ) // we found one...
	  {
	    results.push_back ( *iter );
	    nn++;
	  }
      
      if ( unalias_uwords2( iter->get_token(), str ) )
	if ( token.compare(str) == 0 ) // we found one...
	  {
	    results.push_back ( *iter );
	    nn++;
	  }

      if ( unalias_uwords( iter->get_name(), str ) && nn == 0 )
	if ( token.compare(str) == 0 ) // we found one...
	  {
	    results.push_back ( *iter );
	    nn++;
	  }
      
      if ( unalias_uwords2( iter->get_name(), str ) && nn == 0  )
	if ( token.compare(str) == 0 ) // we found one...
	  {
	    results.push_back ( *iter );
	    nn++;
	  }
    }

#if 0  // print initial result set... used only for debugging
  {
    std::vector<adhoc_db_compound>::iterator iter;   
    int n1 = 0;
    // try to pare down the list by looking at the guess and context
    for (iter = results.begin(); iter!= results.end(); ++iter )
      {
	std::string strall;
	
	((adhoc_db_compound)*iter).ToText(strall);
	wxLogMessage( wxT("result[%d] = %s"),n1, strall.c_str() );
	n1++;
      }
  }
#endif
  
  if ( nn == 1 ) // we matched one thing (this had better be IT)...
    {
      results[0].get_link(linkname); 
      std::string strall;
      results[0].ToText(strall);
      //wxLogMessage( wxT("FindMyString() 1 match: %s"), strall.c_str() );
    }
  else if ( nn > 1 ) // we matched sheet
    {
      //wxLogMessage( wxT("FindMyString(%s,%c,%s) has intermediate %d results"), token.c_str(), guess, context .c_str(), nn );
      std::vector<adhoc_db_compound>::iterator iter;   
      int n1 = 0;
      // try to pare down the list by looking at the guess and context
      for (iter = results.begin(); iter!= results.end(); ++iter )
	{
	  std::string cname;
	  unalias_uwords ( context, cname );
	  if (guess != AUKN && cname.compare(iter->get_name() ) == 0 )
	    {
	      finalists.push_back (*iter );
	      n1++;
	    }
	}

      // if there are no finalists, we have to try something else!
      if ( n1 == 0 )
	{
	  //wxLogMessage( wxT("FindMyString(%s) has finalist %d results - try again"), token.c_str(), n1 );
	  for (iter = results.begin(); iter!= results.end(); ++iter )
	    {
	      std::string cname;
	      unalias_uwords2 ( context, cname );
	      if (guess != AUKN && cname.compare(iter->get_name() ) == 0 )
		{
		  finalists.push_back (*iter );
		  n1++;
		}
	    }
	}
      
      //wxLogMessage( wxT("FindMyString(%s) has finalist %d results"), token.c_str(), n1 );
      n1 = 0;
      for (iter = finalists.begin(); iter!= finalists.end(); ++iter )
	{
	  if ( n1 == 0 ) iter->get_link(linkname); // fake it
	  std::string strall;
	  iter->ToText(strall);
	  //printf ("%s", strall.c_str() );
	  //wxLogMessage( wxT("[%d] %s"), n1, strall.c_str() );
	  n1++;
	}
      
      //wxLogMessage( "sheesh, still nothing, just return the 1st link " );
      if ( n1 == 0 ) // FALLBACK HARD 12-1-09 VG
	{
	  results[0].get_link(linkname); 
	  //std::string strall;
	  //results[0].ToText(strall);
	  //wxLogMessage( wxT("-8-FindMyString() force match: %s"), strall.c_str() );
	  n1++;
	}

    }
  else // we got 0 -- make sure the linkname is cleared
    {
      linkname = "";
    }

  return nn;
}


//=====================================  
//
// unpack er 
//
//=====================================

unpakHandler::unpakHandler( doxy_engine *proj ) :
  XMLEvtHandler(),
  m_contents(proj),
  m_element(),
  m_parser(NULL),
  hcount(0),         // heirarcy count   
  working_record (NULL)
{
  // printf ( "unpakHandler::unpakHandler (0x%X)\n", proj );
  working_record = new adhoc_db_compound; // make the 1st one
}

unpakHandler::~unpakHandler()
{
  m_contents = NULL; 
  working_record = NULL;
}

void unpakHandler::SetParser ( XML_Parser *prs )
{
  //printf ( "unpakHandler::SetParser (0x%X)\n", prs );
  m_parser = prs;
}

XML_Parser *unpakHandler::GetParser()
{
  return m_parser; 
}

void unpakHandler::OnStartElement(const XML_Char* name, const XML_Char** attrs)
{
  if ( m_contents == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
  SetElement ( name );
  
  int numa = XML_GetSpecifiedAttributeCount( *GetParser() );
  
  if ( attrs && numa > 0 ) // from expat sample...
    {
      if ( numa == 2 ) // use tag name as key, not attribute name
        {
 	  // printf (" attr `%s` = `%s` ", attrs[0], attrs[1]);
	}
      else // has more than one attr, use attr name as key, with caveats...
        {
	  for (int nn = 0; attrs [nn]; nn += 2)
            {
	      // printf (" attr `%s` = `%s` ", attrs[nn], attrs[nn+1]);
            }
        }
      SetElement (""); //  and clear the element name, these cant have content data
    }

  //in the "new" defaults.tags
  // <compound kind="group">
  // <compound kind="class">
  // <compound kind="struct">
  // fyi <compound kind="file"> is not in there anymore ...
 
  if ( strcmp ( name, "compound" ) == 0 )
    {
      if (hcount==0) // only at the base hierarchy
	{
	  if (attrs && strcmp ( attrs[0], "kind") == 0 ) // what it is
	    working_record->set_kind ( attrs[1] );
	} 
    }
  else if ( strcmp ( name, "class" ) == 0 )
    {
       if (hcount==0) // only at the base hierarchy
	{
	  if (attrs && strcmp ( attrs[0], "kind") == 0 ) // what it is
	    working_record->set_class ( attrs[1] );
	} 
    }
  else if ( strcmp ( name, "member" ) == 0 )  // we found  <member kind="wtf">
    {
      if (attrs && strcmp ( attrs[0], "kind") == 0 ) // what it is
	working_record->set_mkind ( attrs[1] );
      if ( attrs && numa > 2 ) // what it is
	working_record->set_mattr ( attrs[3] );
      
      hcount++; // add to the heirarchy
    }  
}

void unpakHandler::OnEndElement(const XML_Char* name) 
{  
  if ( strcmp ( name, "compound") == 0 ) // main heirachy tag  
    {
      hcount = 0; // ensure this... 
    }
  
  if ( strcmp ( name, "member" ) == 0 )  // end a heirarchy
    {
      // were done! make a new rec 
      adhoc_db_compound *tmp_record = new adhoc_db_compound; 
      //  copy the nonmember info,
      tmp_record->set_name ( working_record->get_name() );
      tmp_record->set_kind ( working_record->get_kind() );
      tmp_record->set_file ( working_record->get_file() );
      tmp_record->set_class ( working_record->get_class() );
      // push the old one 
      m_contents->add_record (working_record); 
      // and continue on
      working_record = tmp_record;
      hcount--; // remove to the heirarchy
    }
  
  SetElement (""); //  and clear the element name
}

void unpakHandler::OnCharacterData(const XML_Char* data, int len) 
{
  int nn = 0;
  char *tbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
  strncpy (tbuff, data, len); // capture the data
   
  trimWhiteSpace (tbuff); // allow internal whitespaces PLEASE JM
  
  // look at the heirarchy level and the element name and put the data
  // into the right place in the adhoc_db_compound working record
  if ( hcount == 0 )
    {
      // look at compound kind ( group|class|struct|file? )
      // and encode the right string for the current element tag 
      if (working_record)
	{
	  if ( GetElement().compare ("name") == 0 ) 
	    {
	      working_record->set_name (tbuff );
	    }
	  if ( GetElement().compare ("filename") == 0 ) 
	    {
	      working_record->set_file (tbuff);
 	    }
	  if ( GetElement().compare ("class") == 0 ) // this is not called - why? Is it an attr?
	    {
	      working_record->set_class (tbuff);
 	    }
	}
    }
  if ( hcount == 1 )
    {
      // look at the member kind ( variable|function|typedef|enumeration|enumvalue )
      // and encode the string for the current element tag
      if (working_record)
	{
	  if ( GetElement().compare ("name") == 0 )
	    {
	      working_record->set_mname (tbuff);
 	    }
	  if ( GetElement().compare ("type") == 0 ) // this can have multiple ocd calls
	    {
	      working_record->append_mtype (tbuff);
 	    }
	  if ( GetElement().compare ("anchorfile") == 0 )
	    {
	      working_record->set_mafile(tbuff);
	    }
	  if ( GetElement().compare ("anchor") == 0 ) 
	    {
	      working_record->set_manchor(tbuff);
 	    }
	  if ( GetElement().compare ("arglist") == 0 ) // this can have multiple ocd calls
	    {
 	      working_record->append_margs(tbuff);  
 	    }
	}
    }
  
  if (strlen (tbuff) == 0 )
    {
      delete [] tbuff;
      return;
    }
  
  delete [] tbuff;
  tbuff = NULL;
}


/** collect the element name for use in OnCharacterData() */
const std::string &unpakHandler::GetElement() const
{
    return m_element;
}

/** retrieve the name of the current element name */
void unpakHandler::SetElement( const char *str )
{
     m_element = str; 
}

















//=================================================================
//
// a module that decomposes the users source
// code to determine the type of elements in the function,
// if it is a variable, what its type is, and if it is in scope.
// It also maps scopes in a given function.
//
//=================================================================
  

//
// main access point for file/buffer information
//
StcLineMap::StcLineMap( int num, int pos, int scope, int func )
  :  m_line_number(num),    // the line number
     m_start_pos(pos),      // starting character position for this line
     m_scope_handle(scope), // scope handle that is in effect
     m_function_index(func) // function index that is in effect -- risky should be a handle...
{
}

StcLineMap::~StcLineMap()
{
}




StcVariable::StcVariable( const wxString &name, 
			  const wxString &func, 
			  const wxString &path, 
			  int pos, 
			  int line, 
			  int scope )
  : m_varname(name), // name of the variable
    m_vartype("(NoType)"), // name of the type of the variable
    m_pathname(path), // full name of the file the var is defined in
    m_function(func),
    m_def_pos(pos),  // the position in the file of the definition
    m_def_line(line), // the line in the file of the definition
    m_def_scope(scope), // the scope handle of the definition
    m_token_number(-1) // its token number in the file tokens
{
}

StcVariable::~StcVariable()
{
}




//=================================================================
// a class that identifies a scope range in a function, 
// so a target line number(position) can be categorized
//=================================================================

StcScopeRange::StcScopeRange( int handle, int pos, int line ) 
  : m_handle(handle),  // a handle for this range
    m_start_pos(pos),  // the position in the file of the open brace
    m_start_line(line), // the line in the file of the open brace
    m_end_pos(-1),  // the position in the file of the close brace
    m_end_line(-1), // the line in the file of the close brace
    m_parent_scope(-1), // an indicator of heirachy 
    m_children()  // children scopes
  
{
}

StcScopeRange::~StcScopeRange()
{
}





//=================================================================
// a container for a specific function, which maps the
// scope ranges and the variables and input arguments 
//=================================================================  

StcFunction::StcFunction(const wxString &name, const wxString &path, int sp, int sl, int ep, int el, int scope ) 
  :  m_funcname(name), // name of the target function
     m_pathname(path),  // full name of the file the function resides in
     m_start_pos(sp),  // the position in the file of the function
     m_start_line(sl), // the line in the file of the function
     m_end_pos(ep),  // the end position of the functions close brace
     m_end_line(el), // the end line of the functions close brace 
     m_def_scope(scope),  // scope handle where the function is defined
     m_locals(),  // array of local variables, input args
     m_args(),  // array of input arg variables 
     m_return(NULL)  // function return type
{
}

StcFunction::~StcFunction()
{
}



//=================================================================
// database for the tracking of variables and scopes while the 
// test program is being debugged and stopping at breakpoints.
//=================================================================
StcFileInfo::StcFileInfo()
  : m_globals(),
    m_functions(),
    m_scopes(),
    m_lines() 
{
}

StcFileInfo::~StcFileInfo()
{ 
}

namespace 
{
  class EnumLookupSingleton
  {
    private:
      //       enum name         enum namespace       enum values
      std::map<std::string,std::map<std::string,std::set<std::string> > >enumMap;
      //       alias                   namespace   target
      std::map<std::string,std::map<std::string,std::string> > typedefLookup;
      EnumLookupSingleton() {}
      EnumLookupSingleton(const EnumLookupSingleton& els) {}
      ~EnumLookupSingleton() {}
    public:
      static EnumLookupSingleton& instance();
      std::set<std::string> GetEnumList(const std::string& enumType);
      void AddTypedef(const std::string& alias, const std::string& namespaceStr, const std::string& target);
      // value has namespace built in (if there is one)
      void AddEnum (const std::string& enumType, const std::string& value);
      void Clear() { enumMap.clear(); typedefLookup.clear(); }
  };
  EnumLookupSingleton& EnumLookupSingleton::instance()
  {
    static EnumLookupSingleton * instance = new EnumLookupSingleton;
    return *instance;
  }

  std::set<std::string> EnumLookupSingleton::GetEnumList(const std::string& enumType)
  {
    std::string namespaceStr = "";
    std::string baseEnumType = enumType;
    auto n = enumType.rfind("::");
    if (n != std::string::npos)
    {
      namespaceStr = enumType.substr(0,n);
      baseEnumType = enumType.substr(n+2);
    }

    std::set<std::string> enumlist;
    auto it = enumMap.find(baseEnumType);
    if (it == enumMap.end())
    {
      auto it2 = typedefLookup.find(baseEnumType);
      // don't know about possible super-namespaces
      if (it2 != typedefLookup.end())
      {
        for (auto &typedefNsPair : it2->second)
        {
          // skip namespaces that don't match ending
          if (namespaceStr.empty() || boost::algorithm::ends_with(typedefNsPair.first, namespaceStr)) 
          {
            auto typeDefedEnums = GetEnumList(typedefNsPair.second);
            enumlist.insert(typeDefedEnums.begin(), typeDefedEnums.end());
          }
        }

      }
      return enumlist;
    }
    
    // don't know about possible super-namespaces
    for (auto & nsPair: it->second)
    {
      if (namespaceStr.empty() || boost::algorithm::ends_with(nsPair.first, namespaceStr)) // can't tell context or using namespace!
      {
        enumlist.insert(nsPair.second.begin(), nsPair.second.end());
      }
    }
    return enumlist;

  }

  void EnumLookupSingleton::AddTypedef(const std::string& alias, const std::string& namespaceStr, const std::string& target)
  {
    auto it = typedefLookup.find(alias);
    if (it != typedefLookup.end())
    {
      it->second.insert({namespaceStr, target});
    }
    else
    {
      std::map<std::string,std::string> initmap { {namespaceStr, target} };
      typedefLookup.insert({alias, initmap});
    }
  }

  void EnumLookupSingleton::AddEnum (const std::string& enumType, const std::string& value)
  {
    std::string namespaceStr = "";
    std::string baseEnumType = enumType;
    auto n = enumType.rfind("::");
    if (n != std::string::npos)
    {
      namespaceStr = enumType.substr(0,n);
      baseEnumType = enumType.substr(n+2);
    }
    auto it = enumMap.find(baseEnumType);
    if (it != enumMap.end())
    {
      auto it2 = it->second.find(namespaceStr);
      if (it2 != it->second.end())
      {
        it2->second.insert(value);
      }
      else
      {
        std::set<std::string> initial { value };
        it->second.insert({namespaceStr, initial});
      }
    }
    else
    {
      std::set<std::string> initial { value };
      std::map<std::string,std::set<std::string> > initNamespace { {namespaceStr, initial} };
      enumMap.insert({baseEnumType, initNamespace});
    }
  }
}

namespace EnumLookup
{
  std::set<std::string> GetEnumList(const std::string& enumType)
  { 
    return EnumLookupSingleton::instance().GetEnumList(enumType);
  }

  void AddTypedef(const std::string& alias, const std::string& namespaceStr, const std::string& target)
  {
    EnumLookupSingleton::instance().AddTypedef(alias, namespaceStr, target);
  }

  void AddEnum (const std::string& enumType, const std::string& value)
  {
    EnumLookupSingleton::instance().AddEnum(enumType, value);
  }

  void Clear()
  {
    EnumLookupSingleton::instance().Clear();
  }
};