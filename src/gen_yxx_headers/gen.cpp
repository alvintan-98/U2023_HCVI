/* Generate Keyword and Token Information for Yacc Error Processing
// rrvt 12/15/03

  Description:

    gen <Yacc_tokenKeyword header file> <Translation Table header file> <input file> ...
  
    This program accepts one or more input files that contain information about Yacc++ 
    Keywords and Tokens and produces two files.  The Yacc_tokenKeyword header file is an 
    output file is "included" in a Yacc++ source file that is used to make a Lexical 
    Analyzer.  This header file contains Keyword and token declarations.  
    
    The Translation Table header file is an output file and contains a hash table containing 
    the transalation of the Token and Keyword names to either the actual keyword string used 
    in an input file to the parser produced by Yacc++ or a descriptive string found in the 
    input file that describes the token.
    
    The remaining files on the command line are treated as input files and are read 
    consecutively.
    
    The program is used during the build process.  The specific file names used are 
    contained in the make file (i.e. ST_Makefile) in the directories where the builds take 
    place.
    
    The syntax of the input files is as follows:
    
    file        = {"keyword" keywordList ';' | "token" tokenList ';'};
    
    keywordList = keywordDesc {keywordDesc} [';'];
    
    keywordDesc = identifier [string] [',' [slash2Comment]] Eol;
      When string missing and slash2Comment present, use slash2Comment for translation.
      When String begins with "!*@&" use slash2Comment for translation.
      When string and slash2Comment are missing, do not save descriptor in hash table, 
      but do output to token file.                                                            
    
    tokenList   = "token" { identifier string };
    
    string      = '"' {<any characters except '"'> | '\' '"' } '"';
    
    The Yacc_tokenKeyword header file must be included in the Yacc source file in a place 
    where a Token or Keyword declaration would go.
    
    The Translation Table header file must be included in a file where the corresponding 
    Yacc Parser is called.  The following declaration must be executed before the parser is 
    called:
    
      KeywordTranslator kywd(keywordTable, noKeywordEntries, keywordTableIndex);
      
    Here is an example.
    
      tokenKeywords.info contains all the token and keyword definitions according to the 
      syntax shown above.
      
      gen myTokens.hxx myKeywordTable.hxx tokenKeywords.info  // This creates both header 
    files
      
      In myParser.yxx the following line must appear:
      
    #include "myTokens.hxx"
    
      In myParser.cxx the following lines must appear:
      
    #include "myKeywordTable.hxx"                     // This defines keywordTable, etc.
    
    ooo
    
    bool myParser() {
    KeywordTranslator kywd(keywordTable, noKeywordEntries, keywordTableIndex);
    
      ooo
    
      code = yy_psr(expr_psr_obj_ptr);                // lex and parse the input file
      
      ooo
      }
*/


#include "lex.hxx"
#include "SymbolTable.hxx"
#include <primitives.h>
#include <stdio.h>

// diana - I had to move this here because it was too big to inline in WS6
Symbol::
Symbol() : type(NilType), code(NilToken), count(0) {
}

enum {
    MaxKeywordLength = 30
};


struct KeywordTable : public KeywordTableBase {
    SymbolTable& symTbl;

    KeywordTable(SymbolTable& SymTbl) : symTbl(SymTbl) { }
    ~KeywordTable() { }

    void insertKeywords();

    // This function returns true if the identifier is a keyword and sets the token_code to
    // the identifier's keyword value in the Token_Code enum, otherwise returns false and 
    // sets the node value to the symbol table entry pointer, if any.  If no symbol was found
    // the value of node is unchanged.

    virtual bool find(const char* identifier, Token_Code& code, Symbol*& node) {
        Symbol* sym;

        if( symTbl.find(identifier, sym) ) {

            if( sym->type == Symbol::Reserved ) {
                code = sym->code; return true;
            }

            node = sym; 
        }

        return false;
    }
};


