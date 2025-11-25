/* $ANTLR 2.7.6 (2005-12-22): "envParser.g" -> "CSCEnvParser.cpp"$ */
#include "CSCEnvParser.hpp"
#include <antlr/NoViableAltException.hpp>
#include <antlr/SemanticException.hpp>
#include <antlr/ASTFactory.hpp>
#line 1 "envParser.g"
#line 8 "CSCEnvParser.cpp"
CSCEnvParser::CSCEnvParser(ANTLR_USE_NAMESPACE(antlr)TokenBuffer& tokenBuf, int k)
: ANTLR_USE_NAMESPACE(antlr)LLkParser(tokenBuf,k)
{
}

CSCEnvParser::CSCEnvParser(ANTLR_USE_NAMESPACE(antlr)TokenBuffer& tokenBuf)
: ANTLR_USE_NAMESPACE(antlr)LLkParser(tokenBuf,1)
{
}

CSCEnvParser::CSCEnvParser(ANTLR_USE_NAMESPACE(antlr)TokenStream& lexer, int k)
: ANTLR_USE_NAMESPACE(antlr)LLkParser(lexer,k)
{
}

CSCEnvParser::CSCEnvParser(ANTLR_USE_NAMESPACE(antlr)TokenStream& lexer)
: ANTLR_USE_NAMESPACE(antlr)LLkParser(lexer,1)
{
}

CSCEnvParser::CSCEnvParser(const ANTLR_USE_NAMESPACE(antlr)ParserSharedInputState& state)
: ANTLR_USE_NAMESPACE(antlr)LLkParser(state,1)
{
}

void CSCEnvParser::compilationUnit() {
	
	try {      // for error handling
		{ // ( ... )*
		for (;;) {
			if (((LA(1) >= Header && LA(1) <= ENV))) {
				languageElement();
			}
			else {
				goto _loop3;
			}
			
		}
		_loop3:;
		} // ( ... )*
		match(ANTLR_USE_NAMESPACE(antlr)Token::EOF_TYPE);
#line 100 "envParser.g"
		
					// throw exception for fail.
		
#line 54 "CSCEnvParser.cpp"
	}
	catch (ANTLR_USE_NAMESPACE(antlr)RecognitionException& ex) {
#line 106 "envParser.g"
		
		throw std::invalid_argument(" unexpected token: "
		+ LT(1)->getText()); 
		
#line 62 "CSCEnvParser.cpp"
	}
}

void CSCEnvParser::languageElement() {
	
	switch ( LA(1)) {
	case ENV:
	{
		version();
		break;
	}
	case Header:
	{
		headerBlock();
		break;
	}
	case Env:
	{
		envBlock();
		break;
	}
	default:
	{
		throw ANTLR_USE_NAMESPACE(antlr)NoViableAltException(LT(1), getFilename());
	}
	}
}

void CSCEnvParser::version() {
	ANTLR_USE_NAMESPACE(antlr)RefToken  v1 = ANTLR_USE_NAMESPACE(antlr)nullToken;
#line 183 "envParser.g"
	
	std::string v;
	
#line 97 "CSCEnvParser.cpp"
	
	match(ENV);
	v1 = LT(1);
	match(NUM_FLOAT);
	{
	switch ( LA(1)) {
	case SEMI:
	{
		match(SEMI);
		break;
	}
	case LCURLY:
	{
		match(LCURLY);
		match(RCURLY);
		break;
	}
	default:
	{
		throw ANTLR_USE_NAMESPACE(antlr)NoViableAltException(LT(1), getFilename());
	}
	}
	}
#line 189 "envParser.g"
	
	
	m_env->setVersion(v1->getText());
	
#line 126 "CSCEnvParser.cpp"
}

void CSCEnvParser::headerBlock() {
	
	match(Header);
	match(LCURLY);
	{ // ( ... )*
	for (;;) {
		if ((LA(1) == Date || LA(1) == Title)) {
			{
			{
			switch ( LA(1)) {
			case Title:
			{
				match(Title);
#line 149 "envParser.g"
				
				
								            m_env->setTitle(LT(1)->getText());
				
				
#line 148 "CSCEnvParser.cpp"
				break;
			}
			case Date:
			{
				match(Date);
#line 155 "envParser.g"
				
				
								            m_env->setDate(LT(1)->getText());
				
#line 159 "CSCEnvParser.cpp"
				break;
			}
			default:
			{
				throw ANTLR_USE_NAMESPACE(antlr)NoViableAltException(LT(1), getFilename());
			}
			}
			}
			match(LITERAL_STRING);
			match(SEMI);
			}
		}
		else {
			goto _loop12;
		}
		
	}
	_loop12:;
	} // ( ... )*
	match(RCURLY);
}

