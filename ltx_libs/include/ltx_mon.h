/***********************************************************************************/
/*                                                                                 */
/*  LTX_MON.H                                                                      */
/*                                                                                 */
/*  Revision History:                                                              */
/*      Monday,  09/16/91   pk  add support for 68030 TM's (PVI)                   */
/*      Tuesday, May 7, 1985   9:11:54 pm (EDT)                                    */
/*      9/25/91 changed TM_030 def to dbx ram @FA0000                              */
/*  ltx_mon.h - header file for ltx_mon debugger.                                  */
/*                                                                                 */
/***********************************************************************************/


#define T_ASCII    1
#define T_BYTE     2
#define T_DOUBLE   3
#define T_FLOAT    4
#define T_INT      5
#define T_NONE     6
#define T_STRING   7
#define T_WORD     8

#ifdef VME110
#define LTX_MON_DATA_START  0x408
#else
#ifdef VME120
#define LTX_MON_DATA_START  0x400       /* watch out for overwriting data! */
        /* if this is changed, also change the value of work in asm_code.s */
#else
#ifdef WMT
#define LTX_MON_DATA_START  0x10D000
#else
#ifdef RICH
#define LTX_MON_DATA_START  0xF90000
#else
#ifdef DBX
#define LTX_MON_DATA_START  0xFA0000
#else
#ifdef TM
#define LTX_MON_DATA_START  0x800
#else
#ifdef TM_030
#define LTX_MON_DATA_START  0xFA0000
#else
#ifdef ENVISION_TC
#define LTX_MON_DATA_START  0x400
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif

#define TRACE_RTN           0x0024      /* Trace vector */
#define BREAKPT_RTN         0x0028      /* use line 1010 emulator */
#define ABORT_RTN           0x007C      /* abort key user autovector 7 */
#define TRAP1_RTN           0x0084      /* trap 1 vector */
#define BREAKPOINT          0xAAA0      /* code for line 1010 emulator with encoding */
#define ENTRY_PT            0xAAC0      /* code for initial entry to ltx_mon */
#define CALL_LTX_MON        0xABCD      /* code used to fork to ltx_mon */
#define ALL_BKPTS           0xFF        /* number indicator to print out all bkpts */
#define MAX_BKPTS           16          /* limited to one hex digit since the */

#define SKIP_MAIN_LP        0x1         /* these are position of bits in the */
#define TRACE_MODE          0x2         /* global variable "conditions" that */
#define IN_BKPT             0x4         /* is used for indication of ltx_mon */
#define CASE_CONVERT        0x80        /*     case conversion bit           */
#define VERBOSE             0x40        /*     verbose option bit            */

#define V_INFO_SIZE     50              /* size of long form exception info  */

