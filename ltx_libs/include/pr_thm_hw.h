/* for pr_thm_hw.c
 *  02/01/91    Ruth    created for ansi and c++
*/

#ifndef PR_THM_HW_H
#define PR_THM_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern COUNT   pr_th_matrix (COUNT cur_row, COUNT col);


#else /* not_LTX_PROTOTYPES */ 
extern  COUNT       pr_th_matrix ();


#endif  
extern HTTAB       th_matrix_tab[];
extern SET_TYPE_T *th_matrix_bank_set;

#ifdef  _LTX_CXX
    }
#endif          
#endif
