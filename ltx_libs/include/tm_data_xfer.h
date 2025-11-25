#ifndef TM_DATA_XFER_H
#define TM_DATA_XFER_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987, LTX Corporation
 *
 *
 *  TM_DATA_XFER.H -- Header file for tm data transfers 
 *
 *  Revision:   01-Oct-87   DST     Created file from MS.H
 *              09-Nov-87   JEZ     Added action packet size macros.  
 *              08-Jan-88   DAW     Added CONVERT_SET_LEN macro.
 *              11-Jan-88   DAW     Added vd_ptr macros.
 *              13-Jan-88   DAW     Added AP_OPCODE() macro.
 *              05-Feb-88   JEZ     Added ANS_LEN macro and added BOOLEAN macros
 *              21-Dec-89   JEZ     Added ANS_BYTE() macro.
 *		97-11-11    pk	    add support for PPC aligned AP read/write routines
 *		97-12-31    pk      use getVd*() routines for PPC to fetch Variable Data
 *					from action packets;
 *				    add putAns*() macros for PPC
 *              01-03-05    pssm    SPR LTXun14139 - replaced references to PPC603_TARGET by VXWORKS or PPC_TARGET
 *                                                   (depending on the goal)
 */
 

/* 
 *  Read from action packet
 */ 

#define AP_WORD()           (*ap_ptr.w++)	/* works the same for 68K, and PPC */

#ifdef PPC_TARGET
#define AP_FLOAT()          getApFloat()
#define AP_LWORD()          getApLword()
#define AP_DOUBLE()         getApDouble()
#define AP_INT()            getApInt()
#define AP_BOOLEAN()        getApBool()
#define AP_LCOUNT()         getApLcount()

#define AP_BYTE_PTR()       getApBptr()
#define AP_WD_PTR()         getApWptr()
#define AP_FLT_PTR()        getApFptr()
#define AP_LWD_PTR()        getApLwptr()
#define AP_DBL_PTR()        getApDptr()
#define AP_INT_PTR()        getApIptr()
#define AP_BOOL_PTR()       getApBlptr()
#define AP_LCT_PTR()        getApLctptr()

#else	/* PPC_TARGET */
#define AP_FLOAT()          (*ap_ptr.f++)
#define AP_LWORD()          (*ap_ptr.l++)
#define AP_DOUBLE()         (*ap_ptr.d++)
#define AP_INT()            (*ap_ptr.i++)
#define AP_BOOLEAN()        (*ap_ptr.bl++)
#define AP_LCOUNT()         (*ap_ptr.lc++)

#define AP_WD_PTR()         (*ap_ptr.wp++)
#define AP_FLT_PTR()        (*ap_ptr.fp++)
#define AP_LWD_PTR()        (*ap_ptr.lp++)
#define AP_DBL_PTR()        (*ap_ptr.dp++)
#define AP_INT_PTR()        (*ap_ptr.ip++)
#define AP_BOOL_PTR()       (*ap_ptr.blp++)
#define AP_LCT_PTR()        (*ap_ptr.lcp++)
#endif	/* PPC_TARGET */

/* 
 *  Read from Variable Data area
 */ 

#define VD_WORD()           (*vd_ptr.w++)	/* works the same for 68K, and PPC */

#ifdef PPC_TARGET
#define VD_FLOAT()          getVdFloat()
#define VD_LWORD()          getVdLword()
#define VD_DOUBLE()         getVdDouble()
#define VD_INT()            getVdInt()
#define VD_BOOLEAN()        getVdBool()
#define VD_LCOUNT()         getVdLcount()

#define VD_BYTE_PTR()       getVdBptr()
#define VD_WD_PTR()         getVdWptr()
#define VD_FLT_PTR()        getVdFptr()
#define VD_LWD_PTR()        getVdLwptr()
#define VD_DBL_PTR()        getVdDptr()
#define VD_INT_PTR()        getVdIptr()
#define VD_BOOL_PTR()       getVdBlptr()
#define VD_LCT_PTR()        getVdLctptr()

#else	/* PPC_TARGET */

#define VD_FLOAT()          (*vd_ptr.f++)
#define VD_LWORD()          (*vd_ptr.l++)
#define VD_DOUBLE()         (*vd_ptr.d++)
#define VD_INT()            (*vd_ptr.i++)
#define VD_BOOLEAN()        (*vd_ptr.bl++)
#define VD_LCOUNT()         (*vd_ptr.lc++)

