//  ltxprint.hxx - header for ltxprint.cxx
//
//
//          Copyright 1994, LTX Corporation
//

//  Revision History:
//
//  96-11-18    sgorin  Added ltxprint_default_printer() and
//                      ltxprint_printer_list().
//  96-02-02    alam    moved all X routines to xclasslib
//  01-dec-95   alam    added ltxprint_pixmap(), ltx_xwd(),
//                      LTXPRINT_WIDTH/HEIGHT
//  09-nov-94   sherryl changed debug method to use DEBUG class
//  28-oct-94   sherryl added LTXPRINT_NO_OPTS
//  18-oct-94   sherryl created


#ifndef LTXPRINT_H
#define LTXPRINT_H

#include "include/sts.hxx"


//  Required for C++ V2.0
//  12/7/00 BQ - Incompatible with Workshop C++ 6.0
//#ifdef  _LTX_CXX
//    extern "C" {
//#endif

// enumerated type to specify the os type of the printer node
enum OSTYPE { DOMAINOS, SOLARIS2 };

// various constants
#define MAX_OPT_LEN 512
#define MAX_ERRMSG_LEN 1024
#define MAX_FILE_NAME 1024
#define MAX_LINE_LEN 1024

// print options for text printing
#define LTXPRINT_TEXT_ENV  "LTXPRINT_TEXT_OPTS"
#define LTXPRINT_TEXT_LAND "landscape"
#define LTXPRINT_TEXT_PORT "portrait"

// This should be used with ltxprint_graphics to pass an empty option string
#define LTXPRINT_NO_OPTS ""

#define LTXPRINT_TKN_RES     TKN_MAX_TYP+1    // for /ltx/printers file
#define LTXPRINT_TKN_NAME    TKN_MAX_TYP+2
#define LTXPRINT_TKN_NODE    TKN_MAX_TYP+3
#define LTXPRINT_TKN_XPROPT  TKN_MAX_TYP+4
#define LTXPRINT_TKN_OSTYPE  TKN_MAX_TYP+5


typedef struct ltxprint_config
    {
    TEXT   printer_name[MAX_FNAME + 2 ];
    TEXT   node_name[MAX_FNAME + 2 ];
    OSTYPE ostype;
    WORD   resolution;
    TEXT   xpropts[MAX_OPT_LEN];
    } LTXPRINT_CONFIG;

extern char *AppPrinterEnvVarName;
extern char *ConnectedTesterName;

//-h-  VOID ltxprint_read_printer_file ( LTXPRINT_CONFIG *config,
//                                       TEXT *printer,
//                                       STS &sts)
//
//      LTXPRINT_CONFIG *config - structure to hold configuration parameters
//      TEXT *printer           - leafname of printer config file in /ltx/printers
//
//  This function will open the printer configuration file /ltx/printers/printer
//  and parse the configuration parameters.  Any error in accessing the file
//  causes the routine to set sts.error with a bad status code and error message.
//  Unknown parameters are not considered errors.  This includes misspelled parameters.
//
//  If there are no errors and no unknown parameters sts.ok() will return true
//  and sts.msg() will return a 0 length string.
//
//  If unknown parameters are found in the file sts.ok() will return true
//  but the sts.msg() contains a non-zero length message with info regarding the
//  unknown parameters.  This is intended to be used mainly by a printer config
//  file  checker program.
//
//  If there are no errors "config" will hold the printer configuration.  This
//  is the default configuration modified by the options found in the file.
//
extern VOID   ltxprint_read_printer_file ( LTXPRINT_CONFIG *config,
                                           TEXT *printer,
                                           STS &sts );
//-h-  VOID ltxprint_text ( TEXT *printer, TEXT *file, STS &sts )
//
//      TEXT *printer   - name of printer config file that contains the name of
//                        the printer
//      TEXT *file      - name of text file on disk to print
//
//  The file named is printed to the printer named.  This is done
//  using the following command on Apollos:
//     lpr -P<printer> file
//  On Sun the command is:
//     lp -d <printer> file
//
//  Any command that fails prevents the succeeding commands from executing.  sts
//  should be checked on return, sts.msg() will return the error message.  If
//  the printer configuration file contains an unknown option sts.ok() will
//  return true but sts.msg() will be longer than length 0, and will hold a
//  message detailing the non-fatal problem in the config file, which may be
//  ignored by the caller.
extern VOID   ltxprint_text ( TEXT *printer,
                              TEXT *file,
                              STS &sts );


extern "C" int get_printer_names(char ***list, int (*compare)(const void *, const void *));

//-h- int ltxprint_printer_list(void (*new_entry)(char *printer),
//                              int *default_printer_pos)
//
//  void (*new_entry)(char *printer) - routine to receive the name of a printer
//                                     config filename
//  *default_printer_pos - the position in the list of the default printer
//                         is returned here.  Positions start at one.
//                         Returns 1 when there is no default_printer.
//  Returns the number of printer config files found.
//
//  Routine that returns the list of printer config files, one at a time.
int ltxprint_printer_list(void (*new_entry)(char *printer),
                          int *default_printer_pos);

//-h- int ltxprint_printers(char*** printers, int* default_printer_pos)
//
//  char*** printers     - list of printers is returned. Call free(printers)
//                         when the list is no longer needed.
//  *default_printer_pos - the position in the list of the default printer
//                         is returned here.  Positions start at one.
//                         Returns 1 when there is no default_printer.
//  Returns the number of printers found.
//
int ltxprint_printers(char*** printer, int* default_printer_pos = NULL);

//-h- char *ltxprint_default_printer(void);
//
//  Return the default printer
char *ltxprint_default_printer(void);


// For testing only:
//-h-  VOID ltxprint_set_ltxprinterdir ( TEXT *dir)
//
//      TEXT *dir - alternate directory to locate printer config files
//
//  Allows user to specify that printer config files are to be found in
//  an alternate directory.  The intention of this is to be used ONLY in the
//  testing of ltxprint.  In production ALL printer config files must come
//  from /ltx/printers.
//
extern VOID ltxprint_set_ltxprinterdir(const char *dir);

//  12/7/00 BQ - Incompatible with Workshop C++ 6.0
//#ifdef  _LTX_CXX
//    }
//#endif

#endif /* LTXPRINT_H */
