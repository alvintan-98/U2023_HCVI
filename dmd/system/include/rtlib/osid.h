
#ifndef _OSID_H
#define _OSID_H

/*
 * Identify the Operating System
 */

#ifdef __GNUC__
#define Kalos_i960 (1)
//#define Kalos_Tester (1)
#define OSID_NAME "Linux"
#else
#define Kalos_NT (1)
#define Kalos_Host (1)
#define OSID_NAME "Linux"
#endif

/*
 * Identify the version of WindRiver
 */
#define KALOS_II_AE (1)

/*
 * Identify the product line
 */
extern int bKalos48;
extern int bKalos96;
#define KALOS_ARCH_2 (1)

/*
 * Enable 128 slices
 */
#ifndef MATURITY_128
#define MATURITY_128
#endif

#endif
