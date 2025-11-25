//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: ewDocHistory.cpp
// Created: Mar 02, 2007
// Description:  source code for the re-engineered docview
//   framework to make the core be non-file based.
//

#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif
  
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef   _WX_CONFBASE_H_
#include "wx/confbase.h"
#endif
#ifndef _WX_FILEH__
#include "wx/file.h"
#endif
#ifndef   _WX_FFILE_H_
#include "wx/ffile.h"
#endif
#ifndef _WX_FILEDLG_H_BASE_
#include "wx/filedlg.h"
#endif
#ifndef _WX_INTL_H_
#include "wx/intl.h"
#endif
#ifndef _WX_LOG_H_
#include "wx/log.h"
#endif
#ifndef _WX_MENU_H_BASE_
#include "wx/menu.h"
#endif
#ifndef _WX_PRINTDLG_H_BASE_
#include "wx/printdlg.h"
#endif
#ifndef _WX_PRNTBASEH__
#include "wx/prntbase.h"
#endif
#ifndef _WX_WXSTRINGH__
#include "wx/string.h"
#endif
#ifndef _WX_UTILSH__
#include "wx/utils.h"
#endif
#ifndef _WX_MSGDLG_H_BASE_
#include "wx/msgdlg.h"
#endif
#ifndef _WX_CHOICDLG_H_BASE_
#include "wx/choicdlg.h"
#endif
#ifndef _WX_DC_H_BASE_
#include "wx/dc.h"
#endif
#ifndef _WX_DIALOG_H_BASE_
#include "wx/dialog.h"
#endif


#if wxUSE_STD_IOSTREAM
#include "wx/ioswrap.h"
#if wxUSE_IOSTREAMH
#include <fstream.h>
#else
#include <fstream>
#endif
#else
#include "wx/wfstream.h"
#endif

#include <wx/tokenzr.h>

// ----------------------------------------------------------------------------
// wxWidgets macros
// ----------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(ewDocHistory, wxObject)
 
// ----------------------------------------------------------------------------
// File history processor
// ----------------------------------------------------------------------------
/** @bug - this format string only works id you have 
    9 files in the history for the accelerators. 
*/
static const wxChar *s_MRUEntryFormat = wxT("&%d %s");


/** MYcopystring is a utility function used in the
    ewDocHistory class.
    @param str is a reference to the string to copy
    @return returns the copied string
*/
static inline wxChar* MYcopystring(const wxString& str)
{
  wxChar* copy = new wxChar[str.length() + 1];
  return wxStrcpy(copy, str.c_str());
}

/** MYcopystring is a utility function used in the
    ewDocHistory class.
    @param str is a pointer to the string to copy
    @return returns the copied string
*/static inline wxChar* MYcopystring(const wxChar* s)
{
  wxChar* copy = new wxChar[wxStrlen(s) + 1];
  return wxStrcpy(copy, s);
}

/**  ewDocHistory Constructor.  
     @param maxFiles the maximum number of files that should be stored and displayed.
     @param idBase defaults to wxID_FILE1 and represents the id given to the first 
     history menu item. Since menu items can't share the same ID you should change 
     idBase (To one of your own defined IDs) when using more than one wxFileHistory 
     in your application.
*/
ewDocHistory::ewDocHistory( size_t maxFiles, wxWindowID idBase) 
  : m_idBase(idBase),
    m_fileHistory(NULL),
    m_fileHistoryN(0),
    m_fileMenus(),
    m_fileMaxFiles(maxFiles),
    m_configString(wxT("file")),
    m_viewmode(ewVIEW_SHORTPATH)  
{
  m_fileHistory = new wxChar *[m_fileMaxFiles];
}

ewDocHistory::~ewDocHistory()
{
    size_t ii=0;
    for (ii = 0; ii < m_fileHistoryN; ii++)
        delete[] m_fileHistory[ii];
    delete[] m_fileHistory;
}

// use this string as the prefix for the histories in the config
void ewDocHistory::SetConfigString(const wxString& configString)
{
  m_configString = configString;
}

