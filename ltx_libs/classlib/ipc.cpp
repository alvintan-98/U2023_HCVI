////////////////////////////////////////////////////////////////////////
// ipc.cxx - implementation of module 'ipc'
////////////////////////////////////////////////////////////////////////
// Revision History
//
//  01-06-07    LTXun17055: interrupted select handling added in read_ready().
//  97-03-35    sherryl In set_read_timeout() set tout to NULL when free.
//  95-03-23    jfs     Created.
////////////////////////////////////////////////////////////////////////

#include "include/ipc.hxx"
#if defined(LINUX_TARGET)
#include <sys/time.h>
#include <unistd.h>
#endif
#include <stdlib.h>
#include <errno.h>

/*-h-  IPC::IPC (INT fid)
 *
 *
 */
IPC::IPC (INT fid)
{
  tout = NULL; fd = fid;
  memset (&this->fdset, 0, sizeof(this->fdset));
  dbg = (getenv ("IPCDEBUG") != NULL);
}

/*-h-  IPC::~IPC ()
 *
 *
 */
IPC::~IPC ()
{
  if (tout) free (tout);
  if (fd) ::close (fd);
}

/*-h-  LWORD IPC::read_ready (STS &sts)
 *
 *
 */
LWORD IPC::read_ready (STS &sts)
{
  INT s;
  struct timeval timeout;
  
  if (tout == NULL || (fd == 0)) return 1;

  // select may modify the timeout so we need to save the original timeout here.
  timeout = *tout;
  
  FD_SET (fd, &fdset);

  // LTXun17055
  int loop_count = 0;
  while ( ( ( s = select(fd+1, &fdset, NULL, NULL, &timeout) ) < 0 ) && ( loop_count  < 10 ) )
      if ( errno == EINTR )
          loop_count++;
      else
          break;
  
  if (s < 0)
      sts.error (UNIX_STS, "IPC: waiting for input");
  if (dbg)
      printf ("Input on fid %d (select=%d)\n", fd, s);
  return ((LWORD)s);
}

/*-h-  VOID IPC::set_sid (INT newfd, STS &sts)
 *
 *
 */
VOID IPC::set_sid (INT newfd, STS &sts)
{
  if (fd && (::close (fd) != 0))
      {
      sts.error (UNIX_STS, "IPC::close can't close socket (fd %d)", fd);
      return;
      }
  memset (&this->fdset, 0, sizeof(this->fdset));
  fd = newfd;
}

/*-h-  VOID IPC::set_read_timeout (INT secs)
 *
 *
 */
VOID IPC::set_read_timeout (INT secs)
{
    if (secs < 0)
        {
        if (tout)
            {
            free (tout);
            tout = NULL;
            }
        }
    else
        {
        if (tout == NULL)
            tout = (struct timeval *) malloc (sizeof (struct timeval));
        tout->tv_sec  = secs;
        tout->tv_usec = 0;
        }
}
