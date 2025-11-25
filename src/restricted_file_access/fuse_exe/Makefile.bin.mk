include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET :=  ev_fmon

CPPSOURCES := main.cpp

CPPINCS := \
	-isystem $(VALGRIND_DIR)/include \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys \
	-I/vobs/src \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ui \

LIBS := \
	-lstgcore_ev_fuse_lib \
	-lstgcore_comm_utils \
	-lsys \
	-lfuse3 \
	-lboost_unison_filesystem \
	-lstgcore_uipc \
	-lstgcore_rfa \
	-lstgcore_fileapi \
	-lstgcore_crash_handler \
	$(ENCRYPTION_LIBRARY_ARGS) \
	$(LICENSING_LIBRARY_ARGS) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

