/*--------------------------------------------------------------------------
 *
 *	****   Copyright (c) 1990 SKY Computers, Inc.,  ****
 *	****  27 Industrial Ave., Chelmsford, MA. 01852 ****
 >++
 *
 *@(#)FILE: war_ops.h
 *
 *   Calling Sequence: See below
 *
 *@(#)Function: Include file w/ host opcode table for Warrior III
 *
 *   Implementation Details:
 *
 *   Restrictions:
 *	1. Use extrem care in changing this file.
 *	2. Do NOT make changes that are not necessary.
 *
 >**
 *   Revision Information:
 *	Date	   By	Base Rev	Changes Made....
 *	11/14/90   bc   S 0.20          added scatter/gather opcodes
 *	11/15/90   bc   S 0.20          added vmovat, vmovaf, vmeoffset,
 *					vsboffset
 *      01/07/91   bwj  S 1.10          Fixed vmaxv, vminv opcodes.
 *	01/14/91   bwj  S 1.10          Purged comments, made control f's 1st.
 *      01/31/91   bc   S 2.00          added VMXML
 *      02/07/91   bc   S 2.00          added VTRANS
 *      03/07/91   bc   S 2.10          moved #inc user_ops.h down into
 *                                      table, deleted user_tbl.h, not used
 *      04/24/91   bc   S 2.10          fixed err in VDOT section - DPC had
 *                                      out-in-out, should be out-in-in
 *      06/12/91   bbs  S 3.00          Added VBURSTIN & VBUSTOUT
 *      06/28/91   bbs  S 3.00          Added VBURSTCTRL
 *      08/01/91   bc   D 3.00          added VDMA
 *      09/24/91   bc   S 4.10          VMAXM had all 3 vectors as input
 *                                      VNOT had both vectors as inputs
 *                                      VSP2D had V2_OUT for complex a 32B
 *                                      when it should be a 64B. Changed
 *                                      all w_ssvvnn to w_ssvvnnn
 *
 >--
 *--------------------------------------------------------------------------
 */

#include "include/SKYtype.h"

#define VDUMMY 0x0

/*
 * SKY supported data types.  These MUST NOT be changed.
 */
#define R_TYPE		0	/* Real		*/
#define C_TYPE		1	/* Complex	*/
#define M_TYPE		2	/* Mixed R&C	*/

/*
 * Sky supported data precisions.  These MUST NOT be changed.
 */
#define SP_PREC		0	/* 4 byte data */
#define DI_PREC		0	/* 4 byte data */
#define DF_PREC		0	/* 4 byte data */
#define DP_PREC		3	/* 8 byte data */
#define MM_PREC		6	/* Mixed  data */
#define IN_PREC		9	/* 2 byte data */
#define FR_PREC		9	/* 2 byte data */
#define BY_PREC		12	/* 1 byte data */

/*
 *  Available command block sizes
 */
#define NVEC_1          0x00010000
#define NVEC_2		0x00020000
#define NVEC_3		0x00030000
#define NVEC_4		0x00040000

/* 
 *  List the control functions.  Put these low and never
 *  change the order (put new control functions at the end of the
 *  current control functions, before the vector functions).
 */
#define VNONE	    0x0008
#define VABSET	    VNONE		/* @@vabset */
#define VACSET	    VABSET	+ 1	/* @@vacset */
#define VADDR	    VACSET	+ 1	/* @@vaddr */
#define VBLOCK	    VADDR	+ 1	/* @@vblock */
#define VBUS	    VBLOCK	+ 1	/* @@vbus */
#define VCBGN	    VBUS	+ 1	/* @@vcbgn */
#define VCEND	    VCBGN	+ 1	/* @@vcend */
#define VCEXE	    VCEND	+ 1	/* @@vcexe */
#define VCONT	    VCEXE	+ 1	/* @@vcont */
#define VCONTROL    VCONT	+ 1	/* @@vcontrol */
#define VCRDP	    VCONTROL   	+ 1	/* @@vcrdp */
#define VCWRP	    VCRDP	+ 1	/* @@vcwrp */
#define VDEBUG	    VCWRP	+ 1	/* @@vdebug */
#define VDONE	    VDEBUG	+ 1	/* @@vdone */
#define VFIDLE	    VDONE	+ 1	/* @@vfidle */
#define VFSTAT	    VFIDLE	+ 1	/* @@vfstat */
#define VINCR	    VFSTAT	+ 1	/* @@vincr */
#define VINIT	    VINCR	+ 1	/* @@vinit */
#define VNINIT	    VINIT	+ 1	/* @@vninit */
#define VNOP	    VNINIT	+ 1	/* @@vnop */
#define VNSELAP	    VNOP	+ 1	/* @@vnselap */
#define VNWAIT	    VNSELAP	+ 1	/* @@vnwait */
#define VOPCNT	    VNWAIT	+ 1	/* @@vopcnt */
#define VPREC	    VOPCNT	+ 1	/* @@vprec */
#define VRDPTR	    VPREC	+ 1	/* @@vrdptr */
#define VREPEATE    VRDPTR	+ 1	/* @@vrepeate */
#define VREPEATS    VREPEATE	+ 1	/* @@vrepeats */
#define VREPEATX    VREPEATS	+ 1	/* @@vrepeatx */
#define VSELAP	    VREPEATX    + 1	/* @@vselap */
#define VSKYID	    VSELAP	+ 1	/* @@vskyid */
#define VSLEEP	    VSKYID	+ 1	/* @@vsleep */
#define VTIMEOUT    VSLEEP	+ 1	/* @@vtimeout */
#define VTIMER	    VTIMEOUT	+ 1	/* @@vtimer */
#define VTYPE	    VTIMER	+ 1	/* @@vtype */
#define VWAIT	    VTYPE	+ 1	/* @@vwait */
#define VWHOST	    VWAIT	+ 1	/* @@vwhost */
#define VWRPTR	    VWHOST	+ 1	/* @@vwrptr */
#define VWTYPE	    VWRPTR	+ 1	/* @@vwtype */
#define VMEOFFSET   VWTYPE	+ 1	/* @@vmeoffset */
#define VSBOFFSET   VMEOFFSET	+ 1	/* @@vsboffset */
#define VBURSTIN    VSBOFFSET	+ 1	/* @@vburstin */
#define VBURSTOUT   VBURSTIN 	+ 1	/* @@vburstout */
#define VBURSTCTRL  VBURSTOUT	+ 1	/* @@vburstctrl */
#define VDMA        VBURSTCTRL  + 1     /* @@vdma */

#define VEND	0x40		/* leave space for more control functions */

