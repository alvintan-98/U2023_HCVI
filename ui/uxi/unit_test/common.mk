export UNIT_TEST_SIMULATOR_DIR = ${LOG_DEST}

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \
	-I/vobs/release/include/uxi \
	-I/vobs/ui \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

LIBS := \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lstgcore_tpra \
	-lstgcore_comm_utils \
    -lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \

MALLOC_LIBS := 

