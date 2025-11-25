#pragma once
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

#include "Writer.h"
#include <iostream>
#include <utility>


class WriteCppHeader : public Writer
{
public:
    WriteCppHeader(std::ostream& out);

    virtual void write(Node*) override {};
    virtual void write(Top*) override;
    virtual void write(Include*) override;
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override {};
    virtual void write(Member*) override;
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    void write(Method*, bool server);
    void writeGetSet(Union* node, Member* member);

    std::ostream& out;
    int           level;
};


class WriteCppHeaderNoNamespace : public Writer
{
public:
    WriteCppHeaderNoNamespace(std::ostream& out);

    virtual void write(Node*) override {};
    virtual void write(Top*) override;
    virtual void write(Include*) override {};
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override {};
    virtual void write(Member*) override {};
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    std::ostream& out;
    int           level;
};


class WriteCppSource : public Writer
{
public:
    WriteCppSource(std::ostream& out, const std::string& basename);

    virtual void write(Node*) override {};
    virtual void write(Top*) override;
    virtual void write(Include*) override {};
    virtual void write(Namespace*) override;
    virtual void write(Interface*) override;
    virtual void write(Method*) override {};
    virtual void write(Member*) override {};
    virtual void write(Structure*) override;
    virtual void write(Union*) override;
    virtual void write(Enum*) override;

private:
    void writeInterfaceClient(Interface*);
    void writeInterfaceServer(Interface*);
    void writeMethodClient(Method*);
    void writeMethodServer(Method*);
    void writeStructureInitializers(Structure*);
    void writeStructureEncode(Structure*);
    void writeStructureDecode(Structure*);
    void writeUnionConstructor(Union*);
    void writeUnionEncode(Union*);
    void writeUnionDecode(Union*);
    void writeUnionWhichMember(Union*);
    void writeUnionGetSet(Union* node, Member* member);
    void writeArgumentEncode(Argument*);
    void writeArgumentDecode(Argument*);
    void writeTypeEncode(Type*, const std::string& varName);
    void writeTypeDecode(Type*, const std::string& varName);
    void writeTypeDefinition(Type*, const std::string& varName);
    void writeTypeInitializer(Type*, const std::string& varName);
    void writeArrayEncode(Type*, const std::string& varName);
    void writeArrayDecode(Type*, const std::string& varName);
    void writeMapEncode(const std::pair<Type*, Type*>& m, const std::string& varName);
    void writeMapDecode(const std::pair<Type*, Type*>& m, const std::string& varName);

    std::ostream& out;
    int           level;
};
