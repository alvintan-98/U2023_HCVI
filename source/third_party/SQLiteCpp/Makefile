include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    :=
AR_TARGET := ltxc_sqlitecpp
# Overwrite LIB_DEST here so we don't copy it into the build
# Further, use ARCH_NAME instead of LOCAL_DEST as we need to copy the library into the right place
# in /vobs/release and the rules are set up to have it be based off LIB_DEST
LIB_DEST := $(ARCH_NAME)/$(LIB)

CSOURCES := sqlite3/sqlite3.c
CPPSOURCES := \
	src/Backup.cpp \
	src/Column.cpp \
	src/Database.cpp \
	src/Exception.cpp \
	src/Statement.cpp \
	src/Transaction.cpp \

CPPINCS := -Iinclude -Isqlite3
OPTIMIZATION_OPTIONS := -DNDEBUG -O3
CFLAGS := -Wno-return-local-addr

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

# sqlite3 requires specific options to build, and annoyingly requires -Wno-write-strings
# THREADSAFE=1 specifies that sqlite will support multithreading. We'll be using the serialized full mutex mode to avoid issues.
# SQLiteCpp offers -DSQLITECPP_ENABLE_ASSERT_HANDLER to process errors instead of causing asserts

SQLITE_CPPDEFS := -DSQLITE_TEMP_STORE=2 -DSQLITECPP_ENABLE_ASSERT_HANDLER -DTHREADSAFE=1

$(LOCAL_DEST)/sqlite3/sqlite3.o: CPPDEFS += $(SQLITE_CPPDEFS)
$(LOCAL_DEST)/sqlite3/sqlite3.o: WOPTIONS :=
$(LOCAL_DEST)/sqlite3/sqlite3.o: OPTIMIZATION_OPTIONS := -DNDEBUG -O3