/*
 *  These are the base entries for each host function.
 *  To add new functions, add an entry at the end of the
 *  list.  
 *
 *  GATHER and SCATTER are special opcodes that are utilized 
 *  by the 960 only.
 *
 *  Warning: 
 *	1.  Each new function must be have a multiple of 
 *	    VOFFSET entries.
 *	2.  Do NOT add user functions here.  Use the user_ops.h
 *	    include file.
 */
#define VOFFSET	    8	/*  offset between opcodes */

#define GATHER  VEND
#define SCATTER GATHER	+ VOFFSET*2
#define	VABS	SCATTER	+ VOFFSET*2
#define	VADD	VABS	+ VOFFSET
#define VAND	VADD	+ VOFFSET
#define VATAN	VAND	+ VOFFSET
#define VATN2	VATAN	+ VOFFSET
#define VB2SP	VATN2	+ VOFFSET
#define VBND	VB2SP	+ VOFFSET*2
#define VCDOT	VBND	+ VOFFSET
#define VCLIP	VCDOT	+ VOFFSET
#define VCMP	VCLIP	+ VOFFSET
#define VCMPM	VCMP	+ VOFFSET
#define VCMUL	VCMPM	+ VOFFSET
#define VCONJ	VCMUL	+ VOFFSET
#define VCONV	VCONJ	+ VOFFSET
#define	VCOS	VCONV	+ VOFFSET
#define	VCPIV	VCOS	+ VOFFSET
#define VD2SP	VCPIV	+ VOFFSET
#define VDFSP	VD2SP	+ VOFFSET
#define	VDIV	VDFSP	+ VOFFSET
#define VDOT	VDIV	+ VOFFSET
#define VDPSP	VDOT	+ VOFFSET
#define VEXPE	VDPSP	+ VOFFSET
#define VF2SP	VEXPE	+ VOFFSET
#define VSFFT	VF2SP	+ VOFFSET*2
#define VFIR	VSFFT	+ VOFFSET
#define VFRAC	VFIR	+ VOFFSET
#define VI2SP	VFRAC	+ VOFFSET
#define VIBND	VI2SP	+ VOFFSET*2
#define VICLP	VIBND	+ VOFFSET
#define VSIFT	VICLP	+ VOFFSET
#define VINT	VSIFT	+ VOFFSET
#define VLOGD	VINT	+ VOFFSET
#define VLOGE	VLOGD	+ VOFFSET
#define VMAX	VLOGE	+ VOFFSET
#define VMAXG	VMAX	+ VOFFSET
#define VMAXI	VMAXG	+ VOFFSET
#define VMAXM	VMAXI	+ VOFFSET
#define VMAXV	VMAXM	+ VOFFSET
#define VMCMM	VMAXV	+ VOFFSET
#define VMCMP	VMCMM	+ VOFFSET
#define VMGSQ	VMCMP	+ VOFFSET
#define VMIN	VMGSQ	+ VOFFSET
#define VMING	VMIN	+ VOFFSET
#define VMINI	VMING	+ VOFFSET
#define VMINM	VMINI	+ VOFFSET
#define VMINV	VMINM	+ VOFFSET
#define VMNMG	VMINV	+ VOFFSET
#define VMNMI	VMNMG	+ VOFFSET
#define VMNMV	VMNMI	+ VOFFSET
#define VMOV	VMNMV	+ VOFFSET
#define VMOVAF	VMOV	+ VOFFSET*2
#define VMOVAT	VMOVAF  + VOFFSET
#define VMSCM	VMOVAT	+ VOFFSET
#define VMSCP	VMSCM	+ VOFFSET
#define VMUL	VMSCP	+ VOFFSET
#define VMXMG	VMUL	+ VOFFSET
#define VMXMI	VMXMG	+ VOFFSET
#define VMXML   VMXMI   + VOFFSET
#define VMXML4	VMXML	+ VOFFSET
#define VMXMV	VMXML4	+ VOFFSET
#define VNAND	VMXMV	+ VOFFSET
#define VNEG	VNAND	+ VOFFSET
#define VNOT	VNEG	+ VOFFSET
#define VOR	VNOT	+ VOFFSET
#define VPIV	VOR	+ VOFFSET
#define VPOLY	VPIV	+ VOFFSET
#define VRAMP	VPOLY	+ VOFFSET
#define VSADD	VRAMP	+ VOFFSET
#define VSCML	VSADD	+ VOFFSET
#define VSCMM	VSCML	+ VOFFSET
#define VSCMP	VSCMM	+ VOFFSET
#define VSDIV	VSCMP	+ VOFFSET
#define VSET	VSDIV	+ VOFFSET
#define	VSIN	VSET	+ VOFFSET*2
#define VSLCT	VSIN	+ VOFFSET
#define VSMAX	VSLCT	+ VOFFSET
#define VSMIN	VSMAX	+ VOFFSET
#define VSMNM	VSMIN	+ VOFFSET
#define VSMUL	VSMNM	+ VOFFSET
#define VSMXM	VSMUL	+ VOFFSET
#define VSP2B	VSMXM	+ VOFFSET
#define VSP2D	VSP2B	+ VOFFSET
#define VSP2F	VSP2D	+ VOFFSET
#define VSP2I	VSP2F	+ VOFFSET
#define VSPDF	VSP2I	+ VOFFSET
#define VSPDP	VSPDF	+ VOFFSET
#define VSPIV	VSPDP	+ VOFFSET
#define VSQR	VSPIV	+ VOFFSET
#define VSQRT	VSQR	+ VOFFSET
#define VSSUB	VSQRT	+ VOFFSET
#define	VSUB	VSSUB	+ VOFFSET
#define VSUM	VSUB	+ VOFFSET
#define VSWAP	VSUM	+ VOFFSET
#define VTAN	VSWAP	+ VOFFSET*2
#define VTBLK	VTAN	+ VOFFSET
#define VTBLKI	VTBLK	+ VOFFSET
#define VTRANS  VTBLKI  + VOFFSET
#define VXOR	VTRANS	+ VOFFSET
#define VXPWY	VXOR	+ VOFFSET

/*
 *  VUSER marks the end of the user functions.  It MUST be
 *  the last SKY item defined.
 */
#define VUSER	VXPWY	+ VOFFSET

/*
 * Build the function code from the base index plus
 * combinations of data type and precision
 */
#define GATH32_OP	GATHER + SP_PREC + R_TYPE
#define GATH64_OP	GATHER + SP_PREC + C_TYPE
#define GATH128_OP      GATHER + DP_PREC + C_TYPE
#define GATH16_OP	GATHER + IN_PREC + R_TYPE

