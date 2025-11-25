/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include <assert.h>
#include "JNIDSP.h"

__int32*
CJNIDSP::MeanRelativePrime(__int32 nM, __int32 nN, __int32 nCount, char cMnCalc, __int32* pnaResults)
{
    BOOLEAN_t   bAnswer;
    unsigned int    nLoM = 0;
    unsigned int    nLoN = 0;
    unsigned int    nHiM = 0;
    unsigned int    nHiN = 0;

    assert(NULL != pnaResults);

    // Call the DSP utility library to perform the calculation.
    ERRORTYPE   error = mn_relative_prime(nM, nN, &bAnswer, nCount,
                                          (cMnCalc & LO_M) ? &nLoM : NULL,
                                          (cMnCalc & LO_N) ? &nLoN : NULL,
                                          (cMnCalc & HI_M) ? &nHiM : NULL,
                                          (cMnCalc & HI_N) ? &nHiN : NULL);
    CheckDSPError(error);

    pnaResults[0] = static_cast<__int32>(bAnswer);
    pnaResults[1] = nLoM;
    pnaResults[2] = nLoN;
    pnaResults[3] = nHiM;
    pnaResults[4] = nHiN;

    return pnaResults;
}

