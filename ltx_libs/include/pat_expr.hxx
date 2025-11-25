/*  Externals from pat_expr.cxx file
 *
 *          Copyright 1991, LTX Corporation
 */
/*   
 *   REVISION HISTORY : most recent first
 *  
 *    03/27/91  EYM   : Created
 *
 */

extern   PSYM_CONST  *pat_get_expr(STS&);
extern   KSET        *pat_set (STS& sts);
extern   WORD_LIST   *pat_list (STS& sts);
extern   LCOUNT       pat_get_int(LCOUNT max, LCOUNT min, STS& sts);
extern   BOOL         check_int(LCOUNT number, LCOUNT max, LCOUNT min, STS& sts);
