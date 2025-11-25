#include "ParseTree.h"
#include "Exception.h"
#include "Writer.h"
#include <iostream>
#include <sstream>
#include <map>

using namespace std;


template <class T>
class SymbolTable
{
public:
    void insert(T* t);
    T*   find(string scope, const string& name);

private:
    map<string, T*> table;
};

template <class T>
void SymbolTable<T>::insert(T* t)
{
    table[t->nestedName()] = t;
}


template <class T>
T* SymbolTable<T>::find(string scope, const string& name)
{
    auto it = table.find(name);

    if (it != table.end())
        return it->second;

    while (!scope.empty())
    {
        it = table.find(scope + "::" + name);
        if (it != table.end())
            return it->second;

        size_t colon = scope.find_last_of("::");
        if (colon != string::npos)
            scope.erase(colon - 1);
        else
            break;
    }

    return 0;
}


static SymbolTable<Interface> interfaceSymbolTable;
static SymbolTable<Structure> structSymbolTable;
static SymbolTable<Union>     unionSymbolTable;
static SymbolTable<Enum>      enumSymbolTable;


Node::Node(Tokenize& tokens, Node* parent)
    : parent(parent)
{
    string preComment = tokens.getLast().preComment;
    token             = tokens.next();
    token.preComment  = preComment;
}

Node::Node(Node* parent)
    : parent(parent)
{
}

Node::~Node()
{
}

void Node::write(Writer& writer)
{
    writer.write(this);
}

string Node::name() const
{
    return token.name;
}

string Node::nestedName() const
{
    string fullname;

    if (parent != 0)
        fullname = parent->nestedName();

    if (!fullname.empty() && (fullname[fullname.length() - 1] != ':'))
        fullname += "::";

    fullname += name();

    return fullname;
}


//-----------------------------------------------------------------------------
//
// Client method signatures declare objects as const references. The server
// method signature though doesn't. This permits the server to use std::move
// on the object's data if it needs to.
//
//-----------------------------------------------------------------------------

string Type::argument(const string& varname, bool clientSide, bool commentedNames)
{
    string str;

    switch (type)
    {
    case Type::VOID:
    case Type::BOOL:
    case Type::CHAR:
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
    case Type::FLOAT:
    case Type::DOUBLE:
    case Type::ENUM:
        str += cppType() + " ";
        break;
    case Type::STRING:
    case Type::STRUCT:
    case Type::UNION:
    case Type::ARRAY:
    case Type::MAP:
        if (clientSide)
            str += "const " + cppType() + " &";
        else
            str += cppType() + " &&";
        break;
    case Type::INTERFACE:
        // Interface references are always const. They are light-weight
        // and it's no problem to copy them
        str += "const " + cppType() + " &";
        break;
    }

    if (!varname.empty())
    {
        if (commentedNames)
            str += "/* ";
        str += varname;
        if (commentedNames)
            str += "*/ ";
    }

    return str;
}


string Type::cppType()
{
    string result;

    switch (type)
    {
    case VOID:
        result = "void";
        break;
    case BOOL:
        result = "bool";
        break;
    case CHAR:
        result = "int8_t";
        break;
    case BYTE:
        result = "uint8_t";
        break;
    case SHORT:
        result = "int16_t";
        break;
    case USHORT:
        result = "uint16_t";
        break;
    case INT:
        result = "int32_t";
        break;
    case UINT:
        result = "uint32_t";
        break;
    case LONG:
        result = "int64_t";
        break;
    case ULONG:
        result = "uint64_t";
        break;
    case FLOAT:
        result = "float";
        break;
    case DOUBLE:
        result = "double";
        break;
    case STRING:
        result = "std::string";
        break;
    case ENUM:
        result = enumeration->nestedName();
        break;
    case STRUCT:
        result = structure->nestedName();
        break;
    case UNION:
        result = unionn->nestedName();
        break;
    case INTERFACE:
        result = interface->nestedName();
        break;
    case ARRAY:
        result = "std::vector<" + array->cppType() + ">";
        break;
    case MAP:
        result = "std::map<" + map.first->cppType() + ", " + map.second->cppType() + ">";
        break;
    }

    return result;
}


void Type::parseArrayType(Tokenize& tokens)
{
    type = Type::ARRAY;

    tokens.confirm("<");
    array = new Type(tokens, this);
    tokens.confirm(">");
}


void Type::parseMapType(Tokenize& tokens)
{
    type = Type::MAP;

    tokens.confirm("<");
    map.first = new Type(tokens, this);
    tokens.confirm(",");
    map.second = new Type(tokens, this);
    tokens.confirm(">");
}


