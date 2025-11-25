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

#if defined(__XRT_FILE) && defined(NDEBUG)
static char sccsid_h[] = "@(#)file.h	5.3	00/03/22 KL Group Inc.";
#endif

#ifndef _NO_PROTO
extern void		create_load_selector(Widget);
extern void		create_save_script_selector(Widget);
extern void		create_load_script_selector(Widget);
extern void		create_save_selector(Widget);
extern void     create_save_values_selector(Widget);
extern void		load_file(String fname);
extern void		reset(void);

#else
extern void		create_load_selector();
extern void		create_load_script_selector();
extern void		create_save_script_selector();
extern void		create_save_selector();
extern void     create_save_values_selector();
extern void		load_file();
extern void		reset();
#endif
