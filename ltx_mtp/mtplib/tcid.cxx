 
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tcid.cxx

	Created: Jim Panopulos, Feb 17, 1998

	Purpose: Distribute tcid's for session processes. 

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to whoever may maintain this>

	Tcid allocation scheme:

        When envif sarts up, it will check if 1st tcid (31) is not being used.
        If that tcid is not used, then envif will use it and allocate shared
        memory.  If that tcid is used, then envif will try the next tcid and
        so on until it finds a tcid that is not in use and then allocate shared
        memory.


     Revision History:
     ~~~~~~~~~~~~~~~~~
     00-03-10  jhj     LTXun07690: Removed dependency on the existence of the
                       tcid_exceptions database in initializing tcids.
     00-02-29  jhj     LTXun07690: Moved tcid.cxx from /vobs/src/rtm to allow
                       both Cadence and Envision to get tcids.

 ***************************************************************************/

#include <stdlib.h>
#include <string.h>

#ifdef LINUX_TARGET
#include <fcntl.h>
#include <sys/file.h>
#else
#include <ndbm.h>
#endif

#include <sys/shm.h>
#include <sys/sem.h>
#include "mtplib/mtp_boolean.h"
#include "mtplib/tcid.hxx"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <cstdio>
#include <linux/limits.h>

typedef struct tcid_exceptions_type {
    int   min;
    int   max;
    struct tcid_exceptions_type *next;
} TCID_REC;
 
typedef struct tcid_exceptions_list {
    TCID_REC *head;
    TCID_REC *tail;
}TCID_REC_LIST;
 
#ifdef LINUX_TARGET
#endif

boolean tcid_debug = FALSE;  // A flag to turn debug messages on.  Initially off.
TCID_REC_LIST tcid_exceptions_list = { NULL, NULL };  // a list of tcids not to allocate to user
char tcid_exceptions[PATH_MAX] = "";  // tcid exceptions yp database file name
int tcidLockFilePtr = -1;  // tcid lock mode for 2 headed operation.


