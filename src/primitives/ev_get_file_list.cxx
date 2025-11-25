/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

        Modual: ev_get_file_list

        Created: Mei-Mei Su	September 14, 1990

        History: Modified to build under C++  09/16/93  -Neela

 ***************************************************************************/
#include <stdio.h>
#include <sys/types.h>
#include <malloc.h>
#include <dirent.h>
#include <stdlib.h>
#include <pwd.h>
#include <string.h>
#include <primitives.h>
#include <limits.h>
#include <EV_Buf.hxx>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

#define MAX_FILE_NAME 500
static char fullname[MAX_FILE_NAME+1];
static char nxtword[MAX_FILE_NAME+1];
static char cwd[PATH_MAX];

/* ***************************************************************************** */

class ev_DirCache {
    public:
	ev_DirCache ();
	~ev_DirCache ();

	const char *GetDirName () const;
	int GetDirLen () const;
	void SetDirName (const char *name);

	void ReadDir ();

	int NumFiles () const;
	const char *GetFile (int) const;

	void Zap ();
    private:
	char DirName[1024];
	int DirLen;
	int NFiles;
	char **Files;

	ev_DirCache (const ev_DirCache &);
	ev_DirCache &operator = (const ev_DirCache &);
};

ev_DirCache::
ev_DirCache () : NFiles (0), Files (NULL), DirLen (0)
{
    memset (DirName, char (0), sizeof (DirName));
}

ev_DirCache::
~ev_DirCache ()
{
    Zap ();
}

void ev_DirCache::
Zap ()
{
    for (int ii = 0; ii < NFiles; ii++) {
	if (Files[ii] != NULL) {
	    delete[] Files[ii];
	    Files[ii] = NULL;
	}
    }
    if (Files != NULL) {
	delete[] Files;
	Files = NULL;
    }
    NFiles = 0;
}

const char *ev_DirCache::
GetDirName () const
{
    return DirName;
}

int ev_DirCache::
GetDirLen () const
{
    return DirLen;
}

void ev_DirCache::
SetDirName (const char *name)
{
    if (name != NULL) {
	DirLen = strlen (name) + 1;
    	strcpy (DirName, name);
    }
}

void ev_DirCache::
ReadDir ()
{
    Zap ();
    DIR *dir = opendir (DirName);
    if (dir != NULL) {
	NFiles = 0;
	errno = 0;
	struct dirent *dent = NULL;
	for (dent = readdir(dir); errno == EINTR || dent != NULL; dent = readdir(dir))
	  {
	    if (errno == EINTR) 
	      {
		//		printf ("########## readdir aborted, retrying \n");
		errno = 0;
		continue;
	      }
            else if (errno != 0)
                break;

	    if (dent->d_name != NULL)
		NFiles++;
	  }

	//	printf ("Readdir NFiles = %d \n", NFiles);

	if (errno != 0)
	  printf ("########## ERROR reading DIR, cannot get number of files, errno = %d\n", errno);

	if (NFiles > 0 && errno == 0) {
	    Files = new char *[NFiles];
	    memset(Files, 0, NFiles*(sizeof(char*)));
	    rewinddir (dir);
	    int cnt = 0;
	    errno = 0;
	    for (dent = readdir(dir); errno == EINTR || dent != NULL; dent = readdir(dir)) {
	      if (errno == EINTR) 
		{
		  //		  printf ("########## readdir aborted, retrying \n");
		  errno = 0;
		  continue;
		}
              else if (errno != 0)
                 break;

	       if (dent->d_name != NULL && cnt < NFiles) {
		  int len = strlen (dent->d_name);
		  Files[cnt] = new char[len + 1];
		  strcpy (Files[cnt], dent->d_name);
		  cnt++;
	       }
	    }
	}

	if (errno != 0)
	  printf ("########## ERROR reading DIR, cannot get file names, errno = %d\n", errno);

	closedir (dir);
    }
}

int ev_DirCache::
NumFiles () const
{
    return NFiles;
}