#define SCAT32_OP	SCATTER + SP_PREC + R_TYPE
#define SCAT64_OP	SCATTER + SP_PREC + C_TYPE
#define SCAT128_OP      SCATTER + DP_PREC + C_TYPE
#define SCAT16_OP	SCATTER + IN_PREC + R_TYPE

#define	ABSSPR_OP	VABS + SP_PREC + R_TYPE
#define	ABSDPR_OP	VABS + DP_PREC + R_TYPE

#define	ADDSPR_OP	VADD + SP_PREC + R_TYPE
#define	ADDDPR_OP	VADD + DP_PREC + R_TYPE
#define	ADDSPC_OP	VADD + SP_PREC + C_TYPE
#define	ADDDPC_OP	VADD + DP_PREC + C_TYPE

#define ANDDIR_OP	VAND + DI_PREC + R_TYPE

#define ATANSPR_OP	VATAN + SP_PREC + R_TYPE

#define ATN2SPC_OP	VATN2 + SP_PREC + C_TYPE

#define B2SPBYR_OP	VB2SP + BY_PREC + R_TYPE

#define BNDSPR_OP	VBND + SP_PREC + R_TYPE

#define CDOTSPC_OP	VCDOT + SP_PREC + C_TYPE
#define CDOTDPC_OP	VCDOT + DP_PREC + C_TYPE

#define CLIPSPR_OP	VCLIP + SP_PREC + R_TYPE

#define CMPSPR_OP	VCMP + SP_PREC + R_TYPE

#define CMPMSPR_OP	VCMPM + SP_PREC + R_TYPE

#define CMULSPC_OP	VCMUL + SP_PREC + C_TYPE
#define CMULDPC_OP	VCMUL + DP_PREC + C_TYPE

#define CONJSPC_OP	VCONJ + SP_PREC + C_TYPE
#define CONJDPC_OP	VCONJ + DP_PREC + C_TYPE

#define CONVSPR_OP	VCONV + SP_PREC + R_TYPE
#define CONVSPC_OP	VCONV + SP_PREC + C_TYPE
#define CONVDPR_OP	VCONV + DP_PREC + R_TYPE
#define CONVDPC_OP	VCONV + DP_PREC + C_TYPE
#define CONVMMR_OP	VCONV + MM_PREC + R_TYPE
#define CONVMMC_OP	VCONV + MM_PREC + C_TYPE

#define	COSSPR_OP	VCOS + SP_PREC + R_TYPE
#define	COSDPR_OP	VCOS + DP_PREC + R_TYPE

#define CPIVSPC_OP	VCPIV + SP_PREC + C_TYPE
#define CPIVDPC_OP	VCPIV + DP_PREC + C_TYPE

#define D2SPDIR_OP	VD2SP + DI_PREC + R_TYPE
#define D2SPDIC_OP	VD2SP + DI_PREC + C_TYPE

#define DFSPDFR_OP	VDFSP + DF_PREC + R_TYPE
#define DFSPDFC_OP	VDFSP + DF_PREC + C_TYPE

#define	DIVSPR_OP	VDIV + SP_PREC + R_TYPE
#define	DIVDPR_OP	VDIV + DP_PREC + R_TYPE
#define	DIVSPC_OP	VDIV + SP_PREC + C_TYPE
#define	DIVDPC_OP	VDIV + DP_PREC + C_TYPE

#define DOTSPR_OP	VDOT + SP_PREC + R_TYPE
#define DOTSPC_OP	VDOT + SP_PREC + C_TYPE
#define DOTDPR_OP	VDOT + DP_PREC + R_TYPE
#define DOTDPC_OP	VDOT + DP_PREC + C_TYPE

#define DPSPDPR_OP	VDPSP + DP_PREC + R_TYPE
#define DPSPDPC_OP	VDPSP + DP_PREC + C_TYPE

#define EXPESPR_OP	VEXPE + SP_PREC + R_TYPE

#define F2SPFRR_OP	VF2SP + FR_PREC + R_TYPE
#define F2SPFRC_OP	VF2SP + FR_PREC + C_TYPE

#define	FFTSPR_OP	VSFFT + SP_PREC + R_TYPE
#define	FFTSPC_OP	VSFFT + SP_PREC + C_TYPE

#define FIRSPR_OP	VFIR + SP_PREC + R_TYPE

#define FRACSPR_OP	VFRAC + SP_PREC + R_TYPE
#define FRACSPC_OP	VFRAC + SP_PREC + C_TYPE

#define I2SPINR_OP	VI2SP + IN_PREC + R_TYPE
#define I2SPINC_OP	VI2SP + IN_PREC + C_TYPE

#define IBNDSPR_OP	VIBND + SP_PREC + R_TYPE

#define ICLPSPR_OP	VICLP + SP_PREC + R_TYPE

#define	ISFTSPR_OP	VSIFT + SP_PREC + R_TYPE
#define	ISFTSPC_OP	VSIFT + SP_PREC + C_TYPE

#define INTSPR_OP	VINT + SP_PREC + R_TYPE
#define INTSPC_OP	VINT + SP_PREC + C_TYPE

#define LOGDSPR_OP	VLOGD + SP_PREC + R_TYPE

#define LOGESPR_OP	VLOGE + SP_PREC + R_TYPE

#define	MAXSPR_OP	VMAX + SP_PREC + R_TYPE

#define	MAXGSPR_OP	VMAXG + SP_PREC + R_TYPE

#define	MAXISPR_OP	VMAXI + SP_PREC + R_TYPE

#define	MAXMSPR_OP	VMAXM + SP_PREC + R_TYPE

#define	MAXVSPR_OP	VMAXV + SP_PREC + R_TYPE

#define MCMMSPR_OP	VMCMM + SP_PREC + R_TYPE

#define MCMPSPR_OP	VMCMP + SP_PREC + R_TYPE

#define MGSQSPC_OP	VMGSQ + SP_PREC + C_TYPE
#define MGSQDPC_OP	VMGSQ + DP_PREC + C_TYPE

#define	MINSPR_OP	VMIN + SP_PREC + R_TYPE

#define MINGSPR_OP	VMING + SP_PREC + R_TYPE

#define	MINISPR_OP	VMINI + SP_PREC + R_TYPE

#define	MINMSPR_OP	VMINM + SP_PREC + R_TYPE

#define	MINVSPR_OP	VMINV + SP_PREC + R_TYPE

#define MNMGSPR_OP	VMNMG + SP_PREC + R_TYPE

#define MNMISPR_OP	VMNMI + SP_PREC + R_TYPE

#define MNMVSPR_OP	VMNMV + SP_PREC + R_TYPE

