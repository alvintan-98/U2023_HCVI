/////////////////////////////////////////////////////////////////////////////
// Name:        Filedata.cpp
// Purpose:     Encapsulates lstat and stat, plus misc others
// Author:      David Hart
// Modified by:
// Created:     17/6/04
// Copyright:   (c) David Hart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop 
#endif

#ifndef WX_PRECOMP
#ifndef _WX_LOG_H_
#include "wx/log.h"
#endif
#ifndef _WX_APP_H_BASE_
#include "wx/app.h"
#endif
#ifndef _WX_FRAME_H_BASE_
#include "wx/frame.h" 
#endif
#endif

#ifndef   _DYNARRAY_H
#include <wx/dynarray.h>
#endif

#include <wx/arrimpl.cpp>


#ifndef _PWD_H
#include <pwd.h>                   // For finding usernames from ids
#endif
#ifndef _GRP_H
#include <grp.h>                   // Ditto groupnames
#endif
#ifndef _SYS_STATVFS_H
#include <sys/statvfs.h>           // For statvfs(), used in CanTHISUserWrite()
#endif

#ifndef FILEDATAH
#include "Filedata.h"
#endif

#ifdef UNUSED_IDE_LIB_CODE
wxString ParseSize( size_t bytes );  // added to make compile... 11-16-06 VG
#endif //UNUSED_IDE_LIB_CODE

FileData::FileData( wxString filepath, bool defererence /*=false*/ ) 
  :  Filepath(filepath),
     statstruct(NULL),
     result(0)
{		    
  statstruct = new struct stat;
  
  if ( ! defererence )
    { 
      // lstat rather than stat as it doesn't dereference symlinks
      result = lstat(Filepath, statstruct);  
      // If we have a valid result & it's a symlink
      if ( !result && IsSymlink() )  
	// load another FileData with its reference
	symlinkdestination = new FileData( filepath, true );  
      else symlinkdestination = NULL;
    }
  else
    {  
      // Unless we WANT to dereference, in which case use stat
      result = stat(Filepath, statstruct);  
      if ( result != -1 )
	{  
	  // Strangely, stat/lstat don't return any filepath data. 
	  // Here we need it, so we have to use readlink
	  // We have to specify a char buffer.  500 bytes should
	  // be long enough: it gets truncated anyway
          char buf[1024]; 
	   // Readlink inserts into buf the destination filepath of the symlink
          int ans = readlink(Filepath, buf, 500 ); 
          if ( ans != -1 )
	    // If it worked, ans holds the length of the destination filepath. Put it into Filepath
	    Filepath = wxString( buf, ans );
	  else 
	    { 
	      // If readlink was unsuccessful, store the broken-link name here
	      BrokenlinkName = Filepath; 
	      // and kill the symlink's name
	      Filepath = wxEmptyString; 
	    }
	}
      
      else 
	// If result was unsuccessful, store the broken-link name here 
	BrokenlinkName = Filepath;  
      // We don't use symlinkdestination, so NULL it
      symlinkdestination = NULL;  
    }
}

wxString FileData::GetPath()
{
  if ( ! IsValid() ) return wxEmptyString;
  
  wxString Path = GetFilepath();
  if ( Path.Right(1) == wxFILE_SEP_PATH ) 
    // Avoid problems with any terminal '/'
    Path = Path.BeforeLast(wxFILE_SEP_PATH);   
  // Chop off any filename & add a '/' for luck.  This also means
  // we return '/' if the original filepath was itself '/' !
  return wxString( Path.BeforeLast(wxFILE_SEP_PATH) + wxFILE_SEP_PATH );  
}

