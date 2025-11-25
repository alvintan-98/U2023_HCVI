
/* 
 * Database of map tester channel information
 *
 * This "include" file is meant to be included just once on each
 * operating system. For the I960 its included by rt_dpram.c. For
 * the I960 its included by ELC10/Chlist.cpp. It instantiates
 * the chmap array so care needs to be taken at what point in
 * the file its included.
 *
 * This file is shared in rt and ELC10.
 *
 * The following table details information about a tester channel.
 * It is specifically designed to steer the DPRAM rt functions.
 * Note that is NOT a mistake that in "slave" mode all the channels
 * are of type RT_CH_MASTER. In master and slave modes the notion
 * of master or slave channel is irrelevant. Typing the channels
 * master in slave mode allows the same code to work in master
 * and slave mode.
 */

//##ModelId=3FCF75BB0134
#include <ktypes.h>
#include <rt_i960.h>
#include <kspec.h>
#include <rt_system.h>

struct s_chinfo
{
    //##ModelId=3FCF75D00102
	UINT section;
    //##ModelId=3FCF75D0016F
	unsigned type;
    //##ModelId=3FCF75D0018D
	int channel;
};

#define NORM  RT_CH_NORMAL
#define PS    RT_CH_PSUEDO
#define PE    RT_CH_PEPSUEDO
#define MS    RT_CH_MASTER
#define SV    RT_CH_SLAVE
#define DL    MS|SV

static struct s_chinfo chmap[N_CHNL+N_PEPSCHNL][RT_NUMKALOSMODES] =
{
	/*        master               slave                   dual                       */ 
	{  {ANC,  MS|NORM,   0},  {ANC,  MS|NORM,   0},  {K_ANC_M, MS|NORM,   0}	}, /*   0 */
	{  {ANC,  MS|NORM,   1},  {ANC,  MS|NORM,   1},  {K_ANC_M, MS|NORM,   1}	}, /*   1 */
	{  {ANC,  MS|NORM,   2},  {ANC,  MS|NORM,   2},  {K_ANC_M, MS|NORM,   2}	}, /*   2 */
	{  {ANC,  MS|NORM,   3},  {ANC,  MS|NORM,   3},  {K_ANC_M, MS|NORM,   3}	}, /*   3 */
	{  {ANC,  MS|NORM,   4},  {ANC,  MS|NORM,   4},  {K_ANC_M, MS|NORM,   4}	}, /*   4 */
	{  {ANC,  MS|NORM,   5},  {ANC,  MS|NORM,   5},  {K_ANC_M, MS|NORM,   5}	}, /*   5 */
	{  {ANC,  MS|NORM,   6},  {ANC,  MS|NORM,   6},  {K_ANC_M, MS|NORM,   6}	}, /*   6 */
	{  {ANC,  MS|NORM,   7},  {ANC,  MS|NORM,   7},  {K_ANC_M, MS|NORM,   7}	}, /*   7 */
	{  {ANC,  MS|NORM,   8},  {ANC,  MS|NORM,   8},  {K_ANC_M, MS|NORM,   8}	}, /*   8 */
	{  {ANC,  MS|NORM,   9},  {ANC,  MS|NORM,   9},  {K_ANC_M, MS|NORM,   9}	}, /*   9 */
	{  {ANC,  MS|NORM,  10},  {ANC,  MS|NORM,  10},  {K_ANC_M, MS|NORM,  10}	}, /*  10 */
	{  {ANC,  MS|NORM,  11},  {ANC,  MS|NORM,  11},  {K_ANC_M, MS|NORM,  11}	}, /*  11 */
	{  {ANC,  MS|NORM,  12},  {ANC,  MS|NORM,  12},  {K_ANC_M, MS|NORM,  12}	}, /*  12 */
	{  {ANC,  MS|NORM,  13},  {ANC,  MS|NORM,  13},  {K_ANC_M, MS|NORM,  13}	}, /*  13 */
	{  {ANC,  MS|NORM,  14},  {ANC,  MS|NORM,  14},  {K_ANC_M, MS|NORM,  14}	}, /*  14 */
	{  {ANC,  MS|NORM,  15},  {ANC,  MS|NORM,  15},  {K_ANC_M, MS|NORM,  15}	}, /*  15 */
	{  {ANC,  MS|NORM,  16},  {ANC,  MS|NORM,  16},  {K_ANC_M, MS|NORM,  16}	}, /*  16 */
	{  {ANC,  MS|NORM,  17},  {ANC,  MS|NORM,  17},  {K_ANC_M, MS|NORM,  17}	}, /*  17 */
	{  {ANC,  MS|NORM,  18},  {ANC,  MS|NORM,  18},  {K_ANC_M, MS|NORM,  18}	}, /*  18 */
	{  {ANC,  MS|NORM,  19},  {ANC,  MS|NORM,  19},  {K_ANC_M, MS|NORM,  19}	}, /*  19 */
	{  {ANC,  MS|NORM,  20},  {ANC,  MS|NORM,  20},  {K_ANC_M, MS|NORM,  20}	}, /*  20 */
	{  {ANC,  MS|NORM,  21},  {ANC,  MS|NORM,  21},  {K_ANC_M, MS|NORM,  21}	}, /*  21 */
	{  {ANC,  MS|NORM,  22},  {ANC,  MS|NORM,  22},  {K_ANC_M, MS|NORM,  22}	}, /*  22 */
	{  {ANC,  MS|NORM,  23},  {ANC,  MS|NORM,  23},  {K_ANC_M, MS|NORM,  23}	}, /*  23 */
	{  {ANC,  MS|NORM,  24},  {ANC,  MS|NORM,  24},  {K_ANC_M, MS|NORM,  24}	}, /*  24 */
	{  {ANC,  MS|NORM,  25},  {ANC,  MS|NORM,  25},  {K_ANC_M, MS|NORM,  25}	}, /*  25 */
	{  {ANC,  MS|NORM,  26},  {ANC,  MS|NORM,  26},  {K_ANC_M, MS|NORM,  26}	}, /*  26 */
	{  {ANC,  MS|NORM,  27},  {ANC,  MS|NORM,  27},  {K_ANC_M, MS|NORM,  27}	}, /*  27 */
	{  {ANC,  MS|NORM,  28},  {ANC,  MS|NORM,  28},  {K_ANC_M, MS|NORM,  28}	}, /*  28 */
	{  {ANC,  MS|NORM,  29},  {ANC,  MS|NORM,  29},  {K_ANC_M, MS|NORM,  29}	}, /*  29 */
	{  {ANC,  MS|NORM,  30},  {ANC,  MS|NORM,  30},  {K_ANC_M, MS|NORM,  30}	}, /*  30 */
	{  {ANC,  MS|NORM,  31},  {ANC,  MS|NORM,  31},  {K_ANC_M, MS|NORM,  31}	}, /*  31 */
	{  {ANC,  MS|NORM,  32},  {ANC,  MS|NORM,  32},  {K_ANC_M, MS|NORM,  32}	}, /*  32 */
	{  {ANC,  MS|NORM,  33},  {ANC,  MS|NORM,  33},  {K_ANC_M, MS|NORM,  33}	}, /*  33 */
	{  {ANC,  MS|NORM,  34},  {ANC,  MS|NORM,  34},  {K_ANC_M, MS|NORM,  34}	}, /*  34 */
	{  {ANC,  MS|NORM,  35},  {ANC,  MS|NORM,  35},  {K_ANC_M, MS|NORM,  35}	}, /*  35 */
	{  {ANC,  MS|NORM,  36},  {ANC,  MS|NORM,  36},  {K_ANC_M, MS|NORM,  36}	}, /*  36 */
	{  {ANC,  MS|NORM,  37},  {ANC,  MS|NORM,  37},  {K_ANC_M, MS|NORM,  37}	}, /*  37 */
	{  {ANC,  MS|NORM,  38},  {ANC,  MS|NORM,  38},  {K_ANC_M, MS|NORM,  38}	}, /*  38 */
	{  {ANC,  MS|NORM,  39},  {ANC,  MS|NORM,  39},  {K_ANC_M, MS|NORM,  39}	}, /*  39 */
	{  {ANC,  MS|NORM,  40},  {ANC,  MS|NORM,  40},  {K_ANC_M, MS|NORM,  40}	}, /*  40 */
	{  {ANC,  MS|NORM,  41},  {ANC,  MS|NORM,  41},  {K_ANC_M, MS|NORM,  41}	}, /*  41 */
	{  {ANC,  MS|NORM,  42},  {ANC,  MS|NORM,  42},  {K_ANC_M, MS|NORM,  42}	}, /*  42 */
	{  {ANC,  MS|NORM,  43},  {ANC,  MS|NORM,  43},  {K_ANC_M, MS|NORM,  43}	}, /*  43 */
	{  {ANC,  MS|NORM,  44},  {ANC,  MS|NORM,  44},  {K_ANC_M, MS|NORM,  44}	}, /*  44 */
	{  {ANC,  MS|NORM,  45},  {ANC,  MS|NORM,  45},  {K_ANC_M, MS|NORM,  45}	}, /*  45 */
	{  {ANC,  MS|NORM,  46},  {ANC,  MS|NORM,  46},  {K_ANC_M, MS|NORM,  46}	}, /*  46 */
	{  {ANC,  MS|NORM,  47},  {ANC,  MS|NORM,  47},  {K_ANC_M, MS|NORM,  47}	}, /*  47 */

#ifdef KALOS48
	/*         master                slave                  dual                      */ 
	{  {ANC,  MS|PS|PE, 48},  {ANC,  MS|PS|PE, 48},  {K_ANC_M, MS|PS|PE, 48}	}, /*  48 */
	{  {ANC,  MS|PS|PE, 49},  {ANC,  MS|PS|PE, 49},  {K_ANC_M, MS|PS|PE, 49}	}, /*  49 */
	{  {ANC,  MS|PS|PE, 50},  {ANC,  MS|PS|PE, 50},  {K_ANC_M, MS|PS|PE, 50}	}, /*  50 */
	{  {ANC,  MS|PS|PE, 51},  {ANC,  MS|PS|PE, 51},  {K_ANC_M, MS|PS|PE, 51}	}, /*  51 */
	{  {ANC,  MS|PS|PE, 52},  {ANC,  MS|PS|PE, 52},  {K_ANC_M, MS|PS|PE, 52}	}, /*  52 */
	{  {ANC,  MS|PS|PE, 53},  {ANC,  MS|PS|PE, 53},  {K_ANC_M, MS|PS|PE, 53}	}, /*  53 */
	{  {ANC,  MS|PE,    54},  {ANC,  MS|PE,    54},  {K_ANC_M, MS|PE,    54}	}, /*  54 */
	{  {ANC,  MS|PE,    55},  {ANC,  MS|PE,    55},  {K_ANC_M, MS|PE,    55}	}  /*  55 */
#endif

#ifdef KALOS96
	/*   master             slave           dual    */ 
	{  {ANC,  MS|PS|PE, 48},  {ANC,  MS|PS|PE, 48},	 {K_ANC_S, SV|NORM,   0}	}, /*  48 */
	{  {ANC,  MS|PS|PE, 49},  {ANC,  MS|PS|PE, 49},	 {K_ANC_S, SV|NORM,   1}	}, /*  49 */
	{  {ANC,  MS|PS|PE, 50},  {ANC,  MS|PS|PE, 50},	 {K_ANC_S, SV|NORM,   2}	}, /*  50 */
	{  {ANC,  MS|PS|PE, 51},  {ANC,  MS|PS|PE, 51},	 {K_ANC_S, SV|NORM,   3}	}, /*  51 */
	{  {ANC,  MS|PS|PE, 52},  {ANC,  MS|PS|PE, 52},	 {K_ANC_S, SV|NORM,   4}	}, /*  52 */
	{  {ANC,  MS|PS|PE, 53},  {ANC,  MS|PS|PE, 53},	 {K_ANC_S, SV|NORM,   5}	}, /*  53 */
	{  {ANC,  MS|PE,    54},  {ANC,  MS|PE,    54},	 {K_ANC_S, SV|NORM,   6}	}, /*  54 */
	{  {ANC,  MS|PE,    55},  {ANC,  MS|PE,    55},	 {K_ANC_S, SV|NORM,   7}	}, /*  55 */
	{  {ANC,  0,         8},  {ANC,  0,         8},	 {K_ANC_S, SV|NORM,   8}	}, /*  56 */
	{  {ANC,  0,         9},  {ANC,  0,         9},	 {K_ANC_S, SV|NORM,   9}	}, /*  57 */
	{  {ANC,  0,        10},  {ANC,  0,        10},	 {K_ANC_S, SV|NORM,  10}	}, /*  58 */
	{  {ANC,  0,        11},  {ANC,  0,        11},	 {K_ANC_S, SV|NORM,  11}	}, /*  59 */
	{  {ANC,  0,        12},  {ANC,  0,        12},	 {K_ANC_S, SV|NORM,  12}	}, /*  60 */
	{  {ANC,  0,        13},  {ANC,  0,        13},	 {K_ANC_S, SV|NORM,  13}	}, /*  61 */
	{  {ANC,  0,        14},  {ANC,  0,        14},	 {K_ANC_S, SV|NORM,  14}	}, /*  62 */
	{  {ANC,  0,        15},  {ANC,  0,        15},	 {K_ANC_S, SV|NORM,  15}	}, /*  63 */
	{  {ANC,  0,        16},  {ANC,  0,        16},	 {K_ANC_S, SV|NORM,  16}	}, /*  64 */
	{  {ANC,  0,        17},  {ANC,  0,        17},	 {K_ANC_S, SV|NORM,  17}	}, /*  65 */
	{  {ANC,  0,        18},  {ANC,  0,        18},	 {K_ANC_S, SV|NORM,  18}	}, /*  66 */
	{  {ANC,  0,        19},  {ANC,  0,        19},	 {K_ANC_S, SV|NORM,  19}	}, /*  67 */
	{  {ANC,  0,        20},  {ANC,  0,        20},	 {K_ANC_S, SV|NORM,  20}	}, /*  68 */
	{  {ANC,  0,        21},  {ANC,  0,        21},	 {K_ANC_S, SV|NORM,  21}	}, /*  69 */
	{  {ANC,  0,        22},  {ANC,  0,        22},	 {K_ANC_S, SV|NORM,  22}	}, /*  70 */
	{  {ANC,  0,        23},  {ANC,  0,        23},	 {K_ANC_S, SV|NORM,  23}	}, /*  71 */
	{  {ANC,  0,        24},  {ANC,  0,        24},	 {K_ANC_S, SV|NORM,  24}	}, /*  72 */
	{  {ANC,  0,        25},  {ANC,  0,        25},	 {K_ANC_S, SV|NORM,  25}	}, /*  73 */
	{  {ANC,  0,        26},  {ANC,  0,        26},	 {K_ANC_S, SV|NORM,  26}	}, /*  74 */
	{  {ANC,  0,        27},  {ANC,  0,        27},	 {K_ANC_S, SV|NORM,  27}	}, /*  75 */
	{  {ANC,  0,        28},  {ANC,  0,        28},	 {K_ANC_S, SV|NORM,  28}	}, /*  76 */
	{  {ANC,  0,        29},  {ANC,  0,        29},	 {K_ANC_S, SV|NORM,  29}	}, /*  77 */
	{  {ANC,  0,        30},  {ANC,  0,        30},	 {K_ANC_S, SV|NORM,  30}	}, /*  78 */
	{  {ANC,  0,        31},  {ANC,  0,        31},	 {K_ANC_S, SV|NORM,  31}	}, /*  79 */
	{  {ANC,  0,        32},  {ANC,  0,        32},	 {K_ANC_S, SV|NORM,  32}	}, /*  80 */
	{  {ANC,  0,        33},  {ANC,  0,        33},	 {K_ANC_S, SV|NORM,  33}	}, /*  81 */
	{  {ANC,  0,        34},  {ANC,  0,        34},	 {K_ANC_S, SV|NORM,  34}	}, /*  82 */
	{  {ANC,  0,        35},  {ANC,  0,        35},	 {K_ANC_S, SV|NORM,  35}	}, /*  83 */
	{  {ANC,  0,        36},  {ANC,  0,        36},	 {K_ANC_S, SV|NORM,  36}	}, /*  84 */
	{  {ANC,  0,        37},  {ANC,  0,        37},	 {K_ANC_S, SV|NORM,  37}	}, /*  85 */
	{  {ANC,  0,        38},  {ANC,  0,        38},	 {K_ANC_S, SV|NORM,  38}	}, /*  86 */
	{  {ANC,  0,        39},  {ANC,  0,        39},	 {K_ANC_S, SV|NORM,  39}	}, /*  87 */
	{  {ANC,  0,        40},  {ANC,  0,        40},	 {K_ANC_S, SV|NORM,  40}	}, /*  88 */
	{  {ANC,  0,        41},  {ANC,  0,        41},	 {K_ANC_S, SV|NORM,  41}	}, /*  89 */
	{  {ANC,  0,        42},  {ANC,  0,        42},	 {K_ANC_S, SV|NORM,  42}	}, /*  90 */
	{  {ANC,  0,        43},  {ANC,  0,        43},	 {K_ANC_S, SV|NORM,  43}	}, /*  91 */
	{  {ANC,  0,        44},  {ANC,  0,        44},	 {K_ANC_S, SV|NORM,  44}	}, /*  92 */
	{  {ANC,  0,        45},  {ANC,  0,        45},	 {K_ANC_S, SV|NORM,  45}	}, /*  93 */
	{  {ANC,  0,        46},  {ANC,  0,        46},	 {K_ANC_S, SV|NORM,  46}	}, /*  94 */
	{  {ANC,  0,        47},  {ANC,  0,        47},	 {K_ANC_S, SV|NORM,  47}	}, /*  95 */
	{  {ANC,  MS|PS|PE, 48},  {ANC,  MS|PS|PE, 48},  {    ANC, DL|PS|PE, 48}	}, /*  96 */
	{  {ANC,  MS|PS|PE, 49},  {ANC,  MS|PS|PE, 49},  {    ANC, DL|PS|PE, 49}	}, /*  97 */
	{  {ANC,  MS|PS|PE, 50},  {ANC,  MS|PS|PE, 50},  {    ANC, DL|PS|PE, 50}	}, /*  98 */
	{  {ANC,  MS|PS|PE, 51},  {ANC,  MS|PS|PE, 51},  {    ANC, DL|PS|PE, 51}	}, /*  99 */
	{  {ANC,  MS|PS|PE, 52},  {ANC,  MS|PS|PE, 52},  {    ANC, DL|PS|PE, 52}	}, /* 100 */
	{  {ANC,  MS|PS|PE, 53},  {ANC,  MS|PS|PE, 53},  {    ANC, DL|PS|PE, 53}	}, /* 101 */
	{  {ANC,  MS|PE,    54},  {ANC,  MS|PE,    54},  {    ANC, DL|PE,    54}	}, /* 102 */
	{  {ANC,  MS|PE,    55},  {ANC,  MS|PE,    55},  {    ANC, DL|PE,    55}	}  /* 103 */
#endif
};

#undef NORM
#undef PS
#undef PE
#undef MS
#undef SV
#undef DL

/*
 * Fast local access
 */
#define SECTION(ch) (chmap[ch][rt_mode].section)
#define CHANNEL(ch) (chmap[ch][rt_mode].channel)
