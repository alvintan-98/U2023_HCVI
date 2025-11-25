
/******************************************************************************

    Copyright (c) 1990-94, Compiler Resources, Inc.

    FILENAME:             yy_cfg.h (Sun4 SunOS 5.x for Sparcworks C++)
  
    FILE DESCRIPTION:     insert file with system configuration macros.
  
    MODIFICATION HISTORY:

      05/05/94   bz/cc    updated for use of System 5 file includes
      07/26/93   bz/cc    updated for g++ 2.4.3 installation.  removed 
                          yy_malloc_ok_ as <stdlib.h> takes care of it (and 
                          the g++ header file is not C++ compatible).  Also
                          added yy_read_decl_needed_ and yy_lseek_decl_needed_
                          as prototypes weren't available for them.
      03/30/90   bz/cc    coding and final review completed.
  
    --------------------------------------------------------------------------
  
    "yy_cfg.h" contains the manifest constants which control the use of 
    potentially non-portable features.  These constants customize the code
    provided in the Yacc++ Language Objects Library to work with a specific
    system.

******************************************************************************/

#ifndef yy_cfg_h_
#define yy_cfg_h_

#define yy_sunos4_

#ifndef sparc
#define sparc
#endif /* sparc */

//  If your compiler supports standard Ansi C++ headers
//  and you are using them in your application (via STL
//  for example), you will need to turn on yy_use_ansicxx_hdrs_.
//  This will prevent mismatches of new and old headers
//  that cause compilation errors.  For example, <iostream> 
//  and <iostream.h> in the same app.
//
//  #define yy_use_ansicxx_hdrs_
//  #define yy_no_ansicxx_hdrs_
//
// for new versions of g++ default to ansi header files
// instead of the deprecated header files
#ifdef __GNUC__
#if 3 <= __GNUC__
#ifndef yy_no_ansicxx_hdrs_
#define yy_use_ansicxx_hdrs_
#define yy_use_sstream_
#define yy_openmode_ok_
#endif /* yy_no_ansicxx_hdrs_ */
#endif
#endif /* __ GNUC__  */

#define yy_string_ok_

#define yy_stdlib_ok_

#define yy_stdio_ok_

#define yy_memory_hdr_

#define yy_memcpy_ok_

#define yy_struct_assign_ok_

#define yy_size_t_ok_

#define yy_time_t_ok_

#define yy_setjmp_ok_

#define yy_systypes_ok_

#define yy_sys5_files_

#define yy_open_decl_needed_ 

#define yy_close_decl_needed_ 

#ifndef yy_cxx_ok_

#define yy_fflush_decl_needed_

#define yy_fclose_decl_needed_

#define yy_fprintf_decl_needed_

#define yy_printf_decl_needed_

#define yy_vfprintf_decl_needed_

#define yy_vprintf_decl_needed_

#define yy_vsprintf_decl_needed_

#define yy_fscanf_decl_needed_

#define yy_scanf_decl_needed_

#define yy_fgetc_decl_needed_

#define yy_fgets_decl_needed_

#define yy_gets_decl_needed_

#define yy_fputc_decl_needed_

#define yy_fputs_decl_needed_

#define yy_puts_decl_needed_

#define yy_ungetc_decl_needed_

#define yy_filbuf_decl_needed_

#define yy_flsbuf_decl_needed_

#endif /* yy_cxx_ok_ */

#define yy_unistd_ok_

#define yy_lseek_decl_needed_

#define yy_tell_decl_needed_

/* These two defines were added to avoid multiple name space collisions
   when there are multiple parsers. */
#define yy_ref_inline_ok_
#define yy_ast_obj_defn_

#endif /* yy_cfg_h_ */
