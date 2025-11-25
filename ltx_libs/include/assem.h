typedef struct {
    unsigned short int count, mode, EffAddr, ext[2];
} BUCKET;

typedef struct {
    char *mnemonic;
    unsigned short int opcode;
    int (*func)();
} INSTR_ENT;

#define delmode(x)      (x &= 07)
#define delreg(x)       (x &= 070)
#ifndef PC
#define PC              1
#endif
#define ADDRREG         2
#define K64             65536
#define K32             32768
