/*
 * Copyright (c) 2000, KL GROUP INC.  
 * ALL RIGHTS RESERVED 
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
 * KL GROUP MAKES NO REPRESENTATIONS AND EXTENDS NO WARRANTIES, EX-
 * PRESS OR IMPLIED, WITH RESPECT TO THE SOFTWARE, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR ANY PARTICULAR PURPOSE, AND THE WARRANTY AGAINST IN-
 * FRINGEMENT OF PATENTS OR OTHER INTELLECTUAL PROPERTY RIGHTS.  THE
 * SOFTWARE IS PROVIDED "AS IS", AND IN NO EVENT SHALL KL GROUP OR
 * ANY OF ITS AFFILIATES BE LIABLE FOR ANY DAMAGES, INCLUDING ANY
 * LOST PROFITS OR OTHER INCIDENTAL OR CONSEQUENTIAL DAMAGES 
 * RELATING TO THE USE OF THIS SOFTWARE.
 */

#ifdef __XRT_FILE
#ifdef NDEBUG
static char sccsid_h[] = "@(#)file.h	3.3	00/03/22 KL Group Inc.";
#endif
#endif

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int system(char *string);
int chdir(char *fname);
#endif

#ifdef _NO_PROTO
extern void		create_load_selector();
extern void		create_save_selector();
extern void		load_file();
#else
extern void		create_load_selector(Widget parent);
extern void		create_save_selector(Widget parent);
extern void		load_file(char *fname);
#endif
