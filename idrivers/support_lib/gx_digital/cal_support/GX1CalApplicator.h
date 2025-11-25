#pragma once
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/* 
 * This support module, GX1CalAdjuster, provides four different methods
 * to update the values of calibration registers for Stinger.
 * Along with Timing Cal itself, it owns all the timing calibration registers:
 * NO other code should touch the timing calibration registers.
 * It does *not* update timing markers or the period generators.
 * It also owns the segmented levels cal registers as well.
 *
 * As detailed belows, there is a unique method for each of 4 different use cases.
 *
 * All error handling is performed by underlying generic objects.
 * NO routine in this object changes the frequency of the master oscillator on the THCTL.
 *
 * REFERENCES
 *  "Stinger Runtime for Timing Cal Application - SDS", v0.2
 *  Sec 3.4 "The Four Use Cases of the Soft Cal Routine"
 *  \\cafsrv2\Phoenix\Stinger\SW Development\Driver Development\Design Specifications\StingerRuntimeTimingCalSDS.docm
 *
 * "StgPat Functional Specification," v0.22
 * Sec. 8.1.1 "Timing Calibration"
 * http://pdeng.ltx.com/projects/Stinger/phase3/fpga/STGPAT_FS_DOCX.docx
 */

// The following includes are needed to ensure self-capsulation.
// This means that the user need include only this .h file to use the objected defined herein.
// See NOTEA_h
#include <map>														// for std::map
#include "support_lib/gx_config_support/cal_support/GX1BoardBaseCalData.h"
#include "GXModesCacheContainer.h"
#include <iostream>

namespace LTXC {
	namespace Core
	{
		class Register;
		class HWContext;
	}
	namespace PHX_GX1 {

		// GX1TimingCalData class is used for storing timing calibration values to write for given CalId
		class GX1TimingCalData {
		public:
			GX1TimingCalData(LTXC::Core::HWContext &hwc, int calId, double freq, int freqSlotIndex);
			~GX1TimingCalData();

			int GetCalId() const;
			double GetFrequency() const;
			int GetFreqSlotIndex() const;

			void SetDirty(bool flag);
			bool IsDirty() const;

			Core::DmaScatterBuffer& GetDmaBuffer();
			void Execute(LTXC::Core::HWContext &hwc);

			friend std::ostream& operator<<(std::ostream&, const GX1TimingCalData&);

		private:
			int CalId;
			double Frequency;
			int FreqSlotIndex;
			Core::DmaScatterBuffer DScatBuf;
			bool Dirty;

			GX1TimingCalData(const GX1TimingCalData&);            // Not implemented
			GX1TimingCalData& operator=(const GX1TimingCalData&); // Not implemented
		};

		// GX1TimingCalCommonData class is used for storing timing calibration common data values for given CalId
		class GX1TimingCalCommonData {
		public:
			GX1TimingCalCommonData(int calId);
			~GX1TimingCalCommonData();

			int GetCalId() const;

			void SetTCalRsrcMask(const Cosmos::BitMask &bitMask);
			const Cosmos::BitMask &GetTCalRsrcMask() const;

			void SetTCalHvModeMaskMSB(const Cosmos::BitMask &);
			void SetTCalHvModeMaskLSB(const Cosmos::BitMask &);
			const Cosmos::BitMask &GetTCalHvModeMaskMSB() const;
			const Cosmos::BitMask &GetTCalHvModeMaskLSB() const;

			void saveLevelValue(const double *drh_value, const double *drl_value);
			void restoreLevelValue(double *drh_value, double *drl_value) const;

			friend std::ostream& operator<<(std::ostream&, const GX1TimingCalCommonData&);

		private:
			int CalId;
			Cosmos::BitMask TCalRsrcMask;
			Cosmos::BitMask HvModeMaskMSB;
			Cosmos::BitMask HvModeMaskLSB;
			double vihLevel[65];
			double vilLevel[65];

			GX1TimingCalCommonData(const GX1TimingCalCommonData&);             // Not implemented
			GX1TimingCalCommonData& operator=(const GX1TimingCalCommonData&);  // Not implemented
		};

		// GX1CalApplicator and GX1BoardCalData are simply both part of the same name space:
		// 		LTXC::Core::PHX_GX1
		class GX1CalApplicator {

