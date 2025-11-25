// *****************************************************************************
// hsio_connect.cpp
// This is the physical driver connect syntax of the HSIO.
// *****************************************************************************

#include <HsioCtrl.h>

HSIO_CONNECT *hsioConnectPropertyPtr = NULL;


static UTL_PROPERTY_MANAGER* propMgr;

// *****************************************************************************
// Properties classes

// HSIO_CONNECT_PATH()
//-------------------------------------------------------------------------------
class HSIO_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH>
{
public:
    HSIO_CONNECT_PATH(int maxResourcesPerModule) : UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH>(
                        UTL_SERDES_PR_CONNECT_PATH,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                        maxResourcesPerModule,
                        SERDES_DISCONNECTED)
    {
        AddConstraint(SERDES_DCL_TO_DUT);
        AddConstraint(SERDES_DISCONNECTED);
    }
};
HSIO_CONNECT_PATH *hsioConnectPathPropertyPtr = NULL;


// HSIO_CONNECT()
//-------------------------------------------------------------------------------
bool HSIO_CONNECT::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
    return true;
}

//-------------------------------------------------------------------------------
bool HSIO_CONNECT::Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_SERDES_CONNECT_SETUP_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_SETUP_STRUCT const &> (value);
    if (connectStruct.Task != UTL_SERDES_CONNECT_DUT_TASK) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connect path invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    utl_IPinMLIter pinItr = iPins.Begin();
    utl_IREnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr); // use model restricts same value for all pins
    if ( !pinItr.End() && !((*connectStateItr)== CONNECT_ON || (*connectStateItr)== CONNECT_OFF ) ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Connect State invalid", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return false;
    }

    return true;
}

//-------------------------------------------------------------------------------
void HSIO_CONNECT::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
{
    UTL_SERDES_CONNECT_SETUP_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_SETUP_STRUCT const &> (value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CONNECT::Write ()");

    utl_IPinMLIter pinItr = iPins.Begin();
    if ( pinItr.End())
        return;

    utl_IREnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
    int connState = *connectStateItr;

    // 1: Get ConnectPath cache value
    SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
    hsioConnectPathPropertyPtr->Get(iPins, connectPath);

    // 2: Update HW
    HSIOEvent event;
    CHsioCtrl * hsioCtrl = CHsioCtrl::GetInstance();

    if (connState == CONNECT_ON) {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CONNECT_PATH::Write () - CONNECT_ON");
        event.dut_op  = true;
        event.dut_flg = true;
        connectPath = SERDES_DCL_TO_DUT;

    }
    else {
        TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CONNECT_PATH::Write () - CONNECT_OFF");
        event.dut_op  = true;
        event.dut_flg = false;
        connectPath = SERDES_DISCONNECTED;
    }

    hsioCtrl->StateMachine.UpdateStateMachine( iPins, event );

    // 3: Update ConnectPath cache
    hsioConnectPathPropertyPtr->SetCache(iPins, connectPath);

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CONNECT_PATH::Write ()");

}

//-------------------------------------------------------------------------------
void HSIO_CONNECT::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value)
{
    UTL_SERDES_CONNECT_RESULT_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_RESULT_STRUCT const &> (value);
    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Enter HSIO_CONNECT::Read ()");

    switch( connectStruct.Task ) {
        case UTL_SERDES_CONNECT_DUT_TASK:
            TR_DEBUG0 (EV_HSIO_DEBUG, BIT_1, 0, "      HSIO_CONNECT::Read () - CONNECT_TASK");
            break;
        default:
            UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                             "Incorrect Connect path HSIO/HSIO_CONNECT",
                             NO_SITES, UTL_VOID, __FILE__, __LINE__);
            break;
    }

    // 1: Get ConnectPath cache value
    SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
    hsioConnectPathPropertyPtr->Get(iPins, connectPath);
    utl_IPinMLIter pinItr = iPins.Begin();
    utl_IREnumM1DIter connectPathItr (connectPath, pinItr);

    // 2: Fill in ConnectState
    utl_IRWEnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
    for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        if ( (*connectPathItr) == SERDES_DCL_TO_DUT )
            (*connectStateItr) = CONNECT_ON;
        else 
            (*connectStateItr) = CONNECT_OFF;
    }  

    TR_DEBUG0 (EV_HSIO_DEBUG, BIT_0, 0, "Exit  HSIO_CONNECT::Read ()");
}

// HSIO_DRIVER()
//-------------------------------------------------------------------------------
void HSIO_DRIVER::InitializeConnect()
{
    propMgr = GetPropertyManager();

    RegisterProperty(hsioConnectPathPropertyPtr = new HSIO_CONNECT_PATH(maxResourcesPerModule));
    RegisterProperty(hsioConnectPropertyPtr = new HSIO_CONNECT());

    if (hsioConnectPropertyPtr == NULL) {
        UTL_ReportError(UTL_ERR_INTERNAL, "Internal error : Invalid hsio connect property.", UTL_VOID, NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    } // if (hsioConnectPropertyPtr == NULL)

}

