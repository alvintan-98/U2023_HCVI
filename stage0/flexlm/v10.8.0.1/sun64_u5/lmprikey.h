#include "lmclient.h"		    
lm_extern int *l_prikey_sign(void);            
static int l_priseedcnt = 0;            
static int lm_prisize[4][3] = {{0}};            
static unsigned char lm_prikey[1][3][40] = {{{0}}};
