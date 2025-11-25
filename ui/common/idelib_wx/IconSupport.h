#ifndef ICONSUPPORTH
#define ICONSUPPORTH

#include <stdio.h>
#include <stdlib.h>
#include <symtab.hxx>
#include <wx/artprov.h>
#include <wx/imaglist.h>
#include <wx/dynarray.h>
#include <wx/arrstr.h>
#include "PrivacyEnum.h"


// imagelist indexes for envision object types
#define MINI_MASK     0 //cell_mask_xpm[];
#define MINI_LEVELS   1 // extern const char *cell_levels_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed  MINI_PSEQ:                                                
#define MINI_PINSTATE 2 //extern const char *cell_pinstate_xpm[];
// 146644 MEM 02-12-2013 removed  MINI_UFLOW:
// 146644 MEM 02-12-2013 removed  MINI_CAD:
#define MINI_MSD      3 //extern const char *cell_msd_xpm[];
#define MINI_PATSETUP 4 //extern const char *cell_psetup_xpm[];
#define MINI_SYNC_REF 5 // extern const char * cell_sync_ref_xpm[]						
#define MINI_FUNCCALL 6 // extern const char *cell_funccall_xpm[]
#define MINI_OBJECT   7 //extern const char *cell_object_xpm[];
#define MINI_MEMBIT   8 //extern const char *cell_membit_xpm[];
#define MINI_PAT      9 //extern const char *cell_pat_xpm[];
#define MINI_PINGROUP 10 //extern const char *cell_pingroup_xpm[];
#define MINI_EXPR     11 //extern const char *cell_expression_xpm[];
#define MINI_ADAPTER  12 //extern const char *cell_adapter_xpm[];
#define MINI_AXIS     13 //extern const char *cell_axis_xpm[];
#define MINI_CAL      14 //extern const char *cell_cal_xpm[];
#define MINI_LOG      15 //extern const char *cell_log_xpm[];
#define MINI_PIN      16 //extern const char *cell_pin_xpm[];
#define MINI_PINTYPE  17 //extern const char *cell_pintype_xpm[];
#define MINI_PLOT     18 //extern const char *cell_plot_xpm[];
#define MINI_TEST     19 //extern const char *cell_test_xpm[];
#define MINI_SPEC     20 //extern const char *cell_spec_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed  MINI_THREAD:
// 146644 MEM 02-12-2013 removed  MINI_TRIGGER:                         
#define MINI_WAV      21 //extern const char *cell_wav_xpm[];
#define MINI_ALIASMAP 22 // extern const char *cell_aliasmap_xpm[];
#define MINI_BIN      23 //  extern const char *cell_bin_xpm[];
#define MINI_BINMAP   24 // extern const char *cell_binmap_xpm[];
#define MINI_FLOW     25 // extern const char *cell_flow_xpm[];
#define MINI_OPVAR    26 //  extern const char *cell_ovar_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed  MINI_PATTERNMAP                    
#define MINI_SUBFLOW  27 // extern const char *cell_subflow_xpm[];
#define MINI_SUBFLOWI 28 // extern const char *cell_subflowi_xpm[];
#define MINI_EXTREF   29 // extern const char *cell_subflowi_xpm[];
#define MINI_EXEC     30 // extern const char *cell_exec_xpm[];
#define MINI_ENUM     31 // enum_list_xpm[]
#define MINI_CPP      32 // cpp_xpm[] = {
#define MINI_APPLIB   33 // extern const char *cell_applib_xpm[]
#define MINI_DIRTY_APPLIB 34 // extern const *dirty_applib_xpm
#define MINI_BOOLEAN  35 // boolean_xpm[]     
#define MINI_MARGIN   36 // cell_margin_xpm                        
// 146644 MEM 02-12-2013 for UDIG removed MINI_TIME_SET 
#define MINI_BREAKPOINT 37 // breakpoint_xpm
// 146644 MEM 02-12-2013 for UDIG removed  MINI_PAT_GROUP:
#define MINI_MEMORY_DESC 38 // memory_xpm
#define MINI_WAFER 39 // wafer_xpm
// 146644 MEM 02-12-2013 removed MINI_ECONTEXT
#define MINI_PAT_DEBUG 40 // pat_debug_xpm
#define MINI_CAPTURE 41 // icosetup_xpm
#define MINI_WFDATALOG 42 // icodlog_xpm
// 146644 MEM 02-12-2013   for UDIG removed  MINI_SIGNAL_HDR
#define MINI_GDT 43 // gdt_xpm
// 146644 MEM 02-12-2013 removed MINI_HARDWARE
#define MINI_PARAM    44 // param_xpm                                  
#define MINI_LOCKED_TEST 45 // cell_locked_test_xpm
#define MINI_LOCKED_FUNCCALL 46 // cell_locked_func_call
#define MINI_LIMITTABLE 47
#define MINI_GLOBAL_PATH 48  // search_path_xpm
#define MINI_SERMAP   49 // sermap_xpm
#define MINI_CTEST  50         //extern const char *ctest_xpm[];
#define MINI_LOCKED_CTEST 51   //extern const char *locked_ctest_xpm[];
#define MINI_INH_TEST    63 // inh_test          
#define MINI_LOCKED_INH_TEST 64  // locked_inh_test
#define MINI_FORMAT_SET 65 // format_set_xpm // 147751 MEM 2013-04-22
#define MINI_IMMMODE   66 // extern const char *cell_immmode_xpm[]
#define MINI_DIRTY_IMMMODE 67 // extern const *dirty_immmode_xpm[]
#define MINI_12x12_LOCK 68
#define MINI_UNLOCK 69
#define MINI_EMPTY 70
#define MINI_EYE 71
#define MINI_16x16_LOCK 72
#define MINI_DEVICE_SETUP 73
#define MINI_LAST_VALID   MINI_DEVICE_SETUP // make this equal the last valid mini value 

