#pragma once

#include <fstream>

struct Token
{
    std::string name;        // the token string
    std::string preComment;  // comment found on the line before the token
    std::string postComment; // comment found on the same line as the token
    Token() {}
};

class Tokenize
{
public:
    Tokenize(const std::string& filename);

    Token next(bool errorIfEol = true);
    void  confirm(const char* ch);
    bool  optional(const char* ch);
    void  pushBack(const Token& token);
    int   line();
    Token getLast(); // Get the last token again

private:
    bool getComment(std::string& comment, bool onCurrentLine);
    char skipWhitespace(bool onCurrentLine);

    std::ifstream input;
    int           lineno;
    Token         pushed;
    Token         last; // the last token extracted from this stream
};
