Unison:SyntaxRevisionU1909.12;
__DeviceSetup SetupDuplicateTagError {
    __Row DS1 {
        __Task = SetVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.2V"; __Type = V; }
    }
    __Row DS1 {
        __Task = MaxExpectedVoltage;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; __Type = V; }
    }
}
__DeviceSetup SetupRefBadDeviceSetup {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&wake_up_routine"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
__DeviceSetup SetupCircularSelf {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&SetupCircularSelf"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
__DeviceSetup SetupInvalidTask {
    __Row DS1 {
        __Task = InvalidTask;
        __Pins = __Expression { __String = "PwrPins"; __Type = PIN; }
        __Value = __Expression { __String = "2.5V"; __Type = V; }
    }
}
__DeviceSetup TopSetup {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&MiddleSetup"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
__DeviceSetup MiddleSetup {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&BackToTopSetup"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
__DeviceSetup BackToTopSetup {
    __Row DS1 {
        __Task = DeviceSetup;
        __Value = __Expression { __String = "&TopSetup"; __Type = EXPR_OBJECT_REF<DeviceSetup>; }
    }
}
