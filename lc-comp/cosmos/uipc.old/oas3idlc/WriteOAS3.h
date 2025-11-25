#pragma once
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "Writer.h"
#include <iostream>
#include <utility>

class WriteOAS3Source : public Writer
{
public:
    WriteOAS3Source(std::ostream& out, const std::string& basename);
    ~WriteOAS3Source();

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
    bool          firstMember;
};
