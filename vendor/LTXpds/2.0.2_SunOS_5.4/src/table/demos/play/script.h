/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This file is provided for demonstration and educational uses only.
* Permission to use, copy, modify and distribute this file for
* any purpose and without fee is hereby granted, provided that the
* above copyright notice and this permission notice appear in all
* copies, and that the name of KL Group not be used in advertising
* or publicity pertaining to this material without the specific,
* prior written permission of an authorized representative of
* KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY USERS AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifdef __XRT_SCRIPT
static char sccsid_h[] = "@(#)script.h	5.2	00/03/22 KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern Boolean load_script_file(String fname);
extern void save_script_file(String fname);
extern void run_script_file(String fname);
extern void create_titles(XrmDatabase db, String string);
extern void set_inherited_values(XrmDatabase db);

#else
extern Boolean load_script_file();
extern void save_script_file();
extern void run_script_file();
extern void create_titles();
extern void set_inherited_values();
#endif
extern MenuItem tbl_routine_menu[], xt_routine_menu[], script_routine_menu[];
