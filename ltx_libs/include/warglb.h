/*  Global variables for Sky Warrior Array Processor
 *
 *  Revision History:
 *  
 *  05-Dec-91   Wendy   Added include of warrior.h for type SKY_WAR definition
 *  22-Nov-91   FLB     Changed field messages from BYTE to char since that is what
 *                          is being put in it and what the compiler requires.
 *                      Added multiple inclusion protection.
 *  17-Dec-87   DB      make same as Sky's version
 *  10-Feb-86   DB
 */
#ifndef WARGLB_H
#define WARGLB_H

#include <util/ltx_trans_path.h>
#include "include/warrior.h"

#ifdef _LTX_CXX
extern "C"
    {
#endif

        /* START OF CONFIGURATION PARAMETER BLOCK FOR VINIT
         *
         *      CHANGES MUST BE MADE TO THIS PARAMETER BLOCK 
         *              FOR CONFIGURATION -- USER SHOULD CAREFULLY 
         *              TAILOR THESE TO THE TARGET SYSTEM
         *              CONFIGURATION.
         *
         *      ? = THE USER MAY ALTER THESE, BUT BE CAUTIOUS 
         *              SINCE THESE MAY HAVE SOME SIDE EFFECTS
         *              THAT MAY NOT BE DESIRED. CONSULT SKY
         *              CUSTOMER ENGINEERING IF YOU WANT TO 
         *              ALTER THESE ITEMS.
         *
         *      X = THESE ARE RESERVED BY SKY COMPUTERS.  
         *              MODIFICATIONS MAY BE DANGEROUS
         *
         *      DO "NOT" CHANGE THINGS BEYOND THIS PARAMETER BLOCK 
         *              WITHOUT FIRST CONSULTING WITH SKY COMPUTERS.
         *
         *      THIS BLOCK CAN BE DYNAMICALLY ALTERED AT RUN-TIME
         *              BY USING THE VMINIT CALL.  REFER TO THE 
         *              'WARRIOR REFERENCE MANUAL - CHAP. 5'
         */

typedef struct  war_dat {
        /*      SET ADDR32/END32 TO 0 IF NO 32-BIT MEMORY */
        LCOUNT  addr32;
        LCOUNT  end32;
 
        /*      default type/prec values */
        BYTE    pad1[3];
        BYTE    dtype;
        BYTE    pad2[2];
        BYTE    dprec;
        BYTE    dprec2;
 
        /*      warrior base address/interrupt vector start */
        SKY_WAR *basadr;
        LCOUNT  basvec;

        /*      segbgn/siz must include mvme204 csr space when present */
        LCOUNT  segbgn;
        LCOUNT  segsiz;

        /*      set v10map/v10end to 0 for non vme-10 specific systems
         *        - these are very special mapping constants
         *        for motorola vme-10's 'only'
         */
        LCOUNT  v10map;
        LCOUNT  v10end;

        /*      accumulator pointers should not be modified */
        LCOUNT  acptr1;
        LCOUNT  acptr2;
        LCOUNT  acptr3;

        /*      dual ported warrior constants */
        LCOUNT  vmxvme;
        LCOUNT  vme204;

        /*  vwait timeout counter */
        LCOUNT  timout;

        /*      sky reserved parameters */
        LCOUNT  pbuff17;
        LCOUNT  pbuff18;
        LCOUNT  pbuff19;
        LCOUNT  pbuff20;
        /*
         * end of configuration parameter block for vinit
         */

        LCOUNT  tmp1[20];           /*template size is 20*/
        LCOUNT  tmp2[20];
        LCOUNT  tmp3[20];
        LCOUNT  tmp4[20];

        LCOUNT  debug;
        LCOUNT  cpxflg;
        LCOUNT  dprflg;
        LCOUNT  accadr;          /*address of accumulator*/
        LCOUNT  accad2;
        LCOUNT  accad3;
        LCOUNT  accad4;
        LCOUNT  shfcnt;
        LCOUNT  ishift;
        LCOUNT  oshift;
        LCOUNT  dshift;

        LCOUNT  count;
        LCOUNT  remain;

        LCOUNT  chnmod;
        LCOUNT  chnbgn;
        LCOUNT  chnend;
        LCOUNT  chnsiz;
        LCOUNT  chnptr;
        LCOUNT  chnmax;

        BYTE    iniflg;
        BYTE    init_w_n[4];
        BYTE    pad3;               /*waste 1 byte to align the data*/

        LCOUNT  isadr1;
        LCOUNT  isadr2;
        LCOUNT  isadr3;
        LCOUNT  isadr4;

        LCOUNT  czero;
        LCOUNT  czero2;
        LCOUNT  czero3;
        LCOUNT  czero4;
        LCOUNT  posmsk;
        LCOUNT  xormsk;
        LCOUNT  log10e;
        LCOUNT  spone;
        LCOUNT  sponeb;
        LCOUNT  dpone;
        LCOUNT  dponeb;
        LCOUNT  dponec;
        LCOUNT  dponed;
        LCOUNT  accnum;
        LCOUNT  acptrn;
        LCOUNT  maxsiz;
        LCOUNT  vtop;

        BYTE    errnum;
        BYTE    errvp1;
        BYTE    errvp2;
        BYTE    errvp3;
        BYTE    errvp4;
        BYTE    pad4;

        SKY_WAR *apadr;
        LCOUNT  numwar;
        LCOUNT  curwar;

        LCOUNT  one;
        LCOUNT  oneb;

        COUNT   lremain;

        LCOUNT  lpcoun;
        LCOUNT  numelm;
        LCOUNT  retadr;
        LCOUNT  modadr;
        LCOUNT  numarg;
        LCOUNT  elem;
        LCOUNT  vinc1;
        LCOUNT  vinc2;
        LCOUNT  vinc3;
        LCOUNT  vfcoef;
        LCOUNT  maxfft;
        LCOUNT  blkadr;
        LCOUNT  bufst;
        LCOUNT  absbgn;
        LCOUNT  absend;
        LCOUNT  abssiz;

        LCOUNT  spare[14];

        /*temporary storage areas */
        LCOUNT  imppnt;
        LCOUNT  savea0;

        /*---variables used by interrupt routine */
        BYTE    progint;
        BYTE    progint1;
        BYTE    progint2;
        BYTE    progint3;
        BYTE    progint4;
        BYTE    pad6;               /*waste 1 to align*/

        /*--queue space counters */
        BYTE    qspace;
        BYTE    qspace_n[4];
        BYTE    pad7;               /*waste 1 to align*/

        /*--error messages table */
        COUNT   msgcnt;
        COUNT   msglen;
        char    messages[64][50];

        /*
         * parameter block for receiving segment data
         */

        LCOUNT  rsblk;
        LCOUNT  session;
        COUNT   segmt;
        COUNT   pad8;               /*not used*/
        LCOUNT  heapstr;
        LCOUNT  logaddr;
        LCOUNT  seglen;
        LCOUNT  bufadr;
        BYTE    rcvbuf[18];         /*receiving buffer*/

        /*
         * parameter block for connecting an interrupt
         * vector to an interrupt service routine
         */
        LCOUNT  cisblk;
        LCOUNT  isessn;
        COUNT   allibv;
        BYTE    pad9;               /*reserved byte*/
        BYTE    intvno;
        LCOUNT  lisvno;
        LCOUNT  jama4;

        /*
         * parameter block to allocate segment for the device registers
         */
        LCOUNT  gsgblk;
        LCOUNT  nsessn;
        COUNT   allphy;
        COUNT   mappio;
        LCOUNT  segnam;
        LCOUNT  regbas;
        LCOUNT  oneksg;

        /*
         * parameter block for asq
         */
        LCOUNT  asqblk;
        LCOUNT  tsessn;
        BYTE    allasq;
        BYTE    len20;
        LCOUNT  len80;
        LCOUNT  noasr;
        LCOUNT  pad10;

        /*
         * parameter block for system clock time
         */
        LCOUNT  timblk;
        LCOUNT  timems;

        /* area for storing the pointers to the user specified scratch buffer
         *  as defined in vinit or vminit calls
         */
        LCOUNT  accsav;
        LCOUNT  accsav2;
        LCOUNT  accsav3;
        LCOUNT  accsav4;
        }   WARDAT;

#ifdef _LTX_CXX
    }
#endif

#endif /* WARGLB_H */

