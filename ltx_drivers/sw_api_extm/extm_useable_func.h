/*
**  This header file is the property of LTX Corporation.
**
**          Copyright 2001, LTX Corporation
**
*/

/*
*	This header contains the declarations of the functions
*	in the tc that can be used by extm module writers
*
*	As this can be included into non LTX software, do not
*	use any LTX internally defined macros or typedefs.
*	(e.g. WORD, etc.)
*
*	To add a function to the list:
*
*	    Move the function's prototype to the
*		bottom of this file.  Use the EXTM_USEABLE_FUNC
*		macro as illustrated.  Include this header in
*		the source module from where you moved the
*		prototype.
*/

#undef EXTM_USEABLE_FUNC
#ifdef EXTM_USEABLE_FUNC_STAR
#define EXTM_USEABLE_FUNC(type,name,body) type (*name) body ;
#endif
#ifdef EXTM_USEABLE_FUNC_EXSTAR
#define EXTM_USEABLE_FUNC(type,name,body) extern type (*name) body ;
#endif
#ifdef EXTM_USEABLE_FUNC_COPYOUT
#define EXTM_USEABLE_FUNC(type,name,body) extm_useable_func_ptrs.name=name;
#endif
#ifdef EXTM_USEABLE_FUNC_COPYIN
#define EXTM_USEABLE_FUNC(type,name,body) name=lib_func_ptrs.name;
#endif
#ifndef EXTM_USEABLE_FUNC
#ifdef  EXTM_USEABLE_FUNC_H
#define EXTM_USEABLE_FUNC(type,name,body) 
#endif
#ifndef EXTM_USEABLE_FUNC_H
#define EXTM_USEABLE_FUNC_H
#define EXTM_USEABLE_FUNC(type,name,body) type name body ;
#endif
#endif
#undef EXTM_USEABLE_FUNC_COPYIN
#undef EXTM_USEABLE_FUNC_COPYOUT
#undef EXTM_USEABLE_FUNC_STAR
#undef EXTM_USEABLE_FUNC_EXSTAR

/*	EXTM_USEABLE_FUNC( type, name, argument specifier list ) */


 EXTM_USEABLE_FUNC(void,pr,(unsigned short flags, const char *format, ...))
 EXTM_USEABLE_FUNC(void,prs,(unsigned short flags, char *text))
 EXTM_USEABLE_FUNC(int, report_fault, (const char *filename, int line_num,unsigned int status, const char *fmt, ...)) 
 EXTM_USEABLE_FUNC(int, dpro4_send_dig_pins, (unsigned short action, unsigned short num_sites, unsigned short chan_lps, unsigned short *chans))
 EXTM_USEABLE_FUNC(unsigned int, dpro4_get_lite_info, (unsigned short *lite_bank_mask))
 EXTM_USEABLE_FUNC(void,extm_update_active_sites,(unsigned int active_sites))
