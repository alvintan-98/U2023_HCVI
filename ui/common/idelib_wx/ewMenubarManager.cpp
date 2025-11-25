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
#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef EWDOCVIEWH
#include "EWDocView.h"
#endif
#ifndef _WX_ARTPROV_H_
#include "wx/artprov.h"
#endif

#include "encryption/EncryptionInterface.h"
#include "ShmemMutex.h"

const char * ex_entry_typenames[] =
{
  "SEPARATOR",  ///< [0]separator
  "BUTTON",     ///< [1]pushbutton
  "TOGGLE",     ///< [2]checkbox
  "RADIO",      ///< [3]radio button 
  "CASCADE",    ///< [4]submenu, cascade button
  "CHOICE",     ///< [5]combo, choice               (tb only)
  "LABEL",      ///< [6]static text                 (tb only) 
  "TEXT",       ///< [7]text                        (tb only)
  "CUSTOM"      ///< [8]manually inserted control...(tb only)
};

const char *ex_menu_typenames[] =
{
  "PULLDOWNMENU",   ///< plain pulldown menu
  "TEAROFFMENU",    ///< tear off pulldown menu
  "SUBMENU",        ///< submenu
  "CONTEXTMENU",    ///< context menu
  "TOOLBAR",        ///< toolbar
  // -------------     -------------------------
  "MENU_MGR",       ///< menubar manager
  "TOOLBAR_MGR",    ///< toolbar collective
  "CONTEXTMENU_MGR" ///< context menu collective
};

const ewEntryType eweGetType ( const wxString &str )
{
  if ( str.Cmp (ex_entry_typenames[eweSEPARATOR] ) == 0 ) return eweSEPARATOR;
  else if ( str.Cmp (ex_entry_typenames[eweBUTTON] ) == 0 ) return eweBUTTON;
  else if ( str.Cmp (ex_entry_typenames[eweTOGGLE] ) == 0 ) return eweTOGGLE;
  else if ( str.Cmp (ex_entry_typenames[eweRADIO] ) == 0 ) return eweRADIO;
  else if ( str.Cmp (ex_entry_typenames[eweCASCADE] ) == 0 ) return eweCASCADE;
  else if ( str.Cmp (ex_entry_typenames[eweCHOICE] ) == 0 ) return  eweCHOICE;
  else if ( str.Cmp (ex_entry_typenames[eweLABEL] ) == 0 ) return eweLABEL;
  else if ( str.Cmp (ex_entry_typenames[eweTEXT] ) == 0 ) return eweTEXT;
  else if ( str.Cmp (ex_entry_typenames[ewCUSTOM] ) == 0 ) return ewCUSTOM;
  
  return eweSEPARATOR;
}

#ifdef UNUSED_IDE_LIB_CODE
const ewMenuType ewmGetType ( const wxString &str ) 
{
  if ( str.Cmp ( ex_menu_typenames[ewmPULLMENU] ) == 0 ) return ewmPULLMENU;
  else if ( str.Cmp ( ex_menu_typenames[ewmTEARMENU] ) == 0 ) return ewmTEARMENU;
  else if ( str.Cmp ( ex_menu_typenames[ewmSUBMENU] ) == 0 ) return ewmSUBMENU;
  else if ( str.Cmp ( ex_menu_typenames[ewmCONTEXTMENU] ) == 0 ) return ewmCONTEXTMENU;
  else if ( str.Cmp ( ex_menu_typenames[ewmTOOLBAR] ) == 0 ) return ewmTOOLBAR;
  else if ( str.Cmp ( ex_menu_typenames[ewmMENU_MGR] ) == 0 ) return ewmMENU_MGR;
  else if ( str.Cmp ( ex_menu_typenames[ewmTOOLBAR_MGR] ) == 0 ) return ewmTOOLBAR_MGR;
  else if ( str.Cmp ( ex_menu_typenames[ewCONTEXTMENU_MGR] ) == 0 ) return ewCONTEXTMENU_MGR;
  return ewmPULLMENU;
}
#endif // UNUSED_IDE_LIB_CODE

namespace {

  // This should be used sparingly on menu items as it is very restrictive in checking 
  // shared memory and assuming the worst. So don't add entry ids willy-nilly as things 
  // could get turned on/off when you don't want them to
  bool IsSecureEntry(ex_base_entry * entry)
  {
    if (!entry) return false;

    if (entry->get_id() == DEBUG_START_ID)
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (!tryShmLock)
      {
        return true; // assume the worst if we couldn't lock to check
      }
      bool secure = stgcore::Encryption::IsProtectedProgram() && !stgcore::Encryption::IsRemoteDebug();
      return (secure);
    }
    return false;
  }
}

/***********************************************************************************************
 *
 *
 *                    ex_base_entry  -- an entry in a menu
 *
 *
 ************************************************************************************************/

ex_base_entry::ex_base_entry() 
 : m_parent(NULL),     ///< internal - where it lives
   m_clientdata(NULL), ///< client data
   m_id(wxID_ANY),     ///< internal - ID in wxWidgets
   m_submenuid(wxID_ANY),  ///< ID of the submenu, if used
   m_entrytype(eweSEPARATOR), ///< type of entry
   m_label(),          ///< menu label (not used in toolbar)
   m_accelerator(),    ///< menu accelerator
   m_bitmap(),         ///< name of the bitmap or art provider name
   m_help(),           ///< help string
   m_mnemonic('\0'),  ///< menu mnemonic 
   m_enable(1),        ///< cached enable state 0=disable, 1=enable
   m_checked(0),       ///< cached checked state 0=0ff, 1=set
   m_shown(1),         ///< is entry shown in a menu  0=no, 1=yes
   m_public_attr(0),   ///< user accessable attributes
   m_private_attr(0)   ///< internal attrs
{
}

ex_base_entry::ex_base_entry ( const ex_base_entry &other )
 : m_parent(NULL),                 ///< internal - where it lives
   m_clientdata(NULL),             ///< client data
   m_id(wxID_ANY),                 ///< internal - ID in wxWidgets
   m_submenuid(other.m_submenuid), ///< ID of the submenu, if used
   m_entrytype(other.m_entrytype), ///< name of the type of entry
   m_label(other.m_label),         ///< menu label (not used in toolbar)
   m_accelerator(other.m_accelerator), ///< menu accelerator
   m_bitmap(other.m_bitmap),       ///< name of the bitmap or art provider name
   m_help(other.m_help),           ///< help string
   m_mnemonic(other.m_mnemonic), ///< menu mnemonic
   m_enable(other.m_enable),       ///< cached enable state
   m_checked(other.m_checked),     ///< cached checked state
   m_shown(other.m_shown),         ///< is entry shown in a menu
   m_public_attr(0),               ///< user accessable attributes
   m_private_attr(other.m_private_attr)   ///< internal attrs
{
}


