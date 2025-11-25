#pragma once
#include "ubi/CommonInterface.h"
#include <memory>

/// \file
/// \brief Provide some helper functions for UBIBaseSymbol interface impl class implementations
/// \ingroup UBIBaseSymbol
///
/// This file contains some helper functions for the implementation classes for Uipc interfaces
/// which are part of the UBIBaseSymbol interface library


class Expr;

namespace LTXC
{
namespace UBI
{

///////////////////////////////////////////////////////////////////////////////////////////////////////
/// Convenience function used by the plugin objects to fill in an ExpressionValue
/// structure for an expression
///////////////////////////////////////////////////////////////////////////////////////////////////////
ExpressionValue GetExpressionValues(
    Expr const*,          ///< expression pointer
    GetDataContext const& ///< data context
);
}
}
