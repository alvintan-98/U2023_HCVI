#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "hmm_brick.h"
#include "hmm_constants.h"
#include "support_lib/rf/rf_generator.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "dev/UTLRFCommon.h"
#include "rf/diag/RFDiag.h" // For RF_DEBUG_xxx flags.
#include "utl_PinML.h" // for utl_PinSRec 

namespace mmWave_HMM
{
    class UTL_HMM_CAL_OBJECT;

  struct HMM_LO_DATA
	{
		double if_frequency;
		double offset;
		double frequency;
		double level;
	};

  const RFS::COMMAND commandConverter(const UTL::RF_GENERATOR_COMMAND);
    class HMM_LO_GEN {
    public:
        HMM_LO_GEN(RFS::GENERATOR *gen);
        ~HMM_LO_GEN() {};
        const HMM_LO_DATA SetupLOGenerator(const double offset, const double frequency, const bool fast_sync = false);
        RFS::GENERATOR *getGen();
        HMM_LO_GEN(const HMM_LO_GEN&) = delete; // No copies
        HMM_LO_GEN &operator=(const HMM_LO_GEN&) = delete; // No copies
    private:
        const double GetLOLevel(const double frequency) const;
        RFS::GENERATOR *_gen;
    };


 	class HMM_HARDWARE : public LTXC::RFSystem::AreaHardware {
		HMM_HARDWARE();
		~HMM_HARDWARE();

	public:
	    static HMM_HARDWARE &get(); // Auto constructs on first access.

	    virtual HMM_BRICK* getHmm() const;

	    int getNumBricks() const { return 1; }


	
	    virtual void initialize(LTXC::Core::HWContext&); // For program startup.
	    virtual void shutdown(LTXC::Core::HWContext&); // For program shutdown.

        const bool isDigHsb() const;

        void EnableSBCClock(const bool keep_enabled = false);
        void DisableSBCClock(const bool keep_enabled = true);

        HMM_LO_GEN *getLoGenerator() const;

        static const int hmmPinToCalPort(const utl_PinSRec &srec);

        UTL_HMM_CAL_OBJECT *getCalObject();

        static const UTL::RF_PORT_DIPLEXER GetRcvDiplexer(const double diplexer_frequency);
        static const UTL::RF_PORT_FILTER GetRcvFilter(const double filter_frequency);

        double *GetBlackmanWindow(int index);

        int  getNumDIGs() const;

        int  getDIGSlot(int digId) const;

        HMM_HARDWARE(const HMM_HARDWARE&) = delete; // No copies
        HMM_HARDWARE &operator=(const HMM_HARDWARE&) = delete; // No copies
  
    private:
        bool KeepEnabled;
        bool SBCClockEnabled;
        bool BricksExist;
        HMM_LO_GEN *_loGen;
        HMM_BRICK *_hmmBrick;
        double HMMBlackmanWindow[2][HMM_FILTER_SAMPLES];
	};
}
