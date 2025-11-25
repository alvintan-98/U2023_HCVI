/* for scale_num.c
 *  02/01/91    Ruth    created for ansi and c++
*/

#ifndef SCALE_NUM_H
#define SCALE_NUM_H

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES
extern TEXT    *scale_num (TEXT *ans, FLOAT value, BYTE *unit, COUNT prec);
#else /* not_LTX_PROTOTYPES */ 
extern TEXT    *scale_num ();
#endif  

#ifdef  _LTX_CXX
    }
#endif          

#endif
