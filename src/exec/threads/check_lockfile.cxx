//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// check_lockfile.cxx  --  
//
// This file include functions that create a separate thread to check
// which file pointer (FILE *) is locked if any
//////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <pthread.h>

//this is the entry point function of a thread
//it tells which (FILE *) is currently locked by some other thread
//Note: this function is intentionally kept simple (e.g. no I/O at
//all, no complicated stuff)
//
//Note: this thread is really very simple, so we can consider using a
//smaller stack size to reduce memory overhead
#ifdef __cplusplus
extern "C"
{
#endif
static void *check_filelock(void */*arg*/)
{
    FILE *file = NULL;
    int i = 0;
    //_NFILE (20) is defined in stdio.h, it is the number initially setup for the
    //number of I/O streams, it is not the max number of open files per process,
    //which is defined as 64 in Solaris 7. But here 20 is big enough, we should not
    //expect to open so many files

    //from getdtablesize manual page:
    /* The getdtablesize() function returns the current soft  limit
       as   if  obtained  from  a  call  to  getrlimit()  with  the
       RLIMIT_NOFILE option.
       
       There is no direct relationship between the  value  returned
       by getdtablesize() and OPEN_MAX defined in <limits.h>.

       Each process has a file descriptor table which is guaranteed
       to  have  at  least 20 slots.

       Ideally we probably should check OPEN_MAX (defined in limits.h) first;
       if it is not set, then check sysconf(_SC_OPEN_MAX), if that is not set,
       then use _NFILE. (see W. Richard Stevens Advanced Programming in the UNIX Environment prog 2.3)
    */
#ifndef LINUX
    for (i = 0; i < _NFILE; i++)
    {
#if defined(__STDC__)
        file = &__iob[i];
#else
        file = &_iob[i];
#endif
        //file->_base tells if this file has ever opened it's buffer (for read/write)
        if (!file->_base)
        {
            continue;
        }
        //is it locked before
        int locked = ftrylockfile(file);
        if (locked == 0) //no
            funlockfile(file); //unlock the lock from ftrylockfile
        else
        {
            //normally only one file can possibly be locked
            //locked_file is file;
            break;
        }
    }
    //use the locked file as exit status so when the other thread join this
    //thread, it will get this exit status, which is the file
    return ((i == _NFILE) ? NULL : (void *)file);

#else
    return ((void *)file);
#endif
}

#ifdef __cplusplus
}
#endif
//this is a wrapper to create a thread with the above entry point function, let
//the thread run and then wait for it to finish, which will tell if "locked_file"
//has a valid FILE *, if so, it will check if the thread itself has the lock, if
//so, it will unlock it.
//This function is meant to be called from a signal handler that handle synchronous
//signals where it may happen inside an I/O call and which can leave a FILE * locked
//and prevent other threads from doing I/O on the file, which usually leads to deadlock
void process_filelock()
{
    pthread_t tc;
    FILE *file = NULL;
    pthread_create(&tc, NULL, check_filelock, NULL);
    pthread_join(tc, (void **)&file);

    //test the file
    if (file)
    {
        //need to make sure I'm (this calling thread) is the actual holder of the lock
        if (ftrylockfile(file) == 0)
        {
            //yes, I'm the holder, unlock it first to undo the ftrylockfile we just did
            funlockfile(file);

            //probably we should flush the file and close it??
            if (fileno(file) > 0)
                fflush(file);

            //don't close it, it may be a global resource used in the process
            //if (fileno(file) > 2)
            //    fclose(file);

            //release the lock we orignal hold
            funlockfile(file);
        }
        //otherwise we are not the owner of the lock, some other thread should do the job. But
        //this is normally not a problem since whoever calls this signal handler should release
        //the lock it holds if any
    }

    //otherwise there's no file locked, we are lucky!
}
            

//
// Local Variables:
// c-file-style: "envision"
// End:
//