const char *ev_DirCache::
GetFile (int fnum) const
{
    if ((fnum >= 0) && (fnum < NFiles))
	return Files[fnum];
    return NULL;
}


/* ***************************************************************************** */

class ev_DirPool {
    public:
	ev_DirPool ();
	~ev_DirPool ();

	ev_DirCache *FindCache (const char *dirname);
        int AddCache (ev_DirCache *cache);
        void ClearCache();
    private:
	int NCaches;
 	ev_DirCache **Caches;

	ev_DirPool (const ev_DirPool &);
	ev_DirPool &operator = (const ev_DirPool &);
};

ev_DirPool::
ev_DirPool () : NCaches (0), Caches (NULL)
{
}

ev_DirPool::
~ev_DirPool ()
{
  ClearCache();
}

void ev_DirPool::
ClearCache()
{
    for (int ii = 0; ii < NCaches; ii++) {
	if (Caches[ii] != NULL) {
	    delete Caches[ii];
	    Caches[ii] = NULL;
	}
    }
    if (Caches != NULL) {
	delete[] Caches;
	Caches = NULL;
    }
    NCaches = 0;
}

ev_DirCache *ev_DirPool::
FindCache (const char *dirname)
{
    if (dirname != NULL) {
    	for (int ii = 0; ii < NCaches; ii++) {
	    if ((Caches[ii] != NULL) && (strcmp (dirname, Caches[ii] -> GetDirName ()) == 0))
		return Caches[ii];
	}
    }
    return NULL;
}

int ev_DirPool::
AddCache (ev_DirCache *cache)
{
    if ((Caches == NULL) || (Caches[NCaches - 1] != NULL)) {
	int next_size = NCaches + 8;
	ev_DirCache **Arr = new ev_DirCache *[next_size];
	int ii = 0;
	for ( ii = 0; ii < NCaches; ii++)
	    Arr[ii] = Caches[ii];
	for (ii = NCaches; ii < next_size; ii++)
	    Arr[ii] = NULL;
	delete[] Caches;
	Caches = Arr;
	NCaches = next_size;
    }
    for (int ii = NCaches - 1; ii >= 0; ii--) {
	if (Caches[ii] != NULL) {
	    Caches[ii + 1] = cache;
	    return ii;
	}
    }
    Caches[0] = cache;
    return 0;
}

static ev_DirPool evDirPool;

void ev_clear_file_cache()

{
  evDirPool.ClearCache();
}

static void find_file_in_cache(char* fname, char* dir_name, char**list, int& size)
{

    if ((dir_name != NULL) && (fname != NULL)) {
    	ev_DirCache *cache = evDirPool.FindCache (dir_name);
    	if (cache == NULL) {
	    cache = new ev_DirCache ();
	    cache -> SetDirName (dir_name);
	    cache -> ReadDir ();
	    evDirPool.AddCache (cache);
	}
	int nfiles = cache -> NumFiles ();
	for (int ii = 0; ii < nfiles; ii++) {
            const char *fp = cache->GetFile(ii);
	    if (fp && (strcmp(fname, fp) == 0)) {
//	    if (ev_string_match(fname, (char *) cache -> GetFile (ii))) {
		struct stat file_status;
		int lsize = strlen (fname) + cache -> GetDirLen () + 2;
		char *ptr = (char*)malloc(lsize + 1);
		strcpy(ptr, dir_name);
		strcat(ptr, "/");
		strcat(ptr, fname);
		if (stat (ptr, &file_status) != -1) {
		    if (*list == NULL) {
			size = lsize;
			*list = (char*)malloc(size + 1);
			tr_assert(*list != NULL);
			char *temp = *list;
			strcpy(temp, ptr);
			*(temp + size) = '\0';
		    } else {
			*list = (char*)realloc(*list, size + lsize + 1);
			tr_assert(*list != NULL);
			char *temp = *list + size;
			size += lsize;
			strcpy(temp, ptr);
			*(*list + size) = '\0';
		   }
		}
		free (ptr);
	    }
	}
    }
}


