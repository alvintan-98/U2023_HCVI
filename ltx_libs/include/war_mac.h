/*
 *--------------------------------------------------------------------------
 *
 *	****   Copyright (c) 1990 SKY Computers, Inc.,  ****
 *	****  27 Industrial Ave., Chelmsford, MA. 01824 ****
 >++
 *
 *  FILE: war_mac.h
 *
 *  Function:
 *	Contains macros that are used in the Warrior C library.
 *
 *  Calling Sequence: 
 *	See individual macro definitions for information.
 *
 *  Returns:
 *	See individual macros.
 *
 *  Implementation Details:
 *	See individual macros.
 *
 *  Known Anomolies:
 *	None.
 *
 >**
 *  Revision Information:
 *  Date	By	Base Rev	Changes Made....
 *  04/14/94    rjn     Fixed PREC_TYPE_NUM macro so vp would work on simulator
 *  02/02/94    rjn     Added VP_FILL_PREC_TYPE macro as part of change to reduce
 *                          vp overhead. Also removed PREC_NUM, PREC_CONV, and
 *                          TYPE_NUM macros. Added PREC_TYPE_NUM macro.
 *  06/29/90	bc	00.00 beta	created module
 *  07/02/90	bc	00.00 beta	all macros are now upper case
 *
 >--
 *--------------------------------------------------------------------------
 */

#ifndef WARMACH
#define WARMACH

/*
 *  Macro definitions for getting stuff off the stack.  This is
 *  messy until we change all of the data types in each module.
 */
#define G_ADDRESS(p1, p2)  (p2)  = (DATAPTR)(p1)
#define G_NUMBER(p1, p2)   ((p2) = (*p1))
#define G_STRIDE(p1, p2)   ((p2) = (*p1))

/*
 *  Define the macros to convert type and precision into 
 *  index values.  Refer also to .../internal/warglobals.c
 *  for the data structures that contain the conversion values.
 *
 *  Note that these take advantage of how the characters are packed.
 */

/*
#define PREC_CONV(x,y) (((x) + (y)) & 0x1f)
#define PREC_NUM(p1,p2) (p2) = \
	prec_index[PREC_CONV((W_ULONG)(*(char *)(p1)),\
		             (W_ULONG)(*((char *)(p1)+1)))]
#define TYPE_NUM(p1, p2) p2 = \
	type_index[((W_ULONG)(*(char *)(p1)) & 0x03)]
  
*/
                          
/*
 *  Macro to put type and precision info int the VP_INTFC structure
 */

#define VP_FILL_PREC_TYPE(p,prec,type,size)\
    ((VP_INTFC *) (p))->w3_type=vp_type_tbl_ptr[(type)].w3_type;\
    ((VP_INTFC *) (p))->w12_type=vp_type_tbl_ptr[(type)].w12_type;\
    ((VP_INTFC *) (p))->w3_prec=vp_prec_tbl_ptr[(prec)].w3_prec;\
    ((VP_INTFC *) (p))->w12_prec=vp_prec_tbl_ptr[(prec)].w12_prec;\
    ((VP_INTFC *) (p))->type_index=(type);\
    ((VP_INTFC *) (p))->prec_index=(prec);\
    *((LCOUNT *)(size))=vp_prec_tbl_ptr[(prec)].prec_size
/*
 *  Change the following if we need a natural 'C' interface.
 */
typedef unsigned int	*W_DATA;	/* data on the stack */
typedef unsigned int	*W_SCAL;	/* scaler on the stack */
typedef unsigned int	*W_INCR;	/* scaler on the stack */
typedef unsigned int	*W_SIZE;	/* scaler on the stack */
typedef char		*W_ADDR;	/* vector address on the stack */
typedef char		*W_RADDR;	/* return address on the stack */
typedef unsigned int	*W_LADDR;	/* long pointer on the stack */
typedef unsigned int	*W_CHAR;	/* pointer to chars */

/*
 * Print macros - can not use variable arguments
 */
