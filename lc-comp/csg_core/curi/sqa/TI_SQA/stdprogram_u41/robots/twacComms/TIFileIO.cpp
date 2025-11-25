 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFileIO.cxx                
        VERSION NO.     : 1.46
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 07/20/12 19:39:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFileIO.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFileIO.cxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     12/17/00    First release of TIFileIO            ***/
/***  dvo   1.2     12/17/00    Move includes to TIFileIO.hxx        ***/
/***  dvo   1.3     12/17/00    Get headnumberstring right           ***/
/***  dvo   1.4     12/19/00    Add WriteTIFile                      ***/
/***  dvo   1.5     12/19/00    Remove access check, just use fopen  ***/
/***  dvo   1.6     12/19/00    Add default <CR> to WriteTIFile      ***/
/***  dvo   1.7     12/19/00    Add mode (w/a) to WriteTIFile        ***/
/***  dvo   1.8     12/19/00    Change mode arg to char*             ***/
/***  dvo   1.9     01/04/01    Add BuildDateTimeString              ***/
/***  dvo   1.10    01/04/01    Remove debug printfs                 ***/
/***  dvo   1.11    01/16/01    Write data to stderr if file IO fails***/
/***  dvo   1.12    08/12/01    Modify BuildDateTimeString to take   ***/
/***                            time to be converted as argument     ***/
/***  dvo   1.13    08/31/01    Add fflush before fclose             ***/
/***  dvo   1.14    01/23/04    In simulation, use headnumber = 0    ***/
/***  dvo   1.15    01/23/04    Add SimulationMode to BuildFileName  ***/
/***  msh   1.16    02/14/04    Use zstr in BuildFileNameString.     ***/
/***                            Add BuildFileNameString usage info.  ***/
/***                            Move most includes here from module's***/
/***                            header file to speed compilation.    ***/
/***  dvo   1.17    02/20/04    Add include debug_goodies because    ***/
/***                            taking it out of zstr.hxx header file***/
/***                            lost it to this file                 ***/
/***  dvo   1.18    10/01/04    Move testerprofile file to temporary ***/
/***                            filename before writing to ensure no ***/
/***                            collisions with TOEER reader         ***/
/***  dvo   1.19    10/13/04    Switch to unbuffered writes to try to***/
/***                            avoid the missing data in OEE file   ***/
/***  dvo   1.20    10/14/04    Add all necessary header files for   ***/
/***                            unbuffered file I/O                  ***/
/***  dvo   1.21    10/14/04    Fix file permission for O_CREATE     ***/
/***  dvo   1.22    10/24/04    Check write and close for errors and ***/
/***                            retry and log fails if write errors  ***/
/***  dvo   1.23    10/24/04    Increase outbuf to LOTINFO_BUF_SIZE  ***/
/***  dvo   1.24    10/26/04    Use EV_NS to make WriteTIFile proof  ***/
/***                            against NULL strings passed in       ***/
/***  dvo   1.25    04/17/05    Add optional linefeed boolean to     ***/
/***                            WriteTIFile to inhibit EOL to file   ***/
/***  dvo   1.26    06/19/06    Change "boolean" control to "int" in ***/
/***                            BuildTIFileName and WriteTIFile for  ***/
/***                            Linux compatibility                  ***/
/***  dvo   1.27    07/31/08    Change file output to fopen/fprintf  ***/
/***  dvo   1.28    09/08/08    Add include to ev_ns.hxx             ***/
/***  dvo   1.29    09/16/08    Add include to iostream for R15.2.0  ***/
/***  dvo   1.30    09/16/08    Move include ev_ns.hxx before        ***/
/***                            std_globs.hxx                        ***/
/***  dvo   1.31    09/17/08    change endl to "\n"                  ***/
/***  dvo   1.32    03/15/09    Add CheckDateAndMove to manage log   ***/
/***                            files                                ***/
/***  dvo   1.33    03/15/09    Add CHECKROLLOVER capability to      ***/
/***                            WriteTIFile                          ***/
/***  dvo   1.34    03/16/09    Use int not boolean in WriteTIFile   ***/
/***  dvo   1.35    03/16/09    Fix string handling bug in function  ***/
/***                            CheckDateAndMove                     ***/
/***  dvo   1.36    03/17/09    Take out extra command from function ***/
/***                            CheckDateAndMove                     ***/
/***  dvo   1.37    08/04/10    Add BuildDateTimeString milliseconds ***/
/***                            option                               ***/
/***  dvo   1.38    08/04/10    More Linux compile debug             ***/
/***  dvo   1.39    08/05/10    Fix decimal in ms time output        ***/
/***  dvo   1.40    08/19/10    Pad ms time output with leading 0    ***/
/***  dvo   1.41    06/27/11    Do not rollover file if checkrollover***/
/***                            is FALSE                             ***/
/***  phb   1.42    10/05/11    Fixed -Wall warnings                 ***/
/***  dvo   1.43    10/07/11    Remove EV_NS, use LTX function from  ***/
/***                            LTX Release R15 onward               ***/
/***  phb   1.44    03/07/12    Coverity Fixes                       ***/
/***  phb   1.45    04/09/12    Fix endless loop in WriteTIFile      ***/
/***  dvo   1.46    07/20/12    Unison integration                   ***/
/***                                                                 ***/
/***********************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include "std_globs.hxx"

#if !defined(UNISON) || defined(ENVISION)
#include "ev_ns.hxx"
#endif

#include "debug_goodies.hxx"
#include "TIFileIO.hxx"

void LogError(const char * fmt, ...);


/*****************************************************************************
* *** BuildFileNameString ***
*
*  DESCRIPTION:
*	Construct a full filename, with tester name and headnumber for logging.
*	The pointer filename should point to a buffer that is at least MAX_PATH+1
*	chars in size. This function will not write more than that many chars.
*	Form: <FusionAppsPath><TesterName>/TI_apps/<basenamestr><headnum>
*	Ex:   /opt/ltx/ltx_os/testers/sovereign/TI_apps/lotinfo1
*****************************************************************************/
void BuildFileNameString(char* filename, const char* basenamestr, 
                         const char* TesterName, int headnum, int simmode)
{
	boolean stop = FALSE;
	zstr path(MAX_PATH);
	path << FusionAppsPath << TesterName << "/TI_apps/";
	mode_t saveumask = umask(0);
	if (!(access(path, W_OK) == 0)) {
		if (!(mkdir(path, S_IRWXU | S_IRWXG | S_IROTH | S_IWOTH | S_IXOTH) == 0)) {
			cerr << "Could not make directory " << path << "\n";
			stop = TRUE;
		}
	}
	umask(saveumask);
	if (!stop)
	{	path << basenamestr << (simmode ? 0 : headnum);
		ASSERT(path.good()); // make sure we didn't truncate it
		strcpy(filename, path.c_str());
	}
}    

