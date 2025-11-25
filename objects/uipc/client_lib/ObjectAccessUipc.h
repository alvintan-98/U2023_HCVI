#pragma once

// Includes all ObjectAccess UIPC client classes and servant base classes

#include "Common.h"
#include "ObjectInterface.h"
#include "ObjectSupportInterface.h"
#include "MarginInterface.h"
#include "ShmooInterface.h"
#include "AxisInterface.h"
#include "TestGroupInterface.h"
#include "SpecInterface.h"
#include "PinInterface.h"
#include "ObjectManagerInterface.h"
#include "EventsInterface.h"
#include "ShmooDataInterface.h"
#include "LevelsInterface.h"
#include "FormatSetInterface.h"
#include "AliasMapInterface.h"
#include "MaskInterface.h"
#include "ParamInterface.h"
#include "PatternSetupInterface.h"
#include "WaveformTableInterface.h"
#include "FlowInterface.h"
#include "FlowNodeInterface.h"
#include "SubFlowInterface.h"
#include "FormatSetInterface.h"
#include "BinMapInterface.h"
#include "BinInterface.h"
#include "FunctionCallInterface.h"
#include "LimitTableInterface.h"
#include <exception>

#include "uipc/UipcRemoteServer.h"

namespace LTXC
{
    namespace ObjectAccess
    {
        // Server API to connect as a client
        // Usage: LTXC::Uipc::RemoteServer server(LTXC::ObjectAccess::CreateClient());
        static const char * CALLBACKS_SERVER_NAME = "ObjectAccess";
        inline LTXC::Uipc::RemoteServer CreateClient()
        {
            return LTXC::Uipc::RemoteServer("", CALLBACKS_SERVER_NAME);
        }

        // Common API to get a specific value type from an Expression
        inline std::string GetExprValue(ExpressionValue const & expr, ExprDisplayMode mode)
        {
            switch(mode)
            {
            case SHOW_EXPR:
                return expr.Expr;
            case SHOW_VALUE:
            case SHOW_MULTIVALUE:
            case SHOW_MULTIRANGE:
                return expr.Range;
            case SHOW_EXPRNAME:
                return expr.Name;
            default: ;
            }
            throw std::runtime_error("Invalid display mode");
        }

        std::string GetObjectTypeName(ObjectType type);
        std::string GetEnumString(LimitBinPriority);
    }
}
