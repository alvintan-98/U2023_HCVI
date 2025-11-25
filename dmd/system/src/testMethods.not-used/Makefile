include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := DMDcscTestMethods
AR_TARGET := DMDcscTestMethods

JAVA      := /vobs/bldtools/sun/jdk/1.4.2/aws3.0/bin/java

GEN_SOURCES := \
	CSCTMCLexer.cpp \
	CSCTMCParser.cpp \
	CSCTMDLexer.cpp \
	CSCTMDParser.cpp \
	CSCTODLexer.cpp \
	CSCTODParser.cpp

GEN_HEADER := \
	CSCTMCLexer.hpp \
	CSCTMCLexerTokenTypes.hpp \
	CSCTMCParser.hpp \
	CSCTMDLexer.hpp \
	CSCTMDLexerTokenTypes.hpp \
	CSCTMDParser.hpp \
	CSCTODLexer.hpp \
	CSCTODLexerTokenTypes.hpp \
	CSCTODParser.hpp

GEN_TEXT := \
	CSCTMCLexerTokenTypes.txt \
	CSCTMDLexerTokenTypes.txt \
	CSCTODLexerTokenTypes.txt

CPPSOURCES := \
	$(GEN_SOURCES) \
	CSCTestMethodCatalog.cpp \
	CSCTestObjectDescription.cpp \
	CSCTestMethodDescription.cpp \
	CSCTODFile.cpp

CPPINCS := \
	-I$(ANTLR_DIR)/include \
	-I../../include/testMethods \
	-I/vobs/dmd/system/include \
	-I/vobs/dmd/system/include/common \


CPPDEFS := -DDIAMOND_LINUX -DRHEL4

CPPFLAGS += -Werror -Wall

LIBPATHS := -L$(ANTLR_DIR)/lib

LIBS := \
	-lDMDcscCommon \
	-lantlr \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk


#------------------------------------------------------------------------------
# Our own rules.
#------------------------------------------------------------------------------

prebuild:: $(GEN_SOURCES) $(GEN_HEADERS)

CSCTMCLexer.cpp CSCTMCLexer.hpp CSCTMCLexerTokenTypes.hpp CSCTMCParser.cpp CSCTMCParser.hpp: tmc.g
	$(RM) -f CSCTMCLexer.cpp CSCTMCLexer.hpp CSCTMCLexerTokenTypes.hpp CSCTMCParser.cpp CSCTMCParser.hpp
	$(JAVA) -cp /usr/share/java:$(ANTLR_DIR)/share/antlr-2.7.2/antlr.jar antlr.Tool $^

CSCTMDLexer.cpp CSCTMDLexer.hpp CSCTMDLexerTokenTypes.hpp CSCTMDParser.cpp CSCTMDParser.hpp: tmd.g
	$(RM) -f CSCTMDLexer.cpp CSCTMDLexer.hpp CSCTMDLexerTokenTypes.hpp CSCTMDParser.cpp CSCTMDParser.hpp
	$(JAVA) -cp /usr/share/java:$(ANTLR_DIR)/share/antlr-2.7.2/antlr.jar antlr.Tool $^

CSCTODLexer.cpp CSCTODLexer.hpp CSCTODLexerTokenTypes.hpp CSCTODParser.cpp CSCTODParser.hpp: tod.g
	$(RM) -f CSCTODLexer.cpp CSCTODLexer.hpp CSCTODLexerTokenTypes.hpp CSCTODParser.cpp CSCTODParser.hpp
	$(JAVA) -cp /usr/share/java:$(ANTLR_DIR)/share/antlr-2.7.2/antlr.jar antlr.Tool $^

clean::
	$(RM) -rf $(GEN_SOURCES) $(GEN_HEADERS) $(GEN_TEXT)
