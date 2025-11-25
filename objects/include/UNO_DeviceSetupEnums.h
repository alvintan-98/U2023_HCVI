#pragma once

namespace UTL {
    enum class DS_DriveMode
    {
        Pattern,
        Low,
        High,
        Off,
        On
    };

    enum class DS_CompareMode
    {
        Pattern,
        Mask
    };

    enum class DS_LoadMode
    {
        Off,
        VTT,
        Rload,
        Active
    };

    enum class DS_DriveState
    {
        Low,
        High,
        Off
    };

    enum class DS_SupplyConnectMode
    {
        Local,
        Remote
    };

    enum class DS_CBit
    {
        Open,
        Close
    };

    typedef EnumS<DS_DriveMode>         DSDriveModeS;
    typedef EnumM<DS_DriveMode>         DSDriveModeM;
    typedef EnumS<DS_CompareMode>       DSCompareModeS;
    typedef EnumM<DS_CompareMode>       DSCompareModeM;
    typedef EnumS<DS_LoadMode>          DSLoadModeS;
    typedef EnumM<DS_LoadMode>          DSLoadModeM;
    typedef EnumS<DS_DriveState>        DSDriveStateS;
    typedef EnumM<DS_DriveState>        DSDriveStateM;
    typedef EnumS<DS_SupplyConnectMode> DSSupplyConnectModeS;
    typedef EnumM<DS_SupplyConnectMode> DSSupplyConnectModeM;
    typedef EnumS<DS_CBit>              DSCBitS;
    typedef EnumM<DS_CBit>              DSCBitM;
}
