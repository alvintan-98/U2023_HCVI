include /vobs/lc-comp/cosmos/environment/make/base.mk

GENERATED_FILES := aio_tokens.h

GEN_FILES := keyword_aio.lst ev_resource_kw.hxx kw_for_hand_parser.hxx TokenTypeNumber.hxx MakeObjectCase.hxx BaseSymbolGenerate.hxx 

GEN := /vobs/src/gen_yxx_headers/gen

# Local rules.

prebuild::	$(GENERATED_FILES) $(GEN_FILES)

$(GENERATED_FILES): keyword_aio.lst ev_token.info
	$(GEN) aio_tokens.h aioKeywordTable.hxx keyword_aio.lst ev_token.info

$(GEN_FILES): ev_keyword.info ev_type.info
	GenerateSourceFiles -c $(CXX)

clean::
	$(RM) -rf $(GEN_FILES)

