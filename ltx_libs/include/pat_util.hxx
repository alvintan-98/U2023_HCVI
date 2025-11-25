/*  Externals from pat_uitl.cxx file
 *
 *          Copyright 1991, LTX Corporation
 */
/*   
 *   REVISION HISTORY : most recent first
 *  
 *  07-20-93    Ken     Added pat_get_dimension
 *    04-12-93  alb     added get_current_label
 *    06/06/91  EYM   : Created
 *
 */

extern   LEX_VAL get_fmt_tok(WORD spc_ok);
extern   BOOL    pat_need(LEX_VAL tt, STS &sts);
extern   BOOL    pat_need_id(const char *id, STS &sts);
extern   TEXT   *pat_error_2str (LCOUNT  errno, const char *str1, const char *str2);
extern   TEXT   *get_new_id(STS &sts);
extern   TEXT   *get_current_label (VOID); 
extern   LCOUNT  pat_get_dimension(STS &sts);

