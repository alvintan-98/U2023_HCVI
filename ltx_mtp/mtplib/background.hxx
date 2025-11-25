//////////////////////////////////////////////////////////////////////
//             Copyright 2005, LTX Corporation, Westwood, MA
//
// Author: Ken Basque
// background.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef BACKGROUND_HXX
#define BACKGROUND_HXX

#define IMMED  0x80000000


enum Q_FLAG
    {
    QF_NOP   = 1,
    QF1,
    QF2,
    QF4,
    QFn,
    QF_COPY,
    QF1_MS,
    QF2_MS,
    QF4_MS,
    QFn_MS,  
    QF1_I,
    QF2_I,
    QF4_I,
    QFn_I,
    QF1_MS_I,
    QF2_MS_I,
    QF4_MS_I,
    QFn_MS_I,
    QF_CONF,
    QF_MS_CONF,
    QF_ADDR,
    QF_MS_ADDR,
    QF_CONF_ADDR,
    QF_MS_CONF_ADDR,
    QF_CONF_STRUCT,
    QF_LIST_SET_EA,
    QF_MS_LIST_SET_EA,
    QF_MMS_CONF,
    QF_MMS_ADDR,
    QF_MMS_CONF_ADDR,
    QF_LAST_FLAG
    };



//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

