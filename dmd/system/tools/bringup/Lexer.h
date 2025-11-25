// Lexer.h: interface for the CSCLexer class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LEXER_H__7828FB79_CF7E_4C4E_8D5C_E441B452949B__INCLUDED_)
#define AFX_LEXER_H__7828FB79_CF7E_4C4E_8D5C_E441B452949B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef NULL
#define NULL 0
#endif

#include "keywords.h"
#include <list>

#define macIsIdentifierChar(x, y) (    (x)=='_'                                  \
                           || ((x)>='a' && (x)<='z')                       \
                           || ((x)>='A' && (x)<='Z')                       \
                           || (!(y) && (((x)>='0' && (x)<='9'))) )


#define macIsWhiteSpaceChar(x) (   (x) == ' '   \
                        || (x) == '\t' \
                        || (x) == 0x0D \
                        || (x) == 0x0A  )

#define macIsOperatorChar(x) (      (x) == '!'    \
                        || (x) == '+'    \
                        || (x) == '-'    \
                        || (x) == '<'    \
                        || (x) == '='    \
                        || (x) == '>'    \
                        || (x) == '.'     )

class CSCLexer
{
  public:
    CSCLexer();
    virtual ~ CSCLexer();

  public:
    void Init(char *pSourceBuf, unsigned int dwSourceLength);
    void RecoverBuffer();
    void SetCharPos(long lCharPos);

    bool Scanner(bool * pbLineString = NULL);
    bool IsNumberChar(char cSim, unsigned int NumberType, bool bStartSim);
    unsigned int OperatorNum();
    void SetBaseFormat()
    {
        m_nBase_Format = m_bHexPrefix ? DEFAULT_BASE : NO_PREFIX_HEX_BASE;
    };

    enum ELexicalToken
    {
        TOKEN_NULL = 1 << 0,
        TOKEN_PUNCTUATION = 1 << 1,
        TOKEN_OPERATOR = 1 << 2,
        TOKEN_NUMBER = 1 << 3,
        TOKEN_STRING = 1 << 4,
        TOKEN_IDENTIFIER = 1 << 5,

        ID_KEYWORD = TOKEN_IDENTIFIER | TOKEN_IDENTIFIER << 1,
        ID_VARIABLE = TOKEN_IDENTIFIER | TOKEN_IDENTIFIER << 2,
    };
    bool IsTokenIdentifier()
    {
        return (m_enTokenType & TOKEN_IDENTIFIER) == TOKEN_IDENTIFIER;
    };

    unsigned int m_dwSourceTextLength;
    char *m_pbuf;
    bool m_bBufferLocked;       // TRUE - lock buffer to read
    unsigned int m_dwCharPos;
    char m_chSymbol;
    char m_chTemp;

    char *m_pchTokenBeg;        // Token start pos in source buffer
    char *m_pchTokenEnd;        // Token end pos in source buffer
    unsigned int m_dwTokenLine;        // Token line in source buffer
    unsigned int m_dwTokenCol; // Token column in source buffer

    unsigned int m_uiLine;      // current line in source buffer
    unsigned int m_uiColumn;    // current column in source buffer

    ELexicalToken m_enTokenType;        //    operator, number, string, identifier, keyword            
    ELexicalToken m_nNextTokenType;

    unsigned int m_nIdentifier;
    bool m_bLineComment;
    unsigned int m_dwCharStringPos;
    bool m_bNewLine;
    bool m_bBlankLine;

    //
    unsigned int m_dwLinePos;


//////////////  Number  ////////////////////////////////
  public:
    enum ENumberBase
    {
        BINARY_BASE = 2,
        OCTAL_BASE = 8,
        DECIMAL_BASE = 10,
        DEFAULT_BASE = 11,
        NO_PREFIX_HEX_BASE = 15,
        HEXADECIMAL_BASE = 16
    };

    enum ENumberType
    {
        UNTYPE_NUMBER,
        SIGNED_NUMBER,
        UNSIGNED_NUMBER,
        REAL_NUMBER,
        ERROR_INT,
    };

    unsigned int m_uiDigitNum;
    unsigned int m_uiNumberPart;
    ENumberType m_enNumberType;
    ENumberBase m_nBase_Format;

    static bool m_bHexPrefix;
    static char Operators[OPERATORS][3];
};

#endif // !defined(AFX_LEXER_H__7828FB79_CF7E_4C4E_8D5C_E441B452949B__INCLUDED_)