#define NORMAL_FILE_ICON  MINI_LAST_VALID+1
#define EXEC_FILE_ICON NORMAL_FILE_ICON+1

// large icons
extern const char *expr_on[];
extern const char *expr_off[];	   
extern const char *error_result_expr[];
extern const char *expr_no_flow[];

// standard small icons
extern const char *cell_margin_xpm[]; 
extern const char *cell_pinstate_xpm[]; 
extern const char *cell_adapter_xpm[];
extern const char *cell_axis_xpm[];
extern const char *cell_cal_xpm[];
extern const char *cell_levels_xpm[];
extern const char *cell_log_xpm[];
extern const char *cell_mask_xpm[];
extern const char *cell_membit_xpm[];
extern const char *cell_msd_xpm[];
extern const char *cell_pat_xpm[];
extern const char *breakpoint_xpm[];
extern const char *memory_xpm[];
extern const char * wafer_xpm[];
extern const char *cell_patgroup_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed cell_pseq_xpm[];
extern const char *cell_pingroup_xpm[];
extern const char *cell_pin_xpm[];
extern const char *cell_pintype_xpm[];
extern const char *cell_plot_xpm[];
extern const char *cell_test_xpm[];
extern const char *cell_locked_test_xpm[];
extern const char *cell_locked_func_call[];
extern const char *cell_spec_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed cell_thread_xpm[];
// 146644 MEM 02-12-2013 removed cell_trigger_xpm[];
// 146644 MEM 02-12-2013 removed cell_uflow_xpm[];  
extern const char *cell_wav_xpm[];
extern const char *cell_expression_xpm[];
extern const char *cell_object_xpm[];
extern const char *cell_exec_xpm[];
// 146644 MEM 02-12-2013 removed cellcad_bm;
extern const char *enum_list_xpm[];
extern const char *cpp_xpm[];
extern const char *boolean_xpm[];
extern const char *cell_aliasmap_xpm[]; 
extern const char *format_set_xpm[]; // 147751 MEM 2013-04-22
extern const char *cell_bin_xpm[]; 
extern const char *cell_binmap_xpm[]; 
extern const char *cell_flow_xpm[]; 
extern const char *cell_opvar_xpm[]; 
// 146644 MEM 02-12-2013 for UDIG removed cell_patternmap_xpm[]; 
extern const char *cell_subflow_xpm[]; 
extern const char *cell_subflowi_xpm[]; 
extern const char *cell_extref_xpm[]; 
extern const char * cell_pat_setup_xpm[];
extern const char * cell_sync_ref_xpm[];
extern const char *cell_funccall_xpm[];
extern const char *cell_applib_xpm[];
extern const char *dirty_applib_xpm[];
extern const char *cell_immmode_xpm[];
extern const char *dirty_immmode_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed time_set_xpm[] 
// 146644 MEM 02-12-2013 removed econtext_xpm[];
extern const char *icosetup_xpm[];
extern const char *icodlog_xpm[];
extern const char *gdt_xpm[];
// 146644 MEM 02-12-2013 for UDIG removed signal_hdr_xpm[];
// 146644 MEM 02-12-2013  removed hardware_xpm[];
extern const char *pat_debug_xpm[];
extern const char *sheet_tree_close[];
extern const char *sheet_tree_open[];
extern const char *sheet_tree_private_close[];
extern const char *sheet_tree_private_open[];
extern const char *sheet_brk_pend[];
extern const char *sheet_brk_set[];
extern const char *sheet_brk_unset[];
extern const char *sheet_object[];
extern const char *sheet_expr[];
extern const char *param_xpm[];
extern const char *limittable_xpm[];
extern const char *search_path_xpm[];
extern const char *sermap_xpm[];
extern const char *ctest_xpm[];
extern const char *locked_ctest_xpm[];
// 145634 vsargsya 2013_11_07
extern const char *open_dialog_xpm[];

extern const char *locked_inh_test[];
extern const char *inh_test[];
extern const char *lock_12x12_xpm[];
extern const char *eye_xpm[];
extern const char *unlock_xpm[];
extern const char *empty_xpm[];
extern const char *lock_16x16_xpm[];
extern const char *DEVICE_SETUP_xpm[];

const char **mini2xpm( int minival );
int ev_type2mini ( ev_type objtype, stgcore::Privacy privacy = stgcore::Privacy::Public );

int FillIconMapTypes(const wxArrayInt& evtypes, wxImageList* imagelist, wxArrayInt* iconindex);
int FillIconMapStrings(const wxArrayString& evtypeStrs, wxImageList* imagelist, wxArrayInt* iconindex);


const char ** LTXGetExprBitmapData(ExprFundementalType fund_type);


/**
 * Essentially this is ev_type2mini then mini2xpm in one convenient global function.
 * 
 * @param obj_type the ev_type of the object to get
 * 
 * @return the bitmap data associated with the envision object.
 */
const char ** LTXGetObjectBitmapData(ev_type obj_type, stgcore::Privacy privacy = stgcore::Privacy::Public);


#endif
