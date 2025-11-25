#pragma once

#include <string>


class Exception : public std::exception
{
public:
    Exception(const std::string& message);
    Exception(const std::string& message, const std::string& token, int lineno);
    virtual ~Exception() throw();

    virtual const char* what() const throw();

private:
    std::string fullMessage;
};
