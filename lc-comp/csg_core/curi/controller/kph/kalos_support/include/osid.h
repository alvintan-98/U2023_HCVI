
#ifndef _OSID_H
#define _OSID_H

/*
 * Identify the Operating System
 */

#ifdef __GNUC__
#define Kalos_i960 (1)
#define OSID_NAME "I960"
#else
#define Kalos_NT (1)
#define OSID_NAME "NT"
#endif

/*
 * Identify the product line
 */
extern int bKalos48;
extern int bKalos96;

#endif
