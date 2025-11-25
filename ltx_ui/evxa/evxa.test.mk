include bld_tools/global_macros.mkf

TEST_CC_CMD        = $(CC_CMD) -g
TEST_CC_OPTS       = -DSTAND_ALONE
TEST_INCLUDE_FLAGS = $(INCLUDE_FLAGS) -I/vobs/src/include -I/vobs/ltx_ui 
TEST_OUT_DIR       = ../$(target)/test
TEST_LIBRARIES     = 

# Test files

TEST_CXX_FILES  = \
	EVX_StreamLookup.tst.cxx
TEST_EXE_FILES  = $(TEST_CXX_FILES:%.cxx=$(TEST_OUT_DIR)/%)
TEST_LOG_FILES  = $(TEST_EXE_FILES:%=%.log)
TEST_PASSED     = $(TEST_EXE_FILES:%=%.ok)
TEST_ALL_PASSED = $(TEST_OUT_DIR)/tst.ok

# Cleanup

FILES_TO_CLEAN   += test/*.log
FILES_TO_CLOBBER += test/*.ok test/*.tst

# Test targets

module_test: $(TEST_ALL_PASSED)
	@$(ECHO) "$@ : Done"

$(TEST_ALL_PASSED): $(TEST_PASSED)
	@$(ECHO) "TEST : all module tests passed"
	touch $@

$(TEST_PASSED): $(TEST_EXE_FILES)
	@$(ECHO) "TEST : Executing module test" $(@:%.ok=%)
	chmod +x $(@:%.ok=%)
	./$(@:%.ok=%) > $(@:%.ok=%.log) 2>&1
	touch $@

$(TEST_OUT_DIR)/EVX_StreamLookup.tst: EVX_StreamLookup.tst.cxx EVX_StreamLookup.o
	$(MKDIRHIER) $(TEST_OUT_DIR)
	@$(ECHO) "TEST : Building module test" $@
	$(TEST_CC_CMD) -o $@ $(TEST_CC_OPTS) $(TEST_INCLUDE_FLAGS) $(@:$(TEST_OUT_DIR)/%=../%.cxx) $(@:$(TEST_OUT_DIR)/%.tst=%.o)