#define	MOVSPR_OP	VMOV + SP_PREC + R_TYPE
#define	MOVSPC_OP	VMOV + SP_PREC + C_TYPE
#define	MOVDPR_OP	VMOV + DP_PREC + R_TYPE
#define	MOVDPC_OP	VMOV + DP_PREC + C_TYPE
#define	MOVINR_OP	VMOV + IN_PREC + R_TYPE
#define	MOVINC_OP	VMOV + IN_PREC + C_TYPE
#define	MOVBYR_OP	VMOV + BY_PREC + R_TYPE
#define	MOVBYC_OP	VMOV + BY_PREC + C_TYPE

#define	MOVAFSPR_OP	VMOVAF + SP_PREC + R_TYPE
#define	MOVAFSPC_OP	VMOVAF + SP_PREC + C_TYPE
#define	MOVAFDPR_OP	VMOVAF + DP_PREC + R_TYPE
#define	MOVAFDPC_OP	VMOVAF + DP_PREC + C_TYPE

#define	MOVATSPR_OP	VMOVAT + SP_PREC + R_TYPE
#define	MOVATSPC_OP	VMOVAT + SP_PREC + C_TYPE
#define	MOVATDPR_OP	VMOVAT + DP_PREC + R_TYPE
#define	MOVATDPC_OP	VMOVAT + DP_PREC + C_TYPE

#define MSCMSPR_OP	VMSCM + SP_PREC + R_TYPE

#define MSCPSPR_OP	VMSCP + SP_PREC + R_TYPE

#define	MULSPR_OP	VMUL + SP_PREC + R_TYPE
#define	MULDPR_OP	VMUL + DP_PREC + R_TYPE
#define	MULSPC_OP	VMUL + SP_PREC + C_TYPE
#define	MULDPC_OP	VMUL + DP_PREC + C_TYPE
#define	MULSPM_OP	VMUL + SP_PREC + M_TYPE
#define	MULDPM_OP	VMUL + DP_PREC + M_TYPE

#define MXMGSPR_OP	VMXMG + SP_PREC + R_TYPE

#define MXMISPR_OP	VMXMI + SP_PREC + R_TYPE

#define MXMLSPR_OP      VMXML + SP_PREC + R_TYPE
#define MXMLSPC_OP      VMXML + SP_PREC + C_TYPE
#define MXMLDPR_OP      VMXML + DP_PREC + R_TYPE
#define MXMLDPC_OP      VMXML + DP_PREC + C_TYPE

#define MXML4SPR_OP	VMXML4 + SP_PREC + R_TYPE

#define MXMVSPR_OP	VMXMV + SP_PREC + R_TYPE

#define NANDDIR_OP	VNAND + DI_PREC + R_TYPE

#define NEGSPR_OP	VNEG + SP_PREC + R_TYPE
#define NEGSPC_OP	VNEG + SP_PREC + C_TYPE
#define NEGDPR_OP	VNEG + DP_PREC + R_TYPE
#define NEGDPC_OP	VNEG + DP_PREC + C_TYPE

#define NOTDIR_OP	VNOT + DI_PREC + R_TYPE

#define ORDIR_OP	VOR + DI_PREC + R_TYPE

#define PIVSPR_OP	VPIV + SP_PREC + R_TYPE
#define PIVSPC_OP	VPIV + SP_PREC + C_TYPE
#define PIVDPR_OP	VPIV + DP_PREC + R_TYPE
#define PIVDPC_OP	VPIV + DP_PREC + C_TYPE

#define POLYSPR_OP	VPOLY + SP_PREC + R_TYPE
#define POLYSPC_OP	VPOLY + SP_PREC + C_TYPE

#define RAMPSPR_OP	VRAMP + SP_PREC + R_TYPE
#define RAMPDPR_OP	VRAMP + DP_PREC + R_TYPE

#define	SADDSPR_OP	VSADD + SP_PREC + R_TYPE
#define	SADDDPR_OP	VSADD + DP_PREC + R_TYPE
#define	SADDSPC_OP	VSADD + SP_PREC + C_TYPE
#define	SADDDPC_OP	VSADD + DP_PREC + C_TYPE

#define SCMLSPC_OP	VSCML + SP_PREC + C_TYPE
#define SCMLDPC_OP	VSCML + DP_PREC + C_TYPE

#define SCMMSPR_OP	VSCMM + SP_PREC + R_TYPE

#define SCMPSPR_OP	VSCMP + SP_PREC + R_TYPE

#define SDIVSPR_OP	VSDIV + SP_PREC + R_TYPE
#define SDIVSPC_OP	VSDIV + SP_PREC + C_TYPE
#define SDIVDPR_OP	VSDIV + DP_PREC + R_TYPE
#define SDIVDPC_OP	VSDIV + DP_PREC + C_TYPE

#define SETSPR_OP	VSET + SP_PREC + R_TYPE
#define SETSPC_OP	VSET + SP_PREC + C_TYPE
#define SETDPR_OP	VSET + DP_PREC + R_TYPE
#define SETDPC_OP	VSET + DP_PREC + C_TYPE
#define SETINR_OP	VSET + IN_PREC + R_TYPE
#define SETINC_OP	VSET + IN_PREC + C_TYPE
#define SETBYR_OP	VSET + BY_PREC + R_TYPE
#define SETBYC_OP	VSET + BY_PREC + C_TYPE

#define	SINSPR_OP	VSIN + SP_PREC + R_TYPE
#define	SINDPR_OP	VSIN + DP_PREC + R_TYPE

#define SLCTDIR_OP	VSLCT + DI_PREC + R_TYPE

#define SMAXSPR_OP	VSMAX + SP_PREC + R_TYPE

#define SMINSPR_OP	VSMIN + SP_PREC + R_TYPE

#define SMNMSPR_OP	VSMNM + SP_PREC + R_TYPE

#define	SMULSPR_OP	VSMUL + SP_PREC + R_TYPE
#define	SMULDPR_OP	VSMUL + DP_PREC + R_TYPE
#define SMULSPC_OP	VSMUL + SP_PREC + C_TYPE
#define	SMULDPC_OP	VSMUL + DP_PREC + C_TYPE
#define	SMULSPM_OP	VSMUL + SP_PREC + M_TYPE
#define	SMULDPM_OP	VSMUL + DP_PREC + M_TYPE

#define SMXMSPR_OP	VSMXM + SP_PREC + R_TYPE

#define SP2BSPR_OP	VSP2B + SP_PREC + R_TYPE

#define SP2DSPR_OP	VSP2D + SP_PREC + R_TYPE
#define SP2DSPC_OP	VSP2D + SP_PREC + C_TYPE

#define SP2FSPR_OP	VSP2F + SP_PREC + R_TYPE
#define SP2FSPC_OP	VSP2F + SP_PREC + C_TYPE

