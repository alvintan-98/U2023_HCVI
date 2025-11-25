
#include "processorSupport.h" 
/*  */
/* #define BOARDBASE     0xC2000000  */
#define BOARDBASE     CBUS_BASE32
/* ================= PPS Controller board  Base Address ============================*/
#define REGBASE       (BOARDBASE+0)      
/* ======================= Control Registers have offset 0 ======================== */
#define SEQ_REG       ((volatile unsigned int *)( BOARDBASE+0x00040000))       
/* ======================  The Serializer Register ===============================  */
#define TRIGBASE      (BOARDBASE+0x1C0000)
/* =====================   Trigger Bus Lookup Memory Starts Here =================  */
#define MEMBASE      (BOARDBASE+0x00400000)
/* ====================    Sequencer Memory Starts Here ==========================  */
#define MEMSIZE        ( 512*1024  )  / * Memory Size is 512KW x 32                 */
#define ALTERA50V_SIZE    77655
#define ALTERA100A_SIZE  149134

typedef struct 
{
  /* Following Registers are inside of  Sequencer FPGA */
   unsigned int         SEQ_PC        ;         
/* 0x0 (0x0) Sequencer PC for Read and PC to be loaded for WR  20 lower bits ===== */
   unsigned int         SEQ_TMR25     ;         
/* 0x1 (0x4) Sequencer PC Timer 25 bit RD only ==================================  */
   unsigned int         dbgrg0[1]     ;         
/* 0x2 (0x8) reserved for debug purposes ========================================  */ 
   unsigned int         EV_POLAR      ; 
/* 0x3 (0x10 ) Event polarity register =========================================== */
 
   unsigned int         SEQ_CSR       ; /* 0x4 (0x10) Sequencer CSR R/W  */

   unsigned int         SEQ_TMR16     ;         
/* 0x5 (0x14) Sequencer PC Timer 16 low bits RD only ============================  */
   unsigned int         SEQ_CNT0      ;
/* 0x6 (0x18) Sequencer Counter #0 R/W 16 low bits  RD only ====================== */   
   unsigned int         SEQ_CNT1      ;  
/* 0x7 (0x1C) Sequencer Counter #1 R/W 16 low bits  RD only ====================== */  
/* ======== END of Sequencer FPGA Registers ====================================== */

/* ==== Following Registers are inside of  Decoder  FPGAs or controld by them ===  */

   unsigned int         FAULT_RG     ;       
/* 0x8 (0x20)  WRite Fault Mask, ReaD Faults from  8 lower bits ================  */
   unsigned int         ALARM_RG     ;       
/* 0x9 (0x24)  WRite Alarm Mask , ReaD Alarms from  8 lower bits ===============  */
   unsigned int         FFLAG_RG     ;       
/* 0xA (0x28)  WRite PMaker Signals , ReaD FIFO and FPGA Flags from  8 lower bits */
    unsigned int         UNUSED1     ;      
/* 0xB  (0x2C)  Unused           */
    unsigned int         FIFO_DC     ;       
/* 0xC (0x30)  Any WRite resets FIFO , ReaD FIFO Data 32 bit ===================  */
    unsigned int         HD_SEL      ;       
/* 0xD (0x34)  WRites and ReaDs Head Select Lines 8 of 32 bit  Mask = 0x1111.1111 */
    unsigned int         FPGA_C      ;       
/* 0xE (0x38)  FPGA programming Control ========================================= */
    unsigned int         FPGA_D      ;       
/* 0xF (0x3C)  FPGA programming Data  and Readback =============================  */
    unsigned int         UNUSED2[15] ; 
/* Empty Space                   */
    unsigned int         TRBUS_RG    ; 
/* 0x1F(0x7C)  Trigger Bus control Register ====================================  */   

}  PPS_SEQ_REG ;

typedef volatile PPS_SEQ_REG*   PPS_REG_PTR ;
typedef volatile unsigned int*   SEQ_MEM_PTR;
typedef volatile unsigned int*  TRIG_MEM_PTR;
/*===============================================================*/


/* Bit Definitions for  Sequencer Control/Status  Register  <SEQ_CSR>*/
/* For WRite */

