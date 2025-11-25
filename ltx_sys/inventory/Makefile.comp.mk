include  /vobs/lc-comp/cosmos/environment/make/base.mk

LEX := /usr/bin/lex
YACC := /usr/bin/yacc

inv_conf_rules.tab.h: inv_conf_rules.tab.cpp

%.tab.cpp: %.y
	$(YACC) -v -d -b $* -o $@ $<

%.lex.cpp: %.l
	$(LEX) -o$@ $<

prebuild:: inv_conf_rules.tab.cpp inv_conf_rules_compiler.lex.cpp

clean::
	$(RM) -f inv_conf_rules_compiler.lex.cpp
	$(RM) -f inv_conf_rules.tab.cpp inv_conf_rules.tab.h inv_conf_rules.output