#define SP2ISPR_OP	VSP2I + SP_PREC + R_TYPE
#define SP2ISPC_OP	VSP2I + SP_PREC + C_TYPE

#define SPDFSPR_OP	VSPDF + SP_PREC + R_TYPE
#define SPDFSPC_OP	VSPDF + SP_PREC + C_TYPE

#define SPDPSPR_OP	VSPDP + SP_PREC + R_TYPE
#define SPDPSPC_OP	VSPDP + SP_PREC + C_TYPE

#define SPIVSPR_OP	VSPIV + SP_PREC + R_TYPE
#define SPIVSPC_OP	VSPIV + SP_PREC + C_TYPE
#define SPIVDPR_OP	VSPIV + DP_PREC + R_TYPE
#define SPIVDPC_OP	VSPIV + DP_PREC + C_TYPE

#define SQRSPR_OP	VSQR + SP_PREC + R_TYPE
#define SQRSPC_OP	VSQR + SP_PREC + C_TYPE
#define SQRDPR_OP	VSQR + DP_PREC + R_TYPE
#define SQRDPC_OP	VSQR + DP_PREC + C_TYPE

#define SQRTSPR_OP	VSQRT + SP_PREC + R_TYPE
#define SQRTDPR_OP	VSQRT + DP_PREC + R_TYPE

#define SSUBSPR_OP	VSSUB + SP_PREC + R_TYPE
#define SSUBSPC_OP	VSSUB + SP_PREC + C_TYPE
#define SSUBDPR_OP	VSSUB + DP_PREC + R_TYPE
#define SSUBDPC_OP	VSSUB + DP_PREC + C_TYPE

#define	SUBSPR_OP	VSUB + SP_PREC + R_TYPE
#define	SUBDPR_OP	VSUB + DP_PREC + R_TYPE
#define	SUBSPC_OP	VSUB + SP_PREC + C_TYPE
#define	SUBDPC_OP	VSUB + DP_PREC + C_TYPE

#define SUMSPR_OP	VSUM + SP_PREC + R_TYPE
#define SUMSPC_OP	VSUM + SP_PREC + C_TYPE
#define SUMDPR_OP	VSUM + DP_PREC + R_TYPE
#define SUMDPC_OP	VSUM + DP_PREC + C_TYPE

#define SWAPSPR_OP	VSWAP + SP_PREC + R_TYPE
#define SWAPSPC_OP	VSWAP + SP_PREC + C_TYPE
#define SWAPINR_OP	VSWAP + IN_PREC + R_TYPE
#define SWAPINC_OP	VSWAP + IN_PREC + C_TYPE
#define SWAPBYR_OP	VSWAP + BY_PREC + R_TYPE
#define SWAPBYC_OP	VSWAP + BY_PREC + C_TYPE

#define TANSPR_OP	VTAN + SP_PREC + R_TYPE

#define TBLKSPR_OP	VTBLK + SP_PREC + R_TYPE
#define TBLKSPC_OP	VTBLK + SP_PREC + C_TYPE

#define TBLKISPR_OP	VTBLKI + SP_PREC + R_TYPE
#define TBLKISPC_OP	VTBLKI + SP_PREC + C_TYPE

#define TRANSSPR_OP	VTRANS + SP_PREC + R_TYPE
#define TRANSSPC_OP	VTRANS + SP_PREC + C_TYPE
#define TRANSDPR_OP	VTRANS + DP_PREC + R_TYPE
#define TRANSDPC_OP     VTRANS + DP_PREC + C_TYPE

#define XORDIR_OP	VXOR + DI_PREC + R_TYPE

#define XPWYSPR_OP	VXPWY + SP_PREC + R_TYPE

/*
 * DMA data type & vector use defines
 */
#define V1_IN_8B	(VECIN | DMA8)
#define V1_IN_18B	(VECIN | DMA8)
#define V1_IN_16B	(VECIN | DMA16)
#define V1_IN_32B	(VECIN | DMA32)
#define V1_IN_64B	(VECIN | DMA64)
#define V1_IN_128B	(VECIN | DMA128)
#define V1_OUT_8B	(VECOUT | DMA8)
#define V1_OUT_16B	(VECOUT | DMA16)
#define V1_OUT_32B	(VECOUT | DMA32)
#define V1_OUT_64B	(VECOUT | DMA64)
#define V1_OUT_128B	(VECOUT | DMA128)
#define V1_SCR_8B	(VECSCRATCH | DMA8)
#define V1_SCR_16B	(VECSCRATCH | DMA16)
#define V1_SCR_32B	(VECSCRATCH | DMA32)
#define V1_SCR_64B	(VECSCRATCH | DMA64)
#define V1_SCR_128B	(VECSCRATCH | DMA128)

#define V2_IN_8B	((VECIN | DMA8) << 8)
#define V2_IN_18B	((VECIN | DMA8) << 8)
#define V2_IN_16B	((VECIN | DMA16) << 8)
#define V2_IN_32B	((VECIN | DMA32) << 8)
#define V2_IN_64B	((VECIN | DMA64) << 8)
#define V2_IN_128B	((VECIN | DMA128) << 8)
#define V2_OUT_8B	((VECOUT | DMA8) << 8)
#define V2_OUT_16B	((VECOUT | DMA16) << 8)
#define V2_OUT_32B	((VECOUT | DMA32) << 8)
#define V2_OUT_64B	((VECOUT | DMA64) << 8)
#define V2_OUT_128B	((VECOUT | DMA128) << 8)
#define V2_SCR_8B	((VECSCRATCH | DMA8) << 8)
#define V2_SCR_16B	((VECSCRATCH | DMA16) << 8)
#define V2_SCR_32B	((VECSCRATCH | DMA32) << 8)
#define V2_SCR_64B	((VECSCRATCH | DMA64) << 8)
#define V2_SCR_128B	((VECSCRATCH | DMA128) << 8)

#define V3_IN_8B	((VECIN | DMA8) << 16)
#define V3_IN_18B	((VECIN | DMA8) << 16)
#define V3_IN_16B	((VECIN | DMA16) << 16)
#define V3_IN_32B	((VECIN | DMA32) << 16)
#define V3_IN_64B	((VECIN | DMA64) << 16)
#define V3_IN_128B	((VECIN | DMA128) << 16)
#define V3_OUT_8B	((VECOUT | DMA8) << 16)
#define V3_OUT_16B	((VECOUT | DMA16) << 16)
#define V3_OUT_32B	((VECOUT | DMA32) << 16)
#define V3_OUT_64B	((VECOUT | DMA64) << 16)
#define V3_OUT_128B	((VECOUT | DMA128) << 16)
#define V3_SCR_8B	((VECSCRATCH | DMA8) << 16)
#define V3_SCR_16B	((VECSCRATCH | DMA16) << 16)
#define V3_SCR_32B	((VECSCRATCH | DMA32) << 16)
#define V3_SCR_64B	((VECSCRATCH | DMA64) << 16)
#define V3_SCR_128B	((VECSCRATCH | DMA128) << 16)

