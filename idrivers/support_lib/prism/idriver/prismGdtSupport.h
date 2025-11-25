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
// helpers to AWGPRISM, DIGPRISM and MTXPRISM GDTs

#include "dev/UTLPropertyS.h"  // for StringS
#include "dev/UTLDspSupport.h" // for DSP_GDT_PR_NUMBER

namespace LTXC {
    namespace PHX_PRISM {

        enum PRISM_GDT_PR
        {
            GDT_PR_SPECIFIC = DSP_GDT_PR_NUMBER,
            GDT_PR_CONNECT_MODE,
            GDT_PR_CONNECT_PATH,
            GDT_PR_SWITCH_DUT_LOOPBACK_P,
            GDT_PR_SWITCH_DUT_ALT_P,
            GDT_PR_SWITCH_DUT_P,
            GDT_PR_SWITCH_DUT_LOOPBACK_N,
            GDT_PR_SWITCH_DUT_ALT_N,
            GDT_PR_SWITCH_DUT_N,
            GDT_PR_SWITCH_OFFSET_MODE,
            GDT_PR_SWITCH_OFFSET_ALT,
            GDT_PR_SWITCH_VCM_DUT,
            GDT_PR_RELAY_TERM_P,
            GDT_PR_RELAY_TERM_N,
            GDT_PR_RELAY_TERM_BAL,
            GDT_PR_DUT_IMPEDANCE,
            GDT_PR_WAVEFORM_AMPLITUDE,
            GDT_PR_WAVEFORM_FREQUENCY,
            GDT_PR_WAVEFORM_PHASE,
            GDT_PR_WAVEFORM_OFFSET,
            GDT_PR_WAVEFORM_RANGE,
            GDT_PR_WAVEFORM_RESOLVED_AMPLITUDE,
            GDT_PR_WAVEFORM_RESOLVED_FREQUENCY,
            GDT_PR_WAVEFORM_RESOLVED_PHASE,
            GDT_PR_WAVEFORM_RESOLVED_OFFSET,
            GDT_PR_WAVEFORM_WAVELET,
            GDT_PR_WAVEFORM_SEQUENCE_NAME,
            GDT_PR_WAVEFORM_TYPE,
            GDT_PR_WAVEFORM_WAVELET_COUNT,
            GDT_PR_CLOCK_SOURCE,
            GDT_PR_CLOCK_REF,
            GDT_PR_WAVEFORM_SAMPLE_RATE,
            GDT_PR_WAVEFORM_POINTS,
            GDT_PR_WAVEFORM_UTP,
            GDT_PR_SAMPLE_CLOCK,
            GDT_PR_SEQUENCE_TABLE,
            GDT_PR_ALTP_PATH,
            GDT_PR_ALTN_PATH,
            GDT_PR_VCM_PATH,
            GDT_PR_VCM_DUT_PATH,
            GDT_PR_PIN_NAME_AP,
            GDT_PR_PIN_NAME_AN,
            GDT_PR_PIN_NAME_BP,
            GDT_PR_PIN_NAME_BN,
            GDT_PR_PIN_NAME_ALTP,
            GDT_PR_PIN_NAME_ALTN,
            GDT_PR_PIN_NAME_VCM1,
            GDT_PR_PIN_NAME_VCM2,
            GDT_PR_PIN_NAME_VCMALT,
            GDT_PR_CHANNEL_CONNECTION,
            GDT_PR_TRIGGER_START_STATE,
            GDT_PR_TRIGGER_NEXT_STATE,
            GDT_PR_TRIGGER_START_SYNCREF,
            GDT_PR_TRIGGER_NEXT_SYNCREF
        };

        enum DUT_LB {
            DUT_LOOPBACK_DSP_TO_DUT,
            DUT_LOOPBACK_DSP_LOOPBACK
        };
        enum DUT_ALT {
            DUT_ALT_DSP_TO_DUT,
            DUT_ALT_DUT_TO_ALT
        };
        enum DUT_RESOURCE {
            DUT_RESOURCE_A,
            DUT_RESOURCE_OPEN,
            DUT_RESOURCE_B
        };
        enum OFFSET_MODE {
            OFFSET_DUT,
            OFFSET_OPEN,
            OFFSET_GND,
            OFFSET_INTERNAL
        };
        enum VCM_ALT {
            VCM_DUT,
            VCM_OPEN,
            VCM_ALT
        };
        enum VCM_DUT {
            VCM_DUT_VCM1,
            VCM_DUT_VCM2
        };
        enum ALTP_PATH_ENUM {
            CONNECT_ALTP_TO_AP,
            CONNECT_ALTP_TO_BP,
            DISCONNECT_ALTP
        };
        enum ALTN_PATH_ENUM {
            CONNECT_ALTN_TO_AN,
            CONNECT_ALTN_TO_BN,
            DISCONNECT_ALTN
        };
        enum VCM_PATH_ENUM {
            CONNECT_VCM_ALT,
            DISCONNECT_VCM_ALT,
        };

        struct SwitchSetup {
            UnsignedS dspOrLoopback_P;
            UnsignedS dspOrAlt_P;
            UnsignedS dutResource_P;
            UnsignedS dspOrLoopback_N;
            UnsignedS dspOrAlt_N;
            UnsignedS dutResource_N;
            UnsignedS dspOrAlt_VCM;
            UnsignedS dutResource_VCM;
        };

        class PrismGdtSupport {
        public:
            // -----------------------------------------------------------------
            // One-time instantiator
            // -----------------------------------------------------------------
            static PrismGdtSupport *getInstance();

            // -----------------------------------------------------------------
            // For the given pin, return the connection switch setup display by
            // getting the connection states of all pins on that channel
            // Read DBG_DUT_CONNECT_1 for getting the switch setup
            // -----------------------------------------------------------------
            SwitchSetup GetConnectionSwitchSetup(const utl_PinSRec &pin, bool isSim) const;

            // -----------------------------------------------------------------
            // For the given pin, return the overall channel connect state
            // (DSP | LOOPBACK | ALTERNATE) (AP | AN | BP | BN | A | B) (SE | DIFF)
            // -----------------------------------------------------------------
            const StringS GetChannelConnectionState(const utl_PinSRec &pin, bool isSim) const;

        private:
            PrismGdtSupport(); // Use the getInstance() to return singleton object
        };
    }
}