/*************************************************************************
initTcidLockFile is used to create a lock so only one process can get a 
tcid at a time.  This became a problme with two headed systems in that
both envif's were getting the same tcid.
Now this lock will allow only one process to continue and others are blocked
until the lock is released.
*************************************************************************/
void initTcidLockFile()
{
  char filename[PATH_MAX];
  
  sprintf(filename,"/tmp/tcidLockFile");
  int orig_mask = umask(0);  //open mask so file can be opened to the world.
  if ((tcidLockFilePtr = open(filename, O_RDWR | O_CREAT, 0666)) == -1) { 
    perror(filename);
    fprintf(stderr, "Error initTcidLockFile open failed\n");
  }
  umask(orig_mask); // restore the old mask
  
#ifndef LINUX_TARGET
  //now create lock to block until file is closed.
  flock_t lock;
#else
  struct flock lock;
#endif
  memset( &lock, 0, sizeof( lock ));
  lock.l_whence = 0;
  lock.l_len = 0;
  lock.l_start = 0;
  lock.l_type = F_WRLCK;
  
#ifndef LINUX_TARGET
  if ((fcntl(tcidLockFilePtr, F_SETLKW, lock)) == -1) {
#else
  if ((fcntl(tcidLockFilePtr, F_SETLKW, &lock)) == -1) {
#endif
    perror(filename);
    fprintf(stderr, "Error initTcidLockFile fcntl failed\n");
   }
}


/**************************************************************************
This function rmoveds the tcid lock.  The file remains because another process
might be waiting on the lock.
**************************************************************************/
void closeTcidLockFile()
{
  if(tcidLockFilePtr != -1)
    close(tcidLockFilePtr);
  tcidLockFilePtr = -1;
}


///////////////////////////////////////////////////////////////////////////
//  initTcidManagement()
//  initializes exception variables, checks if in debug mode.
////////////////////////////////////////////////////////////////////////////
void initTcidManagement()
{

  if (getenv("EV_DEBUG_TCID") != NULL) tcid_debug = TRUE;  // set debug on
  else tcid_debug = FALSE;

  tcid_exceptions_list.head = NULL;
  tcid_exceptions_list.tail = NULL;
}

void clearTcidManagement( void )
{
   TCID_REC* head = tcid_exceptions_list.head;
   while( head )
   {
      TCID_REC* killed = head;
      head             = head->next;
      if( killed ) free( killed );
   }

   tcid_exceptions_list.head = NULL;
   tcid_exceptions_list.tail = NULL;
} // clearTcidManageMent


///////////////////////////////////////////////////////////////////////////
//  malloc_fail() - a error exit code for malloc() fail
//                  This call will exit the program.
///////////////////////////////////////////////////////////////////////////
void 
malloc_fail(const char *file, int line)
{
    perror("malloc");
    fprintf(stderr,"ev_cm:file=%s,line=%d, malloc() failed, cm exit.\n", 
            file,line);
    exit(1);
}

///////////////////////////////////////////////////////////////////////////
//  add_tcid_exceptions() - build tcid_exceptions list
///////////////////////////////////////////////////////////////////////////
void 
add_tcid_exceptions(int min, int max)
{
    TCID_REC *p;
    int tmp;

    if (tcid_debug) fprintf(stderr,"Enter add_tcid_exceptions(%d,%d)\n",min,max);
    if ((max != -1) && (min > max)) {
       tmp = min;
       min = max;
       max = tmp;
    }
    p = (TCID_REC *)malloc(sizeof(TCID_REC));
    if (p == NULL) malloc_fail(__FILE__,__LINE__);
    p->min = min;
    p->max = max;
    p->next = NULL;
    if (tcid_exceptions_list.head == NULL)  {
        tcid_exceptions_list.head = p;
        tcid_exceptions_list.tail = p;
    }
    else  {
        tcid_exceptions_list.tail->next = p;
        tcid_exceptions_list.tail = p;
    }
    if (tcid_debug) fprintf(stderr,"End add_tcid_exceptions()\n");
}


//////////////////////////////////////////////////////////////////////////
//  dump_tcid_exceptions() - dump tcid exceptions list.
///////////////////////////////////////////////////////////////////////////
void 
dump_tcid_exceptions()
{
    TCID_REC *p;

    fprintf(stderr,"\ntcid_exceptions:\n");
    if (tcid_exceptions_list.head == NULL) {
        fprintf(stderr,"End dump_tcid_exceptions(),empty tcid_exceptions list\n");
        return;
    }
    p = tcid_exceptions_list.head;
    while (p != NULL)  {
      fprintf(stderr,"    TCID min=%d,   max=%d\n",p->min,p->max);
      p = p->next;
    }

    fprintf(stderr,"end tcid_exceptions\n");
}


//////////////////////////////////////////////////////////////////////////
//  load_tcid_exceptions() - load unusable tcids.  
//  The first number is the tpa hw semaphore key, second is the simulation
//  tpa semaphore key, 8 numbers after the second number is reserved for
//  tpa downloaders. 
///////////////////////////////////////////////////////////////////////////
void 
load_tcid_exceptions()
{
    add_tcid_exceptions(0,-1); // 0 is the default exception
    if (tcid_debug) dump_tcid_exceptions(); 
    if (tcid_debug) fprintf(stderr,"ev_cm:End load_tcid_exceptions()\n");
}


///////////////////////////////////////////////////////////////////////////
//  openTcidExceptions()
//  opens the tcid exceptions file and passes along the exceptions
///////////////////////////////////////////////////////////////////////////
void openTcidExceptions()
{
  memset(tcid_exceptions,0,PATH_MAX);
  load_tcid_exceptions();

}


/**************************************************************************
   Check shared memory associated with this tcid, if it exists, return false,
   else, return true that it's a non used tcid.

   See original code at ev_cm/cm_tcid.cxx
 *************************************************************************/ 
boolean
tcid_qualify(int tcid)
{
     if(tcid_debug)fprintf(stderr, "In tcid_qualify at beginning tcid=%d\n", tcid);
     if (tcid == 0) return FALSE;
     int key = EVX_GET_BASE_KEY(tcid);
     
     // check each key to see if it already in use.
     // check shmem
     for (int ii=key; ii < key+EVX_MAX_KEYS_PER_TCID; ii++) {
      if(tcid_debug) fprintf(stderr, "qualify: key=0x%x, ii=0x%x\n", key,ii);  // jp
        if (shmget(ii,0,0) != -1) { // segment already exists
          if(tcid_debug) fprintf(stderr, "segment exists\n"); // jp
           return FALSE;
        } // segment already exists
        else {
          if(tcid_debug) fprintf(stderr, "qualify ii=0x%x errno=%d\n", ii, errno);
          if (errno != 2) // don't use this key, may already be used
             return FALSE;
        }
     }
     // now check semaphores
     for (int jj=key; jj < key+EVX_MAX_KEYS_PER_TCID; jj++) {
      if(tcid_debug) fprintf(stderr, "qualify: key=0x%x, jj=0x%x\n", key,jj);  // jp
        if (semget(jj,0,0) != -1) { // segment already exists
          if(tcid_debug) fprintf(stderr, "segment exists\n"); // jp
           return FALSE;
        } // segment already exists
        else {
          if(tcid_debug) fprintf(stderr, "qualify jj=0x%x errno=%d\n", jj, errno);
          if (errno != 2) // don't use this key, may already be used
             return FALSE;

        }
     }
     return TRUE;
}

union semun { /* no endian issue */ 
   int val;
   struct semid_ds *buf;
   ushort *array;
};

// create and initialize semaphore at TCID_INIT_KEY_OFFSET.  The purpose is to
// prevent other processes from seeing that this tcid is still qualified for
// grep.
// copy code from /vobs/src/rtm/rtm.cxx tr_rtm_c::init_shm_sem()
int create_n_init_semaphore( int the_tcid )
{
   int semid = -1;
   if(( semid = semget( SHMEM_BASE( the_tcid ) + TCID_INIT_KEY_OFFSET, 1, 0 ))
      == -1 ) 
   {
      if(( semid = semget( SHMEM_BASE( the_tcid ) + TCID_INIT_KEY_OFFSET, 1,
                           0666 | IPC_CREAT )) == -1 )
      {
         fprintf( stderr, "%s %d : Can't create semaphore for tcid %d, errno "
                  "is %d\n", __FILE__, __LINE__, the_tcid, errno );
         exit( 1 );
      }

      //initialize semaphore value
      union semun s1,s2;
      s1.val = 1;   // initialize to be 1
      s2.val = 1;
      if( semctl( semid, 0, SETVAL, s1 ) == -1 )
      { 
         fprintf( stderr, "%s %d : Can't set semval for semid %d, tcid %d\n",
                  __FILE__, __LINE__, semid, the_tcid );
         perror( "semctl.1" );
         exit( 1 );
      }
      // read it back to make sure it is 1.
      int s = semctl( semid, 0, GETVAL, s2 );
      if( s == -1 )
      { 
         fprintf( stderr, "%s %d : Can't get semval for semid %d, tcid %d\n",
                  __FILE__, __LINE__, semid, the_tcid );
         perror( "semctl.2" );  // not a fatal error
      }
      else if( s != 1 )
         fprintf( stderr, "%s %d : Value of semval isn't as set, it's %d "
                  "for semid %d, tcid %d\n", __FILE__, __LINE__, s, semid,
                  the_tcid );
   }
   else
      fprintf( stderr, "%s %d : There exists a semaphore for tcid %d, semid = "
               "%d.  There shouldn't be.\n", __FILE__, __LINE__, the_tcid,
               semid );
   
   return semid;
}

// check whether the tcid is between EVX_START_TCID and the MAX tcid per
// session allowed.  If so, create semaphore, so that other processes cannot use
// this tcid because there's already a semaphore.
boolean check_tcid_in_range( int the_tcid )
{ // check again to make sure that no one has creeping in to use the tcid since
  // the last time we check.
  if( !tcid_qualify( the_tcid ))
  {
     fprintf( stderr, "tcid is not qualify any more %d\n", the_tcid );
     return FALSE;
  }

  // only allowed tcid between 30 and 129
  if(( the_tcid < EVX_START_TCID ) ||
     ( the_tcid > ( EVX_START_TCID + EVX_MAX_TCID_PER_SESSION - 1 )))
  {
     fprintf( stderr, "You have reached the maximum number of enVision session "
              "(%d) allowed.  Please shutdown another session first before "
              "starting one.\n", the_tcid );
     return FALSE;
  }
  else
  {
     if( create_n_init_semaphore( the_tcid ) != -1 )
        return TRUE;
  }
  return FALSE;
}

/*****************************************************************************
   get_tcid() : computes a usable tcid. Tcid_exceptions records the unwanted
                system key numbers. Each allocated tcid will be expanded to
                a range of 255 key numbers, these numbers are checked against
                the tcid_exceptions, if no conflict, the tcid is a good one,
                otherwise, the next number of tcid or the maximum key number
                in the conflict range plus 1 will be used as the next number
                to check. 
 ****************************************************************************/
int 
get_tcid()
{
    int minimum,maximum;
    TCID_REC *p;
    int alloc_tcid = EVX_START_TCID;

    if (tcid_debug) fprintf(stderr,"ev_cm: Enter get_tcid(),current tcid = %d\n",alloc_tcid);
    while (!tcid_qualify(alloc_tcid)) alloc_tcid++;
    if (tcid_exceptions_list.head == NULL) {
        if (tcid_debug) fprintf(stderr,"ev_cm: End get_tcid(),return %d\n",alloc_tcid);
        if( check_tcid_in_range( alloc_tcid )) return alloc_tcid;
    }
    minimum = EVX_GET_BASE_KEY(alloc_tcid);  /* sur_main expands tcid to start with tcid * 256 */ 
    maximum = EVX_GET_LAST_KEY(alloc_tcid);
    while(1)  {
        p = tcid_exceptions_list.head;
        while (p != NULL)  {
            if (p->max == -1) {
                if ( (p->min < minimum) || (p->min > maximum)) p = p->next; 
                else break;
            }
            else if ((maximum < p->min) || (minimum > p->max)) p = p->next;
            else break;
        }
        if (p == NULL)  { 
            if (tcid_debug) fprintf(stderr,"ev_cm: End get_tcid(),return new tcid %d\n",
                               alloc_tcid);
            if( check_tcid_in_range( alloc_tcid )) return alloc_tcid; 
        }
        while (!tcid_qualify(++alloc_tcid));  // loop until non used tcid is found
        alloc_tcid = (EVX_GET_BASE_KEY(alloc_tcid) > p->max+1)? alloc_tcid: (p->max/EVX_MAX_KEYS_PER_TCID)+1;
        if (tcid_debug) fprintf(stderr,"ev_cm: In get_tcid(),check a new tcid %d\n",alloc_tcid);
        minimum = EVX_GET_BASE_KEY(alloc_tcid);
        maximum = EVX_GET_LAST_KEY(alloc_tcid);
    }
}




///////////////////////////////////////////////////////////////////////////
//  getTcid()
//  envif calls this function to get a new tcid number.  getTcid will do the
//  following:
//  1. open the tcid_exceptions file and note what exceptions are listed.
//  2. find a tcid starting with EVX_START_TCID that is not used and is not an 
//  exception and claim it as its own.
///////////////////////////////////////////////////////////////////////////
int getTcid()
{
  initTcidLockFile();
  initTcidManagement();
  openTcidExceptions();
  int my_tcid = get_tcid();
  clearTcidManagement();
  closeTcidLockFile();
 
  return my_tcid;

}


