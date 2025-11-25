// gsym.hxx -- include file for ltx2/gsym.cxx
// Copyright 2000, LTX Corporation, Westwood, MA.
//
// Original author:  Bob Gray, 05/22/2000

#ifndef _GSYM_HXX
#define _GSYM_HXX

/*
#ifdef CLASSDOC

NAME
    GSYM

BASE CLASSES
    None

SYNOPSIS
    See class definition

DATA TYPES
    GSYM            (abstract class)
    GSYM_ENUM       (handles enums)
    GSYM_STRUCT     (handles structs)
    GSYM_TMETHOD    (handles test methods)

DESCRIPTION
    A GSYM is a "group symbol", which is designed to handle the incremental
compiling of groups of symbols, such as those that come from multi-line 
declarations.

IMPLEMENTATION
    Add in later.

#endif // CLASSDOC
*/


#include <util/ltx_trans_path.h>
#include "include/ltx_std.hxx"
#include "include/cmanag.h"
#include "include/symbol_defs.h"
#include "mtplib/mtp_proc_info.hxx"


#define  CLASS_VAR_CHANGE    0x00000001
#define  TMETHOD_ARG_CHANGE  0x00000002

#define  RESUME_OKAY         0
#define  NO_RESUME_STRUCT    1
#define  NO_RESUME_TMETHOD   2
#define  NO_RESUME_MAX       2

typedef struct mod_buff MOD_BUFF;

class GSYM 
{
public:
    GSYM()
        {
        entries = NULL;
        gsym_size = 0;
        nconf_fields = 0;
        }

    virtual ~GSYM()
        { }

    LWORD get_size()
        { return gsym_size; }

    virtual void add_entry(STMT *)
        { }
    virtual void dump();
    virtual void remove_entry(STMT *)
        { }

    virtual StructNum get_struct_num()
        { return STRUCT_NO_NUM; }
    virtual void set_struct_num(StructNum /*snum*/)
        { }

    STMT_SYM_LIST *get_entries()
        { return entries; }
    SYMBOL *get_sym()
        { return gsym_symbol; }
    void set_sym(SYMBOL *sym)
        { gsym_symbol = sym; }

    static BOOL resume_ok()
        { return (resume_num == RESUME_OKAY); }
    static void reset_resume_flag()
        { resume_num = RESUME_OKAY; }
    static const char *no_resume_msg()
        { return no_resume_text[resume_num]; }

protected:
    STMT_SYM_LIST *entries;
    LWORD         gsym_size;
    INT           nconf_fields;

    static INT    resume_num;

    LWORD         compute_offsets(STMT_SYM_LIST *list, LWORD offset);
    LWORD         compute_offsets(STMT_SYM_LIST *list1, STMT_SYM_LIST *list2, LWORD offset);

private:
    SYMBOL *gsym_symbol;

    static const char *no_resume_text[NO_RESUME_MAX + 1];
    GSYM(const GSYM&);
};


class GSYM_ENUM: public GSYM 
{
public:
    GSYM_ENUM()
        { }
    ~GSYM_ENUM()
        { }

    void add_entry(STMT *stmt);
    void remove_entry(STMT *stmt);
    void dump();

    static SYMBOL *create_enum_entry(E_TERM *expr);

private:
    GSYM_ENUM(const GSYM_ENUM&);
};


class GSYM_STRUCT: public GSYM 
{
public:
    GSYM_STRUCT()
        { }
    ~GSYM_STRUCT()
        { }

    void add_entry(STMT *stmt);
    void remove_entry(STMT *stmt);
    void dump();

    INT  conformant_field_offset(SYMBOL *sym);
    INT  conformant_size_offset(SYMBOL *sym);

    BOOL num_conformant_fields()
        { return nconf_fields; }
    BOOL is_conformant()
        { return (nconf_fields > 0); }

    virtual StructNum get_struct_num()
        { return struct_num; }
    virtual void set_struct_num(StructNum snum)
        { struct_num = snum; }

private:
    GSYM_STRUCT(const GSYM_STRUCT&);

    StructNum     struct_num;
};


class GSYM_TMETHOD: public GSYM 
{
public:
    GSYM_TMETHOD(MOD_BUFF *mb);
    ~GSYM_TMETHOD()
        { }

    void  add_class_decl(STMT *stmt);
    void  remove_class_decl(STMT *stmt);

    void  add_tmethod_arg(STMT *stmt);
    void  remove_tmethod_arg(STMT *stmt);

    void  add_proc_sym(SYMBOL *sym);
    void  remove_proc_sym(SYMBOL *sym);

    LWORD get_class_master_size();
    BOOL  make_class_master(CLASS_HDR *class_hdr);

    void  recompute_tmethod_args();
    void  remove_all_class_vars();
    void  remove_all_tmethod_args();
    void  remove_all_tmethod_procs();

    void  start_edit();
    void  end_edit();
    void  dump();

    STMT_SYM_LIST *get_tmethod_args()  { return tmethod_args; }
    SYM_LIST      *get_procs()         { return procs; }

private:
    void          compute_patch_info_size();
    void          compute_tmethod_arg_offsets();

    LWORD         all_but_args_size;
    LWORD         change_flags;
    LWORD         header_class_data_size;
    LWORD         patch_info_size;
    MOD_BUFF      *mod_buff;
    SYM_LIST      *procs;
    STMT_SYM_LIST *class_vars;
    STMT_SYM_LIST *tmethod_args;

    GSYM_TMETHOD(const GSYM_TMETHOD&);
};

#endif // _GSYM_HXX
