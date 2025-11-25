include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := ritdb_list

LIBPATHS := -L$(ARCH_DEST)/$(LIB) 
LIBS := \
	-ldl \
	-lboost_unison_program_options \
	-lltxc_sqlitecpp \
	$(LICENSING_LIBRARY_ARGS) \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/third_party/SQLiteCpp/include \
	-I/vobs/src \
	-I/vobs/sys/include \

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
