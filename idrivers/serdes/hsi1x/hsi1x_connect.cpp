// *****************************************************************************
// helios_connect.cpp ::  This is the Helios connection physical driver.
// *****************************************************************************
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "hsi1x_properties.h"

using namespace LTXC;
using Helios::SV3DResourceConverter;


namespace LTXC {
    namespace PHX_HSI1X {

        // *****************************************************************************
        // HSI1x_Connect

        HSI1x_Connect::HSI1x_Connect() :
            UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_CONNECT_SETUP,
                                       UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                  UTL_PROPERTY_WITHOUT_LOCAL_SS) )
        {
            // Intentionally left blank
        }

        //-------------------------------------------------------------------------------
        bool HSI1x_Connect::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            return true;
        }

        //-------------------------------------------------------------------------------
        bool HSI1x_Connect::Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const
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
        void HSI1x_Connect::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
        {
            UTL_SERDES_CONNECT_SETUP_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_SETUP_STRUCT const &> (value);

            utl_IPinMLIter pinItr = iPins.Begin();
            if (pinItr.End())
                return;

            utl_IREnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
            int connState = (*connectStateItr); // use model restricts same value for all pins

            // Update cache
            SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
            if ( connState == CONNECT_ON )
                connectPath = SERDES_DCL_TO_DUT; 
            else 
                connectPath = SERDES_DISCONNECTED; 
            hsi1x_ConnectPath->SetCache(iPins, connectPath);

            // Update Helios
            Helios::RuntimeManager::Reference().setConnectState(iPins.GetFilteredTesterBusResource(), connState);
        }

        //-------------------------------------------------------------------------------
        void HSI1x_Connect::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value)
        {
            UTL_SERDES_CONNECT_RESULT_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_RESULT_STRUCT const &> (value);

            switch( connectStruct.Task ) {
                case UTL_SERDES_CONNECT_DUT_TASK:
                    break;
                default:
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Connect path invalid", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    break;
            }

            // 1: Get ConnectPath cache value
            SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
            hsi1x_ConnectPath->Get(iPins, connectPath);
            utl_IPinMLIter pinItr = iPins.Begin();
            utl_IRWEnumM1DIter connectPathItr (connectPath, pinItr);

            // 2: Fill in ConnectState
            utl_IRWEnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
            for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                if ( (*connectPathItr) == SERDES_DCL_TO_DUT )
                    (*connectStateItr) = CONNECT_ON;
                else 
                    (*connectStateItr) = CONNECT_OFF;
            }  
        }

        // *****************************************************************************
        // HSI1x_ConnectPath

        HSI1x_ConnectPath::HSI1x_ConnectPath(const UTL_PROPERTY_PINBASE_INDEXER &idxr) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH> (UTL_SERDES_PR_CONNECT_PATH,
                                                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                   UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                                        1, SERDES_DISCONNECTED, idxr)
        {
            AddConstraint(SERDES_DCL_TO_DUT);
            AddConstraint(SERDES_DISCONNECTED);
        }

    } // PHX_HSI1X
} // LTXC