static EV_String     tokenHeaderFileName;
static EV_String     translationTableFileName;
static SymbolTable   symTbl;
static KeywordTable  keywordTable(symTbl);
static Error         error;
static Lex           lex(keywordTable, error, true);
static FILE*         olu;


// Local Functions

static bool        keywordList();
static bool        keywordDesc();
static bool        tokenList();
static bool        parseLstFile(const char* fileName);
static bool        findIdentifier(Token*& tok);
static bool        findString(    Token*& tok);
static Token_Code  nextNonBlank(  Token*& tok);
static const char* trimComment(const char* stg);
static void        outputSymbolTable();



int main(int argc, char* argv[]) {
    int  i;

    if( argc < 3 ) {
        printf("gen <token header file name> "
               "<token translation table file name> <input files ..>\n");
        return 0;
    }

    tokenHeaderFileName = argv[1]; translationTableFileName = argv[2];

    keywordTable.insertKeywords();

    olu = fopen(tokenHeaderFileName, "w");

    for( i = 3; i < argc; i++ ) {

        if( !parseLstFile(argv[i]) ) {
            printf("Unable to parse file: %s\n", argv[i]); return 1;
        }
    }

    outputSymbolTable();

    printf("Symbol Table Index                = %i\n", symTbl.getIndex());
    printf("Number of entries in Symbol Table = %i\n", symTbl.getNoEntries());

    return 0;
}


// file = {"keyword" keywordList ';' | "token" tokenList ';'}

static bool parseLstFile(const char* fileName) {
    Token_Code    code;
    Token*        token;
    bool          rslt = true;

    if( !lex.open(fileName) ) return false;

    while( (code = lex.get(token)) != EndOfFileToken ) {

        switch( code ) {
            case KeywordToken:
                rslt &= keywordList();
                break;

            case TokenToken:
                rslt &= tokenList();
                break;

            case CommentToken:
            case EndOfLineToken:
            case WhiteSpaceToken:
                lex.acceptToken();
                break;

            default:
                printf("Unexpected token: '%s'\n", token->name);
                rslt &= false; 
                lex.acceptToken();
                break;
        }
    }

    lex.close();
    return rslt;
}



// keywordList = keywordDesc {keywordDesc} [';'];

static bool keywordList() {
    Token_Code    code;
    Token*        token;
    bool          rslt = true;

    fprintf(olu,"keyword\n");
    lex.acceptToken();

    while( (code = lex.get(token)) != EndOfFileToken ) {

        if( !keywordDesc() ) {

            switch( lex.get(token) ) {
                case CommentToken:
                case EndOfLineToken:
                    lex.acceptToken();
                    break;

                case EndOfFileToken:
                case SemicolonToken:
                    fprintf(olu, ";\n");
                    lex.acceptToken();
                    return rslt;

                default:
                    printf("Unexpected token: %s of type %i\n", token->name, code); 
                    lex.acceptToken();
                    return false;
            }
        }
    }

    fprintf(olu, ";\n");
    lex.acceptToken();
    return rslt;
}


// keywordDesc = identifier [string] [',' [slash2Comment]] Eol;
//   When string missing and slash2Comment present, use slash2Comment for translation.
//   When String begins with "!*@&" use slash2Comment for translation.
//   When string and slash2Comment are missing, do not save descriptor in hash table, but
//   do output to token file.