ex_base_entry& ex_base_entry::operator=(const ex_base_entry &other) 
{
  m_parent = NULL;                 ///< internal - where it lives
  m_id = wxID_ANY;                 ///< internal - ID in wxWidgets
  m_public_attr = 0;               ///< external attrs
  m_private_attr = 0;              ///< internal - locked, user, inpool, vague stuff
  m_submenuid = other.m_submenuid; ///< ID of the submenu, if used
  m_shown = other.m_shown;         ///< is entry shown in a menu
  m_entrytype = other.m_entrytype; ///< name of the type of entry
  m_label = other.m_label;         ///< menu label (not used in toolbar)
  m_mnemonic = other.m_mnemonic; ///< menu mnemonic
  m_accelerator = other.m_accelerator; ///< menu accelerator
  m_bitmap = other.m_bitmap;       ///< name of the bitmap or art provider name
  m_enable = other.m_enable;       ///< cached enable state
  m_checked = other.m_checked;     ///< cached checked state
  m_help = other.m_help;           ///< help string
  m_clientdata = NULL;             ///< programmer client data
  return *this;
}

ex_base_entry::~ex_base_entry() 
{
  m_parent = NULL;  
  m_clientdata = NULL;
}

/// create an xml packet of contents
/// @param fp  opened file pointer to save entry contexts into
void ex_base_entry::save_xml ( FILE *fp ) 
{
  if (fp)
    {
      fprintf ( fp, "\t\t\t<%s>\n", ex_entry_typenames[(int)m_entrytype] );
      if (m_id != wxID_ANY) fprintf ( fp, "\t\t\t\t<id>%d</id>\n", m_id );      
      if (m_public_attr != 0) fprintf ( fp, "\t\t\t\t<attributes>%d</attributes>\n", m_public_attr );      
      if (m_private_attr != 0) fprintf ( fp, "\t\t\t\t<reserved>%d</reserved>\n", m_private_attr );      
      if (m_submenuid != wxID_ANY) fprintf ( fp, "\t\t\t\t<submenu>%d</submenu>\n", m_submenuid );      
      fprintf ( fp, "\t\t\t\t<shown>%s</shown>\n", m_shown?"true":"false" );      
      if( !m_label.IsEmpty() )fprintf ( fp, "\t\t\t\t<label>%s</label>\n", m_label.c_str() );      
      if ( m_mnemonic != '\0' ) fprintf ( fp, "\t\t\t\t<mnemonic>%c</mnemonic>\n", m_mnemonic );      
      if( !m_accelerator.IsEmpty() )
	fprintf ( fp, "\t\t\t\t<accelerator>%s</accelerator>\n",  m_accelerator.c_str() );      
      if( !m_bitmap.IsEmpty() )fprintf ( fp, "\t\t\t\t<bitmap>%s</bitmap>\n", m_bitmap.c_str() );      
      fprintf ( fp, "\t\t\t\t<enable>%s</enable>\n", m_enable ==1?"true":"false" );      
      fprintf ( fp, "\t\t\t\t<checked>%s</checked>\n", m_checked==1 ?"true":"false" );      
      if( !m_help.IsEmpty() )fprintf ( fp, "\t\t\t\t<help>%s</help>\n", m_help.c_str() );      
      fprintf ( fp, "\t\t\t</%s>\n", ex_entry_typenames[(int)m_entrytype] );
      // end the packet
    }
}


/***********************************************************************************************
 *
 *
 *                    ex_base_menu - a menu or toolbar           
 *
 *
 ************************************************************************************************/

#ifdef UNUSED_IDE_LIB_CODE
ex_base_menu::ex_base_menu()
  : m_parent (NULL),
    m_id (wxID_ANY), ///< ID in wxWidgets
    m_entrytype(ewmPULLMENU), ///< type of entry (menu,toolbar)
    m_label(),       ///< menubar label 
    m_mnemonic ('\0'), ///< menubar mnemonic
    m_enable(true),  ///< cached enable state
    m_public_attr(0), ///< locked, user, other vague stuff
    m_private_attr(0), ///< locked, user, other vague stuff
    m_entries ()     ///< array of entries
{
}
#endif // UNUSED_IDE_LIB_CODE

ex_base_menu::ex_base_menu( const wxString &menulabel,
		int id,
		char mnemonic,
		ewMenuType menutype,
		ex_base_menu_manager *parent,
		int flags ) 
  : m_parent (parent),      ///< parent object
    m_id (id),              ///< ID in wxWidgets
    m_entrytype(menutype),  ///< name of the type of entry (menu,toolbar)
    m_label(menulabel),     ///< menubar label 
    m_mnemonic (mnemonic),  ///< menubar mnemonic
    m_enable(true),         ///< cached enable state
    m_shown (true),         ///< is toolbar shown
    m_public_attr(flags),   ///< locked, user, other vague stuff
    m_private_attr(flags),  ///< locked, user, other vague stuff
    m_wwid(NULL),           ///< wxWidgets inplementation
    m_entries()             ///< array of entries
{
}

ex_base_menu::~ex_base_menu()
{
  m_parent = NULL;
  m_wwid = NULL;
  m_entries.remove_all_pointers();
}

/// returns the number of elements in the menu
/// @return number of elements
int ex_base_menu::num() const
{
  return( m_entries.total_pointer_address());
}

/// returns menu database entry of menus
/// @param nn  is the index of the requested menu entry 
/// @return  returns a entry pointer if it exists, otherwise NULL.
ex_base_entry *ex_base_menu::get_entry( int nn ) 
{					       
  int children = num();
  if( nn  < 0 || children == 0 ) return NULL;
  if( nn >= children ) return NULL;
  return( m_entries.get_pointer_address(nn));
}

wxString ex_base_menu::get_entry_label( int nn )
{
  int children = num();
  if( nn  < 0 || children == 0 ) return wxEmptyString;
  if( nn >= children ) return wxEmptyString;
  if( m_entries.get_pointer_address(nn)) 
    return  m_entries.get_pointer_address(nn)->get_label();
  return wxEmptyString;
}

wxString ex_base_menu::get_entry_accelerator( int nn)
{
  int children = num();
  if( nn  < 0 || children == 0 ) return wxEmptyString;
  if( nn >= children ) return wxEmptyString;
  if ( m_entries.get_pointer_address(nn))
    return  m_entries.get_pointer_address(nn)->get_accelerator();
  return wxEmptyString;
}