#define START_DATA_AD      (LTX_MON_DATA_START)
#define BP_REGS_AD         (LTX_MON_DATA_START + 4)
#define OUR_STACK_AD       (LTX_MON_DATA_START + 4 + sizeof(STATE))   
#define TEMP_AD            (LTX_MON_DATA_START + 8 + sizeof(STATE)) 
#define V_OFFSET_AD        (LTX_MON_DATA_START + 12 + sizeof(STATE))
#define USER_START_AD      (LTX_MON_DATA_START + 14 + sizeof(STATE))
#define V_INFO_AD          (LTX_MON_DATA_START + 18 + sizeof(STATE))
#define DBXIO_SV_AD        (LTX_MON_DATA_START + 18 + sizeof(STATE) + V_INFO_SIZE)
#define BP_DATA_AD         (LTX_MON_DATA_START + 18 + sizeof(STATE) + V_INFO_SIZE + 12)
#define BP_ADDR_AD         (LTX_MON_DATA_START + 18 + sizeof(STATE) + (2 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define BP_COUNT_AD        (LTX_MON_DATA_START + 18 + sizeof(STATE) + (6 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define TRACE_DATA_AD      (LTX_MON_DATA_START + 18 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define TRACE_ST_ADDR_AD   (LTX_MON_DATA_START + 20 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define TRACE_EN_ADDR_AD   (LTX_MON_DATA_START + 24 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define TRACE_INC_AD       (LTX_MON_DATA_START + 28 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define END_DATA_AD        (LTX_MON_DATA_START + 30 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define CONDITIONS_AD      (LTX_MON_DATA_START + 34 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define B_NUM_AD           (LTX_MON_DATA_START + 36 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define TR_COUNT_AD        (LTX_MON_DATA_START + 40 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define BUF_AD             (LTX_MON_DATA_START + 44 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define OPCODE_AD          (LTX_MON_DATA_START + 124 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define OPND1_AD           (LTX_MON_DATA_START + 154 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define OPND2_AD           (LTX_MON_DATA_START + 184 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define HI_AD              (LTX_MON_DATA_START + 214 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define LOW_AD             (LTX_MON_DATA_START + 216 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define SRC_MODE_AD        (LTX_MON_DATA_START + 218 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define SRC_REG_AD         (LTX_MON_DATA_START + 220 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define COND_AD            (LTX_MON_DATA_START + 222 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define DST_DATA_AD        (LTX_MON_DATA_START + 224 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define DST_MODE_AD        (LTX_MON_DATA_START + 226 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define BIT7_6_AD          (LTX_MON_DATA_START + 228 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define WMT_SZ_AD          (LTX_MON_DATA_START + 230 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define ARG_POINTER_AD     (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12)
#define AS_REG_AD          (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *))
#define AS_REGNUM_AD       (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 2)
#define AS_PREDEC_AD       (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 4)
#define AS_INDEXSIZE_AD    (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 6)
#define AS_INDEXREG_AD     (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 8)
#define AS_NUMBER_AD       (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 10)
#define AS_CPTR_AD         (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + V_INFO_SIZE + 12 + sizeof(TEXT *) + 14)
#define AS_INSTR_OP_AD     (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + (sizeof(TEXT *)) + V_INFO_SIZE + 12 + 18)
#define AS_SIZE_AD         (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + (sizeof(TEXT *)) + V_INFO_SIZE + 12 + 20)
#define AS_SRC_AD          (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + (sizeof(TEXT *)) + V_INFO_SIZE + 12 + 22)
#define AS_DST_AD          (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + (sizeof(TEXT *)) + V_INFO_SIZE + 12 + 22 + sizeof(AS_BUCKET))
#define END_OF_VAR         (LTX_MON_DATA_START + 232 + sizeof(STATE) + (10 * MAX_BKPTS) + (sizeof(TEXT *)) + V_INFO_SIZE + 12 + 22 + sizeof(AS_BUCKET))


#define START_DATA      (*(LWORD *)(START_DATA_AD))
#define BP_REGS         (*(STATE *)(BP_REGS_AD))
#define OUR_STACK       (*(LWORD *)(OUR_STACK_AD))
#define TEMP            (*(LWORD *)(TEMP_AD))          
#define V_OFFSET        (*(WORD *)(V_OFFSET_AD))
#define USER_START      (*(LWORD *)(USER_START_AD))
#define V_INFO           ((WORD *)(V_INFO_AD))
#define DBXIO_SV         ((LWORD *)(DBXIO_SV_AD))
#define BP_DATA          ((WORD *)(BP_DATA_AD))       
#define BP_ADDR          ((LWORD *)(BP_ADDR_AD))       
#define BP_COUNT         ((LCOUNT *)(BP_COUNT_AD))      
#define TRACE_DATA      (*(WORD *)(TRACE_DATA_AD))    
#define TRACE_ST_ADDR   (*(LWORD *)(TRACE_ST_ADDR_AD)) 
#define TRACE_EN_ADDR   (*(LWORD *)(TRACE_EN_ADDR_AD)) 
#define TRACE_INC       (*(COUNT *)(TRACE_INC_AD))     
#define END_DATA        (*(LWORD *)(END_DATA_AD))      
#define CONDITIONS      (*(BYTE *)(CONDITIONS_AD))    
#define B_NUM           (*(LWORD *)(B_NUM_AD))         
#define TR_COUNT        (*(COUNT *)(TR_COUNT_AD))      
#define BUF              ((TEXT *)(BUF_AD))           
#define OPCODE           ((TEXT *)(OPCODE_AD))        
#define OPND1            ((TEXT *)(OPND1_AD))         
#define OPND2            ((TEXT *)(OPND2_AD))         
#define HI              (*(BYTE *)(HI_AD))            
#define LOW             (*(BYTE *)(LOW_AD))           
#define SRC_MODE        (*(BYTE *)(SRC_MODE_AD))      
#define SRC_REG         (*(BYTE *)(SRC_REG_AD))       
#define COND            (*(BYTE *)(COND_AD))          
#define DST_DATA        (*(BYTE *)(DST_DATA_AD))      
#define DST_MODE        (*(BYTE *)(DST_MODE_AD))      
#define BIT7_6          (*(BYTE *)(BIT7_6_AD))        
#define WMT_SZ          (*(COUNT *)(WMT_SZ_AD))        
#define AS_REG          (*(WORD *)(AS_REG_AD))
#define AS_REGNUM       (*(WORD *)(AS_REGNUM_AD))
#define AS_PREDEC       (*(WORD *)(AS_PREDEC_AD))
#define AS_INDEXSIZE    (*(WORD *)(AS_INDEXSIZE_AD))
#define AS_INDEXREG     (*(WORD *)(AS_INDEXREG_AD))
#define AS_NUMBER       (*(LWORD *)(AS_NUMBER_AD))
#define AS_INSTR_OP     (*(WORD *)(AS_INSTR_OP_AD))
#define AS_SIZE         (*(WORD *)(AS_SIZE_AD))
                                          
