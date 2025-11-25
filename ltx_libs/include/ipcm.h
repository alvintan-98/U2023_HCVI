#define READ    1
#define STATUS  2

/* Error codes */
         
#define PARR_ERR    0x02
#define OVRUNR_ERR  0x04
#define FRAMER_ERR  0x08
#define OVRFLWR_ERR 0x10
#define BPC     0x0001
#define STOP    0x0002
#define PARITY  0x0003
#define BAUD    0x0004
#define MOD     0x0005
#define LINE    0x0006
#define ECHO    0x0007
#define IO      0x0008 
#define TERM_COND   0x0009
#define TERM_STR    0x000A
#define TERM_LEN    0x000B
#define SYSFAIL     0x000C
#define OVERFLW     0x0020
#define FRM         0x0021
#define OVERUN      0x0022
#define PARERR      0x0023
#define CONFIG      0x0040
#define UNK_CMD     0x0080 
#define DB_BIG      0x0081
#define DBP_ODD     0x0082
#define BAD_DB_LEN  0x0083
#define BAD_ADDR    0x0084
#define BAD_DB_PTR  0x0085
#define FULL_Q      0x0086
#define VOOR        0x0100

/* Addresses */

#define VEC_ADDR    0x000100
#define BOARD       0xff0000   /*Must be this or internal RAM will not work! */
#define COMMAND     0xff0200
#define DATA_BUF    0xff0214  

#define XMIT_RDY    0x01

/* Action packet op codes */
#define EOAP        1
#define CHK_CHR     2
#define CNFG        3
#define RD_CHR      4
#define RD_LN       5
#define SET_CHN     6
#define SET_ERASE   7
#define SET_MD      8
#define SET_TERM    9
#define WR_CHR      10
#define WR_LN_FIX   11
#define WR_LN_VAR   12
#define STAT        13
#define OPN_CHN     14 
#define INIT_DRIV   15 
#define CLS_CHN     16

/* Number of opcodes */
#define NUM_OPS     16 

/* Number of channels */
#define CHAN_NO     4

/* Maximum record length */
#define MAX_REC_LEN 80
        
typedef struct {
    WORD    err_code;
    TEXT    err_str[256];
    } err_tab;

typedef VOID    ((*STUPID)()); 

/* structure for the command block */

typedef struct {
    WORD    cmd_wrd;
    WORD    resp_wrd;
    BYTE    int_lev;
    BYTE    int_vect;
    BYTE    resp_flag;
    BYTE    am_code;
    LWORD   nxt_blk;
    BYTE    opr[2];
    union {
        BYTE    opr[4];
        LWORD   addr;
        } ptr;
    union {
        BYTE    opr[2];
        WORD    length;
        } len;
    } cmd_blk;
     
typedef struct {
    BYTE    filler;
    BYTE    cbp_am;
    LWORD   cbp;
    } cmd_ptr;
               
/* structure representing the ipcm board */

typedef struct {
    BYTE    mid[129];
    BYTE    st_ctrl;
    BYTE    io_req[5];
    BYTE    res1[11];
    cmd_ptr blk[5];
    BYTE    res2[66];
    BYTE    char_r_x[4][4];
    BYTE    res3[16];
    BYTE    p959[4];
    BYTE    daram[361];
    BYTE    res4;
    BYTE    undef[384];
    } ipcm;  

typedef struct {
    BYTE    bpc;
    BYTE    stb;
    BYTE    baud;
    BYTE    prty;
    BYTE    mod_ctrl;
    BYTE    ln_ctrl;
    BYTE    echo;
    BYTE    char_rec;
    BYTE    charx_int_lev;
    BYTE    charx_int_vec;
    BYTE    charr_int_lev;
    BYTE    charr_int_vec;
    BYTE    req_ack_int;
    BYTE    req_ack_vec;
    BYTE    term_cond;
    BYTE    term_use;
    BYTE    unused;
    BYTE    term_len;
    union {
        BYTE    indiv[4];
        LWORD   entire;
    } term_str;
    BYTE    sysfail;
    BYTE    clk;
    } config;

/* Test stuff */
typedef struct {
    union {
        LWORD   entire;
        WORD    partial[2];
        } address;
    } buf_ptr;


typedef struct {
    LWORD   struct_len;
    WORD    speed;
    WORD    bpc;
    WORD    stb;
    WORD    par;
    WORD    mod;
    WORD    line;
    WORD    echo;
    WORD    chan;
    WORD    e_chr;
    LWORD   rec_term;
    } rs232_stat;
      
typedef struct {
    TEXT    line[MAX_REC_LEN];
    } rec;