static bool keywordDesc() {
    Token*        token;
    Symbol*       node;
    Symbol*       n;
    int           offset;
    const char*   p;
    char          buf[128];
    EV_String     stg;
    EV_String     translation;
    const char*   cmt;
    bool          output    = false;
    bool          nodeSaved = false;

    if( !findIdentifier(token) ) return false;

    node = new Symbol;
    node->name = token->name;
    node->type = Symbol::Identifier;

    lex.acceptToken();

    for( stg = 0, translation = 0; findString(token); lex.acceptToken() ) {

        p = stg.length() ? " " : "";
        sprintf(buf, "%s\"%s\"", p, token->name); stg += buf;

        p = translation.length() ? " or " : "";
        sprintf(buf, "%s%s", p, token->name); 

        translation += buf;
    }

    if( stg.length() ) {

        if( symTbl.insert(node) ) {

            nodeSaved = true;

        } else {

            if( !symTbl.find((const char*) node->name, n) )
                printf("Unable to insert or find %s\n", (const char*) node->name);

            if( strcmp(n->stg, translation) )
                printf("Keyword, %s, is multiply defined.\n", (const char*) node->name);
        }

        node->stg = translation;

        fprintf(olu, "%-30s %s\n", (const char*) node->name, (const char*) stg);
        output = true;
    }

    if( nextNonBlank(token) == CommaToken )
        lex.acceptToken();

    if( nextNonBlank(token) == CommentToken ) {

        cmt = trimComment(token->name);

        if( !node->stg.length() ) {

            node->stg = cmt;
            offset = MaxKeywordLength - node->name.length() - 1;

            if( !output ) {

                fprintf(olu, "%s,%*s // \"%s\"\n", (const char*) node->name, offset, "", 
                        (const char*) node->stg); 

                output = true;
            }
        
        } else if( !strncmp("!*@&", node->stg, 4) ) {
            
            node->stg = cmt;
        
        }

        lex.acceptToken();
    }

    if( nextNonBlank(token) == EndOfLineToken ) {

        if( !output ) {
            fprintf(olu, "%-30s\n", (const char*) node->name);
            output = true;
        }

        if( !nodeSaved ) {
            delete node;
            node = 0;
        }

        lex.acceptToken();

    } else {
        
        return false;
    }

    return true;
}


// tokenList = "token" { identifier string };

static bool tokenList() {
    Token_Code    code;
    Token*        token;
    Symbol*       node;
    bool          inserted;
    bool          first   = true;
    int           lineLng = 0;
    int           lng;
    bool          rslt = true;

    fprintf(olu, "token   "); lineLng = 8; lex.acceptToken();

    while( (code = lex.get(token)) != EndOfFileToken ) {

        if( findIdentifier(token) ) {

            lng = strlen(token->name);

            if( !first ) {
                if( lineLng + lng + 2 < 91 ) {

                    lineLng += fprintf(olu, ", ");

                } else {

                    fprintf(olu, ",\n        ");
                    lineLng = 8;

                }
            }

            lineLng += fprintf(olu, "%s", token->name);
            first = false;

            node = new Symbol;
            node->name = token->name;
            node->type = Symbol::Identifier;

            inserted = symTbl.insert(node);

            if( !inserted && !symTbl.find(token->name, node) ) {
                printf("Unable to insert or find %s\n", token->name);
                rslt = false;
            }

            lex.acceptToken();

            if( findString(token) ) {

                if( !inserted && strcmp(node->stg, token->name) ) {
                    printf("Keyword, %s, is multiply defined.\n", token->name);
                    rslt = false;
                }

                node->stg = token->name;
                lex.acceptToken();

            } else if( nextNonBlank(token) == CommaToken ) {

                lex.acceptToken();

                if( nextNonBlank(token) == CommentToken ) {
                    node->stg = trimComment(token->name);
                    lex.acceptToken();
                }

            } else {

                token->error("Expected a string");
                rslt = false;
            }

        } else if( (code = lex.get(token)) == EndOfLineToken ) {
            
            lex.acceptToken();

        } else if( code == CommaToken || code == CommentToken ) {
            
            lex.acceptToken();

        } else if( code == SemicolonToken ) {
            
            break;

        } else if( code != EndOfFileToken ) {
            
            token->error("Unexpected token");
            lex.acceptToken();
            rslt = false;
        
        }
    }

    fprintf(olu, ";\n");
    lex.acceptToken();
    return rslt;
}


// Find next identifier skipping only whitespace

static bool findIdentifier(Token*& tok) {
    return nextNonBlank(tok) == IdentifierToken;
}



