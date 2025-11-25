#ifndef FILEDATAH
#define FILEDATAH

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#ifndef _WX_DIR_H_
#include <wx/dir.h>
#endif
#ifndef _WX_STRCONV_H_
#include <wx/strconv.h>
#endif
#ifndef _WX_WXSTRINGH__
#include <wx/string.h>
#endif

#ifndef _SYS_TYPES_H
#include <sys/types.h>
#endif
#ifndef _SYS_STAT_H
#include <sys/stat.h>
#endif
#ifndef _UNISTD_H
#include <unistd.h>
#endif
#ifndef _ERRNO_H
#include <errno.h>
#endif


/** FileData Utility class.  Does an lstat, stores the data,
 * has accessor methods.  Also misc similar functions
 */
class FileData 
{
 protected:
  struct stat *statstruct;
  /** Another FileData instance if this one is a symlink */
  class FileData* symlinkdestination; 
  /** Stores whether the FileData instance was successfully 
   *   created, eg whether the file exists
   */
  int result; 


 public:
  /** If dereference, use stat instead of lstat */
  FileData( wxString Filename, bool defererence = false );  
  
  ~FileData()
  {
    if ( symlinkdestination != NULL ) 
      {
	delete symlinkdestination; 
	symlinkdestination = NULL; 
      }
    delete statstruct;
    statstruct = NULL;
  }
  
  bool IsValid(){ return result != -1; }
  wxString GetFilepath(){ return result ? wxString(wxT("")) : Filepath; }
  wxString GetFilename(){ return result ? wxString(wxT("")) : Filepath.AfterLast(wxFILE_SEP_PATH); }
  wxString GetPath();
  
#ifdef UNUSED_IDE_LIB_CODE
  /** See if the file is executable (by SOMEONE, not necessarily us) */
  bool IsFileExecutable();  
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  bool CanTHISUserRead();
#endif // UNUSED_IDE_LIB_CODE
  bool CanTHISUserWrite();
#ifdef UNUSED_IDE_LIB_CODE
  bool CanTHISUserExecute();
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  bool CanTHISUserWriteExec();
#endif // UNUSED_IDE_LIB_CODE
  /** See if the file's PARENT DIR is Writable by THIS USER */
#ifdef UNUSED_IDE_LIB_CODE
  bool CanTHISUserRename();
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  /** See if the file's permissions are changable by US */
  bool CanTHISUserChmod(); 
#endif // UNUSED_IDE_LIB_CODE
  /** Owner ID */
  uid_t OwnerID(){ return statstruct->st_uid; } 
  /** Group ID */
  gid_t GroupID(){ return statstruct->st_gid; }  
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns owner's name as string */
  wxString GetOwner(); 
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns group name as string */
  wxString GetGroup();                                                     
#endif // UNUSED_IDE_LIB_CODE
    
  /** Time last accessed */
  time_t AccessTime(){ return statstruct->st_atime; } 
  /** Time last modified */
  time_t ModificationTime(){ return statstruct->st_mtime; } 
  /** Time last Admin-changed */
  time_t ChangedTime(){ return statstruct->st_ctime; }     
  /** Size in bytes */
  size_t Size(){ return statstruct->st_size; } 
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns the size, but in bytes, KB or MB according to magnitude */
  wxString GetParsedSize(); 
#endif // UNUSED_IDE_LIB_CODE
  /** Returns filesystem's blocksize */
  blksize_t GetBlocksize(){ return statstruct->st_blksize; } 
  /** Returns no of allocated blocks for the file */
  blkcnt_t GetBlockNo(){ return statstruct->st_blocks; } 
  /** Returns inode no */
  ino_t GetInodeNo(){ return statstruct->st_ino; } 
  /** Returns the device ie which disk or partition the file is on */
  dev_t GetDeviceID() { return  statstruct->st_dev; } 
  /** Returns no of hard links */
  nlink_t GetHardLinkNo(){ return statstruct->st_nlink; } 
    
