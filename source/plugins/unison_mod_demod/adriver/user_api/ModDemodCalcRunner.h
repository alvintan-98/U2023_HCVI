///////////////////////////////////////////////////////////////////
// Name:          ModDemodCalcRunner.h
// Purpose:       LTE Demodulation Data Structures
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Apr 2, 2015  Created
///////////////////////////////////////////////////////////////////
#pragma once

namespace UTL {
    namespace APPS {
        // class wFft;
        class DemodulatorBase;
        //
        void *do_calc(void *the_data);
        typedef struct
        {
            DemodulatorBase *demod;
        } demodCalcDataStruct;

    }; // namespace APPS
};     // namespace UTL
