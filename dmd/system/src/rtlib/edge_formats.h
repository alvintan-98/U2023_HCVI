
/********************************************************************
 * edge_formats.h													*
 *																	*
 * This include must reside in $Common/Include because scan.l		*
 * contains the parser statement for the K2 formats.  If the K2		*
 * formats are not present in the K1 include, then scan will NOT	*
 * compile.  A functions was added to the K2 formats in scan.l to	*
 * validate that the right formats are used in the correct env.		*
 *																	*
 * Revision History:												*
 *	3/15/02; S. Griffin												*
 *		+ Moved the K1 edge format definitions from ktypes.h		*
 *		+ Added the K2 edge format definitions.						*
 *	6/18/02; S. Griffin												*
 *		+ Changed FMT_EDMD_ to FMT_EDMD.							*
 *																	*
 ********************************************************************/
//##ModelId=3FCF75A40019
#ifndef _EDGEFORMATS_H
#define _EDGEFORMATS_H


/*
 * edge formats
 */
typedef enum {

/* K1 Compatible Formats */
/* --------------------- */
  FMT_G2L,  /* go to low */
  FMT_G2H,  /* go to high */
  FMT_G2D,  /* go to data */
  FMT_G2D_, /* go to data bar */
  FMT_G2Z,  /* go to high Z */
  FMT_G2VHH, /* go to VHH */
  FMT_CNT,  /* continue */
  FMT_EL,   /* expect low */
  FMT_EH,   /* expect high */
  FMT_ED,   /* expect data */
  FMT_ED_,  /* expect data bar */
  FMT_EM,   /* expect midband */
  FMT_DC,   /* dont' care */
  FMT_OW,   /* open window */
  FMT_STAY, /* stay, must be paired F1,F2 or F3,F4 */
  FMT_DCLK,  /* double clock, must be specified for all edges used */

/* K2 Drive Formats */
/* ---------------- */
   FMT_G2AM,   /* Go to AddrM */
   FMT_G2AM_,  /* Go to AddrM bar */
   FMT_G2AN,   /* Go to Addr N */
   FMT_G2AN_,  /* Go to Addr N bar */
   FMT_G2DGM,   /* Go to DataGen M */
   FMT_G2DGM_,  /* Go to DataGen M bar */
   FMT_G2DGN,   /* Go to DataGen N */
   FMT_G2DGN_,  /* Go to DataGen N bar */
   FMT_G2DGO,   /* Go to DataGen O */
   FMT_G2DGO_,  /* Go to DataGen O bar */
   FMT_G2DGP,   /* Go to DataGen P */
   FMT_G2DGP_,  /* Go to DataGen P bar */
   FMT_G2LVM,   /* Go to Logic Vector M */
   FMT_G2LVM_,  /* Go to Logic Vector M bar */
   FMT_G2LVN,   /* Go to Logic Vector N */
   FMT_G2LVN_,  /* Go to Logic Vector N bar */
   FMT_G2LVO,   /* Go to Logic Vector O */
   FMT_G2LVO_,  /* Go to Logic Vector O bar */
   FMT_G2LVP,   /* Go to Logic Vector P */
   FMT_G2LVP_,  /* Go to Logic Vector P bar */
   FMT_G2DALT,   /* Go to Data Alt */
   FMT_G2DALT_,  /* Go to Data Alt */

/* K2 Expect Formats */
/* ------------------*/
   FMT_EAM,   /* Expect Addr M */
   FMT_EAM_,  /* Expect Addr M bar */
   FMT_EAN,   /* Expect Addr N */
   FMT_EAN_,  /* Expect Addr N bar */
   FMT_EDGM,   /* Expect DataGen M */
   FMT_EDGM_,  /* Expect DataGen M bar */
   FMT_EDGN,   /* Expect DataGen N */
   FMT_EDGN_,  /* Expect DataGen N bar */
   FMT_EDGO,   /* Expect DataGen O */
   FMT_EDGO_,  /* Expect DataGen O bar */
   FMT_EDGP,   /* Expect DataGen P */
   FMT_EDGP_,  /* Expect DataGen P bar */
   FMT_ELVM,   /* Expect Logic Vector M */
   FMT_ELVM_,  /* Expect Logic Vector M bar */
   FMT_ELVN,   /* Expect Logic Vector N */
   FMT_ELVN_,  /* Expect Logic Vector N bar */
   FMT_ELVO,   /* Expect Logic Vector O */
   FMT_ELVO_,  /* Expect Logic Vector O bar */
   FMT_ELVP,   /* Expect Logic Vector P */
   FMT_ELVP_,  /* Expect Logic Vector P bar */
   FMT_EDALT,   /* Expect Data Alt */
   FMT_EDALT_,  /* Expect Data Alt bar */
   FMT_EDM,   /* Expect Data Mask */
   FMT_EDMD,  /* Expect Data Multi-DUT */

/* K2 Misc. Formats */
/* ---------------- */
   FMT_G2DF,   /* Go to Data Fail */
   FMT_G2DF_  /* Go To Data Fail bar */
} EDGE_FORMAT;

#endif