/*-p-  STRUCTURES  */

/* This should be the same structure as found in assem.h */
typedef struct {
    unsigned short int count, mode, EffAddr, ext[2];
} AS_BUCKET;

typedef struct {
    TEXT *name;
    BOOL (*func)();
    INT arg;
    } CMD_ENT;

typedef struct {
    LWORD   user_pc;
    WORD    user_cc;
    LWORD   d_regs[8];
    LWORD   a_regs[8];
    LWORD   user_stack;
    } STATE;    

/*typedef struct {
    LWORD   start_data;
    STATE   bp_regs;         
    LWORD   our_stack;       
    LWORD   temp;            
    LWORD   user_start;
    WORD    bp_data[MAX_BKPTS];         
    LWORD   bp_addr[MAX_BKPTS];         
    LCOUNT  bp_count[MAX_BKPTS];        
    STATE   pnls[MAX_PNLS];            
    WORD    pnls_data[MAX_PNLS];       
    LWORD   pnls_addr[MAX_PNLS];       
    LCOUNT  pnls_count[MAX_PNLS];      
    WORD    trace_data;      
    LWORD   trace_st_addr;   
    LWORD   trace_en_addr;   
    COUNT   trace_inc;       
    LWORD   end_data;        
    BYTE    conditions;      
    LWORD   b_num;
    LWORD   p_num;           
    COUNT   tr_count;
    TEXT    buf[82];
    TEXT   *arg_pointer;
    TEXT    opcode[30];
    TEXT    opnd1[30];
    TEXT    opnd2[30];
    BYTE    hi;
    BYTE    low;
    BYTE    src_mode;
    BYTE    src_reg;
    BYTE    cond;
    BYTE    dst_data;
    BYTE    dst_mode;
    BYTE    bit7_6;
    COUNT   wmt_sz;
    } VARIABLES;*/
/*-p-  DISASSEMBLER DEFINES  */


