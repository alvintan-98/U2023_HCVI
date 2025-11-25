#pragma once

#include <vector>

#include "4gl/privacy_wrappers/Wrap_UNO_DeviceSetup.h"


namespace DeviceSetupGUICommon {

    namespace DeviceSetupLocal {

        struct VisualInfo
        {
            PrivacyWrapper<UNO_DeviceSetup> objOwner;
            std::string fullTag; // cross-reference for Breakpoint info and Expansion info
            int objRow;
            int layersDeep;
            bool canHaveBreakpoint;
            bool breakpointEnabled;
            VisualInfo(const PrivacyWrapper<UNO_DeviceSetup> & obj, int objRow, int layersDeep, const std::string & fullTag)
            : objOwner(obj), objRow(objRow), layersDeep(layersDeep), fullTag(fullTag), canHaveBreakpoint(false), breakpointEnabled(false) {}
            VisualInfo(): objOwner(nullptr), objRow(-1), fullTag(""), layersDeep(0), canHaveBreakpoint(false), breakpointEnabled(false) {}
        };

        struct ExpandInfo
        {
            bool isExpanded;
            const BaseSymbol* taggedObj;
            ExpandInfo(const BaseSymbol* tagged, bool isExpanded): taggedObj(tagged), isExpanded(isExpanded) {}
            ~ExpandInfo() {}
        };

    };

    namespace DeviceSetupShared {

        struct VisualInfoShared : public BaseSharedObject
        {
            UNO_DeviceSetupPtr  objOwner;
            sm_chrptr           fullTag;
            int                 objRow;
            int                 layersDeep;
            bool                canHaveBreakpoint;
            int                 blockIndex;
            bool                breakpointEnabled;

            VisualInfoShared(UNO_DeviceSetup* obj, int objRow, int layersDeep, std::string const& fullTagI):
                BaseSharedObject(),
                objOwner(obj),
                objRow(objRow),
                layersDeep(layersDeep),
                canHaveBreakpoint(false),
                blockIndex(-1),
                breakpointEnabled(false)
            {
                fullTag.strcpy(fullTagI.c_str(), BASE_SHARED_SHMINFO);
            }

            VisualInfoShared():
                BaseSharedObject(),
                objRow(-1),
                layersDeep(0),
                canHaveBreakpoint(false),
                breakpointEnabled(false)
            { }

            ~VisualInfoShared()
            {
                fullTag.free();
            }
            VisualInfoShared(const VisualInfoShared&) = delete;
            VisualInfoShared& operator=(const VisualInfoShared&) = delete;
        };


        struct ExpandInfoShared : public BaseSharedObject
        {
            sm_chrptr fullTag;
            ExpandInfoShared(std::string const& fullTagI):
                BaseSharedObject()
            {
                fullTag.strcpy(fullTagI.c_str(), BASE_SHARED_SHMINFO);
            }
            ~ExpandInfoShared()
            {
                fullTag.free();
            }
            ExpandInfoShared(const ExpandInfoShared&) = delete;
            ExpandInfoShared& operator=(const ExpandInfoShared&) = delete;
        };

    };

    struct DeviceSetupColumnLabel
    {
        std::string labelStr;
        std::string toolTipStr;
        std::string descriptionStr;
    };

    inline std::map<int, DeviceSetupColumnLabel> DeviceSetupColLabels()
    {
        // tag, task, pins, value, comment
        static const std::map<int, DeviceSetupColumnLabel> rval = {
            {0, {"Tag Name", "", ""}},
            {1, {"Task", "Task to perform", "A function/action to perform"}},
            {2, {"Pins", "Pins to be performed against", "A pin-group or pin-expression on which to perform the task"}},
            {3, {"Value", "Task Value", "An expression containing the value for the task. Depending on the task, the expression is either a 1) string, 2) parameter, or 3) an enumeration. Unless specified otherwise the value field will support multisite expressions"}},
            {4, {"Comment", "Comment Field", "Optional comment field for test program documentation purposes"}},
        };
        return rval;
    }

    inline std::string FindUniqueTagName(PrivacyWrapper<UNO_DeviceSetup> const& deviceSetup)
    {
        std::string rval = "";
        // build a new tag name
        for (int idx = 0; true; ++idx)
        {
            std::string name = "DS" + std::to_string(idx);
            if (!deviceSetup.findRowConst(name)) // name not found
            {
                rval = name;
                break;
            }
        }
        return rval;
    }

    inline std::string FindUniqueTagName(UNO_DeviceSetup const& deviceSetup)
    {
        std::string rval = "";
        // build a new tag name
        for (int idx = 0; true; ++idx)
        {
            std::string name = "DS" + std::to_string(idx);
            if (!deviceSetup.findRowConst(name)) // name not found
            {
                rval = name;
                break;
            }
        }
        return rval;
    }
}
