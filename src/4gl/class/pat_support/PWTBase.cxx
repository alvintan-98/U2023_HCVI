/* ***************************************************************************** 
**                                                                               **
**  Confidential and Proprietary.  Copyright (C) 1993 by LTX, San Jose, CA.      **
**  Unpublished - All Rights Reserved Under Copyright Laws Of The United States. **
**                         All Rights Reserved.                                  **
**                                                                               **
**  LTX reserves all rights, title and interest with respect to copying,         **
**  modification or the distribution of such software programs and associated    **
**  documentation.                                                               **
**                                                                               **
   *****************************************************************************
**                                                                               **
**  Module: PWTBase.cxx                                                          ** 
**                                                                               **
**  Created:  Gary Tellgren - 3/30/94                                            **
**                                                                               **
**  Purpose:                                                                     ** 
**                                                                               **
**  History:  Rev   Date     Intls  Comments                                     **
**            ---   ------   -----  -------------------------------------------- **
**            1.0                                                                ** 
**                                                                               **
   ***************************************************************************** */


/* ***************************************************************************** */


#include <sys/stat.h>
#include <unistd.h>
#include <alloca.h>
#include <signal.h>
#include <filestuff.h>
#include <stdlib.h>

#ifndef EV_BUFF_HXX
#endif

#ifndef PATTERNLV_HXX
#include <PatternLV.hxx>
#endif

#ifndef TIPATTERN_HXX
#endif


/* ***************************************************************************** */
/* ***************************************************************************** */
/* EV_PWTBase */
/* ***************************************************************************** */
/* ***************************************************************************** */

#if !defined(STAND_ALONE)
EV_PWTBase::
EV_PWTBase (ev_type type) : BaseSymbol (type)

{
}
#endif // !defined(STAND_ALONE)

/* ***************************************************************************** */
#if !defined(STAND_ALONE)
EV_PWTBase::
EV_PWTBase (const char *name, ev_type type) : BaseSymbol (name, type)
#else
EV_PWTBase::
EV_PWTBase (const char *name, sac_type type) : BaseSymbol (name, type)
#endif // !defined(STAND_ALONE)
{
}

/* ***************************************************************************** */

#if !defined(STAND_ALONE)
EV_PWTBase::
EV_PWTBase (const EV_PWTBase&other) : BaseSymbol (other)
{
}
#endif // !defined(STAND_ALONE)

/* ***************************************************************************** */

EV_PWTBase::
~EV_PWTBase ()
{
}

#if !defined(STAND_ALONE)
/* ***************************************************************************** */

int EV_PWTBase::
NumRows__vtl () const
{
    return 0;
}

/* ***************************************************************************** */

int EV_PWTBase::
NumCycles__vtl () const
{
    return 0;
}

/* ***************************************************************************** */

int EV_PWTBase::
NumPins__vtl () const
{
    return 0;
}

/* ***************************************************************************** */

int EV_PWTBase::
NumVectors__vtl () const
{
    return 0;
}

/* ***************************************************************************** */

EV_PatternType EV_PWTBase::
GetPatternType__vtl () const
{
    return  EV_PatternType (UTL_LOGIC_PAT, EVP_DigitalId(), EVP_ExecuteNormal);
}

/* ***************************************************************************** */

EV_PatternType EV_PWTBase::
GetPatternType () const
{
	SetVPtr ();
	return GetPatternType__vtl ();
}


/* ***************************************************************************** */

EVP_GlobalID &EV_PWTBase::
GetGlobalID__vtl (int, int) {

    static EVP_GlobalID gid (EVP_GlobalID::Invalid, EVP_ID_Invalid);
    return gid;
}

/* ***************************************************************************** */

int EV_PWTBase::
GetGCellID__vtl (EV_Pgid, int ,int *, int  ) const
{
   return -1;
}

/* ***************************************************************************** */

EV_WFTNameId EV_PWTBase::
GetWFTNameID__vtl (int)  const
{
   return 0;
}

/* ***************************************************************************** */

