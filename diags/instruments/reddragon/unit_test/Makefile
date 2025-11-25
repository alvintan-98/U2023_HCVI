include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME   := libDiagBridge.ut

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src \

LIBPATHS := \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \

LIBS := \
	-lstgcore_program_data \
	-lstgcore_ascii_io \
	-lstgcore_fileapi \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_regex \
	$(LICENSING_LIBRARY_ARGS) \

LDFLAGS += -rdynamic

WOPTIONS := -Wall -Wextra -Wconversion

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
