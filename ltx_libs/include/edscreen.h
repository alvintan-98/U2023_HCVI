/* include file for edscreen.c
 *  01/29/91    RAH created for ansi
*/
/*  Required for C++ V2.0  */  
#ifndef EDSCREEN_H
#define EDSCREEN_H
#ifdef  _LTX_CXX
    extern "C" {
#endif
#ifdef _LTX_PROTOTYPES
extern VOID  scroll_screen (COUNT direction);
extern VOID  scroll_partial_screen (COUNT dline, COUNT sline, COUNT nlines);
extern VOID  scroll_line (COUNT direction, COUNT pos, COUNT nchars);
extern VOID  set_font (COUNT fid);
#else
extern VOID  scroll_screen ();
extern VOID  scroll_partial_screen ();
extern VOID  scroll_line ();
extern VOID  set_font ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif




