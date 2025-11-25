/*
 * pps_pc800_utils.h
 *
 *
 *
 *
 */
#ifndef PPS_PC800_UTILS_H
#define PPS_PC800_UTILS_H

#ifdef __cplusplus
   extern "C" {
#endif

     /* function prototypes */

extern void pps_dm_delay (double usec );
extern int init_pps_fifo(void)  ;
extern int init_pps_io(void) ;
extern int pps_io_wr( int chan, int adr, int val );
extern int pps_safe_io_wr( int chan, int adr, int val );
extern int pps_io_rd( int chan, int adr, int* val );
extern int DM_LoadFPGA ( int id,  char *filename) ;
extern int LoadSeq ( char *seq_fname ); 
extern int LoadShft ( void ); 
extern int LoadFPGA ( char *seq_fname) ;

extern PPS_REG_PTR ppsregs;


#ifdef __cplusplus
    }
#endif

#endif /* ifndef PPS_PC800_UTILS_H */
