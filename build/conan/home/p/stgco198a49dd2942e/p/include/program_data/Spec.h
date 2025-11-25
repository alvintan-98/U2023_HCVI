#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class Param_Category
    {
    public:
        Field<std::string> name;  // Deprecated; Legacy enVision Spec Parameter syntax
        Field<int>         index; // Deprecated; Legacy enVision Spec Parameter syntax
        Field<Expression>  min;   // Deprecated; Legacy enVision Spec Parameter syntax
        Field<Expression>  typ;   // Deprecated; Legacy enVision Spec Parameter syntax
        Field<Expression>  max;   // Deprecated; Legacy enVision Spec Parameter syntax

        Param_Category();
        Param_Category(Param_Category const& other) = default;
        Param_Category& operator=(Param_Category const& other) = default;
        virtual ~Param_Category();

        virtual bool operator==(Param_Category const& rhs) const;
        virtual bool operator!=(Param_Category const& rhs) const;
        virtual bool operator<(Param_Category const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Param_Category const&); // ostream operator
    };

    class Spec_CategoryParameter
    {
    public:
        Field<std::string> to;      // Deprecated; Legacy enVision Spec Parameter syntax
        Field<std::string> from;    // Deprecated; Legacy enVision Spec Parameter syntax
        Field<std::string> name;    // Name of Param
        Field<std::string> typical; // Typ column value
        Field<std::string> minimum; // Min column value
        Field<std::string> maximum; // Max column value

        Spec_CategoryParameter();
        Spec_CategoryParameter(Spec_CategoryParameter const& other) = default;
        Spec_CategoryParameter& operator=(Spec_CategoryParameter const& other) = default;
        virtual ~Spec_CategoryParameter();

        virtual bool operator==(Spec_CategoryParameter const& rhs) const;
        virtual bool operator!=(Spec_CategoryParameter const& rhs) const;
        virtual bool operator<(Spec_CategoryParameter const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Spec_CategoryParameter const&); // ostream operator
    };

    class Spec_ParameterGlobal
    {
    public:
        Field<std::string> name;              // Name of Param
        Field<std::string> expressionType;    // Type of expression (eg Hz, V, dB, SCALAR)
        Field<std::string> minimumConstraint; // Minimum constraint (min value parameter is allowed to take)
        Field<std::string> maximumConstraint; // Maximum constraint (max value parameter is allowed to take)
        Field<std::string> comment;           // Comment

        Spec_ParameterGlobal();
        Spec_ParameterGlobal(Spec_ParameterGlobal const& other) = default;
        Spec_ParameterGlobal& operator=(Spec_ParameterGlobal const& other) = default;
        virtual ~Spec_ParameterGlobal();

        virtual bool operator==(Spec_ParameterGlobal const& rhs) const;
        virtual bool operator!=(Spec_ParameterGlobal const& rhs) const;
        virtual bool operator<(Spec_ParameterGlobal const& rhs) const;

        virtual void         initialize();                                           // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Spec_ParameterGlobal const&); // ostream operator
    };

    class Param : public BaseObject
    {
    public:
        Field<std::string>                 type;       // Deprecated; Legacy enVision Spec Parameter syntax
        Field<ObjectReference>             spec;       // Deprecated; Legacy enVision Spec Parameter syntax
        std::vector<Field<Param_Category>> categories; // Deprecated; Legacy enVision Spec Parameter syntax

        Param();
        Param(Param const& other) = default;
        Param& operator=(Param const& other) = default;
        virtual ~Param();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;              // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Param const&); // ostream operator
    };

    class Spec_Category
    {
    public:
        Field<std::string>                         name;       // Name of Spec Category
        Field<int>                                 number;     // Cohu internal use only
        Field<std::string>                         inherit;    // Name of Spec Category to inherit from within same Spec
        std::vector<Field<Spec_CategoryParameter>> parameters; // List of Category Parameters

        Spec_Category();
        Spec_Category(Spec_Category const& other) = default;
        Spec_Category& operator=(Spec_Category const& other) = default;
        virtual ~Spec_Category();

        virtual bool operator==(Spec_Category const& rhs) const;
        virtual bool operator!=(Spec_Category const& rhs) const;
        virtual bool operator<(Spec_Category const& rhs) const;

        virtual void         initialize();                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Spec_Category const&); // ostream operator
    };

    class Spec : public BaseObject
    {
    public:
        Field<int>                                 syntaxVersion;    // Cohu internal use only
        std::vector<Field<Spec_Category>>          categories;       // List of Spec Categories
        std::vector<Field<Spec_CategoryParameter>> categoryInherit;  // Deprecated; Legacy enVision Spec Parameter syntax
        std::vector<Field<Spec_ParameterGlobal>>   parameterGlobals; // List of ParameterGlobal information
        std::vector<Field<ObjectReference>>        param;            // Deprecated; Legacy enVision ParamReferences syntax

        Spec();
        Spec(Spec const& other) = default;
        Spec& operator=(Spec const& other) = default;
        virtual ~Spec();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;             // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Spec const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