		public:
			// Power Modes - hi-speed and hi-voltage [lo-speed]
			enum GX1_CAL_PWR_MODES { GX1_CAL_PWR_MODE_HS=0, GX1_CAL_PWR_MODE_HV, GX1_CAL_PWR_MODE_FE, nGX1_CAL_PWR_MODES }; 
				// 12/13/2013 - Jeff's definitions:
				// Hi-Speed - DVL and DVH are between 0V and 3V, inclusive
				// Hi-Voltage - Either DVL < 0V or DVH > 3V.
				// FastEdge - DVL and DVH are between 0V and 2.6V, inclusive
				// So, for Hi-Speed, the swing could be as large as 3.0V with a range of [0.0V, 3.0V]
				// And for Hi-Voltage, the swing could be as little as just 1.5V with a range of [2.5V, 3.5V] 
			// Operational Modes
			enum GX1_CAL_DCV_MODES { GX1_CAL_DO_DRV=0, GX1_CAL_DO_STB, GX1_CAL_DO_SPAN, GX1_CAL_DO_ALL, GX1_CAL_DO_ALL_NOS2S, nGX1_CAL_DCV_MODES };
			// - for Drive: Normal Mode and Clock Mode 
			//   Clock Mode is essentially an optional cal update based on Normal Drive Mode.
			enum GX1_CAL_DRV_MODES { GX1_CAL_DRV_NONE=0, GX1_CAL_DRV_NORMAL_ONLY, GX1_CAL_DRV_WITH_CLOCK_MODE, nGX1_CAL_DRV_MODES };
			//	- for IO Enable - Vtt and tri-stated
			enum GX1_CAL_IOE_MODES { GX1_CAL_IOE_NONE=0, GX1_CAL_IOE_VTT_MODE, GX1_CAL_IOE_TRISTATE_MODE, nGX1_CAL_IOE_MODES }; 
			enum GX1_CAL_VAL_TYPE { GX1_CAL_TYPE_VIH=0, GX1_CAL_TYPE_VIL, GX1_CAL_TYPE_VTT };
			GX1CalApplicator(Core::HWContext &, int, GX1BoardBaseCalData&);	// Default constuctor. The default destructor is also intact.
			/*
			 * Each update method covers a different use case to do a complete job of updating the values 
			 * of the GX1 calibration registers for soft cal purposes:
			 * 
			 * 1. SegmentInit() - Update timing cal values for initialization of a GX1 module
			 * 3. PowerModeUpdate() - Update cal values for a power mode change.
			 * 4. DCV_Update - Update the DCV Timing Verification
			 * 5. S2S_SetStep - set the step value for Slot-to-slot de-skew search
			 * See below for details of each method.
			 *
			 * These timing cal factors are applied in this API:
			 * - board-to-board de-skew
			 * - span adjustment factors
			 * - drive/compare de-skew factors, both fine and coarse
			 * These segmented levels cal factors are applied in this API:
			 * - DVL, DVL and VTT
			 *
			 * All methods are single-segment and all channels therein are treated homogenously
			 * (no "mode mixing"). However, every effort has been made to allow the user to
			 * perform as much as or as little as calibration update as allowed by the firmware
			 * and hardware so that multiple invocations for the same pins is absolutely not
			 * needed.
			 *
			 * THIS API IS ABSOLUTELY, POSTIVELY THREAD-SAFE !
			 *
			 * It is implemented using Scatter DMA writes.
			 * For maximum performance:
			 * - allocate one of these objects per segment.
			 * - allow one core/processing thread per segment.
			 */
			// 1. SegmentInit() - For GX1 module initialization done by selfReset()
			// PARAMETERS:
			// hwc - hardware context that contains 1 segment of channels (or a subset thereof)
			// DEFAULTS:
			// Power Mode....... Hi Speed
			// Swing............ 1.5V (calibration gen)
			// Frequency........ current system rate as determined by THCTL software.
			// Drive Mode....... normal
			// IOenable Mode.... vtt
			// SegmentResource = Hardware segment [aka software "sections"] resource used to address the hardware.
			// USAGE:
			// in /vobs/idrivers/config/phx_gx1/GX1Instrument.cpp
			// as very last action (following initDDS() and locking the 400MHz phase lock loop)
			void SegmentInit(Core::HWContext &hwc, enum GX1_CAL_DCV_MODES, bool loadDefaults, const Cosmos::BitMask&, const Cosmos::BitMask&);
			// -hwc - The pin-channels the user desires to be adjusted are into the resource based
			// on this hardware context

