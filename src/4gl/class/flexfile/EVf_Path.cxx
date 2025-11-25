
/*
     Module:  EVf_Path.cxx
     Author:  Ed McLaughlin
       Date:  Jan. 1992
    Purpose:  Provides method code for class EVf_Path.
              See dev/EV_FlexPath.h for specification.

    History:  3/8/94 CEM modified to use ResolveObjectFile().
    */

#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <EV_FlexFile.h>
#include <signal.h>
#include <unistd.h>
#include <ev_ns.hxx>

#include "encryption/EncryptionInterface.h"

using namespace stgcore;

#define MAX_BUF_SIZE 2000

/*  Local data used by OpenFile()  */

static int Open_for_read = 2;
static int Open_for_write = 1;

/* static enum IO_modes { Open_for_read = 2, Open_for_write = 1}; */ 

static const char *rm_command = "rm -f ";
static const char *lock_extension = ".LOCK";

/* -------------------------------------------------------------------------- */
/*
    Constructor initializes all variables.
    The "." are put into heap so there is always something to Zap().
*/
EVf_Path::EVf_Path ():
  path_name(NULL),
  file_name (NULL),
  full_path_name (NULL),
  lock_file_cmd (NULL),
  open_mode (EVf_NotOpened),
  lock_flag (0),
  fp()

{
};

/* -------------------------------------------------------------------------- */
/*
    Destructor removes all allocated strings.
*/
EVf_Path::~EVf_Path ()
{
    delete [] file_name;
    delete [] path_name;
    delete [] full_path_name;
    delete [] lock_file_cmd;
};


/* -------------------------------------------------------------------------- */
/*
    Save the Unix path string p. 
*/
void EVf_Path::SetPath (const char *p)
{
    delete[] path_name;
    
    if (p && strlen(p) > 0)
    {
        path_name = new char[strlen(p)+1];
        strcpy(path_name, p);
    }
}

/* -------------------------------------------------------------------------- */

void EVf_Path::SetLockFileMode ()
{
    lock_flag = 1;
}

/* -------------------------------------------------------------------------- */
/*
    Combine the path, a "/", the file name and . suffix. Then open the file and
    return the handle.
    A .LOCK file is written/updated if the lock_flag has be set TRUE.
    The lock file contains an integer 1 if a user is writting it. No other
    users can access the file (e.g. we return a NULL) if LOCKed for writting.
    The lock file contains a 2 or more if users are reading. The count goes up
    one for each reader and goes back down as each user calls CloseFile().
    If there are any readers all writers are blocked (NULL returned.)
*/

#if !defined (STAND_ALONE)
static char evF_filebuf[32768];
extern int ev_i_am_object_mgr;
#endif