char ex_base_menu::get_entry_mnemonic ( int nn )
{
  int children = num();
  if( nn  < 0 || children == 0 ) return '\0';
  if( nn >= children ) return '\0';
  if ( m_entries.get_pointer_address(nn))
    return m_entries.get_pointer_address(nn)->get_mnemonic();
  return '\0';
}

wxString ex_base_menu::get_entry_help( int nn ) 
{
  int children = num();
  if( nn  < 0 || children == 0 ) return wxEmptyString;
  if( nn >= children ) return wxEmptyString;
  if ( m_entries.get_pointer_address(nn))
    return m_entries.get_pointer_address(nn)->get_help();
  return wxEmptyString;
}

wxString ex_base_menu::get_entry_bitmap( int nn ) 
{
  int children = num();
  if( nn  < 0 || children == 0 ) return wxEmptyString;
  if( nn >= children ) return wxEmptyString;
  if ( m_entries.get_pointer_address(nn))
    return m_entries.get_pointer_address(nn)->get_bitmap();
  return wxEmptyString;
}

int ex_base_menu::get_entry_shown( int nn )
{
  int children = num();
  if( nn  < 0 || children == 0 ) return false;
  if( nn >= children ) return false;
  if ( m_entries.get_pointer_address(nn))
    return  m_entries.get_pointer_address(nn)->get_shown();
  return false;
}

char ex_base_menu::get_entry_pubattr( int nn ) 
{
  int children = num();
  if( nn  < 0 || children == 0 ) return false;
  if( nn >= children ) return false;
  if ( m_entries.get_pointer_address(nn))
    return  m_entries.get_pointer_address(nn)->get_attributes();
  return 0;
}

char ex_base_menu::get_entry_privattr( int nn ) 
{
  int children = num();
  if( nn  < 0 || children == 0 ) return false;
  if( nn >= children ) return false;
  if ( m_entries.get_pointer_address(nn))
    return  m_entries.get_pointer_address(nn)->get_private_attr();
  return 0;
}

/// returns menu database entry of menus
/// @param nn  is the index of the requested menu entry 
/// @return  returns a entry pointer if it exists, otherwise NULL.
ex_base_entry *ex_base_menu::clone_entry( int nn ) 
{					       
  int children = num();
  if( nn  < 0 || children == 0 ) return NULL;
  if( nn >= children ) return NULL;
  ex_base_entry *got = m_entries.get_pointer_address(nn);
  ex_base_entry *cloneme = new ex_base_entry( *got );
  //cloneme = got;
  return( cloneme );
}

/// removes a menu database entry
/// @param nn  is the index of the menu entry to delete
void ex_base_menu::delete_entry( int nn ) 
{
  int nm = num();
  if(nn < 0 || nm == 0 ) return;
  if( nn >= nm) return;
  m_entries.remove_pointer_address(nn);
}

/// inserts a menu database entry
/// @param nn  is the index of the position to insert
/// @param entry is the pointer to an ex_base_entry
void ex_base_menu::insert_entry ( int nn, ex_base_entry *entry ) 
{
  if(entry == NULL) return;
  if(nn-1 < 0 ) return;
  m_entries.insert_pointer_address( nn-1, entry );
}

/// adds a menu database entry
/// @param nn  is the index of the position to add
/// @param entry is the pointer to an ex_base_entry
void ex_base_menu::add_entry ( int nn, ex_base_entry *entry ) 
{
  if(entry == NULL)return;
  if( nn < 0 ) return;
  m_entries.insert_pointer_address( nn, entry ); 
}

/// append a menu database entry
/// @param entry is the pointer to an ex_base_entry
void ex_base_menu::append_entry ( ex_base_entry *entry ) 
{   
  if(entry == NULL) return;
  m_entries.add_pointer_address(entry);
}


/// move a menu database entry
/// @param from  position of the entry to move
/// @param to  position to move the entry to
/// @return  returns 0 if successful, 1 if there was an error
int ex_base_menu::move_entry ( int from, int to ) 
{
  if (from < 0 || to < 0 ) return 1;
  ex_base_entry *entry = m_entries.get_pointer_address(from);// save from ptr
  m_entries.remove_pointer_address (from); // clear from position
  m_entries.insert_pointer_address( to, entry ); // insert ptr at to position
  return 0;
}


/// find an entry in the menu database
/// @param label  is the label string of the wanted item
/// @return  returns a pointer to the ex_base_entry if found, otherwise NULL.
ex_base_entry *ex_base_menu::find_entry( const wxString &label ) 
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if ( label.Cmp(entry->get_label()) == 0 ) 
	    return entry;
	}
    }
  return NULL;
}


/// returns the wxWindow pointer for the acknowledged 
/// manager for the collection of ex_base_menus.
/// @return  the wxWindow pointer to the manager.
wxWindow *ex_base_menu::get_manager() 
{
  if (get_parent()) 
    return get_parent()->get_manager();
  return NULL;
}

/// return the wxWindow pointer for the menu/toolbar
/// @return wxWindow pointer for the menu/toolbar
wxWindow *ex_base_menu::get_self() 
{
  return m_wwid; // wxWindow::FindWindowById( get_id() );
}

/// returns something that lives ina menu/toolbar
/// @param nn  is the index in  the menu database of the wanted control
/// @return  returns the wxWindow pointer to the control, otherwise NULL
wxWindow *ex_base_menu::get_control( int nn ) 
{
  int id = wxID_ANY;
  if (get_entry(nn))
    id = get_entry(nn)->get_id();
  if ( id != wxID_ANY) // separators have funny ids too.
    return ( wxWindow::FindWindowById(id) );
  return NULL;
}


/// get array of handles in this menu.
/// @param  handles is a wxArray based array to store collected handles (ids)
/// @param  wanted is a string which selects what type of entry to collect
///          the options are wxEmptyString - which will collect all control
///          ids which are not wxID_ANY, "BUTTON","TOGGLE","RADIO",
///          "CHOICE","TEXT" and "CUSTOM"
void ex_base_menu::get_handles( exIdHandles &handles, const wxString &wanted )  
{
  int nn = 0, nm = num();
  ex_base_entry *entry = NULL;
  ewEntryType et = eweGetType(wanted);
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if ( entry->get_id() != wxID_ANY ) 
	    {
	      if ( wanted.IsEmpty() ) // take all types
		handles.Add ( entry->get_id() );
	      else if ( entry->get_entrytype() == et )
		handles.Add ( entry->get_id() );
	    }
	}
    }
}

