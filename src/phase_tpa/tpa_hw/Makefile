include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := tpa_hw

CPPSOURCES := GetLibraryRevision.cpp

CXXSOURCES := \
         4gl/class/pat_support/FX1/FX1_BitmapThread.cxx \
         4gl/class/pat_support/FX1/FX1_MemoryPageDescriptor.cxx \
         4gl/class/pat_support/FX1/FX1_Segments_Stage3.cxx \
         4gl/class/pattern_exec/FX1/FX1_FailsCache.cxx \
         etic/FX1/FX1_EVe_BurstWait.cxx \
         etic/FX1/FX1_EVe_CaptureCal.cxx \
         etic/FX1/FX1_EVe_Capacitance.cxx \
         etic/FX1/FX1_EVe_CBits.cxx \
         etic/FX1/FX1_EVe_Connect.cxx \
         etic/FX1/FX1_EVe_CurrentPmu.cxx \
         etic/FX1/FX1_EVe_CurrentPs.cxx \
         etic/FX1/FX1_EVe_DCTest.cxx \
         etic/FX1/FX1_EVe_Levels.cxx \
         etic/FX1/FX1_EVe_PinMode.cxx \
         etic/FX1/FX1_EVe_ScopeTrigger.cxx \
         etic/FX1/FX1_EVe_SerdesConnect.cxx \
         etic/FX1/FX1_EVe_SerdesCurrentPpmu.cxx \
         etic/FX1/FX1_EVe_SerdesLevels.cxx \
         etic/FX1/FX1_EVe_SerdesPinMode.cxx \
         etic/FX1/FX1_EVe_SerdesSequencer.cxx \
	 etic/FX1/FX1_EVe_SerdesUtilities.cxx \
         etic/FX1/FX1_EVe_SerdesVoltagePpmu.cxx \
         etic/FX1/FX1_EVe_SerdesWaveform.cxx \
         etic/FX1/FX1_EVe_Utilities.cxx \
         etic/FX1/FX1_EVe_VoltagePmu.cxx \
         etic/FX1/FX1_EVe_VoltagePs.cxx \
	 etic/FX1/FX1_EVe_VXControl.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_FATG1_ES1V.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_FATG2_ES2V.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_FATG3_ES1V.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_FATG4_ES2V.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_GROUP.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_PEPPMUFI.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/cf_PEPPMUFV.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_CPEC.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_FASCPER.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_FASCPERIOD.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_HSIO.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PECVH.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PECVL.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEDVH.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEDVL.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEHVTRM.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEISNK.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEISRC.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PESSVTT.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PETCH.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PETCL.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEVPDN.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEVPUP.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEVREF.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEVTERM.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PEVTRM.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_PPMU.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_TSPER.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_TSPERIOD.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_TSPERIOD_SVM.cxx \
         hw_primitives/tpa_primitives/calibration/FX1/FX1_cf_VXMSBCPER.cxx \
         hw_primitives/tpa_primitives/FX1/FX1_hwp.cxx \
         hw_primitives/tpa_primitives/FX1/FX1_reg_bit_vals.cxx \
         hw_primitives/tpa_primitives/FX1/FX1_RegHandler.cxx \
         hw_primitives/tpa_primitives/reg_exceptions/FX1/ex_FACFX.cxx \
         hw_primitives/tpa_primitives/reg_exceptions/FX1/ex_GLOBFX.cxx \
         hw_primitives/tpa_primitives/reg_exceptions/FX1/ex_HSIO.cxx \
         hw_primitives/tpa_primitives/reg_exceptions/FX1/ex_PECFX.cxx \
         hw_primitives/tpa_primitives/reg_exceptions/FX1/ex_SWFFX.cxx \
         primitives/FX1/FX1_BuildId.cxx \
         rdbu/gened_c_files/FX1/FX1_reg_info.cxx \
         rtts/diags/memoryVx6/FX1/FX1_memDiagInTPA.cxx \
         rtts/misc/FX1/FX1_ev_hsio_stubs.cxx \
         rtts/oint/FX1/FX1_car_init.cxx \
         rtts/oint/FX1/FX1_ev_levels_oint.cxx \
         rtts/oint/FX1/FX1_ev_pintype_oint.cxx \
         rtts/oint/FX1/FX1_ev_timing_oint.cxx \
         rtts/oint/FX1/Serdes_ev_timing_oint.cxx \
         rtts/pattern/load/FX1/FX1_ev_pt_flat_vecs.cxx \
         rtts/pattern/load/FX1/FX1_ev_pt_flat_words.cxx \
         rtts/pattern/load/FX1/FX1_ev_pt_get_words.cxx \
         rtts/pattern/load/FX1/FX1_ev_pt_load_attr.cxx \
         rtts/pattern/load/FX1/FX1_ev_pt_load.cxx \
         rtts/pattern/management/FX1/FX1_ev_pt_manage.cxx \
         rtts/primitives/FX1/FX1_refclk.cxx \
         rtts/primitives/FX1/FX1_tr_system_reset.cxx \
         rtts/primitives/FX1/HSIO_tr_system_reset.cxx \
         rtts/standard_cal/FX1/FX1_ev_standard_cal.cxx \
         rtts/standard_cal/FX1/FX1_ev_standard_levels.cxx \
         rtts/utility/FX1/FX1_ev_tester_config.cxx \
         rtts/utility/FX1/FX1_ev_tester_hsio_config.cxx \
         rtus/FX1/FX1_RegSupport.cxx \
         rtus/FX1/FX1_STSupport.cxx \
         sim/FX1/FX1_siminterface.cxx \
         sim/FX1/FX1_simreg.cxx \
         sim/FX1/FX1_simrw.cxx \
         tpa_lib/common/FX1/evHsioIterators.cxx \
         tpa_lib/common/FX1/FX1_ev_hsio_support.cxx \
         tpa_lib/common/FX1/FX1_ev_TM_cbit.cxx \
         tpa_lib/common/FX1/FX1_ev_TM_vi.cxx \
         tpa_lib/focus_cal/FX1/FX1_ev_bft_array.cxx \
         tpa_lib/rpc/FX1/FX1_cxt_set.cxx \
         tpa_lib/stored_state/FX1/FX1_ev_stored_state.cxx \
         tpa_lib/stored_state/FX1/FX1_stored_block.cxx

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG \
	\
	 \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DTPA \
	-DPCB_BOARD \
	-DPHASE_TPA \
	-DPHASE_TPA \
	-Di686 \
	-DFORCE  \
	-DUNIFIED_BUILD  \
	-DNARROWPROTO \
	-DXTFUNCPROTO \
	-DC_PLUSPLUS \

CPPINCS := \
	-I. \
	-I/vobs/src/include \
	-I/vobs/src/include/VX6 \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/idrivers/config/systems \
	-I/vobs/src/tpa_lib/stored_state \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/include \
	-I/vobs/src/phase_tpa/ltxzip \
	-I/vobs/idrivers \
	-I/usr/X11R6/include \
	-I/vobs/ltx_drivers/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_drivers/msd/etic \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/OemTester \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/src \

LIBS := \
	-lhss \
	-ledt \
	-lPhxAdaptXInfra \
	-loem_g

LIBPATHS := \
	-Wl,-rpath='$$ORIGIN' \

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-switch -Wno-unknown-pragmas -Wno-unused-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