EV_WFTNameId EV_PWTBase::
GetWFTNameID (int loc) const
{
   SetVPtr ();
   return GetWFTNameID__vtl(loc);
}

/* ***************************************************************************** */

EV_HeaderId EV_PWTBase::
GetHeaderId__vtl (int)
{
    EV_HeaderId null_id(EVP_NULL_HEADER_ID);
    return null_id;
}

/* ***************************************************************************** */

int EV_PWTBase::
GetLevel__vtl (int, const EV_Pgid&) const
{
    return 0;
}



/* ***************************************************************************** */

int EV_PWTBase::
NumLabels__vtl(int)
{
    return 0;
}

/* ***************************************************************************** */

const char* EV_PWTBase::
GetVectorLabel__vtl(int, int)
{
    return NULL;
}

/* ***************************************************************************** */

int EV_PWTBase::
MoveFile (PatternErrorObject* error_ptr,
	  const char* orig_dir,
	  const char* orig_file,
	  const char* orig_ext,
	  const char* new_dir,
	  const char* new_file,
	  const char* new_ext,
	  int check_file_status)
{
    int status = 0;
    if (check_file_status)
      status = TestForFileError(error_ptr, EVf_Create, new_dir, new_file, new_ext);
    
    if (status != 0) return status;
    int orig_ext_len = 0;
    int new_ext_len = 0;
    
    if (orig_ext)
      orig_ext_len = strlen(orig_ext);

    if (new_ext)
      new_ext_len = strlen(new_ext);

    char* ofile = new char[strlen(orig_file) + orig_ext_len +2];
    char* nfile = new char[strlen(new_file) + new_ext_len +2];
    if (orig_ext_len > 0)
	sprintf (ofile, "%s%s", EV_NS(orig_file), EV_NS(orig_ext));
    else
	strcpy (ofile, orig_file);
    
    if (new_ext_len > 0)
	sprintf (nfile, "%s%s", EV_NS(new_file), EV_NS(new_ext));
    else
	strcpy (nfile, new_file);

    int nfile_len = strlen(nfile);
    int ofile_len = strlen(ofile);

    int cmd_len = ofile_len + strlen(orig_dir) + nfile_len + strlen(new_dir) + 7;
    char* cmd = new char[cmd_len];
    
    sprintf (cmd, "mv %s/%s %s/%s", EV_NS(orig_dir), EV_NS(ofile), EV_NS(new_dir), EV_NS(nfile));

    system( cmd ); // run command

    delete [] ofile;
    delete [] nfile;
    delete [] cmd;
    return status;
}

/* ***************************************************************************** */

int EV_PWTBase::
CopyFile (PatternErrorObject* error_ptr,
	  const char* orig_dir,
	  const char* orig_file,
	  const char* orig_ext,
	  const char* new_dir,
	  const char* new_file,
	  const char* new_ext,
	  int check_file_status)
{
    int status = 0;
    if (check_file_status)
      status = TestForFileError(error_ptr, EVf_Create, new_dir, new_file, new_ext);
    
    if (status != 0) return status;
    int orig_ext_len = 0;
    int new_ext_len = 0;
    
    if (orig_ext)
      orig_ext_len = strlen(orig_ext);

    if (new_ext)
      new_ext_len = strlen(new_ext);

    char* ofile = new char[strlen(orig_file) + orig_ext_len +2];
    char* nfile = new char[strlen(new_file) + new_ext_len +2];
    if (orig_ext_len > 0)
	sprintf (ofile, "%s%s", EV_NS(orig_file), EV_NS(orig_ext));
    else
	strcpy (ofile, orig_file);
    
    if (new_ext_len > 0)
	sprintf (nfile, "%s%s", EV_NS(new_file), EV_NS(new_ext));
    else
	strcpy (nfile, new_file);

    int nfile_len = strlen(nfile);
    int ofile_len = strlen(ofile);

    int cmd_len = ofile_len + strlen(orig_dir) + nfile_len + strlen(new_dir) + 7;
    char* cmd = new char[cmd_len];
    
    sprintf (cmd, "cp %s/%s %s/%s", EV_NS(orig_dir), EV_NS(ofile), EV_NS(new_dir), EV_NS(nfile));

    system( cmd ); // run command

    
    delete [] ofile;
    delete [] nfile;
    delete [] cmd;
    return status;
}