/// enable only these handles, disable otherwise
/// @param ids  a wxArray of ids to process
void ex_base_menu::enable_only ( exIdHandles ids ) 
{
  fprintf ( stderr, "ex_base_menu::enable_only() base class called\n" );
}  

/// enable these handles present  
/// @param ids  a wxArray of ids to process
void ex_base_menu::enable_on ( exIdHandles ids )
{
  fprintf ( stderr, "ex_base_menu::enable_on() base class called\n" );
}  

/// disable these handles if present
/// @param ids  a wxArray of ids to process
void ex_base_menu::enable_off ( exIdHandles ids )
{
  fprintf ( stderr, "ex_base_menu::enable_off () base class called\n" );
}  

/// set whole menu to a state
/// @param state enable or disable all menu controls 
void ex_base_menu::enable_all ( int state )
{
  fprintf ( stderr, "ex_base_menu::enable_all (%d) base class called \n", state );
}  


/// update menu/toolbar after edits
/// @param forceall  if true, try to rebuild the whole menu/toolbar,
///    if false, then just try to spackle it up the dirty entries
///    a little. 
void ex_base_menu::update_wx ( int forceall ) 
{
  fprintf ( stderr, "ex_base_menu::update_wx (%d) base class called \n", forceall );
}  

//serialize the menu database entries
// @param fp  is an open file pointer to dump the information to.
void ex_base_menu::save_xml ( FILE *fp ) 
{
  if ( fp )
    {
      // insert menu preamble
      fprintf ( fp, "\t<%s>\n", ex_menu_typenames[(int)m_entrytype] );
     
      // insert menu description
      if (m_id != wxID_ANY) fprintf ( fp, "\t\t<id>%d</id>\n", m_id );      
      if( !m_label.IsEmpty() )fprintf ( fp, "\t\t<label>%s</label>\n", m_label.c_str() );      
      if ( m_mnemonic != '\0' ) fprintf ( fp, "\t\t<mnemonic>%c</mnemonic>\n", m_mnemonic );      
      fprintf ( fp, "\t\t<enable>%s</enable>\n", m_enable?"true":"false" );      
      fprintf ( fp, "\t\t<shown>%s</shown>\n", m_shown?"true":"false" );      

      // insert entry array
      fprintf ( fp, "\t\t<elements>\n"  );
      int nn = 0, nm = num();
      ex_base_entry *entry = NULL;
      for( nn = 0; nn < nm; nn++)
	{
	  entry = get_entry( nn );
	  if (entry)
	    {
	      entry->save_xml ( fp );
	    }
	}
      fprintf ( fp, "\t\t</elements>\n"  );
 
      // insert postamble
      fprintf ( fp, "\t</%s>\n\n",  ex_menu_typenames[(int)m_entrytype] );
    }
}


/***********************************************************************************************
 *
 *
 *                               ex_menu
 *
 *
 ************************************************************************************************/
#ifdef UNUSED_IDE_LIB_CODE
ex_menu::ex_menu()
  : ex_base_menu()
{
}
#endif // UNUSED_IDE_LIB_CODE

ex_menu::ex_menu( const wxString &menulabel,   ///< label for menubar
		  int id,                      ///< id
		  char mnemonic,              ///< mnemonic for menubar
		  ex_base_menu_manager *parent,  ///< parent object
		  int flags )                  ///< creation flags 
  : ex_base_menu ( menulabel, id, mnemonic, ewmPULLMENU, parent, flags )
{
  set_private_attr ( flags );
}

ex_menu::~ex_menu()
{
}

// update after edits, hookup submenus 
/// @param forceall  if true, try to rebuild the whole men,
///    if false, then just try to spackle it up the dirty entries
///    a little. 
void ex_menu::update_wx ( int forceall )  
{
  if (forceall == false)
    {
    }
  else // resync menu entries from recipe
    {
      wxMenu *menu = (wxMenu *)get_wwid();
      if (menu)
	{
	  wxString label;
	  int mwhere=-1;
	  // walk thru the entries and reinsert label/mn/acc/help
	  wxMenuItemList &entries = menu->GetMenuItems();
	  int nn = 0; 
	  ex_base_entry *entry = NULL;
	  wxItemKind kind = wxITEM_SEPARATOR; 
	  wxMenuItemList::compatibility_iterator node = entries.GetFirst();
	  while (node)
	    {
	      label.Empty();
	      mwhere=-1;
	      kind = wxITEM_SEPARATOR;
	      entry = get_entry( nn );
	      wxMenuItem *current = node->GetData();
	      if (current && entry && entry->get_dirty() )
		{
		  label = entry->get_label(); // string seed
		  kind = current->GetKind();  // what the wxMenu thinks it is...
		  if ( entry->get_mnemonic() != '\0')  
		    { // in wxland, put an '&' in front of the 1st character
		      mwhere = label.Find ( entry->get_mnemonic() );
		      if (mwhere != wxNOT_FOUND) // found one
			{
			  wxString b1 = label.BeforeFirst (entry->get_mnemonic());
			  b1.Append ( "&" );
			  b1.Append ( entry->get_mnemonic() );
			  b1.Append ( label.AfterFirst (entry->get_mnemonic()));
			  label = b1; // grrr no insert char.
			} 
		    }
		  if ( !entry->get_accelerator().IsEmpty() ) 
		    { // append a '\t' plus the accelerator text
		      label = label.Append ("\t");
		      label = label.Append ( entry->get_accelerator() );
		    }
		  
		  // if not on a separator -- causes GTK errors!!!
		  if ( kind != wxITEM_SEPARATOR && (entry->get_entrytype() != eweSEPARATOR ) ) 
		    {
		      current->SetItemLabel ( "hack" ); // need to change string in order for
		      current->SetItemLabel ( label );  // mnemonics to be changed, grrrr 
		      current->SetHelp( entry->get_help() ); 
		      entry->reset_dirty();
		    }		  
		}
	      node = node->GetNext();
	      nn++;
	    }
	}
      else
	build_wx();
    }
}