void CSCEnvParser::envBlock() {
#line 123 "envParser.g"
	std::string name;
	std::string value;
#line 186 "CSCEnvParser.cpp"
	
	match(Env);
	match(LCURLY);
	{ // ( ... )*
	for (;;) {
		if ((LA(1) == LITERAL_STRING || LA(1) == IDENT)) {
			name=identifier();
			match(ASSIGN);
			value=identifier();
			match(SEMI);
#line 132 "envParser.g"
			
			m_env->setEnv(name, value);
			
#line 201 "CSCEnvParser.cpp"
		}
		else {
			goto _loop7;
		}
		
	}
	_loop7:;
	} // ( ... )*
	match(RCURLY);
}

std::string  CSCEnvParser::identifier() {
#line 169 "envParser.g"
	std::string sIdentifier;
#line 216 "CSCEnvParser.cpp"
	ANTLR_USE_NAMESPACE(antlr)RefToken  id = ANTLR_USE_NAMESPACE(antlr)nullToken;
	ANTLR_USE_NAMESPACE(antlr)RefToken  sl = ANTLR_USE_NAMESPACE(antlr)nullToken;
	
	switch ( LA(1)) {
	case IDENT:
	{
		id = LT(1);
		match(IDENT);
#line 171 "envParser.g"
		sIdentifier = id->getText();
#line 227 "CSCEnvParser.cpp"
		break;
	}
	case LITERAL_STRING:
	{
		sl = LT(1);
		match(LITERAL_STRING);
#line 174 "envParser.g"
		
		std::string t = sl->getText();
		sIdentifier = t.substr(1, t.length() - 2);
		
#line 239 "CSCEnvParser.cpp"
		break;
	}
	default:
	{
		throw ANTLR_USE_NAMESPACE(antlr)NoViableAltException(LT(1), getFilename());
	}
	}
	return sIdentifier;
}

string  CSCEnvParser::versionNum() {
#line 195 "envParser.g"
	string sValue;
#line 253 "CSCEnvParser.cpp"
#line 195 "envParser.g"
	std::string str1, str2;
#line 256 "CSCEnvParser.cpp"
	
	str1=intUnsigned();
	match(DOT);
	str2=intUnsigned();
#line 198 "envParser.g"
	sValue = str1 + '.' + str2;
#line 263 "CSCEnvParser.cpp"
	return sValue;
}

string  CSCEnvParser::intUnsigned() {
#line 202 "envParser.g"
	string sValue;
#line 270 "CSCEnvParser.cpp"
	ANTLR_USE_NAMESPACE(antlr)RefToken  v = ANTLR_USE_NAMESPACE(antlr)nullToken;
	
	v = LT(1);
	match(STRING);
#line 204 "envParser.g"
	
	filter(v->getText().c_str(), "0123456789");
	sValue = v->getText();
	
#line 280 "CSCEnvParser.cpp"
	return sValue;
}

void CSCEnvParser::initializeASTFactory( ANTLR_USE_NAMESPACE(antlr)ASTFactory& )
{
}
const char* CSCEnvParser::tokenNames[] = {
	"<0>",
	"EOF",
	"<2>",
	"NULL_TREE_LOOKAHEAD",
	"\"Date\"",
	"\"Header\"",
	"\"Env\"",
	"\"ENV\"",
	"\"Title\"",
	"\".\"",
	"\"NUM_FLOAT\"",
	"left brace",
	"right brace",
	"semicolon",
	"assign",
	"literal string",
	"WS",
	"SL_COMMENT",
	"ML_COMMENT",
	"ESC",
	"HEX_DIGIT",
	"VOCAB",
	"an identifier",
	"DIGITS",
	"NUM_INT",
	"EXPONENT",
	"FLOAT_SUFFIX",
	"DEFINE_TAG",
	"STRING",
	0
};