/* ***************************************************************************** */

int EV_PWTBase::
PathsEquivalent( const char* dir1, const char* dir2)

{
    struct stat dir1_stats, dir2_stats;
 
    if (stat (dir1, &dir1_stats) == -1) return TRUE;  // unable to get stat info, assume path did not change
    if (stat (dir2, &dir2_stats) == -1) return TRUE;  // unable to get stat info, assume path did not change
    if (dir1_stats.st_ino == dir2_stats.st_ino)
	return TRUE;                                  // path did not change, dir1 == dir2
    else
	return FALSE;                                   // path dir1 != dir2
}

void EV_PWTBase::
UpdateLastPathEVC()

{
    int status = 0;
    const char* evc_path = GetAioDefaultPathEvc();
    const char* resolved_evc_pathn = ResolveObjectFile("x", evc_path, FALSE, GetAIODefaultPath()); // read mode FALSE
    if (resolved_evc_pathn == NULL) return;

    int new_path_len = strlen(resolved_evc_pathn); 
    char* new_path = new char[new_path_len +1];
    strcpy(new_path,resolved_evc_pathn);
    new_path_len--;                                 // subtract 1 for the file name (x)
    new_path[new_path_len] = '\0';                  // get just the resolved path name
    
    PutLastPathEvc(new_path);
    delete [] new_path;
}

/* ***************************************************************************** */




//-------------------------------------------------------------------------------------------------
// This method processes changes in the cache_path epf files. If the
// path has been modified, this method will copy the .epf
// file to the new location (and create a backup if the file already exists).
//-------------------------------------------------------------------------------------------------
int EV_PWTBase::
ProcessPathChange(PatternErrorObject* error_ptr,
		  const char* old_pathname,
		  const char* new_pathname,
		  const char* filename,
		  const char* ext)
{
    int status = 0;


    
    // check for file errors, the path exists, check for file exist, rights, etc.
    status = TestForFileError(error_ptr, EVf_Create, new_pathname, filename, ext);
    if (status != 0) return status;

    const char* tmp_path = GetResolvedPath(new_pathname);;
    if (tmp_path == NULL)
      return FALSE;
    
    char* new_path = new char[ strlen( tmp_path ) + 1 ];
    strcpy( new_path, tmp_path );
    
    // get the resolved path for the old path name
    tmp_path = GetResolvedPath(old_pathname);
    if (tmp_path == NULL)
      {
	if( new_path ) delete[] new_path;
	return FALSE;
      }
    
    char* old_path = new char[ strlen( tmp_path ) + 1 ];
    strcpy( old_path, tmp_path );

    
    int new_path_len = strlen(new_path);
    int old_path_len = strlen(old_path);
    
    
    int old_path_status = 0;
    int path_name_changed = FALSE;
    if (old_pathname != NULL)
      {
	path_name_changed = !(PathsEquivalent(new_path, old_path));
	if (path_name_changed)
	  {
	    int filename_len = strlen(filename);
	    int ext_len = strlen(ext);
	    
            // get the old path name (including the tester specific directory)
            int old_path_dir_len = old_path_len + 1;
            char* old_path_dir = new char[old_path_dir_len +2];
	    strcpy (old_path_dir, old_path);
	    
	    // make sure the old file exists before attempting to copy it. If it does
	    // not exist return FALSE.
	    int old_fullpath_len = old_path_len + filename_len +ext_len +2;
	    char* old_fullpath = new char[old_fullpath_len +1];
            sprintf (old_fullpath, "%s/%s%s", EV_NS(old_path), EV_NS(filename), EV_NS(ext));
	    old_path_status = access(old_fullpath, F_OK);
	    
	    delete [] old_fullpath;
	    
	    // old path exists now check to see if the new path already contains a file.
	    // if so move it to the .bak file.
	    
	    int new_fullpath_len = new_path_len + filename_len +ext_len;
	    char* new_fullpath = new char[new_fullpath_len +2];
	    int file_pre_exists = FALSE;
	    if (old_path_status == 0)
	      {
		sprintf (new_fullpath, "%s/%s%s", EV_NS(new_path), EV_NS(filename), EV_NS(ext));
		if (access(new_fullpath, F_OK) == 0)
		  {
		    file_pre_exists = TRUE;
		    char bak_file[PATH_MAX];
		    sprintf (bak_file, "%s%s.bak", EV_NS(filename), EV_NS(ext));
		    status |= MoveFile(error_ptr, new_path, filename, ext, new_path, bak_file, NULL, FALSE);
		  }
	      }
	    
	    
            // copy the file to the new location, if the old file exists
	    if (status == 0 && old_path_status == 0)
	      {
		status = CopyFile(error_ptr, old_path, filename, ext, new_path, filename, ext, FALSE);
		if (status == 0 && file_pre_exists)
		  {
		    // now remove the .bak file of the copy was ok
		    char cmd[PATH_MAX];
		    sprintf (cmd, "rm %s.bak", new_fullpath);

            system( cmd ); // run command

		  }
	      }
	    
            delete [] new_fullpath;
			delete [] old_path_dir;
	  }
      }
    
    if( new_path ) delete[] new_path;
    if( old_path ) delete[] old_path;


    return status;
}
#endif // !defined(STAND_ALONE)