			// 3. PowerModeUpate() - if the master oscillator has not changed, but the power mode has.
			// Span adjustments and Strobe are not updated.
			// However, Drive and IO Enable are updated if modes other than "none" are selected for them.
			// Levels are optionally updated with this method. 
			// However, if the power mode has really changed, the option for levels should be set to true; otherwise set to false.
			// Because Drive and IO Enable are completely optional in this method thereby
			// supporting the least calibration update possibles.
			// PARMETERS:
			//		See previous method just above.
			void PowerModeUpdate(Core::HWContext&, const Cosmos::BitMask&, 
					     const Cosmos::BitMask&,
					     const Cosmos::BitMask&,
					     GX1_CAL_DRV_MODES driveMode,
					     GX1_CAL_IOE_MODES ioEnableMode);

			// PerformanceTest() - calls your all your favorite varities of the above methods
			// in one call to check for summary run times and as an object reusability check.
			void PerformanceTEST(Core::HWContext &hwc);

			// TODO... The following will require segment iterators to work properly.

			// 4. DCV_Update() - For DCV Timing and Levels Verification
			// in /vobs/diags/instruments/gx1/t_cal/TODO:
			// Implement entry via runtime property manager since this cannot be referenced directly
			//			void DCV_Update(Core::HWContext &hwc);

			// 5. S2S_SetStep() - For the SetStep routine of S2S De-Skew search by MP1_PR_S2S_SET_EDGE_START::Write()
			// in /vobs/idrivers/digital/mp1_digital/mp1_digial_diag.cpp:
			// User calls the S2S_SetStep() with init = true initialize
			// User then calls S2S_SetStep() for each step of his search with init = false.
			// - Only the first two SPEAr groups of each board comprising the 1st node on the TCal FB is adjusted.
			// rsrc = slot resource used to address the hardware.
			// init = true == for the first invocation only; use False thereafter for speed
			void S2S_SetStep(Core::HWContext &hwc, double s2S_step_value, bool init = true);

			void GenCalibrateTiming(Core::HWContext &hwc, int CalId, bool force);
			void CheckCalibrateTiming(Core::HWContext &hwc, int CalId, bool &GenCal, bool &ExecCal);
			void ExecCalibrateTiming(Core::HWContext &hwc, int CalId);

			// The intent is make S2S De-Skew as fast as possible.
			// Note: S2S = Slot-to-slot De-skew (== B2B = Board-to-board deskew)
			void setLevelValue(const Core::Resource&, GX1_CAL_VAL_TYPE, double);
			void setFixtureCalValue(const Core::ResourceItem&, double);
			void loadCalData(Core::HWContext&, enum GX1_CAL_DCV_MODES);
			void loadCalData(Core::HWContext&, enum GX1_CAL_DCV_MODES dcvMode, const Cosmos::BitMask&, const Cosmos::BitMask&);
			void loadCalData(Core::HWContext&, GX1BoardBaseCalData&, enum GX1_CAL_DCV_MODES dcvMode, const Cosmos::BitMask&, const Cosmos::BitMask&);

			friend std::ostream& operator<<(std::ostream&, const GX1CalApplicator&);

		private:
			GX1CalApplicator(const GX1CalApplicator&);  // Disables the copy contructor
			GX1CalApplicator & operator=(const GX1CalApplicator&);  // Disables the assignment operator

			// "Local" variables
			int	Uid;
			double	Frequency;
			double	FreqRatio;
			double adjLSB;

			GX1_CAL_PWR_MODES pwrMode;	
		
			GX1_CAL_DRV_MODES drvMode;
			GX1_CAL_IOE_MODES ioeMode;

			bool DoSpan;
			bool DoStrobe;
			bool loadDefault;
			bool doS2S;

