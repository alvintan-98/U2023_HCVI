#include "Tokenize.h"
#include <string>
#include "Exception.h"
#include <cctype>
#include <sstream>
#include <iostream>

using namespace std;


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Tokenize::Tokenize(const string& filename)
    : input(filename.c_str())
{
    lineno = 1;

    if (!input.good())
        throw Exception(string("Cannot open input file: ") + filename);
}


//-----------------------------------------------------------------------------
//
// EOF will return an empty string if errorIfEol is false.
//
//-----------------------------------------------------------------------------

Token Tokenize::next(bool errorIfEol)
{
    Token result;
    char  ch = '\0';

    if (!pushed.name.empty())
    {
        result = pushed;
        pushed.name.clear();
        return result;
    }

    // Read comments and whitespace up until the next token
    // Only the last comment is saved.
    std::string comment;
    while (getComment(comment, false))
    {
        result.preComment = comment;
        comment.clear();
    }
    if (input.good())
    {
        input.get(ch);
        if (isalpha(ch) || (ch == '#'))
        {
            do
            {
                result.name += ch;
                input.get(ch);

                if (!isalnum(ch) && (ch != '_') && (ch != ':'))
                    input.putback(ch);
            } while (input.good() && (isalnum(ch) || (ch == '_') || ch == ':'));
        }
        else if (ch == '"')
        {
            do
            {
                result.name += ch;
                input.get(ch);
            } while (ch != '"');
            result.name += '"';
        }
        else
            result.name = ch;

        // look for comments up to the end of the line
        getComment(result.postComment, true);
    }
    else if (errorIfEol)
        throw Exception("unexpected end of file");

    last = result;
    return result;
}


//-----------------------------------------------------------------------------
//
// Returns the next non-whitespace character from the input file.
//
//-----------------------------------------------------------------------------

char Tokenize::skipWhitespace(bool onCurrentLine)
{
    char ch;

    do
    {
        input.get(ch);
        if (ch == '\n' && !onCurrentLine)
            ++lineno;
    } while (input.good() && isspace(ch) && !(ch == '\n' && onCurrentLine));

    input.putback(ch);

    return ch;
}

bool Tokenize::getComment(std::string& comment, bool onCurrentLine)
{
    bool rval = false;
    char ch   = '\0';

    skipWhitespace(onCurrentLine);

    if (input.good())
        input.get(ch);

    // check for a comment: //, /*, /**, ///<
    if (ch == '/' && (input.peek() == '/' || input.peek() == '*'))
    {
        rval = true;
        input.get(ch);
        bool openClose = (ch == '*');

        if (openClose)
        {
            // skip past the comment start
            while (input.get(ch) && ch == '*')
                ;

            if (ch != '/') // just in case of /**/
            {
                // read until we hit a close comment
                do
                {
                    comment += ch;
                    if (ch == '\n')
                        ++lineno;
                } while (input.get(ch) && (ch != '*' || (input.peek() != '/')));
            }

            // skip past the comment end
            input.get(ch);
        }
        else
        {
            // skip past the comment start
            while (input.good() && ch != '\n' && (ch == '/' || ch == '<'))
                input.get(ch);

            // read until we hit end of line
            if (ch != '\n')
            {
                while (input.get(ch).good() && ch != '\n')
                    comment += ch;
            }
            if (ch == '\n')
                ++lineno;
        }
        skipWhitespace(onCurrentLine);
    }
    else
        input.putback(ch);

    return rval;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Tokenize::confirm(const char* expected)
{
    Token token = next();

    if (token.name.compare(expected) != 0)
    {
        stringstream str;
        str << "expected \"" << expected << "\"";
        throw Exception(str.str(), token.name, lineno);
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool Tokenize::optional(const char* expected)
{
    Token token = next(false);

    if (token.name.compare(expected) == 0)
        return true;
    else
    {
        pushBack(token);
        return false;
    }
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Tokenize::pushBack(const Token& token)
{
    pushed = token;
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

int Tokenize::line()
{
    return lineno;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

Token Tokenize::getLast()
{
    return last;
}
