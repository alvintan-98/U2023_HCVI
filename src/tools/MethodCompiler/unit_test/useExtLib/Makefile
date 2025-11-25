include /vobs/lc-comp/cosmos/environment/make/base.mk

LIBRARY/EXTERN_LIB/lib/$(ARCH_NAME)/libExternal.so.1: LIBRARY/EXTERN_LIB/SRC/External.c
	$(RM) -f $@ $(dir $@)/libExternal.so
	$(MKDIR) -p $(dir $@)
	$(LN) -s libExternal.so.1 $(dir $@)/libExternal.so
	$(CC) -shared -fPIC -o $@ $<

LIBRARY/EXTERN_LIB/lib/$(TARGET_NAME)/$(ARCH_NAME)/libExternLib.un.so: LIBRARY/EXTERN_LIB/SRC/CompileExternLib.uno LIBRARY/EXTERN_LIB/lib/$(ARCH_NAME)/libExternal.so.1
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $<

Program/$(ARCH_NAME)/libUseExternalUnisonLibAppLib.un.so: Program/UseExtLib.una LIBRARY/EXTERN_LIB/lib/$(TARGET_NAME)/$(ARCH_NAME)/libExternLib.un.so
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $<

buildtest:: Program/$(ARCH_NAME)/libUseExternalUnisonLibAppLib.un.so
