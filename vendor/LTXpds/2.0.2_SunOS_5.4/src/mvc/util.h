/******************************************************************************
*
* Copyright (c) 2000, KL GROUP INC.  All Rights Reserved.
* http://www.klgroup.com
*
* This software is the confidential and proprietary information of KL
* Group, Inc. ("Confidential Information").  You shall not disclose such
* Confidential Information and shall use it only in accordance with the
* terms of the license agreement you entered into with KL Group.
*
* KL GROUP MAKES NO REPRESENTATIONS OR WARRANTIES ABOUT THE SUITABILITY
* OF THE SOFTWARE, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
* TO THE IMPLIED WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
* PURPOSE, OR NON-INFRINGEMENT. KL GROUP SHALL NOT BE LIABLE FOR ANY
* DAMAGES SUFFERED BY LICENSEE AS A RESULT OF USING, MODIFYING OR
* DISTRIBUTING THIS SOFTWARE OR ITS DERIVATIVES.
*
******************************************************************************/

#ifndef _xrtmvc_util_h_
#define _xrtmvc_util_h_

#include <time.h>
#include <X11/Intrinsic.h>
#include <Xm/Xm.h>

#if defined(_xrtmvc_util_c_) && defined(NDEBUG)
static char sccsid_h[] = "@(#)util.h	1.11 00/03/22    KL Group Inc.";
#endif

/* Only SunOS 4.1 doesn't define memmove */
#if sun && !SOLARIS
#	define memmove(a1, a2, n)		bcopy((a2), (a1), (n))
#endif

#ifdef assert
#   undef assert
#endif

#ifndef NDEBUG
#	define assert(ex)	{if (!(ex)){(void)fprintf(stderr,"Assert failed! %s:%d\n",__FILE__,__LINE__);abort();}}
#else
#	define assert(ex)
#endif

#define XrtMax(x, y)	(((x) > (y)) ? (x) : (y))
#define XrtMin(x, y)	(((x) < (y)) ? (x) : (y))

/*
 * Defines for compare functions
 */

#define CMP_GREATER_THAN  1
#define CMP_LESS_THAN    -1
#define CMP_EQUAL         0

/*
 * A little magic to make SunOS compile free of warnings with gcc -Wall
 */

#if defined(sun) && !defined(SOLARIS) && defined(__GNUC__)
int _flsbuf(unsigned char c, FILE *stream);
void bcopy(char *b1, char *b2, int length);
void fclose(FILE *stream);
int fflush(FILE *stream);
int fprintf(FILE *stream, char *format, ...);
int fputc(char c, FILE *stream);
int fputs(char *, FILE *fp);
void perror(char *s);
int printf(char *format, ...);
int sscanf(char *s, char *format, ... );
int strftime(char *buf, int bufsize, char *fmt, struct tm *tm);
double strtod(const char *str, char **ptr);
long strtol(const char *str, char **ptr, int base);
time_t time(time_t *tloc);
int tolower(int);
int toupper(int);
#endif

extern Boolean xrtmvc_StringCompare(const String in, const String test);
extern void xrtmvc_WarningMsgWidget(Widget w,
			String name, String type, String default_text,
			String *params, Cardinal *num_params);
extern void xrtmvc_WarningMsg(Widget w,
                  String name, String type, String default_text,
                  String *params, Cardinal *num_params);
extern void
#if !defined(_NO_PROTO) && __STDC__ && !defined(UNPROTOIZE) || defined(DEC_ULTRIX)
    xrtmvc_VaWarningMsg(Widget w,
                    String name, String type, String default_text, ...);
#else
    xrtmvc_VaWarningMsg();
#endif
extern void xrtmvc_ErrorMsg(Widget w,
		String name, String type, String default_text,
		String *params, Cardinal *num_params);


#endif /* _xrtmvc_util_h_ */