// find next string skipping only whitespace

static bool findString(Token*& tok) {
    return nextNonBlank(tok) == StringToken;
}


static Token_Code nextNonBlank(Token*& tok) {
    Token_Code    code;

    while( (code = lex.get(tok)) == WhiteSpaceToken )
        lex.acceptToken();

    return code;
}


// Trim Special Comment produced by GenerateSourceFiles.  There are two cases:
//
//          // "<string>"
//          // "True" "False"
//
// In both cases the "//", leading and trailing spaces and one leading or trailing quote are 
// removed.  In the latter case, the string is translated to:
//
//          True or False
//
//  Note:  Backslash is the escape character and allows the next character to be copied into
//         the translation string.

static const char* trimComment(const char* stg) {
    const char* p;
    static char buf[128];
    char*       q;
    const char* r;    // diana - declare this const to make WS6 happy 
    // (strchr must be returning a const char* in WS6)
    char        ch;
    int         count;

    if( !stg ) return 0;

    for( p = stg; *p; p++ ) {
        ch = *p;

        if( ch == '/' ) {
            if( *++p ) {

                ch = *p;

                if( ch == '/' ) {
                    p++; break;
                }
                if( ch == '*' ) {
                    p++; break;
                }
            }
        } else if( ch == ' ' || ch == '\t' ) {
            
            continue;
        }
    }

    for( ; *p && (*p <= ' ' || *p == '"'); p++ );

    for( r = strchr(p, 0)-1; r >= p; r-- ) {

        if( *r == '"' ) {
            break;
        } else if( *r >  ' ' ) {
            r++;
            break;
        }
    }

    for( q = buf, count = 0; *p && p < r; p++ ) {
        ch = *p;

        if( ch == '\\' ) {
            p++;
            if( *p && p < r ) *q++ = *p;
            continue;
        }

        if( ch == '"' ) {
            if( ++count == 2 ) q += sprintf(q, "or ");
            continue;
        }

        *q++ = *p;
    }

    *q = 0;

    return buf;
}



static void outputSymbolTable() {
    SymbolTableIndexer indexer(symTbl);
    Symbol*            node;
    FILE*              lu = fopen(translationTableFileName, "w");    if( !lu ) return;
    int                i;
    bool               ok;

    fprintf(lu, "// aio Keyword Table header file\n");
    fprintf(lu, "// This file is generated during construction of the product.\n");
    fprintf(lu, "// Do NOT change this file by hand as the changes will be lost.\n\n\n");

    fprintf(lu, "#include <KeywordTranslator.hxx>\n\n\n");

    fprintf(lu, "static unsigned     noKeywordEntries  = %3i;\n",   symTbl.getNoEntries());
    fprintf(lu, "static unsigned     keywordTableIndex = %3i;\n\n", symTbl.getIndex());

    fprintf(lu, "static KeywordPair* keywordTable[] = {");

    for( ok = indexer.startLoop(node), i = 0; ok; ok = indexer.nextNode(node), i++ ) {

        fprintf(lu, "%s\n                                      ", i ? "," : "");

        if( node ) fprintf(lu, "new KeywordPair(\"%s\", \"%s\")",  (const char*) node->name, 
                           node->stg.length() ? (const char*) node->stg : "");
        else      fprintf(lu, "0");
    }

    fprintf(lu,   "\n                                      };\n"); fclose(lu);
}



struct Keyword {
    const char* name;
    Token_Code  code;
};


Keyword keywords[] = {{"keyword",     KeywordToken}, {"token", TokenToken}};


void KeywordTable::insertKeywords() {
    size_t    i;
    Keyword*  p;
    Symbol*   node;

    for( i = 0; i < EV_DIM(keywords); i++ ) {

        node = new Symbol;

        p = &keywords[i]; node->name = p->name; node->type = Symbol::Reserved; node->code = p->code;

        symTbl.insert(node);
    }
}
