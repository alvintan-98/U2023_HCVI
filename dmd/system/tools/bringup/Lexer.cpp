// Lexer.cpp: implementation of the CSCLexer class.
//
//////////////////////////////////////////////////////////////////////

#include "Lexer.h"
#include "messagedef.h"
#include <string.h>


bool
    CSCLexer::m_bHexPrefix = true;

char
    CSCLexer::Operators[OPERATORS][3] = {
    "+",
    "-",
    "<<",
    ">>",
    "!=",
    "=",
    ".."
};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCLexer::CSCLexer()
{
    m_pbuf = NULL;
    m_pchTokenBeg = NULL;
    m_pchTokenEnd = NULL;
    m_chSymbol = 0;
    m_dwCharPos = 0;
    m_dwLinePos = m_dwCharPos;
    m_chTemp = 0;
    m_bBufferLocked = false;

    m_bLineComment = false;
    m_uiLine = 1;
    m_uiColumn = 0;

    m_nBase_Format = DEFAULT_BASE;
    m_enNumberType = UNTYPE_NUMBER;
    m_uiDigitNum = 0;
    m_uiNumberPart = 0;
    m_bNewLine = false;
    m_bBlankLine = false;
}

CSCLexer::~CSCLexer()
{

}


void
CSCLexer::Init(char *pSourceBuf, unsigned int dwSourceLength)
{
    m_pbuf = pSourceBuf;
    m_dwSourceTextLength = dwSourceLength;

    m_pchTokenBeg = m_pbuf;
    m_pchTokenEnd = m_pbuf;
    m_chSymbol = *m_pbuf;
    m_dwCharPos = 0;
    m_dwLinePos = m_dwCharPos;

    m_chTemp = 0;
    m_bBufferLocked = false;

    m_bLineComment = false;

    m_uiLine = 1;
    m_uiColumn = 0;

    SetBaseFormat();

    m_uiNumberPart = 0;
    m_uiDigitNum = 0;

    m_bNewLine = false;
    m_bBlankLine = false;
}

