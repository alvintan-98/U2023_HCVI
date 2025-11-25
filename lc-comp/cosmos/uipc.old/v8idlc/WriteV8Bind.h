#pragma once
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "Writer.h"
#include <iostream>
#include <utility>


class WriteV8BindHeader : public Writer
{
public:
    WriteV8BindHeader(std::ostream& out, const std::string& basename);

    virtual void write(Top*) override;
    virtual void write(Include*) override;
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override;
    virtual void write(Structure*) override;

private:
    std::ostream& out;
    int           level;
};


class WriteV8BindSource : public Writer
{
public:
    WriteV8BindSource(std::ostream& out, const std::string& basename);
    ~WriteV8BindSource();

    virtual void write(Top*) override;
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override;
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    std::ostream& out;
    int           level;
};

// Writes TypeScript declarations file
class WriteV8BindTypes : public Writer
{
public:
    WriteV8BindTypes(std::ostream& out);
    ~WriteV8BindTypes();

    virtual void write(Top*) override;
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    std::ostream& out;
    int           level;
    virtual void  writeMethod(Method*, bool optional);
};
