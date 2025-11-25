/* include file for sd_hw_status.c
 *  02/04/91    Ruth    Created for ansi and c++
*/

#ifndef SD_HW_STATUS_H 
#define SD_HW_STATUS_H 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern BOOL   get_stat (COUNT hw_id, COUNT hw_id2, LWORD info);
extern VOID   pr_utm_hw_reg_data (COUNT col);
extern VOID   pr_utm_tm_var_data (COUNT col);
extern COUNT  get_utm_dev_id (COUNT utm_num);

#else /* not_LTX_PROTOTYPES */ 
extern BOOL   get_stat ();
extern VOID   pr_utm_hw_reg_data ();
extern VOID   pr_utm_tm_var_data ();
extern COUNT  get_utm_dev_id ();

#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif
