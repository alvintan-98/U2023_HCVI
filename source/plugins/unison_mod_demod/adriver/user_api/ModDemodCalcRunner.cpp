///////////////////////////////////////////////////////////////////
// Name:          ModDemodCalcRunner.h
// Purpose:       LTE Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 2, 2015  Created
///////////////////////////////////////////////////////////////////

#include "ModDemodCalcRunner.h"
#include "DemodBase.h"
#include <stdlib.h>


namespace UTL {
    namespace APPS {

void *do_calc(void *the_data)
{
    demodCalcDataStruct *data = (demodCalcDataStruct *)the_data;
    data->demod->RunCalc();
    return (NULL);
}

    }; // namespace APPS
};     // namespace UTL         
