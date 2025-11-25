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
#include "support_lib/prism/idriver/prismSupport.h"    // For PRISMIndexer

namespace LTXC {
    namespace PHX_PRISM {

        enum PRISM_CONNECTION {
            DISCONNECT,         // 0
            DSP_AP_SE,          // 1
            DSP_AN_SE,          // 2
            DSP_BP_SE,          // 3
            DSP_BN_SE,          // 4
            DSP_A_DIFF,         // 5
            DSP_B_DIFF,         // 6
            LB_AP_SE,           // 7
            LB_AN_SE,           // 8
            LB_BP_SE,           // 9
            LB_BN_SE,           // 10
            LB_A_DIFF,          // 11
            LB_B_DIFF,          // 12
            ALT_AP,             // 13
            ALT_AN,             // 14
            ALT_BP,             // 15
            ALT_BN,             // 16
            ALT_AP_AN,          // 17
            ALT_BP_BN,          // 18
            ALT_AP_BN,          // 19
            ALT_BP_AN           // 20
        };

        // PrismConnectState is a shared class between the MATRIX driver and DSP driver
        // so that the two drivers can access a shared cache for connection state
        class PrismConnectState : public UTL_PROPERTY_ENUM_PM1D<PRISM_CONNECTION>
        {
        public:
            // Instantiator of channel indexer - must be called before getInstance()
            static void CreateChIndexer(int HwTypeAwg, int HwTypeDig, int HwTypeAwgAlt, int HwTypeDigAlt, int HwTypeAwgVcm, int HwTypeDigVcm, int HwTypeAwgVcmAlt, int HwTypeDigVcmAlt);

            // One-time instantiator
            static PrismConnectState* getInstance();

            // From pinSRec, get the current connection state
            PRISM_CONNECTION GetCurrentConnectCache(const utl_PinSRec& pin) const;

            // From AWG pinSRec, get the corresponding DIG channel connection state
            PRISM_CONNECTION GetCorrespondingDigConnectCache(const utl_PinSRec& pin) const;

            // From DIG pinSRec, get the corresponding AWG channel connection state
            PRISM_CONNECTION GetCorrespondingAwgConnectCache(const utl_PinSRec& pin) const;

            // Initialize all connections (disconnect all) for the given pins
            void InitializeAwgConnections(const utl_IPinML& pins);
            void InitializeDigConnections(const utl_IPinML& pins);

            // MATRIX connections
            void WriteConnectAwgDspToAlt(const utl_PinSRec& pin);
            void WriteConnectDigDspToAlt(const utl_PinSRec& pin);
            void WriteDisconnectAwgDspToAlt(const utl_PinSRec& pin);
            void WriteDisconnectDigDspToAlt(const utl_PinSRec& pin);
            void ReadConnectDspPinDspToAlt(const utl_PinSRec& pin, bool &connected) const;
            void ReadConnectAwgAltPinDspToAlt(const utl_PinSRec& pin, bool &connected) const;
            void ReadConnectDigAltPinDspToAlt(const utl_PinSRec& pin, bool &connected) const;

            // DSP connections
            void WriteConnectAwgDspToDut(const utl_IPinML& pins, const DSPConnectModeS& mode);
            void WriteConnectDigDspToDut(const utl_IPinML& pins, const DSPConnectModeS& mode);
            void WriteConnectAwgLoopback(const utl_IPinML& pins, const DSPConnectModeS& mode);
            void WriteConnectDigLoopback(const utl_IPinML& pins, const DSPConnectModeS& mode);
            void WriteDisconnectAwgDsp(const utl_IPinML& pins, const DSPConnectPathS& path);
            void WriteDisconnectDigDsp(const utl_IPinML& pins, const DSPConnectPathS& path);
            void ReadConnectStateDsp(const utl_PinSRec& pin, const DSPConnectPathS& path, bool &connected) const;
            void ReadConnectModeDsp(const utl_PinSRec& pin, const DSPConnectPathS& path, bool &connectModeIsDiff) const;

            // Validate
            bool ValidateConnection(const PinML& curPins, const UTL_GENERIC_STRUCT& value);
            bool ValidateAwgInitialize(const PinML& curPins, const utl_IPinML &awgPins);

            // utility methods
            void DumpCache() const;
        private:
            PrismConnectState (int maxResourcesPerBucket);

            // isSim returns true if in simulation
            bool isSim;

            // registered hardware types for AWG and DIG
            static int hwTypeAwg;
            static int hwTypeDig;

            // Singleton ChannelIndexer to use for the property
            static PRISMIndexer *indexerChannel;

            // Disallow copies of any kind.
            PrismConnectState(PrismConnectState const &) = delete;
            PrismConnectState &operator=(PrismConnectState const &) = delete;
        };
    }
}