std::shared_ptr<std::iostream> EVf_Path::OpenFile (int mode, const char *fn, const char *suffix)
{
    std::map<int, std::ios::openmode> streamMode;
    streamMode[EVf_Create] = std::ios::out | std::ios::in | std::fstream::binary | std::fstream::trunc;
    streamMode[EVf_Update] = std::fstream::out | std::fstream::in | std::fstream::binary;
    streamMode[EVf_ReadOnly] = std::fstream::in | std::fstream::binary;

    open_mode = mode;
    int read_mode = (mode == EVf_ReadOnly) ? TRUE : FALSE ;

    delete[] file_name;
    int file_name_len = strlen(fn);
    file_name = new char[file_name_len+1];
    strcpy (file_name, fn);
    
    // create the full pathname string and then open the file.
    
    delete[]  full_path_name;
    int path_name_len = 0;
    if (path_name != NULL)
        path_name_len = strlen(path_name);
    
    int full_path_name_len = path_name_len + file_name_len + strlen(suffix) + 2; // 1 extra for a slash if needed.
    full_path_name = new char[full_path_name_len];
    full_path_name[0] = '\0';
    if (path_name_len > 0)
    {
        strcpy (full_path_name, path_name);
        if (path_name[path_name_len -1] != '/')
            strcat (full_path_name, "/");
        else
            full_path_name_len--;
    }
    strcat(full_path_name, file_name);
    if (suffix != NULL)
        strcat(full_path_name, suffix);


    /* lock_flag is TRUE if the user want to use the lock file mechinism  */

    if (lock_flag)
    {
        delete[] lock_file_cmd;
        lock_file_cmd = NULL;
        
        /*  build a command of the form:  "rm /path/stuff/file.ext.LOCK"  */
        /*  Note that the file name (path part) starts at lock_file_cmd[6]  */
        
        lock_file_cmd = new char[strlen (rm_command) + full_path_name_len +
                                strlen (lock_extension) + 1];

        strcpy (lock_file_cmd, rm_command);
        strcat (lock_file_cmd, full_path_name);
        strcat (lock_file_cmd, lock_extension);
        
        std::fstream lfp;
        lfp.open((char*)&lock_file_cmd[6], std::fstream::in | std::fstream::out | std::fstream::binary); 
        
        int lock_value = 0;
        
        if (lfp.is_open())
        {

            /* There is already a lock_file. Check for write conflict.  */
            
            lfp.read ((char *) &lock_value, sizeof (int));
            if ((read_mode == FALSE) || (lock_value == Open_for_write))
            {
                lfp.close();
                return NULL;        // open for write already
            }

            // open for read, update the number of readers.
            lfp.seekg(0, std::fstream::beg);          /* rewind  */
            lock_value++;               /* add one for another reader of the file.  */
            lfp.write ((char *) &lock_value, sizeof (int));
            lfp.close ();
        }
        else
        {

            /* No lock file exists.  Make one.  */
            
            lfp.open(&lock_file_cmd[6], std::fstream::out | std::fstream::binary); 
            if (!lfp)
            {
            
                /* Error if we can't write files in the directory. Note: this
                * convention could be a problem if the users file has write
                * privlege, but the rest of the directory is read only. */
            
                if ( read_mode == FALSE)
                {
                    delete[] lock_file_cmd;
                    lock_file_cmd = NULL;
                    return NULL;       /* Error. can't write in dir to make lock
                                       * file.  */
                }
            }
            else
            {

                /* Set the lock file to show the read/write usage of the file.  */
            
                if (read_mode == FALSE)
                    lock_value = Open_for_write;
                else
                    lock_value = Open_for_read;
                lfp.write ((char *) &lock_value, sizeof (int));
                lfp.close (); // close the lock file.
            }
        }
    }

    try {
        auto ptr = Encryption::CreateIOStream(full_path_name, streamMode[mode], Encryption::StreamKey::Program);
        fp.reset(ptr.release());
    }
    catch (...)   {
        fp.reset();
    }

    return fp;

};

/* -------------------------------------------------------------------------- */
/*
    This method closes the file if opened. It also removes any lock file created
    by this object.
*/
void EVf_Path::CloseFile ()
{
    if (fp == NULL) {
        return;
    }

    if (lock_flag) {
        int lock_value = 99;
        std::fstream lfp;
        lfp.open(&lock_file_cmd[6], std::fstream::in | std::fstream::out | std::fstream::binary); 
        if (lfp.is_open()) {  // Check for a lock file present

            lfp.read ((char *) &lock_value, sizeof (int));

            /*  Update the LOCK file count  */

            if (lock_value > Open_for_read) {
                
                /*  2 or more readers.  Decrament the count by 1.  */

                lock_value--;
                lfp.seekp (0, std::fstream::beg);               /* rewind  */
                lfp.write ((char *) &lock_value, sizeof (int));
                lfp.close();
            }
            else {

                lfp.close();
                /*  1 reader. On last reader remove the LOCK file  */               

                unlink( &lock_file_cmd[6] ); // delete the file.

                delete[] lock_file_cmd;
                lock_file_cmd = NULL;
            }
        }
    }

    fp.reset();
};

/* -------------------------------------------------------------------------- */

void EVf_Path::DebugDump (FILE * ds, int  /*  indent  */) const
{
    fprintf (ds, "\n%s%s::DebugDump()\n", EV_NS(" "), EV_NS(Id ()));
    fprintf (ds, "%s  this           : %0*tx\n", EV_NS(" "), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting
    fprintf (ds, "%s  path_name      : =>%s<=\n", EV_NS(" "), EV_NS(path_name));
    fprintf (ds, "%s  full_path_name : =>%s<=\n", EV_NS(" "), EV_NS(full_path_name));
    fprintf (ds, "%s  file_name      : =>%s<=\n", EV_NS(" "), EV_NS(file_name));
    fprintf (ds, "%s  lock_file_cmd: =>%s<=\n", EV_NS(" "), EV_NS(lock_file_cmd));
    fprintf (ds, "%s  lock_flag: %d ", EV_NS(" "), lock_flag);
    if (lock_flag)
        fprintf (ds, " <=> TRUE\n");
    else
        fprintf (ds, " <=> FALSE\n");
    fprintf (ds, "%s    open_mode: =>%d<=\n", EV_NS(" "), open_mode);
    fprintf (ds, "\n");
}







