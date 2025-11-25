include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

UTSO := DMDVis16Task.utso

UNAFILES := vis16_cal.una  vis16_ck.una  vis16_vrf.una

# for Plugins there is no subdirectory structure. All DCV items are in PLUGIN_DEST
INSTDIR := vi1_vis16

LIBPATHS := \
	-L$(ARCH_DEST)/plugins/support/vi1_vis16/$(VI1_VIS16_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../support/vi1_vis16/$(VI1_VIS16_REVISION) \

LIBS := -lDMDSmcVis16Cal -lDMDSmcVis16Diags -lDMDSmcVis16Ver

DIAGNOSTICS_REVISION := $(VI1_VIS16_REVISION)

LDFLAGS += \
	-Wl,--no-allow-shlib-undefined \

include /vobs/lc-comp/cosmos/environment/make/diag_common.mk
