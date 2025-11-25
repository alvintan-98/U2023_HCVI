include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := uxiTestEncryption.ut

# skip buildtest as there is nothing that needs to be done in that phase
NO_BUILDTEST := yes

SERIALTEST_PHASE := yes

CPPSOURCES := \
	GlobalFixture.cpp \
	TestEncryption.cpp \

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ui \
	-I/vobs/sys \
	-I/vobs/src/encryption \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_DIR)/$(LIB)/static

LIBS := \
	-Wl,--whole-archive \
	-luxi \
	-luipc \
	-ltpra \
	-Wl,--no-whole-archive \
    -lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \


# buildtest:: 
# 	$(MKDIR) -p $(LOG_DEST)
# 	$(RM) -fr $(TEMP_DIR)
# 	$(MKDIR) -p $(COPY_DIR)
# # move to cpp file
# 	$(CP) --force -r --remove-destination --no-preserve=mode AppLibBinChecker $(COPY_DIR)/BinChecker
# 	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $(COPY_DIR)/BinChecker/Program/BinChecker.una 

# TESTARGS := -- --tempDir=/vobs/stage0/qce/stgcore_qce/tests/e2e/tempfiles1 --tpraFile=/opt/ltx/releases/${TARGET_NAME}/tpra_files/LatestBuild.tpra
SEQUENCER_ARGS := -nocd
TESTARGS := -- --tempDir=tempfiles1/ --tpraFile=/opt/ltx/releases/${TARGET_NAME}/tpra_files/LatestBuild.tpra

.NO_WINK_IN: uxiTestEncryption.ut-%.txt
.NO_CONFIG_REC: uxiTestEncryption.ut-%.txt

# $(ARCH_DEST)/bin/ut_sequencer -nocd -vnc -long $(PYTHON) test_encryption.py --release $(TARGET_NAME) --tempdir ./tempfiles1 1> $(LOG_DEST)/test_encryption-out.txt 2> $(LOG_DEST)/test_encryption-err.txt
# include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
