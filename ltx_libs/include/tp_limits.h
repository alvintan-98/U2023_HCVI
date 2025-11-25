/* tp_limits.h -- establishes limit parameters for test program menus */
/*
 *  Revision History
 *
 *  09-01-92        alb     - Created for spr 3096
 *
 */

#ifndef TP_LIMITS_H
#define TP_LIMITS_H

#ifdef _LTX_CXX
    extern "C" {
#endif
                                     
#define MAX_TP_LIST  1000            /* max no. of items in operator_tp file */
#define MAX_TP_LEVEL_COUNT 1000      /* max no. of entries per level */
#define MAX_LEVEL 9                  /* highest allowed level count */
#define MAX_ITEMS_MENU_1  MAX_TP_LIST  /* max no. of entries in single
                                          line menus */
#define MAX_ITEMS_MENU_2  64         /* max no. of double line menu entries */

#ifdef _LTX_CXX
 }
#endif

#endif  /* TP_LIMITS_H */
