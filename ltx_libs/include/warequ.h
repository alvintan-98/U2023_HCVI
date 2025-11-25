/**************************************************************************** 
 *  Defined constants for Sky Warrior Array Processor
 *
 *  This more or less replaces Sky's "WAREQU.IN"
 *  and includes a lot of stuff from MSM's "WARRIOR.H"
 **************************************************************************** 
 */

/**************************************************************************** 
 *  REVISION HISTORY:
 *  
 *  12-04-91    WENDY   Changed type for data type for 
 *                      precision codes to WORD
 *                      data typ to BYTE
 *  11-16-91    FLB     Added Multiple inclusion protection.
 *  12-11-89    MDC     Changed all #defines to be fields in the vp_info
 *                          struct. This struct is intended to hold all machine
 *                          specific information for the vector processor.
 *                          Note that all references to op-codes and other pieces
 *                          information that were #defined here now have to use
 *                          the machine pointer to get to the data. For example
 *                              where old code used SKY_BASE
 *                              new code would use  machine->SKY_BASE.
 *                          Note that machine is a global pointer to a struct
 *                          of type vp_info.
 *
 *  13-Nov-89 ALEX  Changed definition of "O_VNEG" to "0x0d30000" for
 *                      the WARRIOR_II_8K.
 *  23-Aug-89 JFS   Added conditionals for SKYWAR_II
 *  17-May-88 DB    Added PRC_MM
 *  21-Jan-87 JFS   Added constant MAX_FVM_SIZE
 *  10-Feb-86 DB
 **************************************************************************** 
 */                                            
#ifndef WAREQU_H
#define WAREQU_H

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