//-------------------------------------------------------------------------------------------------
// Returns the resolved path for the specified path name. The pathname can be 
// an absolute or relative pathname. If it is relative, it is relative to the
// directory where the PatternMap or ExternalRef is located for this object.
// If there is an error NULL will be returned.
//-------------------------------------------------------------------------------------------------
const char* EV_PWTBase::GetResolvedPath(const char* relative_path)
{
  const char* resolved_path = NULL;
  
#if !defined(STAND_ALONE)
  if(GetAioLoadFromFile() != NULL && strcmp(GetAioLoadFromFile(),"") != 0)
    {
      const char* loadFilePath = dir_part(GetAioLoadFromFile());
      resolved_path = ResolveObjectFile("", relative_path, FALSE,loadFilePath);
    }
#endif

  // get the resolved path for the new path name
  if(resolved_path == NULL)
    // could not find the path relative to the PatternMap/ExternalRef use the eva path.
    resolved_path = ResolveObjectFile("", relative_path, FALSE, GetAIODefaultPath()); // read mode FALSE

  return resolved_path;
}    

    /****************************************************************************/
    /*     SetFileErrorType    : Set the error type for file errors                    */ 
     /****************************************************************************/
int EV_PWTBase::
TestForFileError (PatternErrorObject* error_ptr,
		  EVf_OpenMode open_mode,
		  const char* file_dir,
		  const char* file_name,
		  const char* file_ext)

