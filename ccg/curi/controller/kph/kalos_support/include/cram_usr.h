#ifndef CRAM_USR_H
#define CRAM_USR_H

#include "rt_usr.h"

#define CR_RMW(section, addr, data, mask, shift) \
        Kwrite(section, addr, (Kread(section, addr) & ~(mask)) | ((data)<<(shift)))
#define MAX_Y_ADDRESS  65536
#define MAX_X_ADDRESS  65536
#define MAX_COMPRESS_BITSEL 13

typedef struct {
	int *iolist;/*the list of i/o channels. the first element is the number of i/o channels*/
	int num_rows;
	int num_cols;
	int *pclist;/*the first element is the number of pc. The rest is the pc address to be
                copied from the main pg to the slave pg. The enecr bit will be turned on 
                automatically in the slave pg.*/
	BOOL autocopy;/*the cram_init function copies uram and cg setup from the main
				  pg to the slave pg if this bit is set*/
	BOOL addr_compress;/*the g_compress struct must be filled out before using this*/
	BOOL scramble;/*right now scrambling is not supported*/
} CRAM;

enum cram_compress_directive {
  COMPRESS_OFF,
  COMPRESS_FOLD,
  COMPRESS_BITSEL,
  COMPRESS_OVERLAY,
};

typedef struct {
  union compress {
    UINT16 fold;
    UINT16 bitsel[MAX_COMPRESS_BITSEL+1];
    UINT16 overlay;/*must be 2 to the n and address must start from zero*/
  };
  UINT16 row_directive;
  UINT16 col_directive;
  union compress row_compress;
  union compress col_compress;
} CRAM_COMPRESS;

typedef struct {
	int xbitmap[MAX_X_ADDRESS];
	int ybitmap[MAX_Y_ADDRESS];
} CRAM_SCRAMBLE;

EXTERN CRAM    g_cram;
EXTERN CRAM_COMPRESS   g_cram_compress;
EXTERN CRAM_SCRAMBLE   g_cram_scramble;

enum WhichCram {
	CRAM0 = 0,
	CRAM1 = 1
};


STATUS cram_init (int which_cram);
void cram_clear (void);

STATUS cram_set_sf_bitSel_compressECR( UINT *pinlist ); 
STATUS cram_autocopy(void);
STATUS cram_chansetup(int pg);
void cram_scrammxsetup(void);
void cram_scramramsetup(void);
void cram_compression(void);

#endif