#ifdef UNUSED_IDE_LIB_CODE
// See if the file is executable (by SOMEONE, not necessarily us)
bool FileData::IsFileExecutable()  
{
  if ( ! IsValid() )
    // If lstat() returned an error, the answer must be 'No'
    return false;  

  // For readability
  unsigned int st_mode = ((unsigned int)statstruct->st_mode); 
  
  // If user, group or other has execute permission, return true
  return ( !!(st_mode & S_IXUSR) || !!(st_mode & S_IXGRP) || !!(st_mode & S_IXOTH) ); 
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Do WE have permission to read this file
bool FileData::CanTHISUserRead()    
{
  if ( ! IsValid() ) 
    // We can't use access() if this is a symlink, as it reports on 
    //the target instead.  This is a particular problem if the symlink is broken!
    return false;

  if ( IsSymlink() ) 
    // All symlinks seem to have global rwx permissions
    return true;       
  
  // Use 'access' to see if we have read permission
  int result = access(Filepath, R_OK);      
  return ( result==0 ?  true : false );
}
#endif // UNUSED_IDE_LIB_CODE

// Do WE have permission to write to this file
bool FileData::CanTHISUserWrite()   
{
  if ( ! IsValid() ) 
    // We can't use access() if this is a symlink, as it reports on the 
    //target instead.  This is a particular problem if the symlink is broken!
    return false;
  
  // All symlinks seem to have global rwx permissions, so no need to check for these
  if ( IsSymlink() ) 
    { 
      // However we do need to check for a ro filesystem
      struct statvfs buf; 
      // Use the path here, rather than the filepath, as statvfs can't cope with broken symlinks
      int ans = statvfs( GetPath(), &buf );  
      return ( ans==0 && (buf.f_flag & ST_RDONLY)==0 );
    }
  // Use 'access' to see if we have write permission
  int result = access(Filepath, W_OK);   
  return ( result==0 ?  true : false );
}

#ifdef UNUSED_IDE_LIB_CODE
// Do WE have permission to execute this file
bool FileData::CanTHISUserExecute()  
{
  if ( ! IsValid() ) 
  // I _am_ using access() here, even for symlinks. Otherwise, as 
  // symlinks all have rwx permissions, they'll all appear to be 
  // executable, even if the target isn't!
    return false;

  // Use 'access' to see if we have execute permission
  int result = access(Filepath, X_OK);   
  return ( result==0 ?  true : false );
}
#endif // UNUSED_IDE_LIB_CODE
 

#ifdef UNUSED_IDE_LIB_CODE
// Do WE have write & exec permissions for this file
bool FileData::CanTHISUserWriteExec() 
{
  if ( ! IsValid() ) 
  // We can't use access() if this is a symlink, as it reports on the target
  // instead.  This is a particular problem if the symlink is broken! 
    return false;
  if ( IsSymlink() ) 
    // All symlinks seem to have global rwx permissions, but use CanTHISUserWrite() to check for a ro filesystem
    return CanTHISUserWrite(); 
  
  // Use 'access' to see if we have write/exec permissions
  int result = access(Filepath, W_OK | X_OK);    
  return ( result==0 ?  true : false );
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// See if the file's PARENT DIR is Writable by US
bool FileData::CanTHISUserRename()  
{
  if ( ! IsValid() ) 
    // To rename a file or dir, we need to have 'write' permission for 
    //its parent dir (and exec permission, otherwise we can't stat it) 
    return false;
  
  // Make a FileData for the parent dir
  FileData dir( Filepath.BeforeLast(wxFILE_SEP_PATH) );	    
  if ( ! dir.IsValid() )
    // If stat() returned an error, the answer must be 'No'
    return false;                                      
  
  if ( ! dir.CanTHISUserWriteExec() )
    // Return false if parent dir hasn't permissions for us
    return false;              
  
  // If we HAVE got write permission, we still have to check that the Sticky bit isn't set
  if ( ! dir.IsSticky() )
    // If it isn't, we're OK
    return true;                                  
  // Get user's numerical id
  uid_t id = getuid();                                                          
  // We're still OK if we own either the file or the parent dir.  Otherwise we're not
  return ( id == OwnerID()  ||  id == dir.OwnerID() );    
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// See if the file's permissions are changable by US
bool FileData::CanTHISUserChmod()  
{
  if ( ! IsValid() ) return false;
  // To change a file or dir's permissions, we need to own it or be root
  uid_t id = getuid(); // Get user's numerical id
  return ( id == OwnerID()  ||  id == 0 ); // We're OK if we own either the file or are root.  Otherwise we're not
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// If appropriate, change the file's permissions to newmode
bool FileData::DoChmod( mode_t newmode )  
{
  if ( ! IsValid() ) return false;
  if ( ! CanTHISUserChmod() ) return false; // Check we have the requisite authority (we need to own it or be root)
  
  if ( newmode == (statstruct->st_mode & 07777) ) return false; // Check the new mode isn't identical to the current one!

  return (chmod( Filepath, newmode ) == 0); // All's well, so do the chmod. Success is flagged by zero return
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// If appropriate, change the file's owner
bool FileData::DoChangeOwner( uid_t owner )  
{
  unsigned int invalid = (unsigned int)-1; // This is to prevent compiler warnings about -1 in unsigned ints
  if ( ! IsValid() ) return false;
  if ( owner == invalid || owner == OwnerID() )  return false; // because there's nothing to do
  if ( getuid() != 0 )	return false; // Only root can change ownership

  return (lchown( Filepath, owner, invalid ) == 0); // Try to do the chown (actually lchown as this works on links too).  Zero return means success
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// If appropriate, change the file's group
bool FileData::DoChangeGroup( gid_t group )   
{
  unsigned int invalid = (unsigned int)-1; // This is to prevent compiler warnings about -1 in unsigned ints
  if ( ! IsValid() ) return false;
  if ( group == invalid || group == GroupID() )  return false; // because there's nothing to do
  if ( getuid()!=0 && getuid()!=OwnerID() )  return false; // Only the file-owner or root can change a group

  return (lchown( Filepath, invalid, group ) == 0); // Try to do the chown (actually lchown as this works on links too).  Zero return means success
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Returns the size, but in bytes, KB or MB according to magnitude
wxString FileData::GetParsedSize()   
{
  return ParseSize( Size() ); // Uses global function
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Returns a string describing the filetype & permissions eg -rwxr--r--, just like ls -l does
wxString FileData::PermissionsToText()  
{
  wxString text;
  text.Printf(wxT("%c%c%c%c%c%c%c%c%c%c"), IsRegularFile() ? wxT('-') : wxT('d'),  // To start with, assume all non-regular files are dirs
	      IsUserReadable() ? wxT('r') : wxT('-'), IsUserWriteable() ? wxT('w') : wxT('-'), IsUserExecutable() ? wxT('x') : wxT('-'),
	      IsGroupReadable() ? wxT('r') : wxT('-'), IsGroupWriteable() ? wxT('w') : wxT('-'), IsGroupExecutable() ? wxT('x') : wxT('-'),
	      IsOtherReadable() ? wxT('r') : wxT('-'), IsOtherWriteable() ? wxT('w') : wxT('-'), IsOtherExecutable() ? wxT('x') : wxT('-')
              );

  if ( text.GetChar(0) != wxT('-') ) // If it wasn't a file, 
    if ( IsDir() ) ; //   check it really IS a dir (& if so, do nothing).  If it's NOT a dir, it'll be one of the miscellany
    else if ( IsSymlink() ) text.SetChar(0, wxT('l'));	
    else if ( IsCharDev() ) text.SetChar(0, wxT('c'));
    else if ( IsBlkDev() ) text.SetChar(0, wxT('b'));
    else if ( IsSocket() ) text.SetChar(0, wxT('s'));
    else if ( IsFIFO() ) text.SetChar(0, wxT('p'));
  // Now amend string if the unusual permissions are set.
  if ( IsSetuid() ) text.GetChar(3) == wxT('x') ?  text.SetChar(3, wxT('s')) : text.SetChar(3, wxT('S'));  //  If originally 'x', use lower case, otherwise upper
  if ( IsSetgid() ) text.GetChar(6) == wxT('x') ?  text.SetChar(6, wxT('s')) : text.SetChar(6, wxT('S'));
  if ( IsSticky() ) text.GetChar(9) == wxT('x') ?  text.SetChar(9, wxT('t')) : text.SetChar(9, wxT('T'));

  return text;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Returns string version of type eg "Directory"
wxString FileData::Type()   
{
  wxString type;
  
  if ( IsRegularFile() ) type = wxT("Regular File");
  else if ( IsDir() ) type = wxT("Directory");
  else if ( IsSymlink() ) type = wxT("Symbolic Link");
  else if ( IsCharDev() ) type = wxT("Character Device");
  else if ( IsBlkDev() ) type = wxT("Block Device");
  else if ( IsSocket() ) type = wxT("Socket");
  else if ( IsFIFO() ) type = wxT("FIFO");
  else type = wxT("Unknown Type?!");

  return type;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Returns owner's name as string
wxString FileData::GetOwner()  
{
  char buf_passw[1024];
  int rc;
  struct passwd password;
  struct passwd *p;

  rc = getpwuid_r(OwnerID(), &password, buf_passw, 1024, &p); // Use getpwuid_r to fill password struct

  if (p == NULL)
  {
    if (rc != 0)
      errno = rc;
    return wxT("");
  }
  wxString name(p->pw_name );
  return p == NULL ? wxT("") : name;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
// Returns group name as string
wxString FileData::GetGroup()	 
{
  struct group g;
  struct group* grpptr=&g;
  struct group* tempGrpPtr;
  char grpbuffer[200];
  int  grplinelen = sizeof(grpbuffer);

  if (0 != getgrgid_r(GroupID(), grpptr, grpbuffer, grplinelen, &tempGrpPtr))
  {
    // getgrgid_r() error
    return wxT("");
  }
    
  wxString name(grpptr->gr_name );
  return grpptr == NULL ? wxT("") : name;
}
#endif // UNUSED_IDE_LIB_CODE
 
#ifdef UNUSED_IDE_LIB_CODE
// Returns the filepath at the end of a series of symlinks (or the original filepath if not a symlink)
wxString FileData::GetUltimateDestination()  
{
  char buf[500];
  // This function absolutes a relative path, and undoes any symlinks within the path eg /foo/subdir where foo is a symlink for /bar
  if ( realpath( GetFilepath(), buf ) == NULL ) return wxEmptyString;

  return wxString(buf );
}
#endif // UNUSED_IDE_LIB_CODE
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// Global helper function

#ifdef UNUSED_IDE_LIB_CODE
// Returns a string filled with the size, but in bytes, KB or MB according to magnitude
wxString ParseSize( size_t bytes )    
{
  wxString text;

  if ( bytes < 1024 )	text.Printf( wxT("%uB"), bytes );
  else if  ( bytes < 1048576 )	text.Printf( wxT("%.1fK"), ((float)bytes) / 1024 );
  else text.Printf( wxT("%.1fM"), ((float)bytes) / 1048576 );

  return text;
}
#endif //UNUSED_IDE_LIB_CODE