#define VD_WD_PTR()         (*vd_ptr.wp++)
#define VD_FLT_PTR()        (*vd_ptr.fp++)
#define VD_LWD_PTR()        (*vd_ptr.lp++)
#define VD_DBL_PTR()        (*vd_ptr.dp++)
#define VD_INT_PTR()        (*vd_ptr.ip++)
#define VD_BOOL_PTR()       (*vd_ptr.blp++)
#define VD_LCT_PTR()        (*vd_ptr.lcp++)
#endif	/* PPC_TARGET */

/*
 *  Deal with action packet size
 */

#define AP_1ST_OPCODE()     (*(ap_loc + 1))
#define GET_AP_SIZE()       (*ap_loc)
#define PUT_AP_SIZE(val)    *ap_loc = val 
#define INC_AP_LOC(val)     ap_loc += val
#define AP_OPCODE()         (*(ap_ptr.w - 1))

/*
 *  Deal with answer packet size (size is in bytes)
 */

#define ANS_LEN(val)    *ans_loc  = val

/*
 *  Write to answer buffer
 */

#define ANS_BYTE(val)       *ans_ptr.b++ = val
#define ANS_WORD(val)       *ans_ptr.w++ = val

#ifdef PPC_TARGET
#define ANS_FLOAT(_val)      putAnsFloat(_val)
#define ANS_LWORD(_val)      putAnsLword(_val)
#define ANS_DOUBLE(_val)     putAnsDouble(_val)
#define ANS_INT(_val)        putAnsInt(_val)
#define ANS_BOOLEAN(_val)    putAnsBool(_val)
#define ANS_LCOUNT(_val)     putAnsLcount(_val)

#define ANS_WD_PTR(_val)     putAnsWptr(_val)
#define ANS_FLT_PTR(_val)    putAnsFptr(_val)
#define ANS_LWD_PTR(_val)    putAnsLwptr(_val)
#define ANS_DBL_PTR(_val)    putAnsDptr(_val) 
#define ANS_INT_PTR(_val)    putAnsIptr(_val) 
#define ANS_BOOL_PTR(_val)   putAnsBlptr(_val) 
#define ANS_LCT_PTR(_val)    putAnsLcptr(_val)   

#else	/* PPC_TARGET */

#define ANS_FLOAT(val)      *ans_ptr.f++ = val
#define ANS_LWORD(val)      *ans_ptr.l++ = val
#define ANS_DOUBLE(val)     *ans_ptr.d++ = val
#define ANS_INT(val)        *ans_ptr.i++ = val
#define ANS_BOOLEAN(val)    *ans_ptr.bl++ = val
#define ANS_LCOUNT(val)     *ans_ptr.lc++ = val

#define ANS_WD_PTR(val)     *ans_ptr.wp++ = val
#define ANS_FLT_PTR(val)    *ans_ptr.fp++ = val
#define ANS_LWD_PTR(val)    *ans_ptr.lp++ = val
#define ANS_DBL_PTR(val)    *ans_ptr.dp++ = val 
#define ANS_INT_PTR(val)    *ans_ptr.ip++ = val 
#define ANS_BOOL_PTR(val)   *ans_ptr.blp++ = val 
#define ANS_LCT_PTR(val)    *ans_ptr.lcp++ = val   

#endif	/* PPC_TARGET */
/*
 *  Macro to update answer pointers to the next answer. 
 */

#define NEXT_ANS()                                        \
        ans_loc      = (LWORD *) ((WORD *)ans_loc + ((*ans_loc) / sizeof(WORD)) + 2);\
        ans_ptr.w    = (WORD *)(ans_loc + 1);             \
        *ans_loc     = 0;

/*
 *  Convert a set length from # of bits to length in bytes
 */
                                    /* # of bytes to end of set        */
#define CONVERT_SET_LEN( num_bits )    (((num_bits + 15) >> 3) & ~BIT0)

                                    /* # of bytes to end of set using 
                                       the action packet               */
#define AP_SET_LEN()                   CONVERT_SET_LEN( AP_WORD() )

                                    /* move Action Packet pointer past
                                       the set of bits                 */
#define AP_SET_END( set_offset )       ap_ptr.b += set_offset

                                    /* Adjust for bank #               */
#define SET_TO_BANK                    ((LWORD)ap_ptr.w - cset_adjust)

                                    /* Adjust channel data for the bank */
#define READ_CHANNEL()           ((*(LWORD *)SET_TO_BANK) >> set_shift)

#define CHANNELS( chan, set_offset )   AP_SET_END( set_offset ); \
                                       chan = READ_CHANNEL()


#endif /* TM_DATA_XFER_H */