/// take the entry data and render it in wxWidgets
void ex_menu::build_wx() 
{  
  int menupos = wxNOT_FOUND;
  wxMenu *menu = NULL;
  wxMenuBar *mbar = (wxMenuBar *)get_manager(); 
  
  if (mbar == NULL)
    return; // something is very wrong.
  
  if ( get_self() != NULL ) // already created
    {
      update_wx(false); // call update instead
      return;
    }
  
  // check menubar to see if a menu of that name already exists.
  menupos = mbar->FindMenu ( get_label() );
  if ( menupos == wxNOT_FOUND ) // create, populate menu
    {
      menu = new wxMenu;
      set_wwid ( (wxWindow*)menu );
    }
  else // get and clean up menu
    {
      menu = mbar->GetMenu ( menupos );		
      // depopulate ?
    }

  // create entries
  int nn = 0, nm = num();
  wxString label;
  int mwhere=-1;
  wxBitmap bitmap = wxNullBitmap;
  ex_base_entry * entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      label.Empty();
      mwhere=-1;
      bitmap = wxNullBitmap;
      
      entry = get_entry( nn );
      if (entry)
	{
	  if ( !entry->get_bitmap().IsEmpty() )
	    {
	      bitmap = wxArtProvider::GetBitmap( entry->get_bitmap() );
	      if ( !bitmap.IsOk() ) // it didnt load :(  See if it is an XPM,PNG file...
		{
		  if ( ::wxFileExists ( entry->get_bitmap() ) )
		    bitmap.LoadFile ( entry->get_bitmap(), wxBITMAP_TYPE_ANY );
		  // else no bitmap
		}
	    }
 
 	  if ( entry->get_entrytype() == eweSEPARATOR ) //EX_SEPARATOR
	    {
	      menu->AppendSeparator();
	    }
	  else if ( entry->get_entrytype() == eweBUTTON ) //EX_BUTTON
	    {
	      label = entry->get_label(); // string seed
	      if ( entry->get_mnemonic() != '\0')  
		{ // in wxland, put an '&' in front of the 1st character
		  mwhere = label.Find ( entry->get_mnemonic() ); // does the string have the mn char?
		  if (mwhere != wxNOT_FOUND) // found one
		    {
		      wxString b1 = label.BeforeFirst (entry->get_mnemonic());
		      b1.Append ( "&" );
		      b1.Append ( entry->get_mnemonic() );
		      b1.Append ( label.AfterFirst (entry->get_mnemonic()));
		      label = b1; // grrr no insert char.
		    }
		}
	      if ( !entry->get_accelerator().IsEmpty() ) 
		{ // append a '\t' plus the accelerator text
		  label = label.Append ("\t");
		  label = label.Append ( entry->get_accelerator() );
		}
	      wxMenuItem *button = new wxMenuItem( menu,            // parent
						   entry->get_id(), // id
						   label.c_str(),   // composite label
						   entry->get_help(), //  helpString 
						   wxITEM_NORMAL,   // type
						   NULL );          // submenu
	      if (bitmap.IsOk())
			button->SetBitmap(bitmap);
	      wxMenuItem* menuItem = menu->Append(button);
		  menuItem->Enable(entry->get_enable());
	    }
	  else if ( entry->get_entrytype() == eweTOGGLE ) //EX_TOGGLE
	    {
	      label = entry->get_label(); // string seed
	      if ( entry->get_mnemonic() != '\0')  
		{ // in wxland, put an '&' in front of the 1st character
		  mwhere = label.Find ( entry->get_mnemonic() );
		  if (mwhere != wxNOT_FOUND) // found one
		    {
		      wxString b2 = label.BeforeFirst (entry->get_mnemonic());
		      b2.Append ( "&" );
		      b2.Append ( entry->get_mnemonic() );
		      b2.Append ( label.AfterFirst (entry->get_mnemonic()));
		      label = b2; // grrr no insert char.
		    }
		}
	      if ( !entry->get_accelerator().IsEmpty() ) 
		{ // append a '\t' plus the accelerator text
		  label = label.Append ("\t");
		  label = label.Append ( entry->get_accelerator() );
		}
	      wxMenuItem *toggle = new wxMenuItem( menu,            // parent
						   entry->get_id(), // id
						   label.c_str(),   // composite label
						   entry->get_help(), //  helpString 
						   wxITEM_CHECK,    // type
						   NULL );          // submenu
	      wxMenuItem* menuItem = menu->Append(toggle);
		  menuItem->Enable(entry->get_enable());
      menuItem->Check(entry->get_checked()); // 127976

	    }
	  else if ( entry->get_entrytype() == eweRADIO ) //EX_RADIO
	    {
	      label = entry->get_label(); // string seed
	      if ( entry->get_mnemonic() != '\0')  
		{ // in wxland, put an '&' in front of the 1st character
		  mwhere = label.Find ( entry->get_mnemonic() );
		  if (mwhere != wxNOT_FOUND) // found one
		    {
		      wxString b3 = label.BeforeFirst (entry->get_mnemonic());
		      b3.Append ( "&" );
		      b3.Append ( entry->get_mnemonic() );
		      b3.Append ( label.AfterFirst (entry->get_mnemonic()));
		      label = b3; // grrr no insert char.
		    }
		}
	      if ( !entry->get_accelerator().IsEmpty() ) 
		{ // append a '\t' plus the accelerator text
		  label = label.Append ("\t");
		  label = label.Append ( entry->get_accelerator() );
		}
	      wxMenuItem *radio = new wxMenuItem( menu,            // parent
						  entry->get_id(), // id
						  label.c_str(),   // composite label
						  entry->get_help(), //  helpString 
						  wxITEM_RADIO,    // type
						  NULL );          // submenu
	      wxMenuItem* menuItem = menu->Append(radio);
		  menuItem->Enable(entry->get_enable());
	    }
	  else if ( entry->get_entrytype() == eweCASCADE ) //EX_CASCADE
	    {
	      // if the submenu recipe doesnt exist, there will be no action.
  	      ex_base_menu *smenu = m_parent->find_base_menu_id( entry->get_submenuid() );
	      if (smenu) 
		{
		  wxMenu *submenu = (wxMenu *)smenu->get_wwid(); // is it created yet?
		  if (submenu == NULL ) // no, its not, create it
		    { 
		      smenu->build_wx(); // build the submenu
		      submenu = (wxMenu *)smenu->get_wwid(); // re-get the wxmenu pointer
		    }
			wxMenuItem* menuItem = menu->Append( entry->get_id(),
						  entry->get_label(), 
						  submenu, 
						  entry->get_help() );
			menuItem->Enable(entry->get_enable());
		}
	    }
	  else if ( entry->get_entrytype() == eweCHOICE ) //EX_CHOICE
	    {
	      menu->AppendSeparator(); // not supported in a menu
	    }
	  else if ( entry->get_entrytype() == eweLABEL ) //EX_LABEL 
	    {
	      menu->AppendSeparator(); // not supported in a menu, but do something
	    }
	  else if ( entry->get_entrytype() == eweTEXT ) //EX_TEXT
	    {
	      menu->AppendSeparator(); // not supported in a menu
	    }
	  else //EX_CUSTOM
	    {
	      menu->AppendSeparator(); // not supported in a menu
	    }
	}
    } 

  if ( menupos == wxNOT_FOUND ) // we created the menu, now stuff it in the menubar
    {
      if ( get_entrytype() == ewmSUBMENU ) return; // unless its a submenu
      label = get_label(); // string seed
      if ( get_mnemonic() != '\0')  
	{ // in wxland, put an '&' in front of the 1st character
	  mwhere = label.Find ( get_mnemonic() );
	  if (mwhere != wxNOT_FOUND) // found one
	    {
	      wxString b4 = label.BeforeFirst ( get_mnemonic() );
	      b4.Append ( "&" );
	      b4.Append ( get_mnemonic() );
	      b4.Append ( label.AfterFirst ( get_mnemonic() ));
	      label = b4; // grrr no insert char.
	    }
	}
      mbar->Append ( menu, label );
    }
}


