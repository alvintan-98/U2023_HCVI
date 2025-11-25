#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>

#include <ev_signal.hxx>

// SVR4 signal call provides unreliable semantics. Replace it with
// sigaction. Functionality same now on both SunOS and Solaris.

SIG_PF
ev_signal(int signo, SIG_PF func)
{
 
   struct sigaction act, oact;

   act.sa_handler = func;
   oact.sa_handler = NULL;
   sigemptyset(&act.sa_mask);
   sigemptyset(&oact.sa_mask);
   act.sa_flags = SA_RESTART;
   oact.sa_flags = SA_RESTART;

   if ( sigaction(signo, &act, &oact) < 0 ) {
     perror("signal:");
     return(SIG_ERR);
   }
   return( oact.sa_handler );

}
typedef void (*FUNC_PTR)(int);
static FUNC_PTR tool_sig_handler= NULL; 

void ev_signal_handler(void* func)
{
    // this is used to set up the signal handling for the tools.
    tool_sig_handler = (void (*) (int)) (SIG_PF)func;

    ev_signal (SIGCONT, ( SIG_PF )tool_sig_handler);
    ev_signal (SIGINT,  ( SIG_PF )tool_sig_handler);
    ev_signal (SIGHUP,  ( SIG_PF )tool_sig_handler);
    ev_signal (SIGQUIT, ( SIG_PF )tool_sig_handler);
    ev_signal (SIGILL,  ( SIG_PF )tool_sig_handler);
    ev_signal (SIGBUS,  ( SIG_PF )tool_sig_handler);
    ev_signal (SIGSEGV, ( SIG_PF )tool_sig_handler);
    ev_signal (SIGTERM, ( SIG_PF )tool_sig_handler);
    ev_signal (SIGFPE,  ( SIG_PF )tool_sig_handler);
}


//
// Handle signals and fatal errors
//
#include <execinfo.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <cxxabi.h>  // demangle me

#define bsSIZE 1024
#define btSIZE 8192
#define MAXSTKSZ 256

// second offering to get stack
// note if you're out of memory, then this function
// will not do well either... 
int evm_get_stack( int sig, std::string &mystack  )
{
  int jj=0, nptrs=0, gptrs=0, lenx=0, ll=0, got = 0;
  void *buffer[bsSIZE]; 
  char whoiam[btSIZE], addr[20], cmd[btSIZE],line[btSIZE];
  char **strings = NULL, *str=NULL;
  FILE *fp = NULL;
 
  mystack.clear();  // clear string if reused

  memset ( whoiam, 0, sizeof(whoiam) );
  readlink( "/proc/self/exe", whoiam, bsSIZE );  // get full path to executable

  mystack.append ( "\n<![CDATA[\n" );  // start the CDATA
  mystack.append ( "Signal " ); // signal 
  mystack.append ( strsignal(sig)?strsignal(sig)  : "" ); // signal name 
  sprintf(addr, " (%d),", sig);
  mystack.append ( addr ); //signal number
  mystack.append ( " traceback for ");
  mystack.append ( whoiam ); // process pathname
  mystack.append ( "\n" );
  
  nptrs = backtrace( buffer, btSIZE);  // is there a backtrace?
  if (nptrs > 0)   
    {
      if ( nptrs > MAXSTKSZ ) gptrs = MAXSTKSZ; // if recursive, large failures, cap it.
      else gptrs = nptrs;

      strings = backtrace_symbols(buffer, gptrs);  // get them

      if (strings == NULL) // fail, get out assume out of memory
	{
	  mystack.append (  "Alloc failure - out of memory.\n" );
	  mystack.append ( "]]>\n" );
	  return 1;
	}

      char *demang = NULL;
      int status=0, willdm = 0;
      // demangle some stuff in the "( mangled )" part of the string, rebuild the string if necessary
      std::string part0, part1, part2, part3;
      auto posx = std::string::npos,  pos1 = std::string::npos,  pos2 = std::string::npos, pos3 = std::string::npos;
      for (jj = 0; jj < gptrs; jj++)
	{
	  str = strings[jj];  // walk thru stack strings
	  
	  willdm = 0;
	  part0 = str?str:"";    // seed the string
	  pos1 = part0.find("(");  // find the open brace
	  pos2 = part0.find (")", pos1 ); // find close brace
	  pos3 = part0.find("+", pos1 ); // check for + before offset
	  if ( part0.length() > 0 && pos1 != std::string::npos )
	    {
	      if (pos3 != std::string::npos && pos3 < pos2 ) // use the + as the delimiter if present instead of the closing brace
		pos2 = pos3;
	      if ( part0.length() > pos1+1 )  // check math so we dont fire off substr exceptions 147627
		part1 = part0.substr ( 0, pos1+1 );
	      posx = pos2 - pos1 - 1;
	      if ( part0.length() >  pos1+1 )
		part2 = part0.substr ( pos1+1, posx );
 	      posx = part0.length() - pos2;
	      if ( part0.length() > pos2 )
		part3 = part0.substr ( pos2, posx );
	      
	      if (!part2.empty()) // are we prepared to demangle anything?
		{
		  demang = abi::__cxa_demangle( part2.c_str(), 0, 0, &status);  // call system service
		  if ( status == 0 ) // did perform demangle
		    {
		      part0 = part1;
		      part0.append( demang?demang:"" );
		      part0.append( part3 );
		      mystack.append (part0);  // append demangle reassembled string
		      willdm = 1; // flag to declare we did the dmangle
		    }
		}
	    }
	  
	  if ( willdm == 0 ) // didnt dmangle, just pass thru string
	    mystack.append (  str ? str : "NULL" ); // append base stack information
	  
 	  if (demang) // clean this up if necessary.
	    {
	      free(demang);
	      demang = NULL;
	    }
 
	  // "parse" string for address enclosed in [] at end of line
	  lenx = strlen ( str );
	  memset ( addr, 0, sizeof(addr) );
	  if ( str [lenx-1] == ']' )
	    {
	      for (ll=0; ll<9; ll++)
		{
		  addr[ll] = str[(lenx-10)+ll];
		} 
	      memset ( cmd, 0, sizeof(cmd) );     // use addr2line to extract the file and line number info
	      memset(line, 0, sizeof(line)); // sometimes it works, sometimes it doesnt, do it anyway. 
	      got = 0;
	      snprintf ( cmd, btSIZE, "addr2line --exe=%s %s 2>/dev/null", whoiam, addr ); // generate command
 	      fp = popen( cmd, "r");  // execute command
	      if ( fp )
		{
		  while ( fgets( line, sizeof(line), fp))  // get the last string...
		    {                                      // should only be one string
		      got++;                               // maybe not on error though
		    }
		  pclose(fp);
		  fp = NULL;
		}
	      if (got > 0 ) // we had output, print it 
		{
		  mystack.append (line);
	      	}
	      else // else fail, end the current line anyway
		{
		  mystack.append ("\n" );
		}
	    }
	  else // has no usable information, just add a return...
	    {
	      mystack.append ("\n" );
	    }
	}
      free(strings); // no leaks when dying
    }
  else // no stack pointers available, not compiled with debug?
    {
      mystack.append (  "No stack present.\n" );
    }

  mystack.append ( "]]>\n" );  // end the CDATA
  return 0;  // success
}


