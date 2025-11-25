/* This file is a prototype header for the "simulated" interface to the
 * Berkeley regular expression code. On SUN, it is two wrapper
 * functions, implemented using functions regcmp and regex, found in
 * /usr/lib/libc.a. On APOLLO, it is empty, since these functions are
 * what is found in /usr/lib/libc.a.
 *
 *	Revision History:
 *
 *      99-07-27  yux   add re_del() to free compiled_pattern for SUN_TARGET
 *	99-07-16  alam  Re-wrote these funtions using regcomp() and regexec() for Solaris 7
 */
#ifndef REGEX_H
#define REGEX_H

#if defined(LINUX_TARGET)

char *re_comp (const char *pat);
int   re_exec (const char *str);
void  re_del ();

#else  
extern "C" {
char *re_comp (const char *pat);
int   re_exec (const char *str);
};
#endif /* LINUX_TARGET */
#endif /* not REGEX_H */