#define PRINTF1(a1)                printf((a1))
#define PRINTF2(a1,a2)             printf((a1),(a2))
#define PRINTF3(a1,a2,a3)          printf((a1),(a2),(a3))
#define PRINTF4(a1,a2,a3,a4)       printf((a1),(a2),(a3),(a4))
#define PRINTF5(a1,a2,a3,a4,a5)    printf((a1),(a2),(a3),(a4),(a5))
#define PRINTF6(a1,a2,a3,a4,a5,a6) printf((a1),(a2),(a3),(a4),(a5),(a6))


/*
 *  Address translation on the host side.
 */
#define AT_AP2HST(addr)	AT_SP2HST(AT_AP2SP(addr))

#define AT_AP2SP(addr)	\
	((W_ULONG)get_i860_phys_addr((W_ULONG)(addr),0) - \
	(W_ULONG)kernel_infop->mem_start)

#define AT_HST2AP(addr)	\
	AT_SP2AP(AT_HST2SP((addr)))

#define AT_HST2SP(addr)	\
	((W_ULONG)(addr) - HSTstartmem)

#define AT_SP2AP(addr)	\
    ((W_ULONG)(addr) - \
     ((W_ULONG)kernel_infop->h_userarea - (W_ULONG)HSTstartmem) + \
     (W_ULONG)kernel_infop->v_userarea)

#define AT_SP2HST(addr)	((W_ULONG)(addr) + HSTstartmem)
#define AT_SP2VME(addr)	(addr - SPvmemagic)
#define AT_SP2VSB(addr)	(addr)


/*  Following macro is uded by simulator routines to convert the precision and
 *  type into a number. It accesses the vps_prec_type_table in tc/vp_data.c
 *  to extract the number using the precision and type information passed to 
 *  it as an index.
*/

#define PREC_TYPE_NUM(prec,type)\
    vps_prec_type_tbl_ptr[(((COUNT)prec)*3)+(COUNT)(type)]

/* ======================================================================
 *
 *  The following macros are used for parameter validation.  They may
 *  be set to null to gain performance once the application programs
 *  are fully tested and debugged.
 *
 * ======================================================================
 */

#ifdef WARLIBFAST
#define WARREADY()

#define CHECK_ACC1(x)
#define CHECK_ACC2(x)
#define CHECK_ACC3(x)

#define CHECK_CHAIN_BUFFER 
#define CHECK_CHAIN_ON
#define CHECK_CHAIN_OFF

/*
 *  Add some template debug features.
 */
#define MODNAME(p1)
#define ACCWARNING(x)
#define SKYWAITWARN()

/*
 *  Handy debug facilities.
 */
#define W_TRACE(x)

#else
#define WARREADY()	if (!(wd.ready)) return(SKYERR_NOINIT)

#define LTX_WARREADY()	if (!(wd.ready)) gen_fault(VP_SKY3_ERR_NOINIT, NO)

#define CHECK_CHAIN_BUFFER \
	if (wd.chbuffindex > wd.chbuffsize) \
	    { \
	    printf ("Chaining error, index is %d, max size is %d.\n", \
		    wd.chbuffindex, wd.chbuffsize); \
	    return (SKYERR_CHAINOV); \
	    }

#define CHECK_CHAIN_ON if (wd.chainflag != W_TRUE) \
				return (SKYERR_CHAINOFF);
#define CHECK_CHAIN_OFF if (wd.chainflag == W_TRUE) \
				return (SKYERR_CHAINON);

#define LTX_CHECK_CHAIN_ON if (wd.chainflag != W_TRUE) \
				gen_fault(VP_SKY3_ERR_CHAINOFF, NO);
#define LTX_CHECK_CHAIN_OFF if (wd.chainflag == W_TRUE) \
				gen_fault(VP_SKY3_ERR_CHAINON, NO);

/*
 *  Add some template debug features.
 */
#define MODNAME(p1)	wd.modulename = (p1)
#define ACCWARNING(x)	if (wd.debug_print) accwarning(x)
#define SKYWAITWARN()	if (wd.debug_print) skywaitwarn()

#endif	    /* end not WARLIBFAST */

#endif

/* ---------------------- End of Module -------------------------------- */