/** This will change the number of entries that can be kept
    in a doc history. It will delete any files that are
    currently in the list. 
    @param nn  the number of entries wanted in the list
*/
void ewDocHistory::SetMaxFiles( size_t nn ) 
{
  int ii=0;

  if ( m_fileMaxFiles != nn && nn >= 1 ) // only change if needed ...
    { 
      for (ii = 0; ii < m_fileHistoryN; ii++) // remove old content
        delete[] m_fileHistory[ii];
      delete[] m_fileHistory;
      
      m_fileMaxFiles = nn;  // install new content
      m_fileHistoryN = 0;
      m_fileHistory = new wxChar *[m_fileMaxFiles];
    }
}

/** File history management. Adds a file to the file history 
    list, if the object has a pointer to an appropriate file menu
    @param file is the item to add to the history 
*/
void ewDocHistory::AddFileToHistory(const wxString& file)
{
    size_t ii = 0;
    // Check we don't already have this file
    for (ii = 0; ii < m_fileHistoryN; ii++)
    {
        if ( m_fileHistory[ii] && ( file == m_fileHistory[ii] ) )
        {
            // we do have it, move it to the top of the history
            RemoveFileFromHistory (ii);
            AddFileToHistory (file);
            return;
        }
    }

    // if we already have a full history, delete the one at the end
    if ( m_fileMaxFiles == m_fileHistoryN )
    {
        RemoveFileFromHistory (m_fileHistoryN - 1);
        AddFileToHistory (file);
        return;
    }

    // Add to the project file history:
    // Move existing files (if any) down so we can insert file at beginning.
    if (m_fileHistoryN < m_fileMaxFiles)
    {
        wxList::compatibility_iterator node = m_fileMenus.GetFirst();
        while (node)
        {
            wxMenu* menu = (wxMenu*) node->GetData();
			if(menu != NULL)
			{
				if ( m_fileHistoryN == 0 && menu->GetMenuItemCount() )
				{
					menu->AppendSeparator();
				}
				menu->Append(m_idBase+m_fileHistoryN, _("[EMPTY]"), _("This entry is empty."));
			}
            node = node->GetNext();
        }
        m_fileHistoryN++;
    }

    // Shuffle filenames down
    for (ii = (m_fileHistoryN-1); ii > 0; ii--)
    {
        m_fileHistory[ii] = m_fileHistory[ii-1];
    }

    m_fileHistory[0] = MYcopystring(file);

    for (ii = 0; ii < m_fileHistoryN; ii++)
      {
        if ( m_fileHistory[ii] )
	  {
            wxString seed, menustr; // strings to compose
	    seed = m_fileHistory[ii];
	    // which is obj ( ie look for ':' ) or a pathname
	    //if ( seed.Find(':') == wxNOT_FOUND ) // assume its a file
		 if( seed.Find('/') != wxNOT_FOUND ) // assume its a file
		 {
		menustr = MakeMenuName ( seed ); // show simple name
 	      }
	    else // assume its an object
	      {
		menustr = seed; // show full construct
	      }
	    
	    wxList::compatibility_iterator node = m_fileMenus.GetFirst();
            while (node)
	      {
                wxMenu* menu = (wxMenu*) node->GetData();
				if(menu != NULL)
				{	
					menu->SetLabel(m_idBase + ii,  menustr );
					menu->SetHelpString(m_idBase + ii, seed ); // VG
				}
                node = node->GetNext();
	      }
	  }
      }    
}