#define  SEQ_RUN                       0x1    /* "1" Starts the Sequencer                         */
#define  SEQ_BUS                       0x2    /* "1" Gives the Sequencer Access to the RAM        */
# define LOAD_PC                       0x4    /* "1"  Loads Sequencer PC from PC_REG              */
#define  SET_HEAD_ACTIVE              0x40    /* "1" Activates heads                              */
#define  SEQ_STOP                     0x80    /* "1" Begins Stop sequence                         */
/*  0x100....0x8000 - set external event flags 1-active */    
#define  SEQ_ABORT                 0x10000    /* "1" Aborts the Sequence                          */
#define  CPU_BUS                   0x20000    /* "1" Gives the CPU Access to the RAM              */
#define  SEQ_CLR_WRQ               0x80000    /* "1" Clears AnyWait  Flag                         */
#define  CLR_HEAD_ACTIVE          0x400000    /*  "1" Deactivates heads                           */
/*  0x100.0000....0x8000.0000 - set external event flags  0-active */ 
/*----------------------------------------------------------------------------------------------- */
/*For ReaD */

/* #define  SEQ_RUN                    0x1    */
/* #define  SEQ_BUS                    0x2    */
#define SEQ_WAIT                       0x4   /* Sequencer waits for completion of privious operation */
#define SEQ_WRQ                        0x8  /* There has been at least one Sequencer Wait Since Clear */
#define HEAD_ON_A                     0x10
#define HEAD_ON_B                     0x20
/* #define SEQ_STOP                   0x80  Stop is in progress */ 
/* =============================================================================================== */
/* Bit Definition for  Trigger Control Register */

#define TRIG_TBL_WE     0x1     /* "1" Disables Write to Trigger Bus Look-Up Table                 */
#define SEL_TRIG_SRC    0x2     /* "1" Select Trigger Bus as a Trigger Source                      */ 

/* ==============================================================================================  */
/* Bit Definition for  FFLAG_RG :  first FIFO STATUS for Read       */

#define FIFO_HALF      0x20     /* "1" - FIFO is Half Full          */
#define FIFO_FULL      0x40     /* "1"  - FIFO is Full              */
#define FIFO_EMPTY     0x80     /* "1"  - FIFO is Empty             */
 
/* ============================================================================================== */
/* The same register , Pace Maker Lines Control for Write */

#define PM_ENBL0             0x1    /* "1" - Enable PM channel # 0  */
#define PM_ENBL1             0x2    /* "1" - Enable PM channel # 1  */
#define PM_ENBL2             0x4    /* "1" - Enable PM channel # 2  */
#define PM_ENBL3             0x8    /* "1" - Enable PM channel # 3  */

#define PM_MUX0             0x10    /* PM Select Out channel # 0    */
#define PM_MUX1             0x20    /* PM  Select Out channel # 1   */
#define PM_MUX2             0x40    /* PM Select Out channel # 2    */
#define PM_MUX3             0x80    /* PM  Select Out channel # 3   */
/* ================================================================ */

/* Following are bits used for onboard FPGA programming */
/* Bit Definition for  FPGA_C / Control register for programming FPGAs :  for WRite */
#define INFP_CONF          0x1      /* Input FIFO  FPGA Config                               */
#define SEQFP_CONF         0x2      /* Sequencer FPGA Config                                 */
#define INFP_CS            0x4      /* Input FIFO   FPGA CS                                  */
#define SEQFP_CS           0x8      /* Sequencer FPGA Config                                 */
/** ======================================================================================== */
#define AIO_RESET         0x40      
/** All I/O Reset Line - If "0" then reset has to be set to 1 after HW initialization        */
#define FPGA_DEN          0x80      
/** "1" - enales data output to program FPGA, has to be set to "0"  during normal operations */

/* Bit Definition for  FFLAG_RG / Control register for programming FPGAs :  for ReaD         */
#define SEQFP_STAT          0x1    /* Sequencer  FPGA  Program  Status                       */
#define SEQFP_DONE          0x2    /* Sequencer  FPGA  Program  Done                         */
/* ----------------------------------------------------------------------------------------- */
#define INFP_STAT           0x4    /* Input FIFO  FPGA   Program   Status                    */
#define INFP_DONE           0x8    /* Input FIFO   FPGA  Program    Done                     */
/* ========================================================================================= */
#define PPS_CMD_READ        0x81000000
#define PPS_CMD_WRITE       0x41000000
#define PPS_CMD_LVAR        0x01000000
#define PPS_SYNC_STB        0xe4000000
/* ================================= read/write commands for PPS I/O ====================== */









