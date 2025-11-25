#pragma once
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "Writer.h"
#include <iostream>
#include <utility>


class WritePyBindHeader : public Writer
{
public:
    WritePyBindHeader(std::ostream& out, const std::string& basename);

    virtual void write(Node*) override {};
    virtual void write(Top*) override;
    virtual void write(Include*) override;
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override {};
    virtual void write(Method*) override {};
    virtual void write(Member*) override {};
    virtual void write(Structure*) override {};
    virtual void write(Union*) override {};
    virtual void write(Enum*) override {};

private:
    std::ostream& out;
    int           level;
};


class WritePyBindSource : public Writer
{
public:
    struct PythonContext
    {
        std::string commonModule;
        bool        hideUipc;
    };
    WritePyBindSource(std::ostream& out, const std::string& basename,
                      const PythonContext& context);
    ~WritePyBindSource();

    virtual void write(Node*) override {};
    virtual void write(Top*) override;
    virtual void write(Include*) override {};
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override;
    virtual void write(Member*) override {};
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    std::ostream&        out;
    int                  level;
    const PythonContext& context;
};