/* ***************************************************************************** */

static int
have_a_path(char* str)
{
	if (str != (char *) NULL) {
		while( *str != '\0') {
			if (*str == '/') {
				return(1);
			}
			str++;
		}
	}
	return(0);
}

char *
parse_nxtword(const char **str)
{
	int cnt = 0;
	if (str != NULL) {
		if (*str != NULL) {
			for(cnt = 0; cnt < MAX_FILE_NAME && (**str != '\0' && **str != '/'); cnt++) {
				nxtword[cnt] = *((*str)++);
			}
		}
	}
	nxtword[cnt] = '\0';
	return(&(nxtword[0]));
}


static void
find_file_in_dir(char* str, char**temp_dir_name, char**list, int& size, int recursive, bool allow_cache = true)
{
	struct dirent *dent;
	char *temp,*dir_name;
	dir_name = (*temp_dir_name);
	
	DIR *dir;

	if (dir_name == (char *) NULL || str == (char *) NULL) {
		return;
	}

	TR_DEBUG5(GET_FILE_LIST, BIT_3, 0, "find_file_in_dir(%s,%s,%s,%08x,%d)",str,dir_name,list,&size,recursive);

	if(strlen(dir_name) == 0) {
	    if( dir_name ) {
		free( dir_name );
		(*temp_dir_name) = NULL;
	    }
	   
	    dir_name = (char*)malloc(4);
	    tr_assert(dir_name != NULL);
	    (*temp_dir_name) = dir_name;
	    strcpy(dir_name,".\0");
	}

    if (!allow_cache)
    {
        ev_DirCache *cache = evDirPool.FindCache(dir_name);
    	if (cache != NULL) {
            cache->ReadDir(); //re-cache the directory.
        }
    }
	if (recursive == 0) {
		find_file_in_cache (str, dir_name, list, size);
		return;
	}


	if ((dir = opendir(dir_name)) == (DIR *) NULL) {
		return;
	} else {	

            struct dirent *dent = NULL;
            errno = 0;
        	for (dent = readdir(dir); errno == EINTR || dent != NULL; dent = readdir(dir)){
		        if (errno == EINTR) {
		//		printf ("########## readdir aborted, retrying \n");
			        errno = 0;
		                continue;
			}
                        else if (errno != 0)
                            break;

			TR_DEBUG1(GET_FILE_LIST, BIT_3, 0, "find_file_in_dir: Got entry %s",dent->d_name);
			if (ev_string_match(str,dent->d_name)) {
				struct stat file_status;
				size = strlen(dent->d_name)+strlen(dir_name)+2;
				char *ptr = (char*)malloc(size + 1);
				strcpy(ptr,dir_name);
				strcat(ptr,"/");
				strcat(ptr,dent->d_name);
				if (stat(ptr, &file_status) != -1) {
					if (*list == NULL) {
						size = strlen(dent->d_name)+strlen(dir_name)+2;
						*list = (char*)malloc(size + 1);
						tr_assert(*list != NULL);
						temp = *list;
						strcpy(temp,ptr);
						*(temp + size) = '\0';
					} else {
						*list = (char*)realloc(*list, size + strlen(dent->d_name)+strlen(dir_name)+2+1);
						tr_assert(*list != NULL);
						temp = *list + size ;
						size = size + strlen(dent->d_name)+strlen(dir_name)+2;
						strcpy(temp,ptr);
						*(*list + size) = '\0';
					}
					free(ptr);
				}
			}
			if (recursive && (strcmp(dent->d_name, ".") && strcmp(dent->d_name, ".."))) {
				temp = (char*)malloc(strlen(dent->d_name)+strlen(dir_name)+2);
				tr_assert(temp != NULL);
				strcpy(temp,dir_name);
				strcat(temp,"/\0");
				strcat(temp,dent->d_name);
				find_file_in_dir(str,&temp,list,size,recursive);
				free(temp);
		        }
		}
	}
        closedir (dir);
}



	
	
			
static
char *
parse_fullname(const char *str)
{
	int cnt = 0;
	char *tmp;
	char *env;

	char buf_passw[1024];
	//int rc;
	struct passwd password;
	struct passwd *pw;

	if (str != (char *) NULL) {
		for(cnt = 0; cnt < MAX_FILE_NAME && (*str != '\0') ; ) {
			switch(*str) {
				case '~'	:
					str++;
					tmp = parse_nxtword(&str);
					if (tmp[0] == '\0') {
					    /* string is of the form ~/... */
					    char * env_string = getenv("HOME");
					    EV_ASSERT0(env_string != NULL, "Environment variable HOME was not found.");
					    strncpy(&(fullname[cnt]), env_string, MAX_FILE_NAME+1);
					    cnt = cnt + strlen(env_string);
					}
					else
					{
						/*rc =*/ getpwnam_r(tmp, &password, buf_passw, 1024, &pw);
						if (pw != (struct passwd *) NULL) {
						strcpy(&(fullname[cnt]),pw->pw_dir);
						cnt = cnt + strlen(pw->pw_dir);
					}
					}
					break;
				case '$'	:
					str++;
					tmp = parse_nxtword(&str);
					if ((env = getenv(tmp)) != (char *) NULL) {
						strncpy(&(fullname[cnt]),env, MAX_FILE_NAME+1);
						cnt = cnt + strlen(env);
					}
					break;
				default	:
					fullname[cnt++] = *(str++);
					break;
			}
		}
	}
	fullname[cnt] = '\0';	
        return(&(fullname[0]));
}


