include /vobs/build/make/base.mk
include /vobs/build/make/siblings.mk

buildtest::
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/ErrorProgram/errortest.una 
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/MiuProgram/MiuProgram.una
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f $(ARCH_NAME)_$(BUILD_BITS)/SyncProgram/MiuProgram.una

COPY_SOURCES := \
	unison_config \
	SyncProgram/console_.txt.gold \
	SyncProgram/console_0.txt.gold \
	SyncProgram/console_2.txt.gold \
	SyncProgram/console_3.txt.gold \
	SyncProgram/console_4.txt.gold \
	SyncProgram/console_5.txt.gold \
	SyncProgram/console_6.txt.gold \
	SyncProgram/console_7.txt.gold \
	SyncProgram/AppLib.cpp \
	SyncProgram/console_1.txt.gold \
	SyncProgram/subsync_ut_qa_disabled.log.gold \
	SyncProgram/MiuProgram.una \
	SyncProgram/subsync_ut_qa_enabled.log.gold

COPY_DEST := /vobs/ui/uxi/unit_test/miu/$(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

clean::
	$(RM) -rf $(ARCH_NAME)_$(BUILD_BITS)/ErrorProgram/build
	$(RM) -rf $(ARCH_NAME)_$(BUILD_BITS)/MiuProgram/build
	$(RM) -rf $(ARCH_NAME)_$(BUILD_BITS)/SyncProgram/build
