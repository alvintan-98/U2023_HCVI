#ifndef RF16LIB_LOADBOARDTYPE_H
#define RF16LIB_LOADBOARDTYPE_H

typedef enum RF_LBType {
    LB_RF_SRC = 10001, // Distinguishes these value from LB_TYPE in LbSupport.h
    LB_RF_SRCNF,
    LB_RF_THRU,
    LB_RF_10DB,
    LB_RF_AUXMSR,
    LB_RF_CPLR,
    LB_RF_OPEN,
    LB_RF_SHORT,
    LB_RF_LOAD,
    LB_RF_AUTO,
    LB_RF_MISMATCH,
    LB_RF_NOISE_SOURCE_PATH,
    LB_RF_NOISE_SOURCE_Z, // noise source S11 cal data
    LB_RF_UNKNOWN } RF_LBType;

#include <list>
typedef std::list<RF_LBType> LstLBType;

#endif // RF16LIB_LOADBOARDTYPE_H




