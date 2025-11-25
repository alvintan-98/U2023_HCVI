BUILD_BITS := 64

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := CosmLib
AR_TARGET := CosmLib

CPPSOURCES :=  $(call reverse_if_modern_ld,$(sort $(wildcard */*.cpp)))
CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \

ifeq "$(PRODUCT)" "uxi2evxa"
	-include /vobs/build/packages/stgcore_comm_utils.mk
	CPPINCS += $(stgcore_comm_utils_CXXFLAGS)
endif

LIBS := -ldl -lpthread -lrt -lboost_unison_filesystem

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

ifeq "$(PRODUCT)" "unison-tools"
# copy this file from the release destination into the unison_tools destination
library:: $(UNISON_TOOLS_DEST)/$(LIB)/lib$(TARGET).so

$(UNISON_TOOLS_DEST)/$(LIB)/%.so: $(LIB_DEST)/%.so
	$(copy-file)
	$(CHMOD) go-w $@
endif