			double	MaxFineSpan;
			double	MaxFineSpanFix;
			double	S2S_deskew;
			double	S2S_raw;
			double eh[65];
			double el[65];
			double eh2[65];
			double el2[65];
			Cosmos::ArrayOfDouble dh_span_factors[65];
			Cosmos::ArrayOfDouble dl_span_factors[65];
			Cosmos::ArrayOfDouble ioh_span_factors[65];
			Cosmos::ArrayOfDouble iol_span_factors[65];
			Cosmos::ArrayOfDouble eh_span_factors[65];
			Cosmos::ArrayOfDouble eh2_span_factors[65];
			Cosmos::ArrayOfDouble el_span_factors[65];
			Cosmos::ArrayOfDouble el2_span_factors[65];
			Cosmos::ArrayOfDouble dl_deskew_factors[65];
			Cosmos::ArrayOfDouble dh_deskew_factors[65];
			Cosmos::ArrayOfDouble dl2_deskew_factors[65];
			Cosmos::ArrayOfDouble dh2_deskew_factors[65];
			Cosmos::ArrayOfDouble vtt_dl_deskew_factors[65];
			Cosmos::ArrayOfDouble dl_vtt_deskew_factors[65];
			Cosmos::ArrayOfDouble dl_deskew_factorsFE[65];
			Cosmos::ArrayOfDouble dh_deskew_factorsFE[65];
			Cosmos::ArrayOfDouble dl2_deskew_factorsFE[65];
			Cosmos::ArrayOfDouble dh2_deskew_factorsFE[65];
			Cosmos::ArrayOfDouble vtt_dl_deskew_factorsFE[65];
			Cosmos::ArrayOfDouble dl_vtt_deskew_factorsFE[65];
			double vihLevel[65];
			double vilLevel[65];
			double fixtureCalValue[65];
			std::map<std::string, double> timers;
			bool LAST_TIME;
			int  REG_CNT;
			int  CHAN_CNT;
			Core::ResourceItemList _instrRsrcList;
			bool _initDone;
			Core::Resource newRsrc;
			Cosmos::BitMask reportedErrs;
			std::map<int, GX1TimingCalCommonData *> _timingCalCommonDataMap;          // Map by CalId, content is CommonData for generation og GX1TimingCalData later
			std::map<int, std::vector<GX1TimingCalData *> > _timingCalDataVectorMap;  // Map by CalId, content is vector of GX1TimingCalData object for each RefClk50 bucket
			int LastExecCalId;                // Cached value of last executed CalId
			int LastExecCalIdFreqSlotIndex;   // Cached value of last executed CalId's RefClk50 frequency slot

			void Update1Chan_Levels(Core::Register &reg, unsigned int);

			void CalculateSpans(Core::Register &, const Cosmos::ArrayOfDouble &, const char *);
			void Update1Chan_SpanAdjust(Core::Register &reg, unsigned int);

			int CorrectSkew(double, double, double, double, int&, int&, int&, int&, double, const char *, const char *);
			void Update1Chan_DrvDeSkew(Core::Register &reg, unsigned int, GX::GX_PowerModes);
			void Update1Chan_StbDeSkew(Core::Register &reg, unsigned int);

			void DoPins(LTXC::Core::HWContext &hwc);
			void DoPins(LTXC::Core::HWContext &hwc, const Cosmos::BitMask&, const Cosmos::BitMask&);
			void DoPins(LTXC::Core::HWContext &hwc, const Cosmos::BitMask&, const Cosmos::BitMask&, const Cosmos::BitMask&);
			void DoPinsWork(LTXC::Core::HWContext &hwc, Core::Register &reg, Core::DmaScatterBuffer &dscat, const Cosmos::BitMask&, const Cosmos::BitMask&, const Cosmos::BitMask&);
			void CalculatePeriodAndMaxSpan();
			void reportMsg(std::stringstream&);
			void setLevelValue(int, GX1_CAL_VAL_TYPE, double);

			GX1TimingCalData* GetTimingCalData(Core::HWContext &, int, double, bool);
			GX1TimingCalCommonData *GetTimingCalCommonData(int, bool);
		};
	}
}

/*
NOTEA_h - Self-encapsulation test.
TODO To test self-encapsulation, create a .cpp file that calls at least one of the four public methods
and which includes only this .h file.  It should compile without any problems.
See self_encap_test.cpp.notReady.

NOTEB_h - Another possible caller point is from GX_MASTER_CLOCK()
in /vobs/idrivers/digital/type_gx_digital/type_gx_digital.cpp

NOTEC_h
TODO A further impact on DCV Timing Verify usage is that the diagnostic loader doesn't re-scale the marker
values and period generator.  Timing Verify will need to set up its patterns carefully with the 
period generators and marker values "pre-scaled" in the pattern.

NOTED_h
Lew and I considered changing what were orignally utl_IPinML parameters (the first parameter of the public methods) to 
	Core::Resource &gxPins("GX1");
or
	Core::Resource &gxPins(LTXC_UTL_HWTYPE_GX1);
However, David L suggested the following two changes in consultation with me on on 9/12/2013
in order to make this module as independent of other libraries as possible:
1 of 2. The former ult_IPinML parameter specifying the channels should be that of
hardware context references, viz., HWContext &hwc.
The caller sets the desired pin-chans into the resource of his HWContext
so that the methods here can unpack	them.
2 of 2. We change all FloatS1D to double (or long double).
*/
