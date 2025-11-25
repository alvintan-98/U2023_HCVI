// services.hxx -- include file for ltx2/services.cxx
// Copyright 2004, LTX Corporation, Westwood, MA.
//
// Original author:  Bob Gray, 01/07/2004

#ifndef SERVICES_HXX 
#define SERVICES_HXX 

#include <util/ltx_trans_path.h>
#include "include/symbol_defs.h"


extern void   build_service_table();
extern BOOL   object_constructor();
extern TEXT   *p_service_name();
extern VOID   parse_object_constructor(SYMBOL *sym);
extern E_TERM *parse_service_func(TEXT *service_name, SYMBOL *sym, COUNT pos);
extern void   parse_service_proc(TEXT *service_name, SYMBOL *sym, STMT *s);

#endif