/// create a button (typical entry) in a menu
/// @param label  the label of the button
/// @param id  the id 
/// @param mneu  the mnemonic in the label
/// @param acc  the accelerator text for the entry
/// @param bitmap the bitmap to display next to the entry
/// @param help  the string that is displayed in the statusbar on hover
/// @param flags  creation flags
/// @return  returns the pointer to the ex_base_entry it created
///       after appending it to the menu list.
ex_base_entry *ex_menu::create_button ( const wxString &label, 
					int id, 
					char mneu, 
					const wxString &acc, 
					const wxString &bitmap,
					const wxString &help,
					int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweBUTTON );
      entry->set_label (label);
      entry->set_mnemonic (mneu);
      entry->set_accelerator ( acc );
      entry->set_bitmap ( bitmap );
      entry->set_help (help);
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

/// create a check button in a menu
/// @param label  the label of the button
/// @param id  the id 
/// @param mneu  the mnemonic in the label
/// @param help  the string that is displayed in the statusbar on hover
/// @param set  state to initialize to 
/// @param flags  creation flags
/// @return  returns the pointer to the ex_base_entry it created
///       after appending it to the menu list.
ex_base_entry *ex_menu::create_check ( const wxString &label, 
				       int id, 
				       char mneu, 
				       const wxString &help,
				       int set,
				       int flags )
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweTOGGLE );
      entry->set_label (label);
      entry->set_mnemonic (mneu);
      entry->set_help (help);
      entry->set_checked ( set );
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

/// create a radio button in a menu
/// @param label  the label of the button
/// @param id  the id 
/// @param mneu  the mnemonic in the label
/// @param help  the string that is displayed in the statusbar on hover
/// @param set  state to initialize to 
/// @param flags  creation flags
/// @return  returns the pointer to the ex_base_entry it created
///       after appending it to the menu list.
ex_base_entry *ex_menu::create_radio ( const wxString &label, 
				       int id, 
				       char mneu, 
				       const wxString &help,
				       int set,
				       int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweRADIO );
      entry->set_label (label);
      entry->set_mnemonic (mneu);
      entry->set_help (help);
      entry->set_checked ( set );
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

/// create a cascade button in a menu
/// @param label  the label of the button
/// @param id  the id 
/// @param mneu  the mnemonic in the label
/// @param help  the string that is displayed in the statusbar on hover
/// @param subid submenu ID to create the cascade to 
/// @param flags  creation flags
/// @return  returns the pointer to the ex_base_entry it created
///       after appending it to the menu list.
ex_base_entry *ex_menu::create_cascade ( const wxString &label, 
					 int id, 
					 char mneu, 
					 const wxString &help,
					 int subid,
					 int flags ) 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      entry->set_parent ( this );
      entry->set_id ( id );
      entry->set_attributes (flags );
      entry->set_shown (true);
      entry->set_entrytype ( eweCASCADE );
      entry->set_label (label);
      entry->set_mnemonic (mneu);
      entry->set_help (help);
      entry->set_submenuid ( subid );
      entry->set_private_attr ( flags );
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

/// create a separator in a menu
ex_base_entry *ex_menu::create_separator () 
{
  ex_base_entry *entry = new ex_base_entry();
  if (entry)
    {
      entry->set_parent ( this );
      entry->set_id (wxID_ANY);
      entry->set_shown (true);
      entry->set_entrytype ( eweSEPARATOR );
      entry->set_label ( "(Separator)" );
      entry->set_private_attr ( EX_PATTR_LOCK ); // not editable in editor
    }
  append_entry ( entry ); // assuming incremental composition, are we? 
  return entry;
}

/// enable only these handles, disable otherwise
/// @param handles a wxArray of ids to process
void ex_menu::enable_only ( exIdHandles handles )  
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;

  wxMenuBar *mbar = (wxMenuBar *) get_manager();  // tuned for menubar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
        wxString label = entry->get_label();

        if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
	      if ( handles.Index( entry->get_id() ) == wxNOT_FOUND // no find, disable it
           || IsSecureEntry(entry)) // or it's dangerous to enable
          {
//            fprintf(stderr, "\tDisable[%d] %s\n", entry->get_id(), label.IsEmpty()? "blank": label.c_str());

            if (mbar)mbar->Enable( entry->get_id(), false);
            entry->set_enable(false);
          }
	      else // enable it
		  {
//            fprintf(stderr, "\tEnable[%d] %s\n", entry->get_id(), label.IsEmpty()? "blank": label.c_str());
            if (mbar)mbar->Enable( entry->get_id(), true);
    		  entry->set_enable(true);
          }
	    }
	}
    }
}

// enable these handles present  
/// @param handles a wxArray of ids to process
void ex_menu::enable_on ( exIdHandles handles ) 
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxMenuBar *mbar = (wxMenuBar *) get_manager();  // tuned for menubar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
        if (IsSecureEntry(entry))
          continue; // do not enable
	      if ( handles.Index( entry->get_id() ) != wxNOT_FOUND ) // enable it
		{
		  if (mbar)mbar->Enable( entry->get_id(), true);
		  entry->set_enable(true);
		}
	    }
	}
    }
}

/// disable these handles if present
/// @param handles a wxArray of ids to process
void ex_menu::enable_off ( exIdHandles handles )  
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxMenuBar *mbar = (wxMenuBar *) get_manager();  // tuned for menubar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    {   // note the Index() method uses a linear search.
	      if ( handles.Index( entry->get_id() ) != wxNOT_FOUND ) // found, disable it
		{
		  if (mbar)mbar->Enable( entry->get_id(), false);
		  entry->set_enable(false);
		}
	    }
	}
    }
}  