{

  if (error_ptr != NULL)
    {
      char full_name[PATH_MAX];
      strcpy(full_name, file_name);
      if (file_ext) strcat(full_name, file_ext);
      error_ptr->SetFileName(full_name);
      error_ptr->SetPathName(file_dir);
    }
  
  const char* tmp_path = GetResolvedPath(file_dir);
  if (tmp_path == NULL)
    {
      if (error_ptr == NULL) return -1;
      error_ptr->SetErrorType(EVP_Error_InvalidPath);
      return -1;
    }
  
  char dir_path[PATH_MAX];
  strcpy( dir_path, tmp_path );
  
  char path[PATH_MAX];
  // SPR 161384 Klocwork memory leak
  //  sprintf (path, "%s/%s%s", EV_NS(dir_path), EV_NS(file_name), EV_NS(file_ext));
  snprintf (path, sizeof(path), "%s/%s%s", EV_NS(dir_path), EV_NS(file_name), EV_NS(file_ext));
  int file_exists = TRUE;
  if (open_mode != EVf_Create)
    {
      file_exists = access(path, F_OK);                    // check to see if file exists
      if (file_exists != 0)
	{
	  if (error_ptr == NULL) return -1;
	  error_ptr->SetErrorType(EVP_Error_FileDoesNotExist);
	  return -1;
	}
    }
  
  if (open_mode == EVf_Create || open_mode == EVf_Update)
    {
      int dir_exists = access (dir_path, F_OK);    // check to see if the directory exists
      if (dir_exists != 0) {  // make the directory
         int cmd_len = strlen(dir_path) + 7;
         char* cmd = new char[cmd_len];
         sprintf (cmd, "mkdir -p %s", EV_NS(dir_path));
         system( cmd ); // run command
         // SPR 161384 Klocwork memory leak
         delete [] cmd;
      }
      int write_access = access (dir_path, W_OK);                // check to see if the directory can be written
      if (write_access != 0)
	{
	  if (error_ptr == NULL) return -1;
	  error_ptr->SetErrorType(EVP_Error_WriteFileRights);
	  return -1;
	}
      file_exists = access(path, F_OK);
      if (file_exists == 0)
	{
	  write_access = access (path, W_OK);                // check to see if the file can be overwriten
	  if (write_access != 0)
	    {
	      if (error_ptr == NULL) return -1;
	      error_ptr->SetPathName(path);
	      error_ptr->SetErrorType(EVP_Error_WriteFileRights);
	      return -1;
	    }
	}
    }
  else
    {
      int read_access = access (path, R_OK);                // check to see if the file can be read
      if (read_access != 0)
	{
	  if (error_ptr == NULL) return -1;
	  error_ptr->SetPathName(path);
	  error_ptr->SetErrorType(EVP_Error_ReadFileRights);
	  return -1;
	}
    }
  
  
  return 0;
}

#if !defined (PHASE_BUILD_PREP)

/* ***************************************************************************** */
/*                           EV_BaseSymbolList                                   */
/* ***************************************************************************** */

EV_BaseSymbolList::
EV_BaseSymbolList () :
    TransactionCount (0),
    NumObjects (0),
    BaseSymbolArray (NULL),
    NumAlloc (0)    
{
}


/* ***************************************************************************** */

EV_BaseSymbolList::
EV_BaseSymbolList (const EV_BaseSymbolList &other)
{
    *this = other;
}


/* ***************************************************************************** */

EV_BaseSymbolList &EV_BaseSymbolList::
operator= (const EV_BaseSymbolList &other)
{
    TransactionCount = other.TransactionCount;
    NumObjects       = other.NumObjects;
    NumAlloc         = other.NumAlloc;

    BaseSymbolArray = new BaseSymbol*[NumAlloc];
    tr_assert (BaseSymbolArray != NULL);
    memcpy (BaseSymbolArray, other.BaseSymbolArray, sizeof(BaseSymbol *) * NumAlloc);
    return *this;
}


/* ***************************************************************************** */

EV_BaseSymbolList::
~EV_BaseSymbolList () 
{
    Zap();
}


/* ***************************************************************************** */

void EV_BaseSymbolList::
Zap () 
{
    TransactionCount = 0;
    NumObjects = 0;
    delete [] BaseSymbolArray;
    BaseSymbolArray = NULL;
    NumAlloc = 0;    
}


/* ***************************************************************************** */

const char *EV_BaseSymbolList::
GetObjectName (int index) const
{
    if ((index >= 0) && (index < NumObjects)) {
	BaseSymbol *symbol = BaseSymbolArray[index];
	if (symbol != NULL)
	    return symbol->GetName();
    }
    return NULL;
}


/* ***************************************************************************** */

ev_type EV_BaseSymbolList::
GetObjectType (int index) const
{
    if ((index >= 0) && (index < NumObjects)) {
	BaseSymbol *symbol = BaseSymbolArray[index];
	if (symbol != NULL)
	    return symbol->GetType();
    }
    return EV_NOTHING;
}


/* ***************************************************************************** */