  /** Is Filepath a Regular File? */
  bool IsRegularFile(){ if ( ! IsValid() ) return false; return S_ISREG(statstruct->st_mode); } 
  /** Is Filepath a Dir? */
  bool IsDir(){ if ( ! IsValid() ) return false; return S_ISDIR(statstruct->st_mode); } 
  /** Is Filepath a Symlink? */
  bool IsSymlink(){ if ( ! IsValid() ) return false; return S_ISLNK(statstruct->st_mode); } 
  /** Is Filepath a character device? */
  bool IsCharDev(){ if ( ! IsValid() ) return false; return S_ISCHR(statstruct->st_mode); } 
  /** Is Filepath a block device? */
  bool IsBlkDev(){ if ( ! IsValid() ) return false; return S_ISBLK(statstruct->st_mode); } 
  /** Is Filepath a Socket? */
  bool IsSocket(){ if ( ! IsValid() ) return false; return S_ISSOCK(statstruct->st_mode); } 
  /** Is Filepath a FIFO? */
  bool IsFIFO(){ if ( ! IsValid() ) return false; return S_ISFIFO(statstruct->st_mode); }  
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns string version of type eg "Directory" */
  wxString Type();  
#endif // UNUSED_IDE_LIB_CODE
  /** Permissions */
  bool IsUserReadable(){ return !!(statstruct->st_mode & S_IRUSR); } 
  bool IsUserWriteable(){ return !!(statstruct->st_mode & S_IWUSR); }
  bool IsUserExecutable(){ return !!(statstruct->st_mode & S_IXUSR); }
  
  bool IsGroupReadable(){ return !!(statstruct->st_mode & S_IRGRP); }
  bool IsGroupWriteable(){ return !!(statstruct->st_mode & S_IWGRP); }
  bool IsGroupExecutable(){ return !!(statstruct->st_mode & S_IXGRP); }
  
  bool IsOtherReadable(){ return !!(statstruct->st_mode & S_IROTH); }
  bool IsOtherWriteable(){ return !!(statstruct->st_mode & S_IWOTH); }
  bool IsOtherExecutable(){ return !!(statstruct->st_mode & S_IXOTH); }
  
  bool IsSetuid(){ return !!(statstruct->st_mode & S_ISUID); }
  bool IsSetgid(){ return !!(statstruct->st_mode & S_ISGID); }
  bool IsSticky(){ return !!(statstruct->st_mode & S_ISVTX); }
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns a string describing the filetype & permissions eg -rwxr--r--  */
  wxString PermissionsToText();  
#endif // UNUSED_IDE_LIB_CODE
  /** Returns Permissions in numerical form */
  size_t GetPermissions(){ return statstruct->st_mode & 07777; } 
  
  class FileData* GetSymlinkData(){ return symlinkdestination; }
  wxString GetSymlinkDestination()
  { if ( ! GetSymlinkData()->GetFilepath().IsEmpty() ) 
      return GetSymlinkData()->GetFilepath(); 
    else
      /** If the symlink's broken, this is where the original target name is stored */
      return GetSymlinkData()->BrokenlinkName;  
  }
#ifdef UNUSED_IDE_LIB_CODE
  /** Returns the file at the end of a series of symlinks (or original filepath if not a link) */
  wxString GetUltimateDestination();  
#endif // UNUSED_IDE_LIB_CODE
  
#ifdef UNUSED_IDE_LIB_CODE
  /** If appropriate, change the file's permissions to newmode */
  bool DoChmod( mode_t newmode ); 
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  /** If appropriate, change the file's owner */
  bool DoChangeOwner( uid_t owner ); 
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
  /** If appropriate, change the file's group */
  bool DoChangeGroup( gid_t group );  
#endif // UNUSED_IDE_LIB_CODE
  
  wxString Filepath;
  /** If the file is a symlink, & it's broken, the original target name is stored here */
  wxString BrokenlinkName;  
  
 
};


#endif
// FILEDATAH 