/// set whole menu to a state
/// @param state true = enable all menu controls, false = disable all 
void ex_menu::enable_all ( int state )  
{
  int nn = 0, nm = num();
  ex_base_entry * entry = NULL;
  wxMenuBar *mbar = (wxMenuBar *) get_manager();  // tuned for menubar ...
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_entry( nn );
      if (entry)
	{
	  if (entry->get_id() != wxID_ANY )  // dont look at non id'd entries
	    
	    if (mbar) mbar->Enable( entry->get_id(), state); // do wx control if alive
	  entry->set_enable(state); // and update the database
	}
    }
}

/***********************************************************************************************
 *
 *
 *                                 ex_base_menu_manager
 *
 *
 ************************************************************************************************/

ex_base_menu_manager::ex_base_menu_manager ( int id, ewMenuType entrytype ) 
  : m_id(id), // ID in wxWidgets  
    m_entrytype(entrytype),  // name of the type of entry (menubar,toolbar,popup)
    m_manager(NULL),
    m_menus()       // collection of things
{
}

ex_base_menu_manager::~ex_base_menu_manager()
{
  m_menus.remove_all_pointers();
}

void ex_base_menu_manager::delete_base_menu(int nn)
{
  int nm = num();
  if(nn < 0 || nm == 0 ) return;
  if( nn >= nm) return;
  m_menus.remove_pointer_address(nn);
}

void ex_base_menu_manager::insert_base_menu (int nn, ex_base_menu *entry )
{
  if(entry == NULL) return;
  if(nn-1 < 0 ) return;
  m_menus.insert_pointer_address( nn-1, entry );
}

void ex_base_menu_manager::add_base_menu (int nn, ex_base_menu *entry )
{
  if(entry == NULL) return;
  if(nn < 0 ) return;
  m_menus.insert_pointer_address( nn-1, entry );
}

void ex_base_menu_manager::append_base_menu ( ex_base_menu *entry )
{
  if(entry == NULL) return;
  m_menus.add_pointer_address(entry);
}

int ex_base_menu_manager::move_base_menu (int from, int to )
{
  if (from < 0 || to < 0 ) return 1;
  ex_base_menu *entry = m_menus.get_pointer_address(from);// save from ptr
  m_menus.remove_pointer_address (from);       // clear from position
  m_menus.insert_pointer_address( to, entry ); // insert ptr at to position
  return 0;
}

int ex_base_menu_manager::num() const
{
  return( m_menus.total_pointer_address());
}

ex_base_menu *ex_base_menu_manager::get_base_menu(int nn)
{
  int children = num();
  if( nn  < 0 || children == 0 ) return NULL;
  if( nn >= children ) return NULL;
  return( m_menus.get_pointer_address(nn));  
}

wxString ex_base_menu_manager ::get_menu_label(int nn)
{
  int children = num();
  if( nn  < 0 || children == 0 ) return wxEmptyString;
  if( nn >= children ) return wxEmptyString;
  if ( m_menus.get_pointer_address(nn)) 
    return m_menus.get_pointer_address(nn)->get_label(); 
  return wxEmptyString;
}

ex_base_menu *ex_base_menu_manager::find_base_menu( const wxString &label )
{
  if (label.IsEmpty()) return NULL; 

  int nn = 0, nm = num();
  ex_base_menu* entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_base_menu( nn );
      if (entry)
	{
	  if ( label.Cmp(entry->get_label()) == 0 ) 
	    return entry;
	}
    }
  return NULL;
}

ex_base_menu *ex_base_menu_manager::find_base_menu_id( int id ) 
{
  int nn = 0, nm = num();
  ex_base_menu* entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      entry = get_base_menu( nn );
      if (entry)
	{
	  if ( entry->get_id() == id ) 
	    return entry;
	}
    }
  return NULL;
  
}

ex_base_entry *ex_base_menu_manager::find_base_entry( const wxString &label )
{
  int nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  entry = menu->find_entry(label);
	  if ( entry ) 
	    return entry;
	}
    }   
  return NULL;
}

wxWindow *ex_base_menu_manager::get_manager()
{
//   if (m_manager == NULL)
//     return wxWindow::FindWindowById( get_id() ); 
  return m_manager;
}

void ex_base_menu_manager::set_manager(wxWindow *mana)
{
  m_manager = mana; 
}
 
void ex_base_menu_manager::build_manager()
{
  // base class does nothing...
}

void ex_base_menu_manager::update_manager( int forceall )
{
  // base class does nothing...
}

void ex_base_menu_manager::save_xml ( FILE *fp )
{
  if ( fp )
    {
      // insert menu preamble
      fprintf ( fp, "<%s>\n", ex_menu_typenames[(int)m_entrytype] );
     
      // insert menu description
      if (m_id != wxID_ANY) fprintf ( fp, "\t<id>%d</id>\n", m_id );      

      // insert entry array
      fprintf ( fp, "\t<menus>\n" );
      int nn = 0, nm = num();
      ex_base_menu *menu = NULL;
      for( nn = 0; nn < nm; nn++)
	{
	  menu = get_base_menu ( nn );
	  if (menu )
	    {
	      menu->save_xml ( fp );
	    }
	}
      fprintf ( fp, "\t</menus>\n"  );
 
      // insert postamble
      fprintf ( fp, "</%s>\n\n",  ex_menu_typenames[(int)m_entrytype] );
    }
}

int ex_base_menu_manager::change_id_label ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) && !(gpa & EX_PATTR_ROLBL ) ) 
			{
			  entry->set_label (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
 
  // then update the config structure
  
  update_manager(true); // and push out the change 
  
  return 0;
}

int ex_base_menu_manager::change_id_mnemonic ( int id, const char newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) && !(gpa & EX_PATTR_ROLBL ) ) 
			{
			  // is it allowed ? typically (and here) yes.
			  entry->set_mnemonic (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
 
  // then update the config structure
  
  update_manager(true); // and push out the change 
 
  return 0;
}

int ex_base_menu_manager::change_id_accelerator ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      // is it allowed ? typically (and here) yes.
		      entry->set_accelerator (newvalue);
		      entry->set_dirty(); // tag it dirty
		    }
		}
	    }
	}
    }
 
  // then update the config structure
  
  update_manager(true); // and push out the change 

  //save_xml ( stderr );

  return 0;
}

int ex_base_menu_manager::change_id_help ( int id, const wxString &newvalue ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)  // update the shadow system
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( entry->get_id() == id ) 
		    {
		      char gpa = entry->get_private_attr();   
		      // is it allowed ? typically (and here) yes.
		      if (!(gpa & EX_PATTR_LOCK) ) 
			{
			  entry->set_help (newvalue);
			  // should really check to see if the old and new values are the same
			  entry->set_dirty(); // tag it dirty
			}
		    }
		}
	    }
	}
    }
 
  // then update the config structure
  
  update_manager(true); // and push out the change 

  return 0;
}