#define V4_IN_8B	((VECIN | DMA8) << 24)
#define V4_IN_18B	((VECIN | DMA8) << 24)
#define V4_IN_16B	((VECIN | DMA16) << 24)
#define V4_IN_32B	((VECIN | DMA32) << 24)
#define V4_IN_64B	((VECIN | DMA64) << 24)
#define V4_IN_128B	((VEC_IN | DMA128) << 24)
#define V4_OUT_8B	((VECOUT | DMA8) << 24)
#define V4_OUT_16B	((VECOUT | DMA16) << 24)
#define V4_OUT_32B	((VECOUT | DMA32) << 24)
#define V4_OUT_64B	((VECOUT | DMA64) << 24)
#define V4_OUT_128B	((VECOUT | DMA128) << 24)
#define V4_SCR_8B	((VECSCRATCH | DMA8) << 24)
#define V4_SCR_16B	((VECSCRATCH | DMA16) << 24)
#define V4_SCR_32B	((VECSCRATCH | DMA32) << 24)
#define V4_SCR_64B	((VECSCRATCH | DMA64) << 24)
#define V4_SCR_128B	((VECSCRATCH | DMA128) << 24)


/*
 * Vector information structure for the SPCB
 */
typedef struct
       {
        H32  opcode;
	H32  dmainfo;
       } VINFO;

/*
 *  This is the host opcode table. If it's not in this table, 
 *  it won't get done.  When adding function, make sure that
 *  the i860 wrapper routine name is defined in the comment 
 *  field as follows.
 */
#ifdef VNINIT_DEFINED

