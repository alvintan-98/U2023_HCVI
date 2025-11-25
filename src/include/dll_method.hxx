////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      dll_method.hxx
// Created:     Jun 25, 1997
//
// Description: The Dynamic-Linked method interface.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              06/25/97  rst  Initial implementation by rajanee
//              08/31/98  rst  Split the Source_Selection into another file
//              10/14/98  rst  Adding the linking and unlinking from the
//                             configuration specification.
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: $ms/4gl/class/dll_method/dll_method.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(DLL_METHOD_HXX)
#define DLL_METHOD_HXX

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_COM) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS)

// IMPORT -- STANDARD LIBRARIES ************************************************


// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <mtplib/ev_type.h>
#include <Source_Selection.hxx>
#include "include/EV_String.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/EV_String.hxx"
#include "include/VMemString.hxx"

// CONSTANT DECLARATION ********************************************************

static const char*  DYNAMIC_LINK      = "DynamicLink";

// CLASS DECLARATION ***********************************************************

struct msgstruct;
struct exec_msg;
class BaseSymbol;
class ShmptrNamePool;
class VNamePool;
class IPC_MSG;

// These functions are in dll_method.cxx
bool link_dll_method( const char* the_mid_name, const char* the_filename );
void link_dll_method( const char* the_filename, int         the_wait );

int close_dll_method( const char* the_mid_name,
                      const char* the_filename,
                      const char* the_user_wd,
                      const char* the_tool_wd );
// Default, when closing the library, the mid always resynch.  So no-resync is false.
int close_dll_method( const char* the_mid_name,
                      const char* the_filename,
                      bool        the_noResync = false );
int close_dll_method( const char* the_filename,
                      bool        the_noResync = false );
int chk_if_same_evso( const char* the_mid_name, const char* the_filename );
int processing_dll_method( const char* the_mid_name, const char* the_filename,
                           short       the_close,    short       the_prompt,
                           short       the_noResync = 0 );

#if defined(PHASE_EXEC_LIB)
void  processing_dll_method_Ev_exec( msgstruct& the_msg );
void  print_mid_table();
#endif // PHASE_EXEC_LIB

// These functions are in dll_save_method.cxx
int         save_dll_method( FILE*      the_in_file,
                             const char the_external_ref_str[] );
int         is_application_method( const BaseSymbol* the_symbol );
int         dll_method_obj( const char* the_name,
                            const char* the_load_flag = 0 );
const char* dynamic_static_method_string( const BaseSymbol* the_symbol );
const char* dll_method_pathname( const BaseSymbol* the_symbol );
const char* dll_method_filename( const BaseSymbol* the_symbol );
// These functions are in $ms/exec/ghost/Foreman.cxx
#if defined(PHASE_EXEC_LIB)
void processing_dll_method_foreman( int the_list_of_evso, IPC_MSG& msg );
#endif // PHASE_EXEC_LIB

// These functions are in dll_Foreman.cxx
void packing_msg_for_foreman( const char* the_mid_name,
                              const char* the_filename,
                              short       the_close,
                              short       the_no_prompt,
			      short       the_unlink_all );
void sending_all_open_evsofile( IPC_MSG *PassedMsg = NULL, int ReplyToMsg = 0);

// These functions are in dll_makefile.cxx
void listing_source_code( const char* the_evso_filename,
                          const char* the_user_wd,
                          const char* the_tool_wd );
int chk_N_add_mid_in_src_select( const char*                   the_evso_file,
                                 const char*                   the_filename,
                                 const char*                   the_user_wd,
                                 const char*                   the_tool_wd,
                                 Source_Selection::type_select the_type,
                                 int                           the_relink = 0,
                                 bool         the_optimized_flags_removal = false );

#if defined(PHASE_EXEC_LIB)
const ShmptrNamePool* get_all_dll_path( void );
int  is_foreman_running( void );

void install_from_shmem_mid( int the_foreman, const char* );
#endif // PHASE_EXEC_LIB

// These two functions are in dll_startup.cxx
void install_from_shmem_mid( int the_foreman = 0, const char* the_string = 0 );

bool allInstalledMethods( const char* the_file, ev_type the_type );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------
#endif // defined(EV_LIB) || defined(EXEC_LIB) || defined(EV_COM)
#endif // DLL_METHOD_HXX
