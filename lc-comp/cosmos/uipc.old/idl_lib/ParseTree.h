//-----------------------------------------------------------------------------
//
// This file contains the data structures which describe a parsed
// idl input file.
//
//-----------------------------------------------------------------------------

#pragma once

#include "Tokenize.h"
#include <string>
#include <vector>


// Forward declarations.

struct Argument;
struct Enum;
struct Interface;
struct Method;
struct Namespace;
struct Structure;
struct Union;

class Writer;


//-----------------------------------------------------------------------------
//
// Everything in the parse tree derives from this Node structure.
//
//-----------------------------------------------------------------------------

struct Node
{
    Node(Tokenize& tokens, Node* parent);
    Node(Node* parent);
    virtual ~Node();

    virtual void write(Writer& writer); // Visitor design pattern

    std::string name() const;
    std::string nestedName() const;

    Token token;
    Node* parent;
};

//-----------------------------------------------------------------------------
//
// The top of the tree.
//
//-----------------------------------------------------------------------------

struct Top : public Node
{
    Top(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    std::vector<Node*> children;
};


//-----------------------------------------------------------------------------
//
// For included .idl files.
//
//-----------------------------------------------------------------------------

struct Include : public Node
{
    Include(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    std::string filename;
    Top*        top;
};


//-----------------------------------------------------------------------------
//
// Namespaces can contain other namespaces or interfaces, structures, etc.
//
//-----------------------------------------------------------------------------

struct Namespace : public Node
{
    Namespace(Tokenize& tokens, Node* parent, bool isInline);

    virtual void write(Writer& writer) override;

    std::vector<Node*> children;
    bool               isInline;
};


//-----------------------------------------------------------------------------
//
// A type may be a primitive type or an array, structure or enum.
//
//-----------------------------------------------------------------------------

struct Type : public Node
{
    Type(Tokenize& tokens, Node* parent);

    std::string argument(const std::string& name, bool servantSide, bool commentedNames);
    std::string cppType();

    enum
    {
        VOID,
        BOOL,
        CHAR,
        BYTE,
        SHORT,
        USHORT,
        INT,
        UINT,
        LONG,
        ULONG,
        FLOAT,
        DOUBLE,
        STRING,
        ENUM,
        STRUCT,
        UNION,
        ARRAY,
        MAP,
        INTERFACE
    } type;

    union {
        Enum*                   enumeration;
        Structure*              structure;
        Union*                  unionn;
        Type*                   array;
        std::pair<Type*, Type*> map;
        Interface*              interface;
    };

private:
    void parseArrayType(Tokenize& tokens);
    void parseMapType(Tokenize& tokens);
};


//-----------------------------------------------------------------------------
//
// Method arguments have a direction, type and name.
//
//-----------------------------------------------------------------------------

struct Argument : public Node
{
    Argument(Tokenize& tokens, Method* parent);

    bool needsStdMove();

    Type* type;
};


//-----------------------------------------------------------------------------
//
// Method have a name, return value and a list of arguments.
//
//-----------------------------------------------------------------------------

struct Method : public Node
{
    Method(Tokenize& tokens, Interface* parent);

    virtual void write(Writer& writer) override;

    std::string signature();
    std::string argumentSignature(bool includeName, bool clientSide, bool commentedNames);

    bool                   noWait;
    Type*                  returnType;
    std::vector<Argument*> arguments;
};


//-----------------------------------------------------------------------------
//
// An interface contains a list of methods.
//
//-----------------------------------------------------------------------------

struct Interface : public Node
{
    Interface(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    bool                 forwardDeclared;
    Interface*           base;
    std::vector<Method*> methods;
};


//-----------------------------------------------------------------------------
//
// Structure members have a name and a type.
//
//-----------------------------------------------------------------------------

struct Member : public Node
{
public:
    Member(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    Type* type;
};


//-----------------------------------------------------------------------------
//
// Structures contain a list of members.
//
//-----------------------------------------------------------------------------

struct Structure : public Node
{
    Structure(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    Structure*           base;
    std::vector<Member*> members;
};


//-----------------------------------------------------------------------------
//
// Unions also contain a list of members.
//
//-----------------------------------------------------------------------------

struct Union : public Node
{
    Union(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    std::vector<Member*> members;
};


//-----------------------------------------------------------------------------
//
// Enums contain a list of names.
//
//-----------------------------------------------------------------------------

struct Enum : public Node
{
    Enum(Tokenize& tokens, Node* parent);

    virtual void write(Writer& writer) override;

    std::vector<Token> members;
};