void ewDocHistory::AddObjectToHistory(const wxString& name, ewObjectServiceType objtype )
{
  wxString compositename;

  // fprintf ( stderr, "ewDocHistory::AddObjectToHistory( %s, %d )\n", name.c_str(), (int)objtype );

  // because this can be called recursively, check to see if we've already 
  // prefixed the object name.
//   if ( name.Find(':') == wxNOT_FOUND )
//     compositename = wxString::Format( "%s", name.c_str() );
//   else
    compositename = name;

//   fprintf ( stderr, "ewDocHistory::AddObjectToHistory( %s, %d ) = %s \n",
// 	    name.c_str(), (int)objtype, compositename.c_str()  );
  
  int ii=0;
  // Check we don't already have this "thing"
  for (ii = 0; ii < m_fileHistoryN; ii++)
    {
      if ( m_fileHistory[ii] && ( compositename == m_fileHistory[ii] ) )
        {
	  // we do have it, move it to the top of the history
	  RemoveFileFromHistory (ii);
	  AddObjectToHistory ( compositename, objtype );
	  return;
        }
    }
  
  // if we already have a full history, delete the one at the end
  if ( m_fileMaxFiles == m_fileHistoryN )
    {
      RemoveFileFromHistory (m_fileHistoryN - 1);
      AddObjectToHistory ( compositename, objtype );
      return;
    }
  
    // Add to the project file history:
    // Move existing files (if any) down so we can insert file at beginning.
  if (m_fileHistoryN < m_fileMaxFiles)
    {
      wxList::compatibility_iterator node = m_fileMenus.GetFirst();
      while (node)
      {
	  wxMenu* menu = (wxMenu*) node->GetData();
	  if(menu != NULL)
		{

            if ( m_fileHistoryN == 0 && menu->GetMenuItemCount() )
	      {
                menu->AppendSeparator();
	      }
            menu->Append(m_idBase+m_fileHistoryN, _("[EMPTY]"), _("This entry is empty."));
		}
            node = node->GetNext();
      }
      m_fileHistoryN++;
    }

  // Shuffle filenames down
  for (ii = (m_fileHistoryN-1); ii > 0; ii--)
    {
      m_fileHistory[ii] = m_fileHistory[ii-1];
    }

  m_fileHistory[0] = MYcopystring(compositename);
  
  for (ii = 0; ii < m_fileHistoryN; ii++)
    {
      if ( m_fileHistory[ii] )
	{
	  wxString menustr,seed; // strings to compose
	  seed = m_fileHistory[ii];
	  // which is obj ( ie look for ':' ) or a pathname
	  //if (seed.Find(':') == wxNOT_FOUND ) // assume its a file
	  if( seed.Find('/') != wxNOT_FOUND ) // assume its a file
		 
	    {
	      menustr = MakeMenuName ( seed ); // show simple name
	    }
	  else // assume its an object
	    {
	      menustr = seed; // show full construct
	    }
	  
	  wxList::compatibility_iterator node = m_fileMenus.GetFirst();
	  while (node)
	    {
	      wxMenu* menu = (wxMenu*) node->GetData();
		  if(menu != NULL)
    	  {
			  menu->SetLabel(m_idBase + ii,  menustr);
			  menu->SetHelpString(m_idBase + ii, seed ); // VG
		  }
	      node = node->GetNext();
	    }
	}
    } 

//    fprintf ( stderr, "ewDocHistory::AddObjectToHistory( %s, %d ) = %s eom \n",
// 	    name.c_str(), (int)objtype, compositename.c_str()  );

}