Type::Type(Tokenize& tokens, Node* parent)
    : Node(parent)
{
    Token  specToken = tokens.next();
    string specifier = specToken.name;
    // save any pre-comment
    token.preComment = specToken.preComment;

    if (specifier.compare("unsigned") == 0)
    {
        specifier = tokens.next().name;

        if (specifier.compare("short") == 0)
            type = Type::USHORT;
        else if (specifier.compare("int") == 0)
            type = Type::UINT;
        else if (specifier.compare("long") == 0)
            type = Type::ULONG;
    }
    else if (specifier.compare("void") == 0)
        type = Type::VOID;
    else if (specifier.compare("bool") == 0)
        type = Type::BOOL;
    else if (specifier.compare("byte") == 0)
        type = Type::BYTE;
    else if (specifier.compare("char") == 0)
        type = Type::CHAR;
    else if (specifier.compare("short") == 0)
        type = Type::SHORT;
    else if (specifier.compare("int") == 0)
        type = Type::INT;
    else if (specifier.compare("long") == 0)
        type = Type::LONG;
    else if (specifier.compare("float") == 0)
        type = Type::FLOAT;
    else if (specifier.compare("double") == 0)
        type = Type::DOUBLE;
    else if (specifier.compare("string") == 0)
        type = Type::STRING;
    else if (specifier.compare("array") == 0)
        parseArrayType(tokens);
    else if (specifier.compare("map") == 0)
        parseMapType(tokens);
    else if ((enumeration = enumSymbolTable.find(nestedName(), specifier)) != 0)
        type = Type::ENUM;
    else if ((structure = structSymbolTable.find(nestedName(), specifier)) != 0)
        type = Type::STRUCT;
    else if ((unionn = unionSymbolTable.find(nestedName(), specifier)) != 0)
        type = Type::UNION;
    else if ((interface = interfaceSymbolTable.find(nestedName(), specifier)) != 0)
        type = Type::INTERFACE;
    else
        throw Exception("expected a type", specifier, tokens.line());
}


// Create the node with no name, because we don't know its name yet.

