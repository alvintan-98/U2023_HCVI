#pragma once

#include "ParseTree.h"


class Writer
{
public:
    Writer() {};
    virtual ~Writer() {};

    virtual void write(Node*) {};
    virtual void write(Top*) {};
    virtual void write(Include*) {};
    virtual void write(Namespace*) {};
    virtual void write(Method*) {};
    virtual void write(Interface*) {};
    virtual void write(Member*) {};
    virtual void write(Structure*) {};
    virtual void write(Union*) {};
    virtual void write(Enum*) {};
};
