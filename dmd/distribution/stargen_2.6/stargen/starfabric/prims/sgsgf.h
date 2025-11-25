#ifndef __SGSGF_H__
#define __SGSGF_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgsgf.h,v $ $Revision: 1.12 $ (StarGen) $Date: 2004/02/26 19:10:17 $
 */

#include "sgprims.h"

#define SG_SGF_RESPONSE_REQ 0x1


/* Generic Blank Header */
typedef
struct
{
     U32                     DW0;
     U32                     DW1;
     U32                     DW2;
     U32                     DW3;
} Header;

typedef
struct
{
     U32 DW[4];
}FrameLine;

typedef
struct
{
     Header hdr;
     FrameLine data[8];   /* an array of 8 lines = 4 DWords each */
}Frame;

/*  function prototypes of sgf object routines */

void SG_sgf(U32 object_id, U32 opcode, void *op, PS32 status);   
void m_BuildPayload(U32 PayLoad, U8 Start);
void m_PrintFrame(Frame* Frm);

U32  Get_DW(Frame* Frm,U8 DWNum);

/* bandwidth reservation frame */
void Create_16(Frame* Frm, U8 tcin, U32 pathin,
               U8 atcin, U8 soin,
               U16 bwreqin, U32 bwmcastgrpin);
void Show_16(Frame* Frm);

/* special you are-i am frame */
void Create_19(Frame* Frm,SG_SGF_SpecBehavior behavin, 
               U8 node_funcin, U8 ARSin, U8 TDISin, U32 FIDin); 
void Show_19(Frame* Frm);

/* special CoS update/set credit frame */
void Create_22(Frame* Frm, SG_SGF_SpecBehavior behavin, U8 arcin, U8 awccin, U8 ircin, U8 iwccin, U8 hparcin,
               U8 hpawccin, U8 mcastcin, U8 arrcin, U8 arwcin, U8 hpircin,
               U8 hpiwccin, U8 prcin, U8 pwcin);
void Show_22(Frame* Frm);

/* special turn update/set credit frame */
void Create_23(Frame* Frm, SG_SGF_SpecBehavior behavin, U8 t0rcin, U8 t0wccin, U8 t1rcin, U8 t1wccin, U8 t2rcin, 
               U8 t2wccin, U8 t3rcin, U8 t3wccin, U8 t4rcin, U8 t4wccin, U8 t5rcin, 
               U8 t5wccin, U8 t6rcin, U8 t6wccin, U8 t7rcin, U8 t7wccin);
void Show_23(Frame* Frm);