void EV_BaseSymbolList::
PreSize (int size)
{
    if ((size > 0) && (size >= NumAlloc)) {
	BaseSymbol **temp = new BaseSymbol*[size+1];
	tr_assert (temp != NULL);
	memset (temp, 0, sizeof(BaseSymbol *) * (size+1));
      if (BaseSymbolArray) {
	memcpy (temp, BaseSymbolArray, sizeof(BaseSymbol *) * NumAlloc);
	if (NumAlloc > 0) {
	    delete [] BaseSymbolArray;
	    BaseSymbolArray = NULL;
	}
      }
	BaseSymbolArray = temp;
	NumAlloc = size+1;
    }
}


/* ***************************************************************************** */

int EV_BaseSymbolList::
GetObjectIndex (const BaseSymbol *basesymbol) const
{
    for (int ii=0; ii<NumObjects; ii++)
	if (BaseSymbolArray[ii] == basesymbol)
	    return ii;
    return -1;
}


/* ***************************************************************************** */

void EV_BaseSymbolList::
Optimize ()
{
    BaseSymbol **Cache = (BaseSymbol **) alloca (NumObjects * sizeof(BaseSymbol *));
    int NumCache = 0;
    for (int ii = 0; ii < NumObjects; ii++) {
	if (BaseSymbolArray[ii] != NULL) {
	    BaseSymbol *match = BaseSymbolArray[ii];
	    Cache[NumCache++] = match;
	    for (int zz = ii+1; zz < NumObjects; zz++) {
		if (BaseSymbolArray[zz] == match)
		    BaseSymbolArray[zz] = NULL;
	    }
	}
    }
    Zap ();
    PreSize (NumCache);
    memcpy (BaseSymbolArray, Cache, NumCache * sizeof (BaseSymbol *));
    NumObjects = NumCache;
}


/* ***************************************************************************** */

const BaseSymbol *EV_BaseSymbolList::
operator[](int index) const
{
    if ((index >= 0) && (index < NumObjects))
	return BaseSymbolArray[index];

    return NULL;
}


/* ***************************************************************************** */

BaseSymbol *&EV_BaseSymbolList::
operator[](int index)
{
  // diana, 11/2002: The code below was wrapped in "if (index >= 0)" and did nothing
  // in the else case. But WS6 warns if there is no return value for the else.
  // I cannot return NULL cause a reference is being returned.
  // So instead I am going to assert if the index is <0
  EV_ASSERT0(index >= 0, "EV_BaseSymbolList::operator[] negative index!!");
    
  // if (index >= 0) {
	if (index >= NumAlloc)
	    PreSize (index);
	if (index >= NumObjects)
	    NumObjects = index+1;
	return BaseSymbolArray[index];
  //}
}


/* ***************************************************************************** */

EV_BaseSymbolList &EV_BaseSymbolList::
operator+=(const BaseSymbol* basesymbol) 
{
    if (GetObjectIndex (basesymbol) == -1) {
	(*this)[NumObjects] = (BaseSymbol *)basesymbol;
    }
    return *this;
}


/* ***************************************************************************** */

EV_BaseSymbolList &EV_BaseSymbolList::
operator-=(const BaseSymbol* basesymbol) 
{
    int index = GetObjectIndex (basesymbol);
    while (index != -1) {
	(*this)[index] = NULL;
	index = GetObjectIndex (basesymbol);
    }
    return *this;
}

/* ***************************************************************************** */

void EV_BaseSymbolList::
DebugDump (FILE *file) const
{
    fprintf (file, "TransactionCount: %d, NumObjects: %d, NumAlloc: %d\n", TransactionCount, NumObjects, NumAlloc);
    for (int ii=0; ii<NumObjects; ii++) {
	fprintf (file, "BaseSymbolArray[%3d]: %s %s\n", ii, EV_NS(ev_GetTypeStr(GetObjectType(ii))), EV_NS(GetObjectName(ii)));
    }
}

/* ***************************************************************************** */

#endif   // #if !defined(PHASE_BUILD_PREP)
