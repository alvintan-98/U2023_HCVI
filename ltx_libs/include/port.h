#ifndef PORT_H
#define PORT_H
/*
 *  include/port.h   --   parallel port header file.
 */

typedef struct
    {            
    LWORD size ;            /* data size in bytes */ 
    WORD  port_abc ;        /* port enabled ?  b0=a,b1=b,b2=c */
    WORD  d_port ;          /* port d mask */
    }   PP_STATUS_T ;



#define  EN_A      0x1        /* bit 0 of mask register */
#define  EN_B      0x2        /* bit 1 of mask register */
#define  EN_C      0x4        /* bit 2 of mask register */

#define  A_MASK    0x000000ff
#define  B_MASK    0x0000ff00
#define  C_MASK    0x00ff0000
#define  D_MASK    0xff000000


                             
typedef union
    {
    LWORD u ;
    WORD  w[2] ;
    }  PORTS ;

#endif  /* PORT_H */
