include /vobs/lc-comp/cosmos/environment/make/base.mk

runtest::
	/vobs/release/$(ARCH_NAME)/bin/idlc ../parse/parse1.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc parse2.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc parse3.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc parse4.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc parse5.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc parse6.idl >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc missing >& /dev/null ; $(TEST) $$? -eq 1
	/vobs/release/$(ARCH_NAME)/bin/idlc missing.idl >& /dev/null ; $(TEST) $$? -eq 1

clean::
	$(RM) -f *.h *.cpp