/** Removes the specified entry from the history. If an invalid 
    index is selcted an warning message will be displayed.
    @param ii  file entry index number to remove 
*/
void ewDocHistory::RemoveFileFromHistory(size_t ii)
{
  wxCHECK_RET( ii < m_fileHistoryN,
	       wxT("invalid index in ewDocHistory::RemoveFileFromHistory") );
  
  // delete the element from the array (could use memmove() too...)
  delete [] m_fileHistory[ii];
  
  size_t jj = 0;
  for ( jj = ii; jj < m_fileHistoryN - 1; jj++ )
    {
      m_fileHistory[jj] = m_fileHistory[jj + 1];
    }
  
  wxList::compatibility_iterator node = m_fileMenus.GetFirst();
  while ( node )
    {
      wxMenu* menu = (wxMenu*) node->GetData();
      
      // shuffle filenames up
      wxString menustr,seed; // strings to compose
      // wxString buf,doh;
      for ( jj = ii; jj < m_fileHistoryN - 1; jj++ )
	  {
	  //buf.Printf(s_MRUEntryFormat, jj + 1, m_fileHistory[jj]);
	  //doh.Printf("%s", m_fileHistory[jj]);
	  //menu->SetLabel(m_idBase + jj, buf);
	  //menu->SetHelpString(m_idBase + jj, doh ); // VG
 
		  seed = m_fileHistory[jj];
		  // which is obj ( ie look for ':' ) or a pathname
		  //if (seed.Find(':') == wxNOT_FOUND ) // assume its a file
		  if( seed.Find('/') != wxNOT_FOUND ) // assume its a file
		  {
			  menustr = MakeMenuName (seed ); // show simple name
		  }
		  else // assume its an object
		  {
			  menustr = seed; // show full construct
		  }
		if(menu != NULL)
		{
		  menu->SetLabel(m_idBase + jj, menustr);
		  menu->SetHelpString(m_idBase + jj, seed); // VG
		}
	  
      }
      node = node->GetNext();
      
      // delete the last menu item which is unused now
      wxWindowID lastItemId = m_idBase + m_fileHistoryN - 1;

      if ((menu != NULL)&& (menu->FindItem(lastItemId)))
        {
	  menu->Delete(lastItemId);
        }
      
      // delete the last separator too if no more files are left
      if ( m_fileHistoryN == 1 )
        {
		  wxMenuItemList::compatibility_iterator node = menu->GetMenuItems().GetLast();
		  if ( node )
          {
	      wxMenuItem *menuItem = node->GetData();
	      if ( (menuItem!= NULL) && (menuItem->IsSeparator()) )
          {
			if (menu!= NULL) 
				menu->Delete(menuItem);
          }
	      //else: should we search backwards for the last separator?
            }
	  //else: menu is empty somehow
        }
    }
  
  m_fileHistoryN--;
}

/** Returns the entry at this index (zero-based).
    @param ii the index of the wanted history entry.
    @return returns the entry name at the given index. If an invalid
    index is selected, a warning message will be displayed.
*/
wxString ewDocHistory::GetHistoryFile(size_t ii) const
{
  wxString ss;
  if ( ii < m_fileHistoryN )
    {
      ss = m_fileHistory[ii];
    }
  else
    {
      wxFAIL_MSG( wxT("bad index in ewDocHistory::GetHistoryFile") );
    }
  
  return ss;
}

/** Returns the file at this wxWindowID. VG
    @param ii the menu id of the wanted history entry.
    @return returns the entry name at the given id. If the id
    results in an invalid index, a warning message will be displayed.
 */
wxString ewDocHistory::GetHistoryFileById( wxWindowID ii) const
{
  // use the m_idBase to get the index into the data array
  int nn = ii - m_idBase; 
  wxString ss;
  
  if (nn >= 0 && nn < m_fileHistoryN) 
    {
      ss = m_fileHistory[nn];
    }
  else
    {
      wxFAIL_MSG( wxT("bad index in ewDocHistory::GetHistoryFile") );
    }
  
  return ss;
}

/** Adds this menu to the list of those menus that are managed by this
    file history object. Also see AddFilesToMenu() for initializing 
    the menu with filenames that are already in the history when this 
    function is called, as this is not done automatically. 
    @param menu use this menu for filehistory display
*/
void ewDocHistory::UseMenu(wxMenu *menu)
{
    if (!m_fileMenus.Member(menu))
        m_fileMenus.Append(menu);
}

/**
@param menu Removes this menu from the list of those managed 
by this object.
*/
void ewDocHistory::RemoveMenu(wxMenu *menu)
{
    m_fileMenus.DeleteObject(menu);
}

#if wxUSE_CONFIG
/** used to load in the contents of the history entries
    from the config subsystem
    @param config reference to the active config object
*/
void ewDocHistory::Load(wxConfigBase& config)
{
    m_fileHistoryN = 0;
    wxString buf;
    buf.Printf(wxT("%s%d"), m_configString.c_str(),(int)m_fileHistoryN+1);
    wxString historyFile;
    while ((m_fileHistoryN < m_fileMaxFiles) && config.Read(buf, &historyFile) && (!historyFile.empty()))
    {
        m_fileHistory[m_fileHistoryN] = MYcopystring((const wxChar*) historyFile);
        m_fileHistoryN ++;
        buf.Printf(wxT("%s%d"), m_configString.c_str(),(int)m_fileHistoryN+1);
        historyFile = wxEmptyString;
    }
    //AddFilesToMenu();
}