/* ev_get_file_list - 
 * 	searches all colon separated directories in 'path' for filenames matching
 *	the pattern in 'str' and returns the pointer to a string of null terminated 
 *	strings, that is terminated by a 0 lenght string. If no filenames are found, 
 *	then a NULL is returned.  All filenames will contain their full path. 

 *	If the recursive flag is set to TRUE, then sub-directories will be searched also.

// Because find_file_in_dir() returns 0 to n strings, each is NULL terminated,
// ev_get_file_list() will always returns the first string.  So, free the
// string allocated by find_file_in_dir().
// This function will use EV_Buffer::Submit() to store the string so that the user
// don't have to remember to recycle the memory -- RST, LTX03262, purifying
 */
const char *
ev_get_file_list(const char* str, const char* path, int recursive, bool allow_cache)
{
	char *dir_name;
	char *temp_path;
	char *p_ptr;
	char *filename;
	char *pathname = 0;
	char *fullpath;
	char *list = (char *) 0;
	int size = 0;
	int tmp;

	TR_DEBUG3(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list(%08x,%08x,%d)",str,path,recursive);

	if (str == NULL || path == NULL) {
		TR_DEBUG0(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list: return NULL");
		return(NULL);
	}
	TR_DEBUG3(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list(%s,%s,%d)",str,path,recursive);
	filename = parse_fullname(str);
	if (have_a_path(filename)) {
		TR_DEBUG1(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list: filename = %s\n",filename);
		tmp = strlen(filename) - 1;
		for(;tmp >= 0; tmp--) {
			if (filename[tmp] == '/') {
				pathname = (char*)malloc(tmp+2);
				tr_assert(pathname != NULL);
				if (filename[0] != '/' && filename[0] != '.') {
					strcpy(pathname,"/\0");
				} else pathname[0] = '\0';
				strncat(pathname,filename,tmp);
				pathname[tmp+1] = '\0';
				filename = &(filename[tmp+1]);
				break;
			}
		}
		if (tmp < 0) {
			pathname = (char*)malloc(4);
			tr_assert(pathname != NULL);
			strcpy(pathname,"\0");
		}
	} else {
		pathname = (char*)malloc(4);
		tr_assert(pathname != NULL);
		strcpy(pathname,"\0");
	}
	temp_path = (char*)malloc(strlen(path) + 1);
	tr_assert(temp_path != NULL);
	strcpy(temp_path, path);
	dir_name = temp_path;
	p_ptr = temp_path;

	while((p_ptr = strchr(dir_name, ':')) != NULL) {
		*p_ptr = '\0';
		TR_DEBUG2(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list: looking in :%s:(0x%08x)",dir_name,dir_name);
		fullpath = (char*)malloc(strlen(dir_name) + strlen(pathname) + 1);
		tr_assert(fullpath != NULL);
		strcpy(fullpath, dir_name);
		strcat(fullpath, pathname);
		find_file_in_dir(filename, &fullpath, &list, size, recursive, allow_cache);
		free(fullpath);
		dir_name = ++p_ptr;
	}
	TR_DEBUG3(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list:II: looking in :%s:(0x%08x) list = :%s:",dir_name,dir_name,list);
	fullpath = (char*)malloc(strlen(dir_name) + strlen(pathname) + 1);
	tr_assert(fullpath != NULL);
	strcpy(fullpath, dir_name);
	strcat(fullpath, pathname);
	find_file_in_dir(filename, &fullpath, &list, size, recursive, allow_cache);
	free(fullpath);
	free(temp_path);
	if (pathname) {
		free(pathname);
	}
	TR_DEBUG2(GET_FILE_LIST, BIT_3, 0, "ev_get_file_list: returning (%08x) of size %d",list,size);

   const char* result = 0;
   if( list )
   {
      result = EV_Buffer::Submit( list );
      free( list );
   }

   return result;
}


/*----------------------------------------------------------------------------------------------------
	StripSpaces
----------------------------------------------------------------------------------------------------*/
void
StripSpaces(const char *old_name,  char*new_name)
{
	if (old_name != NULL) {
	    boolean done = FALSE;
	    int len = strlen (old_name) + 1;
	    int ii = 0;
	    int jj = 0;
	    done = FALSE;
	    while ((ii < len) && (!done)) {
	      if (old_name[ii] == '\0')
	        done = TRUE;
	      if (old_name[ii] != ' ')
	        new_name[jj++] = old_name[ii];
	      ii++;
	    }
	}
	else
	    new_name[0] = '\0';
} /* StripSpaces */

/*
 *	this routine parses the path and tries to find the file. If file not found and
 *	looking for file in "write" mode, the flattened path is returned
 */
const char *
PathGetFile(char *parsed_path, char *stripped_path, char *stripped_name, boolean read_mode, bool allow_cache)
{
const char *rval;
	strcat(parsed_path, stripped_path);
	rval = parse_fullname(parsed_path);
        if ((stripped_name == NULL) || (stripped_name[0] == '\0')) {
	  if (read_mode)
	    {
	      DIR *dir = opendir(rval);
	      if (dir == NULL)
                return NULL;
	      closedir (dir);
	    }
	  return EV_Buffer::Submit (rval);           /* Just used to resolve the path */
        }
	char *complete_path = new char[strlen(rval) + 1];
	strcpy(complete_path, rval);
	rval = ev_get_file_list(stripped_name, complete_path, 0, allow_cache);
	if ((rval == NULL) && (read_mode == FALSE)) {
            /* for write mode, look for "path/." which assures the directory exists and then
               add the file name to it. */
            const char *dir_path  = ev_get_file_list(".",complete_path, 0, allow_cache);
            if (dir_path != NULL) {
                int path_len = strlen(dir_path) - 1;	//account for "."
                int name_len = strlen (stripped_name);
                char *buff = new char [path_len + name_len + 1];
                strncpy(buff, dir_path, path_len);
                sprintf(&buff[path_len], "%s", stripped_name);
                rval = EV_Buffer::Submit(buff);
                delete [] buff;
            }
	} /* (rval == NULL) && (read_mode = FALSE) */
        delete [] complete_path;
        return rval;
}
/*----------------------------------------------------------------------------------------------------
	ResolveObjectFile
----------------------------------------------------------------------------------------------------*/
const char *
ResolveObjectFile(const char *name, const char *path, boolean read_mode, const char *default_path, bool allow_cache)
{
/*
 *	This routine takes a file name and a path and returns a pointer to the fully qualified
 *	file name if the file is found in the provided path. If the file is not found and "read"
 *	mode is requested, a NULL is returned. If "write" mode is requested, a full name is formed
 *	by taking the path (if a search path is given, the first path is taken) and concatenating
 *	it with the file name. In case of relative paths, default_path is used if it is given.
 *	Otherwise, current working directory of the process is used.
 *	The path can be:
 *	1) user id form e.g. ~bob, ~/, ...
 *	2) environment variable e.g. $OBJ_PATH/...
 *	3) absolute path e.g. /net/disk2/...
 *	4) relative path e.g. ../project/..., my_project/...
 *
 */
	/* ev_get_file_list handles ~name, $NAME. Check for ~/..., and relative paths */
	TR_DEBUG2(GET_FILE_LIST, BIT_3, 0, "Enter ResolveObjectFile(name=%s, path=%s)",name,path);

	enum path_prefix_type {NONE, CWD };
	path_prefix_type path_prefix = NONE;
        int size = strlen( name ) + 1;
	char *stripped_name = new char [size];
        memset( stripped_name, 0, sizeof( char ) * size );
	StripSpaces(name, stripped_name);
        size = strlen( path ) + 1;
        char *stripped_path = new char [size];
        memset( stripped_path, 0, sizeof( char ) * size );
	StripSpaces(path, stripped_path);
	int end_index = 0;			/* end of first part */
	for (; (end_index < strlen(stripped_path) && ((stripped_path[end_index] != '\0') && (stripped_path[end_index] != '/'))); end_index++) 
	  /* noop */ ; 
	if (end_index > 0) {
	  if   ((strncmp(&stripped_path[0], "..", end_index) == 0) || (strncmp(&stripped_path[0], ".", end_index) == 0))
	            /* is of the form ../project/..., get current working directory. */
	            path_prefix = CWD;
	  else   if ((stripped_path[0] != '~') && (stripped_path[0] != '$')) 
	             /* is of the form my_project/..., get current working directory. */
	             path_prefix = CWD;
	}

	char *parsed_path;
	const char *rval = NULL;
	if (path_prefix == CWD) {
	    /* adjust end_index */
	    end_index = 0;
	    /* get current working directory. */
	    // If default_path is specified search for the required filename in that directory only,
	    // If default_path is not specified, search in current working directory for the required file.
	    if ((default_path != NULL) && (default_path[0] != '\0')) {
	        rval = default_path;
	        parsed_path = new char [strlen(rval) + strlen (stripped_path) + 2];
	        strcpy(parsed_path, rval);
                strcat(parsed_path, "/");
	        rval = PathGetFile(parsed_path, &stripped_path[end_index], stripped_name, read_mode, allow_cache);
	    }
            else {
	        /* there was no default path or did not find it yet */
	        rval = getcwd(cwd, PATH_MAX);
	        
		EV_ASSERT0(rval != NULL, "getwd system call returned NULL");
	        parsed_path = new char [strlen(rval) + strlen (stripped_path) + 2];
	        strcpy(parsed_path, rval);
	        strcat(parsed_path, "/");
	        rval = PathGetFile(parsed_path, &stripped_path[end_index], stripped_name, read_mode, allow_cache);
	    }
	}
	else {
	    /* else copy the path as is */
	    parsed_path = new char[strlen(stripped_path) + 1];
	    parsed_path[0] = '\0';
	    end_index = 0;
	    rval = PathGetFile(parsed_path, &stripped_path[end_index], stripped_name, read_mode, allow_cache);
	}
	delete [] parsed_path;
	delete [] stripped_name;
	delete [] stripped_path;
	TR_DEBUG1(GET_FILE_LIST, BIT_3, 0, "Exit ResolveObjectFile( ):%s",rval);
	return rval;
	
} /* ResolveObjectFile */
