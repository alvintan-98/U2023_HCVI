/* dumper.h 
 *          Copyright 1985 - 1989, LTX Corporation
 */

/*  Revision History: 
 *
 *      92-Jun-25   RTP     ANSIFied
 */

#ifndef DUMPER_H
#define DUMPER_H

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define CLASS_MASK 0xC000
                       
#define CLASS_A     0x0000
#define CLASS_A0    0x0000
#define CLASS_A1    0x1000
#define CLASS_A2    0x2000
#define CLASS_A3    0x3000
#define CLASS_B     0x4000
#define CLASS_C     0x8000
#define CLASS_D     0xC000

typedef struct 
    { 
    WORD w2;
    WORD w1;
    WORD w0;
    } INSTR;


#define A_OP       0x0FC0

#define C_OP       0x1C00

#define D_OP       0x3C00

#define SRC        0x03E0
#define DST        0x001F

#define SHFT_A     0x0006
#define SHFT_B     0x0008
#define SHFT_C     0x000A
#define SHFT_D     0x000A
 
#define SR         0x003F
#define DFPH       0x002F
#define EXCL_NUM   0x0006 
#define INCL_NUM   0x0007

#define CC         0x07
#define SEL        0x78

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* DUMPER_H */
