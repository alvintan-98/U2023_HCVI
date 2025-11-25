#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////
// Matrix driver for PRISM
///////////////////////////////////////////////////////

#include "support_lib/prism/idriver/prismConnectStates.h"

namespace LTXC
{
    namespace PHX_PRISM
    {
        class PRISM_MTX_PR_PATH_CONNECT : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            PRISM_MTX_PR_PATH_CONNECT();

            bool Validate(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT const &value) const;
            void Write(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT const &value);
            void Read(const utl_IPinML& pinsA, UTL_GENERIC_STRUCT &value);
        private:
            PrismConnectState *sharedConnectControl;
            bool FindCorrespondingDigPin(const utl_PinSRec &pinA, const utl_IPinML &digPinsA, const utl_IPinML &digPinsB) const;
        };


        class PRISM_MTX_PR_LEAF_OPEN_CLOSE : public UTL_PROPERTY_STRUCT_PINML
        {
        public:
            PRISM_MTX_PR_LEAF_OPEN_CLOSE();

            bool Validate(const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value) const;
            void Write   (const utl_IPinML& pins, UTL_GENERIC_STRUCT const &value);
            void Read    (const utl_IPinML& pins, UTL_GENERIC_STRUCT &value);
        private:
            PrismConnectState *sharedConnectControl;
        };


        class PRISM_MTX_DRIVER : public UTL_DRIVER
        {
            // friend classes for access to hwtypes
            friend class PRISM_MTX_PR_PATH_CONNECT;
            friend class PRISM_MTX_PR_LEAF_OPEN_CLOSE;
        public:
            PRISM_MTX_DRIVER();

            void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
            void ProcessEvent(UTL_DRIVER_EVENT event);
            void Initialize(UTL_DRIVER_MODE mode);

        private:
            static int HwTypeAwg;
            static int HwTypeDig;
            static int HwTypeAwgAlt;
            static int HwTypeDigAlt;
            static int HwTypeAwgVcm;
            static int HwTypeDigVcm;
            static int HwTypeAwgVcmAlt;
            static int HwTypeDigVcmAlt;
            void PrismCheckAndClear();
        };

    }
}