typedef struct  
    {
    TEXT *VP_NAME;
    LWORD TYPE;
    LWORD MAX_ARRAY_SIZE;
    LWORD MAXFFT;   

    LWORD SKY_BASE;

    LWORD VP_COMREG;
    LWORD VP_STSREG;
    LWORD VP_CTLREG;
    LWORD VP_VECREG;
    LWORD VP_PRGADR;
    LWORD VP_PRGMEM;
    LWORD VP_DATADR;
    LWORD VP_DATMEM;

    /*  status register fields
     */
    LWORD Q_DEPTH;
    LWORD CTRL_STAT;
    LWORD INT_REQ;

    /*  CTRL_STAT bit values
     */
    LWORD S_Q_HF_IENA;
    LWORD S_IAS_RUN;
    LWORD S_DMA_RUN;
    LWORD S_SUP_MOD;
    
    /*  INT_REQ bit values
     */
    LWORD I_Q_ERR;
    LWORD I_OP_ERR;
    LWORD I_DMA_ERR;
    LWORD I_PGM_INT;
    LWORD I_Q_HALF;

    /*  control values for ctlreg
     */
    LWORD C_HLF_CLR;
    LWORD C_IAS_CLR;
    LWORD C_DMA_CLR;
    LWORD C_SUP_CLR;
    LWORD C_RESET;
    LWORD C_PRGRST;
    LWORD C_HLF_SET;
    LWORD C_IAS_SET;
    LWORD C_DMA_SET;
    LWORD C_SUP_SET;
    LWORD C_B8K_SET;

    /* other constants
     */
    LWORD MAX_PRG_MEMORY;
    LWORD MAX_DATA_MEMORY;
    
    /*  some values
     */
    LWORD VP_CODE_MEM;
    LWORD VP_DATA_MEM;
    
    LWORD VP_CHAIN;
    LWORD VP_INIT;
    LWORD VP_NOCHAIN;
    LWORD VP_NOINIT;
    
    LWORD VP_SIZOFF;
    LWORD VP_BUFSIZ;
    
    LWORD MAX_FVM_SIZE;

    LWORD W_ACPTR1;       /* 08-23-89 JFS */
    LWORD W_ACPTR2;
    LWORD W_ACPTR3;
    LWORD VP_MXCNT;
    
    LWORD VP_FULSZ;       /*MAXIMUM COUNT ALLOWED*/
    LWORD VP_HLFSZ;     /*HALF THE ABOVE*/
    LWORD VP_MINSZ;
    LWORD VP_QTRSZ;    /*QUARTER OF FULSZ */
    LWORD VP_ZEROF;       /*DATA THAT IS FOR DMA*/
    LWORD VP_CZERO;
    
    /*  flags for template header words
     */
    LWORD VP_BITNC;
    LWORD VP_BITNT;
    LWORD VP_BITNE;
    LWORD VP_BITAU;
    LWORD VP_BITBT;
    LWORD VP_BITIS;
    LWORD VP_BITLK;
    
    /*  precision codes for VP_ function calls
     */
    WORD PRC_SP;
    WORD PRC_DP; 
    WORD PRC_IN;
    WORD PRC_DI;
    WORD PRC_FR;
    WORD PRC_DF;
    WORD PRC_BY;
    WORD PRC_MM;
    WORD PRC_XX;
    
    /*  data type codes for VP_ function calls
     */
    BYTE  TYP_R;
    BYTE   TYP_C;
    BYTE   TYP_M;
    BYTE   TYP_X; /*77*/
    
    /*  opcode definitions
     */
    LWORD O_DP2DP;
    LWORD O_DP2SP;
    LWORD O_INDEX;
    LWORD O_LDAC1;
    LWORD O_LDAC2;
    LWORD O_LDAC3;
    LWORD O_LDAUX;
    LWORD O_MVALT;
    LWORD O_MVFAC;
    LWORD O_MVTAC;
    LWORD O_NOP;  
    LWORD O_RMCMP;
    LWORD O_RMSCM; 
    LWORD O_RSCMP; 
    LWORD O_SP2SP; 
    LWORD O_STAC1; 
    LWORD O_STAC2; 
    LWORD O_STAC3; 
    LWORD O_STAUX; 
    LWORD O_STRAC; 
    LWORD O_VABS ; 
    LWORD O_VADD; 
    LWORD O_VAND; 
    LWORD O_VATAN; 
    LWORD O_VATN2; 
    LWORD O_VB2SP; 
    LWORD O_VBY2SP;
    LWORD O_VCDOT;
    LWORD O_VCMML;
    LWORD O_VCMUL;
    LWORD O_VCNFT;
    LWORD O_VCNV2;
    LWORD O_VCNV3;
    LWORD O_VCNV4;
    LWORD O_VCONJ;
    LWORD O_VCONV;
    LWORD O_VCOS;
    LWORD O_VCPIV;
    LWORD O_VD2DP;
    LWORD O_VD2SP;
    LWORD O_VDFDP;
    LWORD O_VDFSP;
    LWORD O_VDIV;
    LWORD O_VDOT;
    LWORD O_VDPDF;
    LWORD O_VDPSP;
    LWORD O_VEXPE;
    LWORD O_VF2SP;
    LWORD O_VF2SP_C;
    LWORD O_VFRAC;
    LWORD O_VI2DP;
    LWORD O_VI2SP;
    LWORD O_VINDX;
    LWORD O_VINT;
    LWORD O_VLOGE;
    LWORD O_VMAX;
    LWORD O_VMAXM;
    LWORD O_VMAXV;
    LWORD O_VMCMM;
    LWORD O_VMCMP;
    LWORD O_VMGSQ_SP;
    LWORD O_VMGSQ_DP;
    LWORD O_VMIN;
    LWORD O_VMINM; 
    LWORD O_VMINV; 
    LWORD O_VMNMV; 
    LWORD O_VMOV;
    LWORD O_VMSCM;
    LWORD O_VMSCP;
    LWORD O_VMUL;
    LWORD O_VMXMV;
    LWORD O_VNAND;

    LWORD O_VNEG;

    LWORD O_VNOT;
    LWORD O_VOR;
    LWORD O_VPIV;
    LWORD O_VPOLY;
    LWORD O_VSADD;
    LWORD O_VSCML;
    LWORD O_VSCMM;
    LWORD O_VSCMP;
    LWORD O_VSDIV;
    LWORD O_VSET;
    LWORD O_VSFFT_C;
    LWORD O_VSIFT_C;
    LWORD O_VSFFT_R;
    LWORD O_VSIFT_R;
    LWORD O_VSIN;
    LWORD O_VSLCT;
    LWORD O_VSMAX;
    LWORD O_VSMIN;
    LWORD O_VSMNM;
    LWORD O_VSMUL;
    LWORD O_VSMXM;
    LWORD O_VSP2B;
    LWORD O_VSP2BY;
    LWORD O_VSP2D;
    LWORD O_VSP2F;
    LWORD O_VSP2F_C;
    LWORD O_VSP2I;
    LWORD O_VSPDF;
    LWORD O_VSPDP;
    LWORD O_VSPIV;
    LWORD O_VSQR;
    LWORD O_VSQRT;
    LWORD O_VSSUB;
    LWORD O_VSUB;
    LWORD O_VSUMDP;
    LWORD O_VSUMSP;
    LWORD O_VSWAP;
    LWORD O_VTAN;
    LWORD O_VWAIT;
    LWORD O_VXOR;
    LWORD O_VZFFT; /*200*/
    
    /*  COMMAND BLOCK SIZES -SHIFTED INTO POSITION
     */
    LWORD CB_000;
    LWORD CB_001;
    LWORD CB_010;
    LWORD CB_011;
    LWORD CB_100;
    LWORD CB_101;
    LWORD CB_110;
    LWORD CB_111 ;
    
    } vp_info;

#ifdef _LTX_CXX
    }
#endif

#endif /* WAREQU_H */