Argument::Argument(Tokenize& tokens, Method* parent)
    : Node(parent)
{
    // 'in' is optional as in, inout, and out used to be allowed
    // but now 'in' is the only allowed type and is also the default
    // if not specified.
    tokens.optional("in");
    type  = new Type(tokens, this);
    token = tokens.next();
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

bool Argument::needsStdMove()
{
    switch (type->type)
    {
    case Type::VOID:
    case Type::BOOL:
    case Type::CHAR:
    case Type::BYTE:
    case Type::SHORT:
    case Type::USHORT:
    case Type::INT:
    case Type::UINT:
    case Type::LONG:
    case Type::ULONG:
    case Type::FLOAT:
    case Type::DOUBLE:
    case Type::ENUM:
    case Type::INTERFACE:
        return false;
    default: break;
    }

    return true;
}


// Create the node with no name, because we don't know its name yet.

Method::Method(Tokenize& tokens, Interface* parent)
    : Node(parent)
{
    returnType = new Type(tokens, this);
    token      = tokens.next();

    tokens.confirm("(");

    Token next;
    while (next = tokens.next(), next.name.compare(")") != 0)
    {
        tokens.pushBack(next);
        arguments.push_back(new Argument(tokens, this));

        next = tokens.next();
        if (next.name.compare(",") != 0)
            tokens.pushBack(next);
    }

    noWait = tokens.optional("nowait");
    tokens.confirm(";");

    // Validate the method signature.

    if (noWait)
    {
        if (returnType->type != Type::VOID)
            throw Exception("nowait methods must return void", name(), tokens.line());
    }
}


void Method::write(Writer& writer)
{
    writer.write(this);
}


string Method::signature()
{
    return returnType->cppType() + " " + name() + argumentSignature(false, true, false);
}


string Method::argumentSignature(bool includeName, bool clientSide, bool commentedNames)
{
    string str = "(";

    for (size_t i = 0; i < arguments.size(); ++i)
    {
        str += arguments[i]->type->argument(includeName ? arguments[i]->name() : "", clientSide, commentedNames);
        if (i < arguments.size() - 1)
            str += ", ";
    }

    str += ")";

    return str;
}


Member::Member(Tokenize& tokens, Node* parent)
    : Node(parent)
{
    type  = new Type(tokens, this);
    token = tokens.next();
    // copy preComment from the type if there was one.
    token.preComment = type->token.preComment;

    tokens.confirm(";");

    // post comment will be on the ; token if it exists
    token.postComment = tokens.getLast().postComment;
}


void Member::write(Writer& writer)
{
    writer.write(this);
}


Structure::Structure(Tokenize& tokens, Node* parent)
    : Node(tokens, parent)
{
    Token next = tokens.next();
    if (next.name == ":")
    {
        Token  baseToken = tokens.next();
        string baseName  = baseToken.name;
        base             = structSymbolTable.find(nestedName(), baseName);
        if (base == 0)
            throw Exception("expected a structure name", baseName, tokens.line());
    }
    else
    {
        base = 0;
        tokens.pushBack(next);
    }

    structSymbolTable.insert(this);
    tokens.confirm("{");

    while (next = tokens.next(), next.name.compare("}") != 0)
    {
        tokens.pushBack(next);
        members.push_back(new Member(tokens, this));
    }

    tokens.optional(";");
}


void Structure::write(Writer& writer)
{
    writer.write(this);
}


Union::Union(Tokenize& tokens, Node* parent)
    : Node(tokens, parent)
{
    unionSymbolTable.insert(this);
    tokens.confirm("{");

    Token next;
    while (next = tokens.next(), next.name.compare("}") != 0)
    {
        tokens.pushBack(next);
        members.push_back(new Member(tokens, this));
    }

    tokens.optional(";");
}


void Union::write(Writer& writer)
{
    writer.write(this);
}


Enum::Enum(Tokenize& tokens, Node* parent)
    : Node(tokens, parent)
{
    enumSymbolTable.insert(this);

    tokens.confirm("{");

    Token next;
    while (next = tokens.next(), next.name.compare("}") != 0)
    {
        members.push_back(next);

        next = tokens.next();
        if (next.name.compare(",") != 0)
            tokens.pushBack(next);
        // if the comma token was followed by a comment, add it to the last member.
        else if (!next.postComment.empty())
            members.back().postComment = next.postComment;
    }

    tokens.optional(";");

    // Make sure the enum has at least one member.

    if (members.size() == 0)
        throw Exception("enums must have at least one member", name(), tokens.line());
}


void Enum::write(Writer& writer)
{
    writer.write(this);
}


Interface::Interface(Tokenize& tokens, Node* parent)
    : Node(tokens, parent)
{
    forwardDeclared = false;

    // Is it a forward declaration?

    Token next = tokens.next();
    if (next.name == ";")
    {
        forwardDeclared = true;
        interfaceSymbolTable.insert(this);
        return;
    }

    // No. So it should be a complete declaration.

    if (next.name == ":")
    {
        Token baseName = tokens.next();
        base           = interfaceSymbolTable.find(nestedName(), baseName.name);
        if (base == 0)
            throw Exception("expected an interface name", baseName.name, tokens.line());
    }
    else
    {
        base = 0;
        tokens.pushBack(next);
    }

    interfaceSymbolTable.insert(this);
    tokens.confirm("{");

    while (next = tokens.next(), next.name.compare("}") != 0)
    {
        tokens.pushBack(next);
        methods.push_back(new Method(tokens, this));
    }

    tokens.optional(";");
}


void Interface::write(Writer& writer)
{
    writer.write(this);
}


Namespace::Namespace(Tokenize& tokens, Node* parent, bool isInline)
    : Node(tokens, parent)
    , isInline(isInline)
{
    tokens.confirm("{");

    Token tok;
    while (tok = tokens.next(), tok.name != "}")
    {
        if (tok.name == "inline")
        {
            tok = tokens.next();
            if (tok.name != "module")
                throw Exception("unexpected", tok.name, tokens.line());
            children.push_back(new Namespace(tokens, this, true));
        }
        else if (tok.name == "module")
            children.push_back(new Namespace(tokens, this, false));
        else if (tok.name == "interface")
            children.push_back(new Interface(tokens, this));
        else if (tok.name == "struct")
            children.push_back(new Structure(tokens, this));
        else if (tok.name == "union")
            children.push_back(new Union(tokens, this));
        else if (tok.name == "enum")
            children.push_back(new Enum(tokens, this));
        else
            throw Exception("unexpected", tok.name, tokens.line());
    }

    tokens.optional(";");
}


void Namespace::write(Writer& writer)
{
    writer.write(this);
}


Include::Include(Tokenize& tokens, Node* parent)
    : Node(parent)
{
    filename = tokens.next().name;

    // Make sure it has leading and trailing quotes

    if ((filename[0] != '"') || (filename[filename.size() - 1] != '"'))
        throw Exception("expected \"filename.idl\"", filename, tokens.line());

    // Strip them off

    filename = filename.substr(1, filename.size() - 2);

    // Now parse the included file

    Tokenize subTokens(filename);
    top = new Top(subTokens, this);
}


void Include::write(Writer& writer)
{
    writer.write(this);
}


Top::Top(Tokenize& tokens, Node* parent)
    : Node(parent)
{
    Token tok;
    while (tok = tokens.next(false), !tok.name.empty())
    {
        if (tok.name == "#include")
            children.push_back(new Include(tokens, this));
        // We don't handle 'inline module' here because we don't allow top level inline modules.
        else if (tok.name == "module")
            children.push_back(new Namespace(tokens, this, false));
        else
            throw Exception("expected a module", tok.name, tokens.line());
    }
}


void Top::write(Writer& writer)
{
    writer.write(this);
}
