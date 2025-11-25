////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      MCParse.cxx
// Created:     Apr 28, 2008
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2008/04/28       Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <yy_errst.h>

#include <aio_yy_err.tbl>


#include "yy_extRef_lexer.hxx"

#include <Argument.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

//==============================================================================
bool Argument::yaccStringParse(const char* the_str, int the_line) const
{
    //    cout << "MC::yacc( str<" << the_str << ">, line<" << the_line << "> )" << endl;
    if ((the_str == NULL) || (the_str[0] == 0))
        return false;

    // create the default error object.
    static yy_err_dflt_ptr yy_err_default_obj = NULL;
    if (yy_err_default_obj == NULL)
        yy_err_default_obj = new yy_err_dflt_obj(aio_yy_err_tbl,
                                                 aio_yy_err_tbl_max_);
    yy_inp_string_ptr input_string_ptr = new yy_inp_string_obj(yy_err_default_obj);
    ;
    input_string_ptr->yy_inp_is_string((char*)the_str, strlen(the_str));

    // create a symbol table
    static yy_symtab_dflt_ptr symtab_ptr = NULL;
    if (symtab_ptr == NULL)
        symtab_ptr = new yy_symtab_dflt_obj();

    // create a lexer
    yy_lex_dflt_ptr lex_obj_ptr  = new yy_lex_dflt_obj(input_string_ptr, symtab_ptr,
                                                       yy_lex_dflt_obj::yy_lex_class_aio_lexer_);
    lex_obj_ptr->yy_cur_lineno() = the_line;

    // create a parser
    yy_psr_dflt_ptr psr_obj_ptr = new yy_psr_dflt_obj(lex_obj_ptr,
                                                      yy_psr_obj::yy_psr_dflt_class_,
                                                      yy_psr_dflt_obj::tp_object_);

    // lex and parse the input file
    int code = yy_psr(psr_obj_ptr);

    // clean up the lexer/parser etc.
    delete psr_obj_ptr;
    delete lex_obj_ptr;
    delete input_string_ptr;
    return bool(code == 0);
}

//==============================================================================
// FOR MethodCompiler Parser
int aio_lineno = 0;

const char* SourceInfo::my_name = NULL;
void*       SourceInfo::my_obj  = NULL;

#include "ev_resource_kw.hxx"
#include "TokenTypeNumber.hxx"
#define MAKE_TOKEN(aa) ((((aa) >= 0) && (((aa) + (EVA_BEGIN_KEYWORDS)) < EVA_END_KEYWORDS)) ? ((aa) + (EVA_BEGIN_KEYWORDS)) : -1)
#define MAKE_KEYWORD(aa) (((aa) > EVA_BEGIN_KEYWORDS && (aa) < EVA_END_KEYWORDS) ? EVKeyWord[(aa)-EVA_BEGIN_KEYWORDS].Label : "ILLEGAL")

int load_get_keyword(const char* the_keyword)
{
    if (strcmp(the_keyword, "__Option") == 0)
        the_keyword = "__OperatorVariable";
    int total = sizeof(EVKeyWord) / sizeof(EVKeyWord[0]);
    for (int ii = 0; ii < total; ++ii)
        if (strcmp(the_keyword, EVKeyWord[ii].Label) == 0)
            return MAKE_TOKEN((ii == 0) ? 1 : ii);

    return MAKE_TOKEN(0);
}

ev_type load_get_objtype(const char* the_keyword)
{
    if ((the_keyword == NULL) || (the_keyword[0] == 0))
        return EV_NOTHING;
    if (strcmp(the_keyword, "__Option") == 0)
        the_keyword = "__OperatorVariable";

    int total = sizeof(EVAsciiTypeNames) / sizeof(EVAsciiTypeNames[0]);
    for (int ii = 1; ii < total; ++ii)
        if (strcmp(the_keyword, EVAsciiTypeNames[ii].Label) == 0)
            return ev_type(ii);

    return EV_NOTHING;
}

int type_to_token(ev_type the_type)
{
    return (((EV_BEGIN_TYPES <= the_type) && (the_type <= EV_END_TYPES))
                ? type_token_number[the_type]
                : 0);
}

char* objload_strcpy(const char* string, int length)
{
    char* temp = NULL;

    if (length && string)
    {
        temp = new char[length + 1];
        memcpy(temp, string, length);
        temp[length] = '\0';
    }
    return temp;
}

bool is_int(const char* the_str)
{
    if (the_str == NULL)
        return false;

    int start = 0;
    if (the_str[0] == '-')
        ++start;

    int len = strlen(the_str);
    for (int ii = start; ii < len; ++ii)
        if (!isdigit(the_str[ii]))
            return false;

    return true;
}

bool is_whole(const char* the_str)
{
    return is_int(the_str) && (the_str[0] != '-');
}

const char* GetEnvisionParsingSource(void)
{
    return NULL;
}
//==============================================================================

void utlSiteConfigName(const char* name, void* obj)
{
    ((TestProg*)obj)->setSiteConfigName(name);
}

void utlAddSearchPath(const char* path, void* obj)
{
    ((TestProg*)obj)->addSearchPath(path);
}

bool Argument::trimTestProgStr(EV_RefString& syntaxStr) const
{
    // trim TestProg syntax to have only SearchPaths and SiteConfigName

    int loc = syntaxStr.locate('{');
    if (loc++ < 0) // not found
        return false;

    int locSrchPaths  = syntaxStr.locate(MAKE_KEYWORD(EVA_UTL_SEARCH_PATH), loc);
    int locSiteConfig = syntaxStr.locate(MAKE_KEYWORD(EVA_UTL_SITE_CONFIG), loc);
    if (locSrchPaths < 0 && locSiteConfig < 0)
        return false;

    // copy the object name part
    EV_RefString newStr(syntaxStr, loc);
    newStr += "\n";

    // copy SearchPaths
    if (locSrchPaths >= 0)
    {
        int brace = syntaxStr.locate('}', locSrchPaths);
        if (brace > 0)
        {
            newStr.concat(syntaxStr, brace - locSrchPaths + 1, locSrchPaths);
            newStr += "\n";
        }
    }

    // copy SiteConfigName
    if (locSiteConfig >= 0)
    {
        int semi = syntaxStr.locate(';', locSiteConfig);
        if (semi > 0)
        {
            newStr.concat(syntaxStr, semi - locSiteConfig + 1, locSiteConfig);
            newStr += "\n";
        }
    }

    syntaxStr = newStr + "}";
    return true;
}
