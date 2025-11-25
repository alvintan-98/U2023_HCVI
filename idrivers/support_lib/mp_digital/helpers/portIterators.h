#pragma once
/****************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/

// Helper methods (specialized port iterators) for MP1 drivers and diags.

#include "testerbus/resource/NestedRsrcIter.h"

namespace LTXC {
    namespace MP1 {

        enum iterType {
            txIter,
            rxIter,
        };

        // Tx/Rx FPGA port iterator, Iterates to indiviual TxGroup for HW
        // programming.  Base class provides all standard RsrcIter
        // functionality.  The port group definitions come from the MPT
        // Functional Spec, Figure 22, Memory Channel to DUT Pin
        // Resource Map.
    class MP1GroupRsrcIter : public Core::NestedRsrcIter {
            int _groupId;

            int _findGroupId();

            virtual void _setBegin();        // overriding baseclass methods.
            virtual void _setEnd();
            virtual void _next(int delta);
            virtual const Core::Resource &_getResource();
            iterType _type;

        public:
            virtual ~MP1GroupRsrcIter();
            MP1GroupRsrcIter(const Core::Resource&, iterType);
            MP1GroupRsrcIter(const MP1GroupRsrcIter&);
            MP1GroupRsrcIter &operator=(const MP1GroupRsrcIter&);

            int getGroupId() const { return _groupId; }  // Returns Id or -1.
            void getGroupRsrc(Core::Resource&) const; // Sets rsrc for current group.
        };  // class MP1GroupRsrcIter

    }
}

