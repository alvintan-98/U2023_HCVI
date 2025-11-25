// Token Codes for Lexical Analyser
// rrvt 12/18/03


#ifndef tokenCodes_hxx
#define tokenCodes_hxx


//  Token codes

enum Token_Code {
  NilToken,           CommentToken,        WhiteSpaceToken,  IdentifierToken, 
  IntegerToken,       RealToken,           SQuoteToken,      StringToken, 
  PlusToken,          MinusToken,          AsterickToken,    SlashToken, 
  ModToken,           NotToken,            AndToken,         OrToken, 
  AndAndToken,        OrOrToken,           ColonEqualToken,  DollarToken, 
  PercentToken,       LParenToken,         RParenToken,      LBracketToken, 
  RBracketToken,      LBraceToken,         RBraceToken,      ColonToken, 
  SemicolonToken,     CommaToken,          PeriodToken,      LbSignToken, 
  QuestionToken,      AtSignToken,         LeftArrowToken,   RightArrowToken,
  EqualEqualsToken,   LessThanToken,       GreaterThanToken, EqualsToken, 
  NotEqualsToken,     LessGreaterToken,    LessEqualsToken,  LessLessToken, 
  GreaterEqualsToken, GreaterGreaterToken, ApostropheToken,  TildeToken,
  EndOfLineToken,     EndOfFileToken,      IllegalToken,
                
  // The remaining token codes are for reserved words, ie symbols we wish
  // to treat as tokens in the language.  These may be changed as needed.

  KeywordToken, TokenToken,
  EndReservedWordCode
};



#endif