#define ABCD   "ABCD"                                     
#define ADD    "ADD"                                      
#define ADDA   "ADDA"                                     
#define ADDI   "ADDI"                                             
#define ADDQ   "ADDQ"                                     
#define ADDX   "ADDX"                                     
#define AND    "AND"                                      
#define ANDI   "ANDI"                                     
#define Bcc    "B"                                        
#define CHG    "CHG"                                      
#define BRA    "BRA"                                      
#define BSR    "BSR"                                      
#define CHK    "CHK"                                      
#define CLR    "CLR"                                      
#define CMP    "CMP"                                      
#define CMPA   "CMPA"                                     
#define CMPI   "CMPI"                                     
#define CMPM   "CMPM"                                     
#define DBcc   "DB"                                       
#define DIVS   "DIVS"                                     
#define DIVU   "DIVU"                                     
#define EOR    "EOR"                                      
#define EORI   "EORI"                                     
#define EXGA   "EXGA"                                     
#define EXGD   "EXGD"                                     
#define EXGM   "EXGM"                                     
#define EXT    "EXT"                                      
#define JMP    "JMP"                                      
#define JSR    "JSR"                                      
#define LEA    "LEA"                                      
#define LINK   "LINK"                                     
#define MOVE   "MOVE"                                     
#define MFUSP  "MFUSP"                                    
#define MTUSP  "MTUSP"                                    
#define MOVEA  "MOVEA"                                    
#define MOVEM  "MOVEM"                                    
#define MOVEP  "MOVEP"                                    
#define MOVEQ  "MOVEQ"                                    
#define MULS   "MULS"                                     
#define MULU   "MULU"                                     
#define NBCD   "NBCD"                                     
#define NEG    "NEG"                                      
#define NEGX   "NEGX"                                     
#define NOP    "NOP"                                      
#define NOT    "NOT"                                      
#define OR     "OR"                                       
#define ORI    "ORI"                                      
#define PEA    "PEA"                                      
#define RESET  "RESET"                                    
#define RTE    "RTE"                                      
#define RTR    "RTR"                                      
#define RTS    "RTS"                                      
#define SBCD   "SBCD"                                     
#define Scc    "S"                                        
#define SET    "SET"                                      
#define STOP   "STOP"                                     
#define SUB    "SUB"                                      
#define SUBA   "SUBA"                                     
#define SUBI   "SUBI"                                     
#define SUBQ   "SUBQ"                                     
#define SUBX   "SUBX"                                     
#define SWAP   "SWAP"                                     
#define TAS    "TAS"                                      
#define TRAP   "TRAP"                                     
#define TRAPV  "TRAPV"                                    
#define TST    "TST"                                      
#define UNLK   "UNLK"                                     
#define ILLEGAL  "ILLEGAL"                                
                                                          
#define CCR  "CCR"                                        
#define PC   "PC"                                         
#define SP   "SP"                                         
#define SR   "SR"                                         

#define ill_sz      (BIT7_6 == 0xC0)                      
                                                          
#define NumCmd          (sizeof(cmd_tbl) / sizeof(CMD_ENT))   
#define isdigit(c)      ('0' <= (c) && (c) <= '9')
#define islower(c)      ('a' <= (c) && (c) <= 'z')
#define isupper(c)      ('A' <= (c) && (c) <= 'Z')

#ifndef iswhite
#define iswhite(c)      ((c) <= ' ' || 0177 <= (c))
#endif

#define tolower(c)      (isupper(c) ? ((c) + ('a' - 'A')) : (c))
#define toupper(c)      (islower(c) ? ((c) - ('a' - 'A')) : (c))
#define isalpha(c)      (islower(c) || isupper(c))
#define within(a, b, c) (((a) <= (b)) && ((b) <= (c)))
#define skip_white(c)   while(iswhite(*(c))) (c)++;
#define test(c)         (CONDITIONS & (c))
#define turnon(c)       CONDITIONS |= (c)
#define turnoff(c)      CONDITIONS &= ~(c)

#ifndef IMPORT
#define IMPORT(c)       extern
#endif

#define copy_code(s)    copy(OPCODE, (s))
#define ea_ck_0()       (! (SRC_MODE <= 1 || (SRC_MODE == 7 && SRC_REG >= 2)) )
#define ea_ck_1()       (! (SRC_MODE == 1 || (SRC_MODE == 7 && SRC_REG >= 2)) )
#define ea_ck_2()       (! (SRC_MODE == 7 && SRC_REG >= 2) )
#define ea_ck_3()       (! (SRC_MODE == 1 || (SRC_MODE == 7 && SRC_REG > 4)) )
#define ea_ck_4()       (! (SRC_MODE == 1 || (SRC_MODE == 7 && SRC_REG >= 4)) )
#define ea_ck_5()       (! (SRC_MODE <= 1 || (SRC_MODE >= 3 && SRC_MODE <= 4) || (SRC_MODE == 7 && SRC_REG >= 4)) )
#define ea_ck_6()       (! (SRC_MODE <= 1 || SRC_MODE == 3 || (SRC_MODE == 7 && SRC_REG >= 2)) )
#define ea_ck_7()       (! (SRC_MODE <= 1 || SRC_MODE == 3 || (SRC_MODE == 7 && SRC_REG >= 4)) )
#define ea_ck_8()       (! (SRC_MODE <= 1 || SRC_MODE == 4 || (SRC_MODE == 7 && SRC_REG >= 4)) )
#define ea_ck_9()       (! (DST_MODE == 1 || (DST_MODE == 7 && DST_DATA >= 2)) )
