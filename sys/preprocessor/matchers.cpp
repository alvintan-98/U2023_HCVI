#include "clang/ASTMatchers/ASTMatchers.h"

#include <regex>

using namespace clang;
using namespace clang::ast_matchers;
using namespace llvm;

namespace LTXC
{
    namespace internal
    {
        namespace
        {
            std::regex & invalidSVRegex()
            {
                static std::regex regex{"^class UTL::(?:Expression|TestProgram|RunTimeCache|Flow|SubFlow|FlowNode|Sites)|(?:ArrayOf)(?:Object|String)[SM].+|.+Ref$"};
                return regex;
            }

            std::regex & validSVRegex()
            {
                static std::regex regex{"^class UTL::(?:BasicVar|Object)$"};
                return regex;
            }
        }

        bool matchBasicVar(
            QualType const & Node,
            clang::ast_matchers::internal::ASTMatchFinder * Finder,
            clang::ast_matchers::internal::BoundNodesTreeBuilder * Builder,
            clang::ast_matchers::internal::Matcher<CXXRecordDecl> const * InnerMatcher)
        {
            // Strip away reference, etc, to get the basic type:
            auto type = Node.getCanonicalType();
            auto nonRefType = type.getNonReferenceType();
            auto unqualType = nonRefType.getUnqualifiedType();

            // Get to the record declaration from the Type pointer
            auto typePtr = unqualType.getTypePtrOrNull();
            if (!typePtr)
                return false;

            // Get the record decl
            auto recDecl = typePtr->getAsCXXRecordDecl();
            if (!recDecl)
                return false;

            // Make sure it's not a typedef, etc.
            // Probably unnecessary given the above getCanonicalType()
            recDecl = recDecl->getCanonicalDecl();
            if (!recDecl)
                return false;

            std::string unqualTypeString = unqualType.getAsString();
            // Ignore anything not in namespace UTL
            // We're not gonna do much more 'anti-clever-user' checking than this
            if (unqualTypeString.compare(0, 11, "class UTL::") != 0)
                return false;

            // If the type is BasicVar or Object, return true
            if (std::regex_match(unqualTypeString, validSVRegex()))
                return InnerMatcher ? InnerMatcher->matches(*recDecl, Finder, Builder) : true;
            
            // If the type matches an invalid type, return false
            if (std::regex_match(unqualTypeString, invalidSVRegex()))
                return false;

            // See if we're a template (Enum vars)
            auto templateDecl = dyn_cast<ClassTemplateSpecializationDecl>(recDecl);
            if (templateDecl)
            {
                auto templateSpec = templateDecl->getSpecializedTemplate();
                if (!templateSpec)
                    return false;

                // If so, we need to get a different record declaration
                recDecl = templateSpec->getTemplatedDecl();
                if (!recDecl)
                    return false;
            }

            // Ensure the declaration is a definition and not a predeclaration
            recDecl = recDecl->getDefinition();
            if (!recDecl)
                return false;

            auto baseDecl = recDecl;
            // SVs only have one class they inherit from, so weed out anything with multiple bases
            // And then iterate over the base classes until we find BasicVar or Object
            // We'll also weed out invalid types we don't support, like Ref types, Object/String arrays, etc.
            while(baseDecl && baseDecl->getNumBases() == 1)
            {
                auto base = baseDecl->bases_begin();
                if (!base)
                    return false;
                // Get the type of the base
                auto baseType = base->getType().getCanonicalType();

                // If the type is BasicVar or Object, return true
                std::string baseTypeString = baseType.getAsString();
                if (std::regex_match(baseTypeString, validSVRegex()))
                    return InnerMatcher ? InnerMatcher->matches(templateDecl ? *templateDecl : *recDecl, Finder, Builder) : true;
                
                // If the type matches an invalid type, return false
                if (std::regex_match(baseTypeString, invalidSVRegex()))
                    return false;

                baseDecl = baseType->getAsCXXRecordDecl();
            }


            // Ensure we have only one base case (all SVs inherit from BasicVar and nothing else currently)
            if (recDecl->getNumBases() != 1)
                return false;

            // Get the base
            auto base = recDecl->bases_begin();
            if (!base)
                return false;

            // Get the type of the base
            auto baseType = base->getType();
            // Check that it is a basic var
            if (baseType.getAsString() != "class UTL::BasicVar")
                return false;

            return InnerMatcher ? InnerMatcher->matches(templateDecl ? *templateDecl : *recDecl, Finder, Builder) : true;
        };
    }
}