//  This code is here to slience a compiler warning
static size_t TI_strftime(char *s, size_t max, const char *fmt, const struct tm *tm)
{
	return strftime(s, max, fmt, tm);
}

/*****************************************************************************
* *** BuildDateTimeString ***
*
*  DESCRIPTION:
*	Construct a TestOEE date/time string for all TI log files
*****************************************************************************/
void BuildDateTimeString(time_t tt, char* datetime, int use_ms)
{
        struct timeval tp;
		TI_strftime(datetime, DATETIME_BUF_SIZE-1, " %d %b %y   %H:%M:%S", localtime(&tt));
        if (use_ms)
        {
          gettimeofday(&tp, 0);
          sprintf(datetime, "%s.%03ld ", datetime, tp.tv_usec/1000);
        }
        else
        {
          strcat(datetime, " ");
        }
}

/*****************************************************************************
* *** CheckDateAndMove ***
*
*  DESCRIPTION:
*	Check the date of all standard log files, and if the current date is a
*	new month, then save the old data in filename.<MONTH>. This rolls the
*	log files over every month to prevent them from getting oversized.
*****************************************************************************/
void CheckDateAndMove(const char* stdfilename)
{
  struct stat statbuf;
  struct stat* bufptr = &statbuf;
  char month[10];
  char monthstr[10];
  char currmonth[10];
  char mvcommand[512];
  time_t tt;
  if (stat(stdfilename, bufptr) == 0)
  {
    strftime(month, 5, "%m", localtime(&statbuf.st_mtime));
    tt = time(0);
    strftime(currmonth, 5, "%m", localtime(&tt));
    if (strcmp(month, currmonth) != 0)
    {
      strftime(monthstr, 5, "%b", localtime(&statbuf.st_mtime));
      sprintf(mvcommand, "mv -f %s %s.%s", stdfilename, stdfilename, monthstr);
      system(mvcommand);
    }
  }
}


/*****************************************************************************
* *** WriteTIFile ***
*
*  DESCRIPTION:
*	Open a file filename append, write the string outstr into it,
*       and close it. 
*****************************************************************************/
void WriteTIFile(const char* filename, const char* mode, const char* outstr, int checkrollover, int linefeed)
{
  mode_t saveumask = umask(0);
  char openflag[5] = { '\0' };
  int wrstat = -1, clstat;
  if (checkrollover)
  {
    CheckDateAndMove(filename);
  }
  switch (mode[0]) 
  {
    case 'a' :     strcpy(openflag, "a"); break;
    case 'w' :     strcpy(openflag, "w"); break;
    default  :     LogError("Bad file mode for WriteTIFile, nothing written : Mode = %s\n", mode);
  }
  FILE *fp;
  char outbuf[LOTINFO_BUF_SIZE];
  if (strlen(EV_NS(outstr)) > LOTINFO_BUF_SIZE) { LogError("String too long for WriteTIFIle : %s\n", EV_NS(outstr)); }
  memset(outbuf,0x00,sizeof(outbuf));  
  strncpy(outbuf, EV_NS(outstr),sizeof(outbuf)-1);
  if (linefeed) { strcat(outbuf, "\n"); }
  do 
  {
    if ((fp = fopen(filename, openflag)) != NULL) {
      if ((wrstat = fprintf(fp, "%s", outbuf)) < 0)
        LogError("Write FAILED on file %s : %s with error %d\n", filename, EV_NS(outstr), errno);
      if ((clstat = fclose(fp)) != 0)
        LogError("Close FAILED on file %s : %s with error %d\n", filename, EV_NS(outstr), errno);
    }
    else
    {
      LogError("Open FAILED on file %s : %s with error %d\n", filename, EV_NS(outstr), errno);
      wrstat = 0;
    }
  } while (wrstat == -1);
  umask(saveumask);
}
