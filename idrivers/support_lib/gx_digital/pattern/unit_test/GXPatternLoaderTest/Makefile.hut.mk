include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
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
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/digital/type_gx_digital \
	-I/vobs/idrivers/config/phx_gx1 \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/methods/include/user \
	-I/vobs/lc-comp \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/diags/include \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \


CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB

UTSO_LIBS := -lUTLSupport -lTesterBus -lgx_digital_support

COPY_FILES := $(wildcard *.err *.make *.qfc *_config)	\
				GXPatternLoaderTestHUT.una		\
				DIGFormats.uno					\
				DIGPat1.uno						\
				DIGPat128.uno					\
				DIGPat8kminus1.uno				\
				DIGPat10k.uno					\
				MSDIAllFormatJSRI.uno			\
				DIGFormats_PatMemFirstSlotSeg1StartAddr0LoadAddr40.dump.gold	\
				DIGFormats_PatMemFirstSlotSeg2StartAddr0LoadAddr40.dump.gold	\
				DIGPat1_PatMemFirstSlotSeg1StartAddr40LoadAddr1.dump.gold		\
				DIGPat1_PatMemFirstSlotSeg2StartAddr40LoadAddr1.dump.gold		\
				DIGPat128_PatMemFirstSlotSeg1StartAddr48LoadAddr128.dump.gold	\
				DIGPat128_PatMemFirstSlotSeg2StartAddr48LoadAddr128.dump.gold	\
				DIGPat8kminus1_PatMemFirstSlotSeg1StartAddr176LoadAddr8191.dump.gold	\
				DIGPat8kminus1_PatMemFirstSlotSeg2StartAddr176LoadAddr8191.dump.gold	\
				DIGPat10k_PatMemFirstSlotSeg1StartAddr8368LoadAddr10240.dump.gold		\
				DIGPat10k_PatMemFirstSlotSeg2StartAddr8368LoadAddr10240.dump.gold		\
				MSDIAllFormatJSRI_PatMemFirstSlotSeg1StartAddr18608LoadAddr40.dump.gold	\
				MSDIAllFormatJSRI_PatMemFirstSlotSeg2StartAddr18608LoadAddr40.dump.gold	\

include /vobs/lc-comp/cosmos/environment/make/hut.mk







