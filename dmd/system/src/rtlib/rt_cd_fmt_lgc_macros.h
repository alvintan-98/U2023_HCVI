#ifndef RT_CD_FMT_LGC_MACROS_H
#define RT_CD_FMT_LGC_MACROS_H

/*
	Author: Ovi Chitayat
	Content: Macros used in programming of format logic ram
			These macros are not rt pubclic interface and are
			put in this file for the benefit of caldiag

*/

#ifdef __cplusplus
extern "C"
{
#endif



/* data to format muxes */
#define L	0
#define H	(UINT)1
#define AD_M 2
#define AD_N 3
#define DG_M 4
#define DG_N 5
#define DG_O 6
#define DG_P 7
#define LV_M 8
#define LV_N 9
#define LV_O 10
#define LV_P 11
#define SRC1 12
#define SRC2 13
#define FMUX 14 /*use same cycle fail as data for format */
#define PREV 15 /*use previous cycle data to format current cycle*/

/* invert data listed above */
#define INV 0x10
#define LC_INV 0x1


/*effect data listed above to a particular data mux, use as shift count into */
/*  logic ram 0 */
#define DD	0
#define MSC	5
#define HZ	10
#define HC	15
#define LC	20
/*effect above data to a particular data mux, use as shift count into */
/* logic ram 1 */
#define OW	1
#define CW	(OW+5)
#define FF	(CW+5)
#define IGNF (FF+5)
#define SCAL (IGNF+5)
#define FMX	(SCAL+5)
#define DE	31
















#ifdef __cplusplus
}
#endif
#endif

