/*
** Copyright (C) Trillium A Division of LTX 1996
**               ALL RIGHTS RESERVED
**
** Author: Todd Kemmerling
** Module: tester_types.h
** Created: Feb 01, 1996
** Description: This file is used in the file rtus_bit_codes.h and the license server
   code contained in stage 0 of the build. This file has been broken out so that
   tester type identification is stage independant.

   History:
   04/14/98 -las- Changed instances of Delta NT to Fusion DS and EVs_DNT to
                  EVs_FDS or EVs_FHF or EVs_FUSION_G - LTXsj20404          

*/

#ifndef TESTER_TYPES_H
#define TESTER_TYPES_H


#define EVs_AM		0x1			/* Arraymaster */
#define EVs_VM 		0x2			/* Validmaster */
#define EVs_VMP		0x4			/* Validmaster */
#define EVs_MM		0x8			/* Micromaster */
#define EVs_MM2		0x10			/* Micromaster II */
#define EVs_MMP		0x20			/* Micromaster Plus */
#define EVs_DM		0x40			/* Deltamaster */
#define EVs_MM2H	0x80			/* MicroMaster II H */
#define EVs_D100        0x100                   /* Delta Series D100*/
#define EVs_D50         0x200                   /* Delta Series D50*/
#define EVs_D50C        0x400                   /* Delta Series D50C */
#define EVs_DET         0x800                   /* DeltaET / AL7260 */
#define EVs_SM		0x1000			/* Synchromaster */
#define EVs_DST         0x2000                  /* DeltaST - Delta50 with ST */
#define EVs_DSC         0x4000                  /* DeltaSC - Delta50C with ST */
#define EVs_SE		    0x8000			/* E Series */
#define EVs_DSTE	0x10000			/* Delta/STE */
#define EVs_D50D	0x20000			/* Delta50D */
#define EVs_FDS 	0x40000 		/* Fusion DS */ 
#define EVs_FHF 	0x80000 		/* Fusion HF */ 
#define EVs_SYS_MAX	0x40000000		/* end of system types */

#endif