/** used to save in the contents of the history entries
    into the config subsystem.
    @param config reference to the active config object
*/
void ewDocHistory::Save(wxConfigBase& config)
{
    size_t ii;
    for (ii = 0; ii < m_fileMaxFiles; ii++)
    {
        wxString buf;
        buf.Printf(wxT("%s%d"), m_configString.c_str(), (int)ii+1);

        if (ii < m_fileHistoryN && m_fileHistory[ii] ) 
	  config.Write( buf, wxString(m_fileHistory[ii]));
        else config.Write(buf, wxEmptyString);
    }
}
#endif // wxUSE_CONFIG

/** Appends the files in the history list, to all menus 
    managed by the file history object.
*/
void ewDocHistory::AddFilesToMenu()
{
  if(m_fileHistoryN > 0)
  {
    wxList::compatibility_iterator node = m_fileMenus.GetFirst();
    while(node)
    {
      wxMenu* menu = (wxMenu*) node->GetData();
      if( menu )
      {
        if ( menu->GetMenuItemCount())
        {
          menu->AppendSeparator();
        }
  
        size_t ii =0;
        for(ii = 0; ii < m_fileHistoryN; ii++)
        {
          if(m_fileHistory[ii])
          {
            wxString seed, menustr;
            seed = m_fileHistory[ii];
            // which is obj ( ie look for ':' ) or a pathname
            //if(seed.Find(':') == wxNOT_FOUND ) // assume its a file
			if( seed.Find('/') != wxNOT_FOUND ) // assume its a file
            {
              menustr = MakeMenuName (seed ); // show simple name
            }
            else
            { // assume its an object
              menustr = seed; // show full construct
            }
            menu->Append(m_idBase+ii, menustr, seed );
          }
        }
      }
      node = node->GetNext();
    }
  }
}

/**
   Appends the files in the history list
   @param menu add files to this menu only.
*/
void ewDocHistory::AddFilesToMenu(wxMenu* menu)
{
    if (m_fileHistoryN > 0)
    {
        if (menu->GetMenuItemCount())
        {
            menu->AppendSeparator();
        }

        size_t ii=0;
        for (ii = 0; ii < m_fileHistoryN; ii++)
        {
            if (m_fileHistory[ii])
            {
		  wxString seed, menustr;
		  seed = m_fileHistory[ii];
		  // which is obj ( ie look for ':' ) or a pathname
		  //if (seed.Find(':') == wxNOT_FOUND ) // assume its a file
		  if( seed.Find('/') != wxNOT_FOUND ) // assume its a file
		    {
		      menustr = MakeMenuName (seed ); // show view name
		    }
		  else // assume its an object
		    {
		      menustr = seed; // show full construct
		    }
		  menu->Append(m_idBase+ii, menustr, seed );
            }
        }
    }
}

ewFilenameViewType ewDocHistory::GetViewMode()   // filename view mode
{
  return m_viewmode;
}

void ewDocHistory::SetViewMode( ewFilenameViewType fview ) 
{
  m_viewmode = fview;
}

// give the user options on how the recent files are displayed
wxString ewDocHistory::MakeMenuName ( const wxString &pathname ) 
{
   if (m_viewmode == ewVIEW_FILENAME ) return wxFileNameFromPath(pathname);
  else if (m_viewmode == ewVIEW_SHORTPATH ) // show  /startingdir/.../lastdir/filename
    {
      // how many dir,file tokens do we have? if > 4, then continue, else send pathname
      wxArrayString dirlist;
      wxStringTokenizer tkz( pathname, wxT("/")); 
      while ( tkz.HasMoreTokens() ) 
	{ 
	  dirlist.Add( tkz.GetNextToken());  // capture all dirs, and the filename
	}
      int num = dirlist.GetCount(); // hmm token 0 is always empty - why?
      if (num>4)
	return wxString::Format ( "/%s/.../%s/%s",
				  dirlist[1].c_str(),
				  dirlist[num-2].c_str(),
				  dirlist[num-1].c_str() );
      
      
      
    }

  // for ewVIEW_PATHNAME and bad programming...
  return pathname;
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
