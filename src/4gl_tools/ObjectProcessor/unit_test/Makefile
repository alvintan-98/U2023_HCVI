include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-I$(RAPIDJSON_DIR) \

UNSO_SOURCES := \
	GoodProgramSource.cpp \

# There is probably a cleaner way to do something like this but Gnu make does not make it easy
GOOD_UNA := /vobs/release/share/unit_test/Programs/Good/TestProgramA/Program/TestProg.una
GOOD_LIBRARIES := \
	/vobs/release/share/unit_test/Programs/Good/TestProgramA/Libraries/AppsLib/$(ARCH_NAME)/libApplib1.un.so \
	/vobs/release/share/unit_test/Programs/Good/TestProgramA/Libraries/AppsLib2/$(ARCH_NAME)/libApplib2.un.so

BAD_UNA := /vobs/release/share/unit_test/Programs/Bad/TestProgramA/Program/TestProg.una
BAD_LIBRARIES := \
	/vobs/release/share/unit_test/Programs/Bad/TestProgramA/Libraries/AppsLib/$(ARCH_NAME)/libApplib1.un.so

$(GOOD_LIBRARIES): $(GOOD_UNA)
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $^

$(BAD_LIBRARIES): $(BAD_UNA)
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force  -f $^ >& /dev/null

buildtest:: $(GOOD_LIBRARIES) $(GOOD_PATTERNS) $(BAD_LIBRARIES) $(BAD_PATTERNS)

$(ARCH_NAME)_$(BUILD_BITS):
	$(MKDIR) -p $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/sut.mk

# TODO: Right now this has to go here for this test to work
# due to symbol collision/etc. Once the old lib goes away, move this up above sut.mk
# Also, this can be just a += at that point
LIBS := $(LIBS) \
 	-lstgcore_ascii_io \
 	-lstgcore_fileapi \
	-lstgcore_comm_utils \
 	-lboost_unison_filesystem \