int ex_base_menu_manager::find_id ( int menu_id, const wxString &entryname ) 
{
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  if (menu->get_id() == menu_id || menu_id < 0 )
	    {
	      im = menu->num();
	      for ( ii=0; ii<im; ii++)
		{
		  entry = menu->get_entry (ii);
		  if ( entry ) 
		    {
		      if ( entryname.Cmp(entry->get_label()) == 0 ) 
			{
			  return entry->get_id();
			}
		    }
		}
	    }
	}
    }   
  return -1; // not found
}
  
int ex_base_menu_manager::find_accelerator ( const wxString &currentvalue )
{
  // there had better be only 1, but check anyway...  
  int acc_count = 0; // how many accels were found
  int /*ymenu = -1, yentry = -1,*/ yid = -1; // if one match, this will be it
  int ii = 0, im = 0, nn = 0, nm = num();
  ex_base_menu *menu= NULL;
  ex_base_entry *entry = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      menu = get_base_menu( nn );
      if (menu)
	{
	  im = menu->num();
	  for ( ii=0; ii<im; ii++)
	    {
	      entry = menu->get_entry (ii);
	      if ( entry ) 
		{
		  if ( currentvalue.Cmp(entry->get_accelerator()) == 0 ) 
		    {
		      acc_count++; // how many accels were found
		      //ymenu = nn;
		      //yentry = ii; // if one match, this will be it
		      yid = entry->get_id();
		    }
		}
	    }
	}
    }   

  return yid;
}


/***********************************************************************************************
 *
 *
 *                                  ex_menubar_manager
 *
 *
 ************************************************************************************************/
ex_menubar_manager::ex_menubar_manager( int id )
  :
  ex_base_menu_manager(id, ewmMENU_MGR)
{  
}

ex_menubar_manager::~ex_menubar_manager()
{
}

void ex_menubar_manager::build_manager()
{
  // "build" may be overstating it...
  // should check to see if the menubar is created in the frame
  int nn = 0, nm = num();
  ex_menu *nmenu = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      nmenu = (ex_menu *) get_base_menu( nn );
      if (nmenu )
	{
	  nmenu->build_wx();
	}
    }
}
 
void ex_menubar_manager::update_manager( int forceall )
{
  // walk the pulldowns and submenus, if any are dirty, render the changes into wx.
  int nn = 0, nm = num();
  ex_menu *nmenu = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      nmenu = (ex_menu *) get_base_menu( nn );
      if (nmenu)
	{
	  nmenu->update_wx( forceall );
	}
    }
}

// things that need event handlers, that need to assigned in the app
void ex_menubar_manager::get_control_handles ( exIdHandles &handles ) 
{
  int nn = 0, nm = num();
  ex_menu *nmenu = NULL;
  for( nn = 0; nn < nm; nn++)
    {
      nmenu = (ex_menu *) get_base_menu( nn );
      if (nmenu )
	{
	  exIdHandles bhandles,thandles,rhandles;
	  nmenu->get_handles ( bhandles, "BUTTON" );
	  WX_APPEND_ARRAY( handles, bhandles ); // append the ids into the input array.
	  nmenu->get_handles ( thandles, "TOGGLE" );
	  WX_APPEND_ARRAY( handles, thandles ); // append the ids into the input array.
	  nmenu->get_handles ( rhandles, "RADIO" );
	  WX_APPEND_ARRAY( handles, rhandles ); // append the ids into the input array.
	}
    }
}

 
ex_menu* ex_menubar_manager::create_pulldown ( const wxString &name, char mnemonic, int id, int flags ) 
{
  ex_menu *nmenu = new ex_menu( name, id, mnemonic, this, 0 );	
  append_base_menu ( nmenu );
  return nmenu;	
}

ex_menu* ex_menubar_manager::create_submenu ( const wxString &name, int id, char mnemonic, int flags )
{
  ex_menu *nmenu = new ex_menu( name, id, mnemonic, this, 0 );	
  nmenu->set_entrytype ( ewmSUBMENU );
  append_base_menu ( nmenu );
  return nmenu;
}

// edit interface
ex_menu *ex_menubar_manager::insert_pulldown ( int position, const wxString &name, char mnemonic, int id, int flags )
{
  ex_menu *nmenu = new ex_menu( name, id, mnemonic, this, 0 );	
  insert_base_menu ( position, nmenu );
  return nmenu;
}

void ex_menubar_manager::enable_only ( exIdHandles handles ) // enable only these handles, disable otherwise
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      wxString label = entry->get_label();
    //  fprintf(stderr, "enable_only[%d] %s\n", nn, label.IsEmpty()? "blank": label.c_str());
      entry->enable_only(handles);
    }
  }
}

void ex_menubar_manager::enable_on ( exIdHandles handles ) // enable these handles present  
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_on(handles);
    }
  }
}
void ex_menubar_manager::enable_off ( exIdHandles handles ) // disable these handles if present
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_off(handles);
    }
  }
}
void ex_menubar_manager::enable_all ( int state ) // set the whole menu to one state
{
  int nn = 0, nm = num();
  for( nn = 0; nn < nm; nn++)
  {
    ex_base_menu* entry = get_base_menu( nn );
    if(entry)
    {
      entry->enable_all(state);
    }
  }
}



wxMenu *ex_menubar_manager::find_menu_by_name ( const wxString &name )
{
  ex_menu *xmenu = (ex_menu *)find_base_menu (name);
  if (xmenu)
    return (wxMenu *)xmenu->get_self();
  return NULL;
}

ex_menu *ex_menubar_manager::get_menu ( const wxString &name )
{
  return (ex_menu *)find_base_menu (name);
}


  
#ifdef UNUSED_IDE_LIB_CODE
/***********************************************************************************************
 *
 *
 *                                  ex_contextmenu_manager
 *
 *
 ************************************************************************************************/

ex_contextmenu_manager::ex_contextmenu_manager() 
  :
  ex_menubar_manager (wxID_ANY)
{
  set_entrytype ( ewCONTEXTMENU_MGR );
  m_applicationMenuIds.Empty();
}

ex_contextmenu_manager::~ex_contextmenu_manager() 
{
}

void ex_contextmenu_manager::build_manager()
{
  // nothing to build here either,
  // context menus are built on demand from the recipe.  
}

  
ex_menu* ex_contextmenu_manager::create_contextmenu ( wxWindow *parent, const wxString &name, int id, int flags ) 
{
  return NULL;
}
#endif // UNUSED_IDE_LIB_CODE


