include /vobs/lc-comp/cosmos/environment/make/base.mk

PARSER_FILES := yy_expr_lexer.cpp yy_expr_lexer.hxx yy_expr_parser.cpp yy_expr_parser.hxx yy_expr_ref.hxx yy_lex.err

YACC_INC := /vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx

# Local rules.

prebuild::	parse.tab.h expr_yy_err.tbl

parse.tab.h:  yy_expr_lexer.hxx
	$(AWK) -f lex_con.awk yy_expr_lexer.hxx > parse.tab.h

$(PARSER_FILES):    parse.yxx exprTokens.hxx
	$(YACC) parse.yxx
	$(SED) -e "s/struct {/struct TR_EXPR_struct {/" -i yy_expr_lexer.cpp

exprTokens.hxx:    expr_keywords.info
	/vobs/src/gen_yxx_headers/gen exprTokens.hxx exprKeywords.hxx expr_keywords.info

expr_yy_err.tbl:  yy_errs
	/vobs/vendor/Yacc++/Version2.4/linux/ltx/bin/yy_etbl -prefix expr_yy_ yy_errs

yy_errs:  $(YACC_INC)/yy_errs
	$(copy-file)

clean::
	$(RM) -rf $(PARSER_FILES) \
	exprTokens.hxx \
	exprKeywords.hxx \
	yy_expr_lexer.hxx \
	expr_yy_err.tbl \
	parse.tab.h \
	yy_errs