bool
CSCLexer::Scanner(bool * pbLineString)
{
    m_dwCharStringPos = ~0U;
    m_dwTokenLine = ~0U;
    m_dwTokenCol = ~0U;
    m_enTokenType = TOKEN_NULL;
    bool bIdentifierStart = false;

    m_bNewLine = false;
    m_bBlankLine = false;

    if (m_dwCharPos && m_chTemp)
        *m_pchTokenEnd = m_chTemp;
    m_pchTokenBeg = m_pchTokenEnd;

    while (m_dwCharPos < m_dwSourceTextLength) {
        if (m_chSymbol == 0x0A) {
            ++m_uiLine;
            m_bLineComment = false;
        } else if (m_chSymbol != 0x0D)
            ++m_uiColumn;

        // Check Comment start  
        if (m_chSymbol == '/') {
            if (!m_bLineComment && m_dwCharStringPos == ~0U
                && (m_dwCharPos + 1 < m_dwSourceTextLength)) {
                if (*(m_pbuf + m_dwCharPos + 1) == '/') {
                    m_bLineComment = true;
                    m_dwCharPos += 2;
                    ++m_uiColumn;
                    m_chSymbol = *(m_pbuf + m_dwCharPos);
                    continue;
                }
            }
        }
// if no comment
        if (!m_bLineComment && m_dwCharStringPos == ~0U) {
            if (macIsWhiteSpaceChar(m_chSymbol)) {
                if (m_chSymbol == 0x0A) // && m_dwCharPos && *(m_pbuf+m_dwCharPos-1) == 0x0D
                {
                    if (m_dwCharPos - m_dwLinePos == 0
                        || (m_dwCharPos - m_dwLinePos == 1
                            && *(m_pbuf + m_dwLinePos) == 0x0D))
                        m_bBlankLine = true;

                    m_bNewLine = true;
                    m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                    m_dwLinePos = m_dwCharPos;

                    if (m_pchTokenBeg == m_pchTokenEnd) {
                        return false;
                    } else {
                        m_chTemp = *m_pchTokenEnd;
                        *m_pchTokenEnd = '\0';
                        return true;
                    }
                }

                m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                if (m_pchTokenBeg == m_pchTokenEnd)
                    continue;
                else {
                    m_chTemp = *m_pchTokenEnd;
                    *m_pchTokenEnd = '\0';
                    return true;
                }
            } else {
////////////////////////// Start token
                if (m_enTokenType == TOKEN_NULL) {
                    bIdentifierStart = true;
                    m_pchTokenBeg = m_pbuf + m_dwCharPos;       // get token start Pos        
                    m_pchTokenEnd = m_pchTokenBeg + 1;
                    m_dwTokenLine = m_uiLine;   //
                    m_dwTokenCol = m_uiColumn;

                    // String
                    if (m_chSymbol == '"') {
                        //token=m_chSymbol;
                        m_dwCharStringPos = m_dwCharPos;
                        m_enTokenType = TOKEN_STRING;
                        m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                        continue;
                    }
                    // Operator 
                    if (macIsOperatorChar(m_chSymbol)) {
                        m_enTokenType = TOKEN_OPERATOR;
                        if (m_chSymbol == '+' || m_chSymbol == '-') {
                            m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                            m_chTemp = *m_pchTokenEnd;
                            *m_pchTokenEnd = '\0';
                            return true;
                        } else {
                            m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                            continue;
                        }
                    }
                    // Identifier
                    else if ((m_uiNumberPart != 2
                              || !IsNumberChar(m_chSymbol, m_nBase_Format,
                                               true))
                             && macIsIdentifierChar(m_chSymbol,
                                                    bIdentifierStart)) {
                        m_enTokenType = TOKEN_IDENTIFIER;
                        m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                        bIdentifierStart = false;
                        continue;
                    }
                    // Number
                    else if (IsNumberChar(m_chSymbol, m_nBase_Format, true)) {
                        m_enTokenType = TOKEN_NUMBER;
                        m_enNumberType = UNSIGNED_NUMBER;
                        if (m_nBase_Format != NO_PREFIX_HEX_BASE) {
                            if (m_chSymbol == '0') {
                                switch (*(m_pbuf + m_dwCharPos + 1)) {
                                 case 'b':
                                 case 'B':
                                     m_nBase_Format = BINARY_BASE;
                                     break;
                                 case 'x':
                                 case 'X':
                                     m_nBase_Format = HEXADECIMAL_BASE;
                                     break;
                                 default:
                                     m_nBase_Format = OCTAL_BASE;
                                     break;
                                }

                                if (m_nBase_Format == BINARY_BASE
                                    || m_nBase_Format == HEXADECIMAL_BASE) {
                                    if (!IsNumberChar
                                        (*(m_pbuf + m_dwCharPos + 2),
                                         m_nBase_Format, false))
                                        throw FATAL_INVALID_NUMBER_DEFINITION;

                                    m_dwCharPos += 2;
                                    ++m_uiColumn;
                                    m_pchTokenEnd++;
                                    m_chSymbol = *(m_pbuf + m_dwCharPos);
                                    continue;
                                }
                            }
                        }
                        m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                        continue;
                    }
                    // Separator
                    else        // if(macIsPunctuation(m_chSymbol))
                    {
                        //token=m_chSymbol;
                        m_enTokenType = TOKEN_PUNCTUATION;
                        m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                        m_chTemp = *m_pchTokenEnd;
                        *m_pchTokenEnd = '\0';
                        return true;
                    }
                }
// if no first char of token

                // if no current token char 

                else if (m_enTokenType == TOKEN_OPERATOR
                         && (!macIsOperatorChar(m_chSymbol)
                             || OperatorNum() >= OPERATORS)
                         || IsTokenIdentifier() && (m_pchTokenBeg[0] == '\\'
                                                    && !(m_chSymbol >= 0x21
                                                         && m_chSymbol <=
                                                         0x7e)
                                                    || m_pchTokenBeg[0] !=
                                                    '\\'
                                                    &&
                                                    !macIsIdentifierChar
                                                    (m_chSymbol,
                                                     bIdentifierStart))
                         || m_enTokenType == TOKEN_NUMBER
                         && !IsNumberChar(m_chSymbol, m_nBase_Format,
                                          false)) {
                    if (m_enTokenType == TOKEN_NUMBER) {
                        if (m_enNumberType == UNSIGNED_NUMBER
                            && macIsIdentifierChar(m_chSymbol, false)) {
                            m_enNumberType = ERROR_INT;
                            m_pchTokenEnd++;
                        } else if (m_nBase_Format == DEFAULT_BASE) {
                            if (m_uiNumberPart == 0) {
                                if (m_chSymbol == '.') {
                                    if (IsNumberChar
                                        (*(m_pbuf + m_dwCharPos + 1),
                                         m_nBase_Format, false)) {
                                        m_uiNumberPart++;
                                        m_enNumberType = REAL_NUMBER;
                                        //token+=m_chSymbol;
                                        m_pchTokenEnd++;
                                        m_chSymbol =
                                            *(m_pbuf + ++m_dwCharPos);
                                        continue;
                                    } else {
				                        m_uiColumn--;
										m_chTemp = *m_pchTokenEnd;
										*m_pchTokenEnd = '\0';
										return true;
                                        //throw FATAL_INVALID_NUMBER_DEFINITION;
                                    }
                                }
                            } else if (m_enNumberType == REAL_NUMBER) {
                                if (m_uiNumberPart == 1) {
                                    if (m_chSymbol == 'e'
                                        || m_chSymbol == 'E') {
                                        if (IsNumberChar
                                            (*(m_pbuf + m_dwCharPos + 1),
                                             m_nBase_Format, false)
                                            || *(m_pbuf + m_dwCharPos + 1) ==
                                            '+'
                                            || *(m_pbuf + m_dwCharPos + 1) ==
                                            '-') {
                                            m_uiNumberPart++;
                                            //token+=m_chSymbol;
                                            m_pchTokenEnd++;
                                            m_chSymbol =
                                                *(m_pbuf + ++m_dwCharPos);
                                            continue;
                                        } else {
                                            throw
                                                FATAL_INVALID_REAL_NUMBER_E_DEFINITION;
                                        }
                                    }
                                } else if (m_uiNumberPart == 2) {
                                    if (m_chSymbol == '+'
                                        || m_chSymbol == '-') {
                                        if (IsNumberChar
                                            (*(m_pbuf + m_dwCharPos + 1),
                                             m_nBase_Format, false)) {
                                            m_uiNumberPart++;
                                            m_pchTokenEnd++;
                                            m_chSymbol =
                                                *(m_pbuf + ++m_dwCharPos);
                                            continue;
                                        } else {
                                            throw
                                                FATAL_INVALID_REAL_NUMBER_E_SIGN_DEFINITION;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        m_uiColumn--;
                    }
                    // Identifier
                    m_chTemp = *m_pchTokenEnd;
                    *m_pchTokenEnd = '\0';
                    return true;
                }
                // if current token char
                m_pchTokenEnd++;
                bIdentifierStart = false;
                if (m_enTokenType == TOKEN_NUMBER) {
                    m_uiDigitNum++;
                }
            }
        } else {
            if (m_dwCharStringPos != ~0U) {
                int EscapeCharacter = 0;

                if (m_chSymbol == '"') {
                    for (;
                         *(m_pbuf + m_dwCharPos - EscapeCharacter - 1) ==
                         '\\'; EscapeCharacter++);
                    if (EscapeCharacter % 2 == 0) {
                        m_dwCharStringPos = ~0U;
                        //token+=m_chSymbol;
                        m_pchTokenEnd++;
                    }
                }
                if (m_chSymbol != '"' || EscapeCharacter % 2 != 0) {
                    if (m_chSymbol == 0x0A) {
                        //throw FATAL_INVALID_STRING_DEFINITION;
                        throw FATAL_END_OF_STRING_NOT_FOUND;
                    } else {
                        //token+=m_chSymbol;
                        m_pchTokenEnd++;
                        m_chSymbol = *(m_pbuf + ++m_dwCharPos);
                        if (m_dwCharPos >= m_dwSourceTextLength) {
                            throw FATAL_END_OF_STRING_NOT_FOUND;
                        }
                        continue;
                    }
                }
            }
            m_chSymbol = *(m_pbuf + ++m_dwCharPos);
            if (m_pchTokenBeg == m_pchTokenEnd) {
                continue;
            } else {
                m_chTemp = *m_pchTokenEnd;
                *m_pchTokenEnd = '\0';
                return true;
            }
        }
        m_dwCharPos++;
        m_chSymbol = *(m_pbuf + m_dwCharPos);
    }

    m_bLineComment = false;
    m_chTemp = '\0';
    if (m_pchTokenBeg != m_pchTokenEnd) {
        *m_pchTokenEnd = '\0';
        return true;
    }
    return false;
}


////////////////////////////// UNSIGNED_NUMBER //////////////////////
// <UNSIGNED_NUMBER> 
//    ::= A number containing a set of any of the following characters: 0123456789
//
bool
CSCLexer::IsNumberChar(char cSim, unsigned int NumberType, bool bStartSim)
{
    return (NumberType == BINARY_BASE && !bStartSim && cSim == '_')
        || (NumberType >= BINARY_BASE && ((cSim == '0' || cSim == '1')
                                          || (NumberType >= OCTAL_BASE
                                              && ((cSim >= '2' && cSim <= '7')
                                                  || (NumberType >=
                                                      DECIMAL_BASE
                                                      &&
                                                      ((cSim == '8'
                                                        || cSim == '9')
                                                       || (NumberType >=
                                                           NO_PREFIX_HEX_BASE
                                                           &&
                                                           ((cSim >= 'a'
                                                             && cSim <= 'f')
                                                            || (cSim >= 'A'
                                                                && cSim <=
                                                                'F')))))))));
}

unsigned int
CSCLexer::OperatorNum()
{
    char chTemp = *(m_pbuf + m_dwCharPos + 1);

    *(m_pbuf + m_dwCharPos + 1) = '\0';
    int i;

    for (i = 0; i < OPERATORS && strcmp(m_pchTokenBeg, Operators[i]) != 0;
         i++);
    *(m_pbuf + m_dwCharPos + 1) = chTemp;
    return i;
}


void
CSCLexer::SetCharPos(long lCharPos)
{
    RecoverBuffer();

    m_dwCharPos = lCharPos;
    m_chSymbol = *(m_pbuf + lCharPos);
};

void
CSCLexer::RecoverBuffer()
{
    if (m_dwCharPos && m_chTemp)
        *m_pchTokenEnd = m_chTemp;
}