/*      SGF Type that uses this method */
void Set_FrameSize(Frame* Frm,U8 sizein);           /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_FrameSize(Frame* Frm);                     /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_CoS(Frame* Frm,SG_SGF_COSType cosin);      /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_CoS(Frame* Frm);                           /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_TurnCnt(Frame* Frm,U8 tcin);               /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_TurnCnt(Frame* Frm);                       /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_Path(Frame* Frm,U32 pathin);               /* 1, 2, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U32  Get_Path(Frame* Frm);                          /* 1, 2, 4, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_Trans(Frame* Frm,U8 transin);              /* 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_Trans(Frame* Frm);                         /* 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_LO(Frame* Frm,SG_SGF_FrameOverhead loin);  /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_LO(Frame* Frm);                            /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_Oper(Frame* Frm,SG_SGF_FrameOperation operin);/* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
U8   Get_Oper(Frame* Frm);                          /* 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 */
void Set_ATC(Frame* Frm,U8 atcin);                  /* 16 */
U8   Get_ATC(Frame* Frm);                           /* 16 */
void Set_SO(Frame* Frm,SG_SGF_BW_Sec_Op soin);      /* 16, 17 */
U8   Get_SO(Frame* Frm);                            /* 16, 17 */
void Set_BWReq(Frame* Frm,U16 bwreqin);             /* 16, 17 */
U16  Get_BWReq(Frame* Frm);                         /* 16, 17 */
void Set_BWMCastGrp(Frame* Frm,U32 bwmcastgrpin);   /* 16, 17 */
U32  Get_BWMCastGrp(Frame* Frm);                    /* 16, 17 */
void Set_Behavior(Frame* Frm,SG_SGF_SpecBehavior behavin); /* 22, 23 */
U8   Get_Behavior(Frame* Frm);                      /* 22, 23 */
void Set_SpecCoS(Frame* Frm,U8 cosin);              /* 22, 23 */
U8   Get_SpecCoS(Frame* Frm);                       /* 22, 23 */
void Set_ARC(Frame* Frm,U8 arcin);                  /* 22 */
U8   Get_ARC(Frame* Frm);                           /* 22 */
void Set_AWCC(Frame* Frm,U8 awccin);                /* 22 */
U8   Get_AWCC(Frame* Frm);                          /* 22 */
void Set_IRC(Frame* Frm,U8 ircin);                  /* 22 */
U8   Get_IRC(Frame* Frm);                           /* 22 */
void Set_IWCC(Frame* Frm,U8 iwccin);                /* 22 */
U8   Get_IWCC(Frame* Frm);                          /* 22 */
void Set_HPARC(Frame* Frm,U8 hparcin);              /* 22 */
U8   Get_HPARC(Frame* Frm);                         /* 22 */
void Set_HPAWCC(Frame* Frm,U8 hpawccin);            /* 22 */
U8   Get_HPAWCC(Frame* Frm);                        /* 22 */
void Set_MCastC(Frame* Frm,U8 mcastcin);            /* 22 */
U8   Get_MCastC(Frame* Frm);                        /* 22 */
void Set_ARRC(Frame* Frm,U8 arrcin);                /* 22 */
U8   Get_ARRC(Frame* Frm);                          /* 22 */
void Set_ARWC(Frame* Frm,U8 arwcin);                /* 22 */
U8   Get_ARWC(Frame* Frm);                          /* 22 */
void Set_HPIRC(Frame* Frm,U8 hpircin);              /* 22 */
U8   Get_HPIRC(Frame* Frm);                         /* 22 */
void Set_HPIWCC(Frame* Frm,U8 hpiwccin);            /* 22 */
U8   Get_HPIWCC(Frame* Frm);                        /* 22 */
void Set_PRC(Frame* Frm,U8 prcin);                  /* 22 */
U8   Get_PRC(Frame* Frm);                           /* 22 */
void Set_PWC(Frame* Frm,U8 pwcin);                  /* 22 */
U8   Get_PWC(Frame* Frm);                           /* 22 */
void Set_T0Req(Frame* Frm,U8 t0rcin);               /* 23 */
U8   Get_T0Req(Frame* Frm);                         /* 23 */
void Set_T0WCC(Frame* Frm,U8 t0wccin);              /* 23 */
U8   Get_T0WCC(Frame* Frm);                         /* 23 */
void Set_T1Req(Frame* Frm,U8 t1rcin);               /* 23 */
U8   Get_T1Req(Frame* Frm);                         /* 23 */ 
void Set_T1WCC(Frame* Frm,U8 t1wccin);              /* 23 */
U8   Get_T1WCC(Frame* Frm);                         /* 23 */
void Set_T2Req(Frame* Frm,U8 t2rcin);               /* 23 */
U8   Get_T2Req(Frame* Frm);                         /* 23 */
void Set_T2WCC(Frame* Frm,U8 t2wccin);              /* 23 */
U8   Get_T2WCC(Frame* Frm);                         /* 23 */
void Set_T3Req(Frame* Frm,U8 t3rcin);               /* 23 */
U8   Get_T3Req(Frame* Frm);                         /* 23 */
void Set_T3WCC(Frame* Frm,U8 t3wccin);              /* 23 */
U8   Get_T3WCC(Frame* Frm);                         /* 23 */
void Set_T4Req(Frame* Frm,U8 t4rcin);               /* 23 */
U8   Get_T4Req(Frame* Frm);                         /* 23 */
void Set_T4WCC(Frame* Frm,U8 t4wccin);              /* 23 */
U8   Get_T4WCC(Frame* Frm);                         /* 23 */
void Set_T5Req(Frame* Frm,U8 t5rcin);               /* 23 */
U8   Get_T5Req(Frame* Frm);                         /* 23 */ 
void Set_T5WCC(Frame* Frm,U8 t5wccin);              /* 23 */ 
U8   Get_T5WCC(Frame* Frm);                         /* 23 */ 
void Set_T6Req(Frame* Frm,U8 t6rcin);               /* 23 */
U8   Get_T6Req(Frame* Frm);                         /* 23 */
void Set_T6WCC(Frame* Frm,U8 t6wccin);              /* 23 */
U8   Get_T6WCC(Frame* Frm);                         /* 23 */
void Set_T7Req(Frame* Frm,U8 t7rcin);               /* 23 */
U8   Get_T7Req(Frame* Frm);                         /* 23 */
void Set_T7WCC(Frame* Frm,U8 t7wccin);              /* 23 */
U8   Get_T7WCC(Frame* Frm);                         /* 23 */
void Set_ENF(Frame* Frm, U8 ENFin);                 /* 19 */
U8   Get_ENF(Frame* Frm);                           /* 19 */
void Set_SF(Frame* Frm, U8 SFin);                   /* 19 */
U8   Get_SF(Frame* Frm);                            /* 19 */
void Set_ARS(Frame* Frm, U8 ARSin);                 /* 19 */   
U8   Get_ARS(Frame* Frm);                           /* 19 */
void Set_TDIS(Frame* Frm, U8 TDISin);               /* 19 */
U8   Get_TDIS(Frame* Frm);                          /* 19 */
void Set_PFN(Frame* Frm, U8 PFNin);                 /* 19 */
U8   Get_PFN(Frame* Frm);                           /* 19 */
void Set_FID_Field(Frame* Frm, U32 FIDin);          /* 19 */
U32  Get_FID_Field(Frame* Frm);                     /* 19 */

/*
 * HISTORY
 * $Log: sgsgf.h,v $
 * Revision 1.12  2004/02/26 19:10:17  mcmaster
 * Merged with 1.2.2 release into head
 *
 * Revision 1.11  2003/07/21 23:38:14  woo
 * merged 1.2 patches with head
 *
 * Revision 1.10  2003/05/21 19:16:45  woo
 * clean up unused code
 *
 * Revision 1.9.4.1  2003/06/17 15:40:44  mcmaster
 * minor lint updates
 *
 * Revision 1.9  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.8  2001/10/17 17:41:16  woo
 * removed args from Create 19
 *
 * Revision 1.7  2001/10/12 21:07:44  woo
 * added I Am You Are SGF support
 *
 * Revision 1.6  2001/10/10 18:15:41  evers
 * change type of bandwidth reservation from U8 to U16
 *
 * Revision 1.5  2001/09/19 14:47:35  mcmaster
 * Removed include of sgdevgen.h
 *
 * Revision 1.4  2001/09/14 19:11:27  woo
 * merge changes
 *
 * Revision 1.3  2001/09/14 18:48:03  woo
 * merge changes
 *
 * Revision 1.2  2001/09/13 21:11:29  woo
 * first cut of code
 *
 * Revision 1.1  2001/08/15 00:41:08  mcmaster
 * Created initial file in prims CVS
 *
 *
 *
 * $EndLog$
 */
#endif
