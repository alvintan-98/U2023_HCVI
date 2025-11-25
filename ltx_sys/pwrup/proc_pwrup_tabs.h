/* tcif_pwrup_tabs.h  -   prototype header for tcif_pwrup_tabs.c
 */
/* Revision History
 *
 *  96-01-29    pk      SPR# 8110 - add a EXACT_MATCH bit flag for the variation
 *                          filed in the powrup table structures, so that
 *                          check_if_legal() can decide whether to require an
 *                          exact variation match or an >= variation match
 *  91-11-14    jfs     Created (ANSI Conversion).
 */

#ifndef TCIF_PWRUP_TABS_H
#define TCIF_PWRUP_TABS_H

#include  "include/pwrup_structs.h"

#define EXACT_MATCH_REQUIRED    0x8000  /* if this bit is on, check_if_legal() will only
                                         * allow an exact board  variation match to pass
                                         */

extern TMID_CONFIG       *tmid_config;
extern COUNT             tmid_config_ct;
extern CRATE_INFO        *crate_info_tab;
extern COUNT             info_tab_ct;
extern TH_USER_SLOT_DATA *user_slot_tab;
extern COUNT             user_slot_ct;
                                       
#endif /* TCIF_PWRUP_TABS_H */

