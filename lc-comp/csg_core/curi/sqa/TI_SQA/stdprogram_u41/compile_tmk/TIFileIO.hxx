 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFileIO.hxx                
        VERSION NO.     : 1.21
        FILE CREATED    : 02/07/13 12:39:54
        PREVIOUS DELTA  : 02/07/13 12:39:54
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFileIO.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFileIO.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     12/17/00    SCCS release of TIFileIO             ***/
/***  dvo   1.2     12/19/00    Add function declarations            ***/
/***  dvo   1.3     12/19/00    Add mode (w/a) to WriteTIFile        ***/
/***  dvo   1.4     12/19/00    Change mode arg to char*             ***/
/***  dvo   1.5     01/04/01    Add BuildDateTimeString              ***/
/***  dvo   1.6     01/16/01    Add TI_FILE_BUF_SIZE for OEE, etc    ***/
/***  dvo   1.7     08/12/01    Modify BuildDateTimeString to take   ***/
/***                            time to be converted as argument     ***/
/***  dvo   1.8     06/03/02    Change ERROR_BUF to 8192 bytes       ***/
/***  dvo   1.9     06/10/02    Add DATA_REC_BUF_SIZE, must be same  ***/
/***                            as in TIHandler.hxx                  ***/
/***  dvo   1.10    01/23/04    Add SimulationMode to BuildFileName  ***/
/***  msh   1.11    02/14/04    Add conditional to guard header.     ***/
/***                            Move most includes from here to the  ***/
/***                            cxx file to speed compilation.       ***/
/***                            Move USER_INPUT_BUF_SIZE out of here.***/
/***                            Change BuildFileNameString arg       ***/
/***                            TesterName to tester_name to avoid   ***/
/***                            confusion with global.               ***/
/***                            Add TIFileName class.                ***/
/***                            Add DateTimeString class.            ***/
/***                            Add inlines for WriteTIFIle.         ***/
/***  dvo   1.12    10/24/04    Add LOTINFO_BUF_SIZE                 ***/
/***  dvo   1.13    01/12/05    Change DATA_REC_BUF_SIZE to 1024     ***/
/***  dvo   1.14    04/17/05    Add optional linefeed boolean to     ***/
/***                            WriteTIFile to inhibit EOL to file   ***/
/***  dvo   1.15    03/15/09    Add CheckDateAndMove to manage log   ***/
/***                            files                                ***/
/***  dvo   1.16    03/15/09    Add CHECKROLLOVER capability to      ***/
/***                            WriteTIFile                          ***/
/***  dvo   1.17    03/16/09    Use int not boolean in WriteTIFile   ***/
/***  dvo   1.18    08/04/10    Add BuildDateTimeString milliseconds ***/
/***                            option                               ***/
/***  dvo   1.19    08/04/10    Correct time.h path                  ***/
/***  dvo   1.20    08/11/11    Remove WriteTIFile and AppendTIFile  ***/
/***                            inline functions                     ***/
/***  dvo   1.21    02/07/13    Increase TI_FILE_BUF_SIZE to 8192 to ***/
/***                            match Unison TIfaHooks Code 19 return***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIFileIO.hxx
//  Purpose: Header file for TIFileIO
//
//
//******************************************************************************

#if !defined(_TIFILEIO_HXX_)
#define _TIFILEIO_HXX_

#include <sys/time.h>
#include "std_globs.hxx"
#include "TIFileNames.hxx"
#include "zstr.hxx"

enum
{
	ERROR_BUF_SIZE				= 8192,
	DATETIME_BUF_SIZE			= 128,
	INT_BUF_SIZE				= 40,
    TI_FILE_BUF_SIZE            = 8192,
    DATA_REC_BUF_SIZE           = 1024,
    LOTINFO_BUF_SIZE            = 8192
};

const int MAX_PATH  = 1024;
const boolean ROLLOVER = TRUE;
const boolean NOROLLOVER = FALSE;

void BuildFileNameString(char* filename, const char* basenamestr, 
                         const char* tester_name, int headnum, boolean simmode = FALSE);
void BuildDateTimeString(time_t tt, char* datetime, boolean use_ms = FALSE);
void CheckDateAndMove(const char* stdfilename);
void WriteTIFile(const char* filename, const char* mode, const char* outstr, int checkrollover, int linefeed = TRUE);

// encapsulates building the file name so that no external buffer allocation is needed
class TIFileName
{
public:
	TIFileName() : _file_name(MAX_PATH) { }
	TIFileName(const char* base_name, const char* tester_name, int headnum, boolean simmode = FALSE) : _file_name(MAX_PATH)
	{	file_name(base_name, tester_name, headnum, simmode);
	}
	~TIFileName() { }
	const char* file_name(const char* base_name, const char* tester_name, int headnum, boolean simmode = FALSE)
	{	BuildFileNameString(_file_name.data(), base_name, tester_name, headnum, simmode);
		return c_str();
	}
	const zstr& file_name() const   { return _file_name; }
	const char*	c_str()     const   { return _file_name.c_str(); } // need to use c_str in variable arg lists
	operator const char*()  const 	{ return c_str(); }            // allows using object as const char* (no c_str() needed)
private:
	zstr	_file_name;
};


// encapsulates date string so that no external buffer allocation is needed
class DateTimeString
{
public:
	DateTimeString()            	{ date_time(time(0)); }
	DateTimeString(time_t tt) 		{ date_time(tt); }
	~DateTimeString() { }
	const char* date_time() 		{ return date_time(time(0)); }
	const char* date_time(time_t tt)
	{	BuildDateTimeString(tt, _date_time.data());
		return c_str();
	}
	const zstr& date_time() const   { return _date_time; }
	const char*	c_str()     const   { return _date_time.c_str(); } // need to use c_str in variable arg lists
	operator const char*()  const   { return c_str(); }            // allows using object as const char* (no c_str() needed)
private:
	zstr	_date_time;
};

#endif // _TIFILEIO_HXX_