VINFO op_table[] = 
    {

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x08 control function */
    { VDUMMY, VDUMMY	},	/* 0x09 control function */
    { VDUMMY, VDUMMY	},	/* 0x0a control function */
    { VDUMMY, VDUMMY	},	/* 0x0b control function */
    { VDUMMY, VDUMMY	},	/* 0x0c control function */
    { VDUMMY, VDUMMY	},	/* 0x0d control function */
    { VDUMMY, VDUMMY	},	/* 0x0e control function */
    { VDUMMY, VDUMMY	},	/* 0x0f control function */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x10 control function */
    { VDUMMY, VDUMMY	},	/* 0x11 control function */
    { VDUMMY, VDUMMY	},	/* 0x12 control function */
    { VDUMMY, VDUMMY	},	/* 0x13 control function */
    { VDUMMY, VDUMMY	},	/* 0x14 control function */
    { VDUMMY, VDUMMY	},	/* 0x15 control function */
    { VDUMMY, VDUMMY	},	/* 0x16 control function */
    { VDUMMY, VDUMMY	},	/* 0x17 control function */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x18 control function */
    { VDUMMY, VDUMMY	},	/* 0x19 control function */
    { VDUMMY, VDUMMY	},	/* 0x1a control function */
    { VDUMMY, VDUMMY	},	/* 0x1b control function */
    { VDUMMY, VDUMMY	},	/* 0x1c control function */
    { VDUMMY, VDUMMY	},	/* 0x1d control function */
    { VDUMMY, VDUMMY	},	/* 0x1e control function */
    { VDUMMY, VDUMMY	},	/* 0x1f control function */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x20 control function */
    { VDUMMY, VDUMMY	},	/* 0x21 control function */
    { VDUMMY, VDUMMY	},	/* 0x22 control function */
    { VDUMMY, VDUMMY	},	/* 0x23 control function */
    { VDUMMY, VDUMMY	},	/* 0x24 control function */
    { VDUMMY, VDUMMY	},	/* 0x25 control function */
    { VDUMMY, VDUMMY	},	/* 0x26 control function */
    { VDUMMY, VDUMMY	},	/* 0x27 control function */

/* VDUMMY @w_none */
    { VDUMMY, VDUMMY	},	/* 0x28 control function */
    { VDUMMY, VDUMMY	},	/* 0x29 control function */
    { VWAIT,  VDUMMY	},	/* 0x2a control function */
    { VDUMMY, VDUMMY	},	/* 0x2b control function */
    { VDUMMY, VDUMMY	},	/* 0x2c control function */
    { VDUMMY, VDUMMY	},	/* 0x2d control function */
    { VDUMMY, VDUMMY	},	/* 0x2e control function */
    { VDUMMY, VDUMMY	},	/* 0x2f control function */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x30 control function */
    { VDUMMY, VDUMMY	},	/* 0x31 control function */
    { VDUMMY, VDUMMY	},	/* 0x32 control function */
    { VDUMMY, VDUMMY	},	/* 0x33 control function */
    { VDUMMY, VDUMMY	},	/* 0x34 control function */
    { VDUMMY, VDUMMY	},	/* 0x35 control function */
    { VDUMMY, VDUMMY	},	/* 0x36 control function */
    { VDUMMY, VDUMMY	},	/* 0x37 control function */

/* VDUMMY @w_invalid */
    { VDUMMY, VDUMMY	},	/* 0x38 control function */
    { VDUMMY, VDUMMY	},	/* 0x39 control function */
    { VDUMMY, VDUMMY	},	/* 0x3a control function */
    { VDUMMY, VDUMMY	},	/* 0x3b control function */
    { VDUMMY, VDUMMY	},	/* 0x3c control function */
    { VDUMMY, VDUMMY	},	/* 0x3d control function */
    { VDUMMY, VDUMMY	},	/* 0x3e control function */
    { VDUMMY, VDUMMY	},	/* 0x3f control function */

/* @@@ Start of the Vector functions */

/* GATHER @w_vivn */
    { GATH32_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { GATH64_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */ 
    { GATH128_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, M_TYPE */
    { GATH16_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { VDUMMY, VDUMMY	},	/* BY_PREC, R_TYPE */
    { VDUMMY, VDUMMY	},	/* BY_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* SCATTER @w_vvin */
    { SCAT32_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { SCAT64_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */ 
    { SCAT128_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, M_TYPE */
    { SCAT16_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { VDUMMY, VDUMMY	},	/* BY_PREC, R_TYPE */
    { VDUMMY, VDUMMY	},	/* BY_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VABS @w_vvn */
    { ABSSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { ABSDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VADD	@w_vvvn	*/
    { ADDSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { ADDSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY },	/* SP_PREC, M_TYPE */
    { ADDDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { ADDDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VAND @w_vvvn */
    { ANDDIR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VATAN @w_vvn */
    { ATANSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VATN2 @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { ATN2SPC_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VB2SP @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, M_TYPE */
    { VDUMMY, VDUMMY	},	/* IN_PREC, R_TYPE */
    { VDUMMY, VDUMMY	},	/* IN_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { B2SPBYR_OP | NVEC_2, V1_IN_16B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* BY_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VBND @w_vvvn */
    { BNDSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCDOT @w_svvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { CDOTSPC_OP | NVEC_3, V1_OUT_64B | V2_IN_64B | V3_IN_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { CDOTDPC_OP | NVEC_3, V1_OUT_128B | V2_IN_128B | V3_IN_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCLIP @w_svvn */
    { CLIPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCMP @w_vvvn */
    { CMPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCMPM @w_vvvn */
    { CMPMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCMUL @w_vvvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { CMULSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { CMULDPC_OP | NVEC_3, V1_IN_128B | V2_IN_128B | V3_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCONJ @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { CONJSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { CONJDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VCONV @w_vvvnn */
    { CONVSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { CONVSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B }, 
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { CONVDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B }, 
    { CONVDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B}, 
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { CONVMMR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { CONVMMC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B }, 

/* VCOS @w_vvn	*/
    { COSSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { COSDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VCPIV @w_svvvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { CPIVSPC_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { CPIVDPC_OP | NVEC_4, V1_IN_128B | V2_IN_128B | V3_IN_128B | V4_OUT_128B},
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VD2SP @w_vvn */
    { D2SPDIR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { D2SPDIC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VDFSP @w_vvn */
    { DFSPDFR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { DFSPDFC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VDIV	@w_vvvn	*/
    { DIVSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { DIVSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY },	/* SP_PREC, M_TYPE */
    { DIVDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { DIVDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VDOT @w_svvn */
    { DOTSPR_OP | NVEC_3, V1_OUT_32B | V2_IN_32B | V3_IN_32B },
    { DOTSPC_OP | NVEC_3, V1_OUT_64B | V2_IN_64B | V3_IN_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { DOTDPR_OP | NVEC_3, V1_OUT_64B | V2_IN_64B | V3_IN_64B },
    { DOTDPC_OP | NVEC_3, V1_OUT_128B | V2_IN_128B | V3_IN_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VDPSP @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { DPSPDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { DPSPDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VEXPE @w_vvn */
    { EXPESPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VF2SP @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, M_TYPE */
    { F2SPFRR_OP | NVEC_2, V1_IN_16B | V2_OUT_32B },
    { F2SPFRC_OP | NVEC_2, V1_IN_32B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VFFT	@w_vvn */
    { FFTSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_64B },
    { FFTSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VFIR @w_vvvnn */
    { FIRSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VFRAC @w_vvn */
    { FRACSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { FRACSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VI2SP @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, M_TYPE */
    { I2SPINR_OP | NVEC_2, V1_IN_16B | V2_OUT_32B },
    { I2SPINC_OP | NVEC_2, V1_IN_32B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VIBND @w_vvvn */
    { IBNDSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VICLP @w_svvn */
    { ICLPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSIFT @w_vvn */
    { ISFTSPR_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { ISFTSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VINT @w_vvn */
    { INTSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { INTSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VLOGD @w_vvn */
    { LOGDSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VLOGE @w_vvn */
    { LOGESPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMAX	@w_vvvn */
    { MAXSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMAXG @w_ssvvnnn */
    { MAXGSPR_OP | NVEC_4, V1_OUT_32B | V2_OUT_32B | V3_IN_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMAXI @w_svn */
    { MAXISPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMAXM @w_vvvn */
    { MAXMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMAXV @w_svn */
    { MAXVSPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMCMM @w_vvvn */
    { MCMMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMCMP @w_vvvn */
    { MCMPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMGSQ @w_vvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { MGSQSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { MGSQDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMIN	@w_vvvn */
    { MINSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMING @w_ssvvnnn */
    { MINGSPR_OP | NVEC_4, V1_OUT_32B | V2_OUT_32B | V3_IN_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMINI @w_svn */
    { MINISPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMINM @w_vvvn */
    { MINMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B},
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMINV @w_svn */
    { MINVSPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMNMG @w_ssvvnnn */
    { MNMGSPR_OP | NVEC_4, V1_OUT_32B | V2_OUT_32B | V3_IN_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMNMI @w_svn */
    { MNMISPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMNMV @w_svn */
    { MNMVSPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMOV	@w_vvn */
    { MOVSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { MOVSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { MOVDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { MOVDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, M_TYPE */
    { MOVINR_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { MOVINC_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { MOVBYR_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { MOVBYC_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VMOVAF @w_vvn */
    { MOVAFSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { MOVAFSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { MOVAFDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { MOVAFDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMOVAT @w_vvn */
    { MOVATSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { MOVATSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { MOVATDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { MOVATDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMSCM @w_svvn */
    { MSCMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMSCP @w_svvn */
    { MSCPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VMUL	@w_vvvn */
    { MULSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { MULSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { MULSPM_OP | NVEC_3, V1_IN_64B | V2_IN_32B | V3_OUT_64B },
    { MULDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { MULDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    { MULDPM_OP | NVEC_3, V1_IN_128B| V2_IN_64B | V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VMXMG @w_ssvvnnn */
    { MXMGSPR_OP | NVEC_4, V1_OUT_32B | V2_OUT_32B | V3_IN_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMXMI @w_svn */
    { MXMISPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMXML @w_vvvsss */
    { MXMLSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B},
    { MXMLSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B},
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { MXMLDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B},
    { MXMLDPC_OP | NVEC_3, V1_IN_128B | V2_IN_128B | V3_OUT_128B},
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMXML4 @w_vvvn */
    { MXML4SPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B},
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VMXMV @w_svn */
    { MXMVSPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VNAND @w_vvvn */
    { NANDDIR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VNEG @w_vvn */
    { NEGSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { NEGSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { NEGDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { NEGDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VNOT @w_vvn */
    { NOTDIR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VOR @w_vvvn */
    { ORDIR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VPIV @w_svvvn */
    { PIVSPR_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_IN_32B | V4_OUT_32B },
    { PIVSPC_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { PIVDPR_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { PIVDPC_OP | NVEC_4, V1_IN_128B | V2_IN_128B | V3_IN_128B | V4_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VPOLY @w_svvvn */
    { POLYSPR_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_IN_32B | V4_OUT_32B },
    { POLYSPC_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VRAMP @w_ssvn */
    { RAMPSPR_OP | NVEC_3,  V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { RAMPDPR_OP | NVEC_3,  V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSADD @w_svvn */
    {SADDSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    {SADDSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY },	/* SP_PREC, M_TYPE */
    {SADDDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    {SADDDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VSCML @w_svvn */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, R_TYPE */
    { SCMLSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { SCMLDPC_OP | NVEC_3, V1_IN_128B | V2_IN_128B | V3_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSCMM @w_svvn */
    { SCMMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSCMP @w_svvn */
    { SCMPSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSDIV @w_svvn */
    { SDIVSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { SDIVSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SDIVDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { SDIVDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSET @w_svn */
    { SETSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { SETSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SETDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { SETDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, M_TYPE */
    { SETINR_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { SETINC_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { SETBYR_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { SETBYC_OP | NVEC_2, V1_IN_16B | V2_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VSIN @w_vvn */
    { SINSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SINDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, C_TYPE */

/* VSLCT @w_svvvn */
    { SLCTDIR_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_IN_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSMAX @w_svvn */
    { SMAXSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSMIN @w_svvn */
    { SMINSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSMNM @w_svvn */
    { SMNMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSMUL @w_svvn */
    {SMULSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    {SMULSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    {SMULSPM_OP | NVEC_3, V1_IN_32B | V2_IN_64B | V3_OUT_64B },
    {SMULDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    {SMULDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    {SMULDPM_OP | NVEC_3, V1_IN_64B | V2_IN_128B| V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VSMXM @w_svvn */
    { SMXMSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSP2B @w_vvn */
    { SP2BSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSP2D @w_vvn */
    { SP2DSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { SP2DSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSP2F @w_vvn */
    { SP2FSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_16B },
    { SP2FSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSP2I @w_vvn */
    { SP2ISPR_OP | NVEC_2, V1_IN_32B | V2_OUT_16B },
    { SP2ISPC_OP | NVEC_2, V1_IN_64B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSPDF @w_vvn */
    { SPDFSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { SPDFSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSPDP @w_vvn */
    { SPDPSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_64B },
    { SPDPSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSPIV @w_ssvvn */
    { SPIVSPR_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_IN_32B | V4_OUT_32B },
    { SPIVSPC_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SPIVDPR_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_IN_64B | V4_OUT_64B },
    { SPIVDPC_OP | NVEC_4, V1_IN_128B | V2_IN_128B | V3_IN_128B |V4_OUT_128B},
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSQR @w_vvn  */
    { SQRSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { SQRSPC_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SQRDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { SQRDPC_OP | NVEC_2, V1_IN_128B | V2_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSQRT @w_vvn */
    { SQRTSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SQRTDPR_OP | NVEC_2, V1_IN_64B | V2_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSSUB @w_svvn */
    { SSUBSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { SSUBSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SSUBDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { SSUBDPC_OP | NVEC_3, V1_IN_128B | V2_IN_128B | V3_OUT_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSUB	@w_vvvn */
    { SUBSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { SUBSPC_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY },	/* SP_PREC, M_TYPE */
    { SUBDPR_OP | NVEC_3, V1_IN_64B | V2_IN_64B | V3_OUT_64B },
    { SUBDPC_OP | NVEC_3, V1_IN_128B| V2_IN_128B| V3_OUT_128B},
    { VDUMMY, VDUMMY },	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, R_TYPE */
    { VDUMMY, VDUMMY },	/* MP_PREC, C_TYPE */

/* VSUM @w_svn */
    { SUMSPR_OP | NVEC_2, V1_OUT_32B | V2_IN_32B },
    { SUMSPC_OP | NVEC_2, V1_OUT_64B | V2_IN_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { SUMDPR_OP | NVEC_2, V1_OUT_64B | V2_IN_64B },
    { SUMDPC_OP | NVEC_2, V1_OUT_128B | V2_IN_128B },
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VSWAP @w_vvvvn */
    { SWAPSPR_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_OUT_32B | V4_OUT_32B },
    { SWAPSPC_OP | NVEC_4, V1_IN_64B | V2_IN_64B | V3_OUT_64B | V4_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* MP_PREC, M_TYPE */
    { SWAPINR_OP | NVEC_4, V1_IN_16B | V2_IN_16B | V3_OUT_16B | V4_OUT_16B },
    { SWAPINC_OP | NVEC_4, V1_IN_32B | V2_IN_32B | V3_OUT_32B | V4_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* IN_PREC, M_TYPE */
    { SWAPBYR_OP | NVEC_4, V1_IN_16B | V2_IN_16B | V3_OUT_16B | V4_OUT_16B },
    { SWAPBYC_OP | NVEC_4, V1_IN_16B | V2_IN_16B | V3_OUT_16B | V4_OUT_16B },
    { VDUMMY, VDUMMY 	},	/* BY_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* NOT DEFINED     */

/* VTAN @w_vvn */
    { TANSPR_OP | NVEC_2, V1_IN_32B | V2_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VTBLK @w_vvvn */
    { TBLKSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { TBLKSPC_OP | NVEC_3, V1_IN_32B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VTBLKI @w_vvvn */
    { TBLKISPR_OP | NVEC_3, V1_IN_16B | V2_IN_32B | V3_OUT_32B },
    { TBLKISPC_OP | NVEC_3, V1_IN_16B | V2_IN_64B | V3_OUT_64B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VTRANS @w_vvss */
    { TRANSSPR_OP | NVEC_4, V1_IN_32B | V2_OUT_32B | V3_IN_32B | V4_IN_32B},
    { TRANSSPC_OP | NVEC_4, V1_IN_64B | V2_OUT_64B | V3_IN_32B | V4_IN_32B},
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { TRANSDPR_OP | NVEC_4, V1_IN_64B | V2_OUT_64B | V3_IN_32B | V4_IN_32B},
    { TRANSDPC_OP | NVEC_4, V1_IN_128B | V2_OUT_128B | V3_IN_32B | V4_IN_32B},
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VXOR @w_vvvn */
    { XORDIR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/* VXPWY @w_vvvn */
    { XPWYSPR_OP | NVEC_3, V1_IN_32B | V2_IN_32B | V3_OUT_32B },
    { VDUMMY, VDUMMY 	},	/* SP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* SP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, C_TYPE */
    { VDUMMY, VDUMMY 	},	/* DP_PREC, M_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, R_TYPE */
    { VDUMMY, VDUMMY 	},	/* MM_PREC, C_TYPE */

/*
 *  Put the user defined entries here.
 */
    { -1 }
     };

#else

extern VINFO op_table[];

#endif  /* VNINIT_DEFINED */

/* ---------------------- End of Module -------------------------------- */

