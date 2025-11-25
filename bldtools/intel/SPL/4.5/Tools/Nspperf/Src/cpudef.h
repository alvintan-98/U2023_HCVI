/* //////////////////////////////// "cpudef.h" /////////////////////////////////
//
//                  INTEL CORPORATION PROPRIETARY INFORMATION                   
//     This software is supplied under the terms of a license agreement or      
//     nondisclosure agreement with Intel Corporation and may not be copied     
//     or disclosed except in accordance with the terms of that agreement.      
//          Copyright(c) 1999 Intel Corporation. All Rights Reserved.           
//
//
//
*/
#ifndef __CPUDEF_H__
#define __CPUDEF_H__


#if defined( __cplusplus )
extern "C" {
#endif

/* Intel CPU informator */

typedef struct {
   int family;
   int stepping;
   int model;
   int type;
   int feature;
   int tlb;
   int cache;
   int mmx;
   int freq;
   int ssx;
   int wni;
} tstIntelCpuId;

void __CDECL tst_intel_cpu_id_init(tstIntelCpuId*cpu);
void __CDECL tst_get_pentium_ident ( tstIntelCpuId* cpuid );
__INT64  __CDECL tst_get_pentium_counter (void);
int  __CDECL tst_is_mmx_extension (void);
int  __CDECL tst_is_ssx_extension (void);
int  __CDECL tst_is_wni_extension (void);
unsigned int  __CDECL  tst_clear_ssx (void);

int  __CDECL  tst_is_GenuineIntel ( void );
int __CDECL tst_max_cpuid_input( void );
int  __CDECL tst_has_cpuid ( void );
int __CDECL tst_has_rdtsc( void );

unsigned int __CDECL  tst_control87 ( unsigned int newcw, unsigned int mask );
unsigned int __CDECL  tst_status87 ( void );
unsigned int __CDECL  tst_clear87 ( void );
int __CDECL  tst_isnan( double x );
int __CDECL  tst_finite( double x );

/* here are definitions of the CW bits exactly as x87 and ssx have */

#define tst_FPU_MASK_RC     0x0c00
#define tst_FPU_MASK_PC     0x0300
#define tst_FPU_MASK_RCPC   0x0f00

#define tst_FPU_RC_NEAR     0x0000
#define tst_FPU_RC_DOWN     0x0400
#define tst_FPU_RC_UP       0x0800
#define tst_FPU_RC_ZERO     0x0c00

#define tst_FPU_PC_24       0x0000
#define tst_FPU_PC_53       0x0200
#define tst_FPU_PC_64       0x0300

unsigned int __CDECL tst_set_rcpc_fpu( unsigned int newrcpc, unsigned int mask);
void __CDECL tst_set_cw_fpu( unsigned int cw );

#define tst_SSX_RC_NEAR     0x0000
#define tst_SSX_RC_DOWN     0x2000
#define tst_SSX_RC_UP       0x4000
#define tst_SSX_RC_ZERO     0x6000
#define tst_SSX_MASK_RC     0x6000


unsigned int __CDECL tst_set_rc_ssx( unsigned int newrc );
void __CDECL tst_set_cw_ssx( unsigned int cw );

/* ================= FPU section ===================== */

/*  Control bits - disable exceptions   */
#define FPU_EXC_MSK         0x003f  /* Exception Masks Mask         */
#define FPU_MSK_INVALID     0x0001  /*  invalid operation           */
#define FPU_MSK_DENORMAL    0x0002  /*  denormalized operand        */  
#define FPU_MSK_ZERODIV     0x0004  /*  zero divide                 */
#define FPU_MSK_OVERFLOW    0x0008  /*  overflow                    */  
#define FPU_MSK_UNDERFLOW   0x0010  /*  underflow                   */
#define FPU_MSK_INEXACT     0x0020  /*  inexact (precision)         */

/*  Status bits - exceptions    */
#define FPU_EXC_FLG         0x003f  /* Exception Flags Mask         */
#define FPU_FLG_INVALID     0x0001  /*  invalid operation           */
#define FPU_FLG_DENORMAL    0x0002  /*  denormalized operand        */  
#define FPU_FLG_ZERODIV     0x0004  /*  zero divide                 */
#define FPU_FLG_OVERFLOW    0x0008  /*  overflow                    */  
#define FPU_FLG_UNDERFLOW   0x0010  /*  underflow                   */
#define FPU_FLG_INEXACT     0x0020  /*  inexact (precision)         */

/*  Control bits - rounding control */
#define FPU_RND             0x0c00  /* Rounding Control Mask        */
#define FPU_RND_NEAR        0x0000  /*  near                        */
#define FPU_RND_DOWN        0x0400  /*  down                        */
#define FPU_RND_UP          0x0800  /*  up                          */
#define FPU_RND_CHOP        0x0c00  /*  chop                        */

/*  Control bits - precision control    */
#define FPU_PRC             0x0300  /* Precision Control Mask       */
#define FPU_PRC_64          0x0300  /*  64 bits                     */
#define FPU_PRC_53          0x0200  /*  53 bits                     */
#define FPU_PRC_24          0x0000  /*  24 bits                     */

/*  Control bits - all masks    */
#define FPU_ALL             0x0f3f  /* all masks                    */

/* ============= definition for control/status world ============== */

#define FPU_SET_EXC_MASK(mask) ps_set_cw_fpu(mask,FPU_EXC_MSK)
#define FPU_GET_EXC_MASK()     (ps_set_cw_fpu(0,0) & FPU_EXC_MSK)

#define FPU_GET_EXC_FLAG()     (ps_get_sw_fpu() & FPU_EXC_FLG)

#define FPU_SET_RND_MODE(mode) ps_set_cw_fpu(mode,FPU_RND)
#define FPU_GET_RND_MODE()     (ps_set_cw_fpu(0,0) & FPU_RND)

#define FPU_SET_PRC_MODE(mode) ps_set_cw_fpu(mode,FPU_PRC)
#define FPU_GET_PRC_MODE()     (ps_set_cw_fpu(0,0) & FPU_PRC)

unsigned int __CDECL ps_set_cw_fpu( unsigned int newcw, unsigned int msk);
unsigned int __CDECL ps_get_cw_fpu(void);
unsigned int __CDECL ps_get_sw_fpu(void);
unsigned int __CDECL ps_clear_fpu(void);

/* ======================= SSX section ============================ */

/*  Control bits - disable exceptions   */
#define SSX_EXC_MSK             0x1f80  /* Disabling exception mask     */
#define SSX_MSK_INEXACT         0x1000  /*  precision (inexact)         */
#define SSX_MSK_UNDERFLOW       0x0800  /*  underflow                   */
#define SSX_MSK_OVERFLOW        0x0400  /*  overflow                    */
#define SSX_MSK_ZERODIV         0x0200  /*  divide by zero              */
#define SSX_MSK_DENORMAL        0x0100  /*  denormalized                */
#define SSX_MSK_INVALID         0x0080  /*  invalid operation           */

/*  Status bits - exceptions    */
#define SSX_EXC_FLG             0x003f  /* Exception flags mask         */
#define SSX_FLG_INEXACT         0x0020  /*  precision (inexact)         */
#define SSX_FLG_UNDERFLOW       0x0010  /*  underflow                   */
#define SSX_FLG_OVERFLOW        0x0008  /*  overflow                    */
#define SSX_FLG_ZERODIV         0x0004  /*  divide by zero              */
#define SSX_FLG_DENORMAL        0x0002  /*  denormalized                */
#define SSX_FLG_INVALID         0x0001  /*  invalid operation           */

/*  Control bits - rounding control */
#define SSX_RND                 0x6000  /* Rounding control mask        */
#define SSX_RND_NEAR            0x0000  /*  near                        */
#define SSX_RND_DOWN            0x2000  /*  down                        */
#define SSX_RND_UP              0x4000  /*  up                          */
#define SSX_RND_CHOP            0x6000  /*  chop                        */

/*  Control bits - flush to zero mode   */
#define SSX_FZ                  0x8000  /* Flush to zero mask           */
#define SSX_FZ_ENABLE           0x8000  /*  flush to zero               */
#define SSX_FZ_DISABLE          0x0000  /*  not flush to zero           */

#define SSX_ALL                 0xffbf  /* All masks                    */

/* ==================== definition for SSX register =============== */

#define SSX_SET_EXC_MASK(mask) ps_set_ssx(mask,SSX_EXC_MSK)
#define SSX_GET_EXC_MASK()     (ps_get_ssx() & SSX_EXC_MSK)

#define SSX_SET_EXC_FLAG(flag) ps_set_ssx(flag,SSX_EXC_FLG)
#define SSX_GET_EXC_FLAG()     (ps_get_ssx() & SSX_EXC_FLG)

#define SSX_SET_RND_MODE(mode) ps_set_ssx(mode,SSX_RND)
#define SSX_GET_RND_MODE()     (ps_get_ssx() & SSX_RND)

#define SSX_SET_FZ_MODE(mode)  ps_set_ssx(mode,SSX_FZ)
#define SSX_GET_FZ_MODE()      (ps_get_ssx() & SSX_FZ)

unsigned int __CDECL ps_set_ssx(unsigned int newssx, unsigned int msk);
unsigned int __CDECL ps_get_ssx(void);
 
#if defined( __cplusplus )
}
#endif

#endif /* __CPUDEF_H__ */

/* ////////////////////////// End of file "cpudef.h" //////////////////////// */
