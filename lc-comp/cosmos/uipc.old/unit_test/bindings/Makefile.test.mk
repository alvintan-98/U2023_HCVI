include /vobs/build/make/clang.mk

UT_NAME := bindings.ut

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(LOCAL_DEST)/$(LIB) \
	-L$(ARCH_NAME)/$(LIB) \
 	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
 	-L$(BOOST_DIR)/$(LIB)/static 

LIBS := \
	-Wl,--whole-archive \
	-Wl,-Bstatic \
	-lalltypes_clang \
	-luipc_clang \
	-lsys_clang \
	-lCosmLib_clang \
	-Wl,--no-whole-archive \
	-lboost_filesystem-unison \
	-lboost_program_options-unison \
	-lboost_system-unison \
	-lboost_regex-unison \
	-Wl,-Bdynamic \
	-ldl -lssh2 -lxml2 -pthread \
	-lnsl \
        -lcurl \

CPPSOURCES := server.cpp

$(LOCAL_DEST)/client.py: client.py
	$(copy-file)

$(LOCAL_DEST)/servant.py: servant.py
	$(copy-file)

DIFFARGS := -f -w -c -p

buildtest:: $(LOCAL_DEST)/client.py $(LOCAL_DEST)/servant.py

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
