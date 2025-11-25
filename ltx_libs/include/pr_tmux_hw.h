/* 
** pr_tmux_hw.h
**
** Function prototype and external variable declarations for pr_tmux_hw.c
**
** Revision History:
**
**  96-01-18    bkd     Created file
*/

#ifndef PR_TMUX_HW_H
#define PR_TMUX_HW_H

#ifdef  _LTX_CXX
    extern "C" {
#endif

extern HTTAB tmux_tab[];

extern COUNT pr_tmux(BYTE *p_hwstat, BOOL rcl_request, COUNT cur_row, COUNT col);

#ifdef  _LTX_CXX
    }
#endif

#endif
