include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO:= hprf_di_DCV.so

CPPSOURCES:= \
	$(wildcard *.cpp cal/*.cpp check/*.cpp verify/*.cpp common/*.cpp)

# /vobs/testscape is needed here for GNUPlotSV.h, which is included by
# DiagCommonSupport.h.  Please use restraint in introducing new dependencies
# on legacy code.
CPPINCS:= \
	-I/vobs/diags/instruments/hprf_di \
	-I/vobs/diags \
	-I/vobs/idrivers \
	-I/vobs/idrivers/support_lib/rf \
	-I/vobs/ltx_sys/fftw \
	-I/vobs/testscape \
	-I/vobs/source/plugins/rf_options/thor/adriver \
	-I/vobs/testscape/Source/Core/MathLib \

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/generic/required/thor/$(THOR_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../plugins/generic/required/thor/$(THOR_REVISION) \

LIBS:= \
	-lDiagCommonSupport \
	-lDCVDatalog \
	-lDcvApi \
	-lthor \

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

UNAFILES:= hprf_di_ck.una

DIAGNOSTICS_REVISION := $(THOR_REVISION)
WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk
