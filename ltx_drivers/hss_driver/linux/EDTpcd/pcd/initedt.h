/* #pragma ident "@(#)initedt.h	1.2 06/09/06 EDT" */

#ifndef _INITEDT_H
#define _INITEDT_H

#include "edtdef.h"

#ifdef DOXYGEN_SHOW_UNDOC
/**
  * @weakgroup edt_undoc
  * @{
  */
#endif

typedef struct cmdop {
    const char         *cmd_name ;			/* Name	in cfg file	 */
    int		  cmd_type ;			/* Command argument type */
    int	        (*cmd_func)(struct cmdop *) ;	/* Function to call	 */
    struct cmdop *cmd_next ;			/* Pointer to next in list */
    u_int	  cmd_intval1 ;			/* First integer arg	 */
    u_int	  cmd_intval2 ;			/* Second integer arg	 */
    double	  cmd_realval ;			/* Floating arg		 */
    char         *cmd_pathval ;			/* Pathname or string	 */
} cmd_operator ;

#ifdef DOXYGEN_SHOW_UNDOC
/** @} */ /* end weakgroup */
#endif

#endif /* _INITEDT_H */
