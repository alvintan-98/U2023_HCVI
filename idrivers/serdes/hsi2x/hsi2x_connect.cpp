/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

// *****************************************************************************
// helios_connect.cpp ::  This is the Helios connection physical driver.
// *****************************************************************************
#include "dev/UTL_ModelSupport.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "hsi2x_properties.h"

using namespace LTXC;
using namespace LTXC::PHX_HSI2X;
using Helios::SV3DResourceConverter;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace LTXC {
    namespace PHX_HSI2X {

        // HSI2x_Connect
        //-------------------------------------------------------------------------------
        HSI2x_Connect::HSI2x_Connect() :
                UTL_PROPERTY_STRUCT_PINML (UTL_SERDES_PR_CONNECT_SETUP,
                                           UTL_PROPERTY_DESCRIPTION ( UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                      UTL_PROPERTY_WITHOUT_LOCAL_SS) )
        {
            // Intentionally left blank
        }

        //-------------------------------------------------------------------------------
        bool HSI2x_Connect::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
        {
            return true;
        }
        
        //-------------------------------------------------------------------------------
        bool HSI2x_Connect::Validate(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value) const
        {
            UTL_SERDES_CONNECT_SETUP_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_SETUP_STRUCT const &> (value);
            switch( connectStruct.Task ) {
                case UTL_SERDES_CONNECT_DUT_TASK:
                case UTL_SERDES_CONNECT_AC_TASK:
                case UTL_SERDES_CONNECT_DC_TASK:
                    break;
                default:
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
        void HSI2x_Connect::Write(const utl_IPinML& iPins, const UTL_GENERIC_STRUCT& value)
        {
            UTL_SERDES_CONNECT_SETUP_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_SETUP_STRUCT const &> (value);
        
            utl_IPinMLIter pinItr = iPins.Begin();
            if ( pinItr.End() ) 
                return;
       
            utl_IREnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
            int connState = *connectStateItr;

            Helios::RuntimeManager::Reference().waitForCommitDataRate(); // call this method before any SV3D register read/write

            // 0: before connect/disconnect, bring the swing down to minimal
            utl_IPinML txSwingPins(iPins);
            FloatM1D vswingValue(txSwingPins.GetNumPins(), HELIOS_VSWING_DEFAULT);
            HELIOS_DRIVER *drv = HeliosDriverMrg::getInstance()->getHeliosDriver(iPins);
            if (drv != NULL) {
                txSwingPins.SetFilter(drv->GetTxHWType());
                if (txSwingPins.GetFilteredTesterBusResource().any()) {
                    Helios::HelperMethods::doHwWrite(txSwingPins, vswingValue, HELIOS::SV3D::TX_VSWING, Helios::LevelConverter());
                }
            }                
        
            if ( connState == CONNECT_ON ) {
                // A pin can be in one of the states Disconnected, AC coupled, DC coupled. If connect path is not given, find AC/DC coupled from PinType object 
        
                // 1: Get ConnectPath cache value
                SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
                hsi2x_ConnectPath->Get(iPins, connectPath);
        
                // 2: Identify the pins that need to be AC/DC coupled;
                Core::Resource acRsrc;
                Core::Resource dcRsrc;
        
                if (connectStruct.Task == UTL_SERDES_CONNECT_DUT_TASK) {
                    // Find AC/DC coupling from PinType
                    IntM1D couplingType(iPins.GetNumPins(), -1);
                    ((UTL_PROPERTY_INT_PM1D*)propMgr->GetPropertyInstance(UTL_SERDES_PR_PT_COUPLING))->Get(iPins, couplingType);
        
                    // Separate AC/DC resources
                    utl_IRIntM1DIter couplingTypeItr (couplingType, pinItr);
                    utl_IRWEnumM1DIter connectPathItr (connectPath, pinItr);
                    for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                        if ((*couplingTypeItr) == UTLSerdesPinType::AC_Coupling) {
                            (*connectPathItr) = SERDES_DCL_AC_TO_DUT;
                            acRsrc += (*pinItr).GetTesterBusResourceItem();
                        }
                        else if ((*couplingTypeItr) == UTLSerdesPinType::DC_Coupling) { 
                            (*connectPathItr) = SERDES_DCL_DC_TO_DUT;
                            dcRsrc += (*pinItr).GetTesterBusResourceItem();
                        }
                    }
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_AC_TASK) {
                    connectPath = SERDES_DCL_AC_TO_DUT;
                    acRsrc += (iPins.GetFilteredTesterBusResource());
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_DC_TASK) {
                    connectPath = SERDES_DCL_DC_TO_DUT;
                    dcRsrc += (iPins.GetFilteredTesterBusResource());
                }
        
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
        
                // 3: Connect AC coupled pins
                for (Core::SegmentRsrcIter segItr(acRsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DUT_CONNECT, ((0x1 << DUT_CONNECT_DRV_CON_OFFSET) | DUT_CONNECT_DRV_CON_WE));
                }
        
                // 4: Connect DC coupled pins
                for (Core::SegmentRsrcIter segItr(dcRsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DUT_CONNECT, ((0x2 << DUT_CONNECT_DRV_CON_OFFSET) | DUT_CONNECT_DRV_CON_WE));
                }
        
                // 5: Update cache
                hsi2x_ConnectPath->SetCache(iPins, connectPath);
        
                // 6: Update helios
                Helios::RuntimeManager::Reference().setConnectState(iPins.GetFilteredTesterBusResource(), connState);
                
                //7: After CONNECT, bring vswing to its current cache value
                hsi2x_vswing->Get(txSwingPins, vswingValue);
                Helios::HelperMethods::doHwWrite(txSwingPins, vswingValue, HELIOS::SV3D::TX_VSWING, Helios::LevelConverter());

            } // CONNECT_ON
            else if ( connState == CONNECT_OFF ) {
        
                // 1: Get ConnectPath cache value
                SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
                hsi2x_ConnectPath->Get(iPins, connectPath);
        
                // 2: Identify the pins that need to be disconnected;
                Core::Resource disconnectRsrc;
                if (connectStruct.Task == UTL_SERDES_CONNECT_DUT_TASK) {
                    // 2.a: Disconnect the pins regarless of AC/DC coupled
                    disconnectRsrc += (iPins.GetFilteredTesterBusResource());
                    connectPath = SERDES_DISCONNECTED;
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_AC_TASK) {
                    // 2.b: Get pins that are AC coupled and need to be disconnected; no-op for pins that are NOT AC coupled
                    utl_IPinMLIter pinItr = iPins.Begin();
                    utl_IRWEnumM1DIter connectPathItr (connectPath, pinItr);
                    for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                        if ((*connectPathItr) == SERDES_DCL_AC_TO_DUT) {
                            (*connectPathItr) = SERDES_DISCONNECTED;
                            disconnectRsrc += (*pinItr).GetTesterBusResourceItem();
                        }
                    }  
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_DC_TASK) {
                    // 2.c: Get pins that are DC coupled and need to be disconnected; no-op for pins that are NOT DC coupled
                    utl_IPinMLIter pinItr = iPins.Begin();
                    utl_IRWEnumM1DIter connectPathItr (connectPath, pinItr);
                    for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                        if ((*connectPathItr) == SERDES_DCL_DC_TO_DUT) {
                            (*connectPathItr) = SERDES_DISCONNECTED;
                            disconnectRsrc += (*pinItr).GetTesterBusResourceItem();
                        }
                    }  
                }
        
                // 3: Disconnect pins
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::Register &reg(hwc.getRegister());
                for (Core::SegmentRsrcIter segItr(disconnectRsrc); !segItr.atEnd(); ++segItr) {
                    reg.setResource(*segItr);
                    reg.write(DUT_CONNECT, ((DUT_CONNECT_DRV_CON_RESET << DUT_CONNECT_DRV_CON_OFFSET) | DUT_CONNECT_DRV_CON_WE));
                }
        
                // 4: Update cache
                hsi2x_ConnectPath->SetCache(iPins, connectPath);
        
                // 5: Update helios
                Helios::RuntimeManager::Reference().setConnectState(iPins.GetFilteredTesterBusResource(), connState);
            } // CONNECT_OFF
        }
        
        //-------------------------------------------------------------------------------
        void HSI2x_Connect::Read(const utl_IPinML& iPins, UTL_GENERIC_STRUCT& value)
        {
            UTL_SERDES_CONNECT_RESULT_STRUCT const &connectStruct = static_cast<UTL_SERDES_CONNECT_RESULT_STRUCT const &> (value);
        
            switch( connectStruct.Task ) {
                case UTL_SERDES_CONNECT_DUT_TASK:
                case UTL_SERDES_CONNECT_AC_TASK:
                case UTL_SERDES_CONNECT_DC_TASK:
                    break;
                default:
                    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Connect path invalid", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    break;
            }
        
            // 1: Get ConnectPath cache value
            SerdesConnectPathM1D connectPath(iPins.GetNumPins()); 
            hsi2x_ConnectPath->Get(iPins, connectPath);
            utl_IPinMLIter pinItr = iPins.Begin();
            utl_IRWEnumM1DIter connectPathItr (connectPath, pinItr);
        
            // 2: Fill in ConnectState
            utl_IRWEnumM1DIter connectStateItr (connectStruct.ConnectState, pinItr);
            for(pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                if (connectStruct.Task == UTL_SERDES_CONNECT_DUT_TASK) {
                    if ( ((*connectPathItr) == SERDES_DCL_AC_TO_DUT) || ((*connectPathItr) == SERDES_DCL_DC_TO_DUT) )
                        (*connectStateItr) = CONNECT_ON;
                    else 
                        (*connectStateItr) = CONNECT_OFF;
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_AC_TASK) {
                    if ( (*connectPathItr) == SERDES_DCL_AC_TO_DUT )
                        (*connectStateItr) = CONNECT_ON;
                    else 
                        (*connectStateItr) = CONNECT_OFF;
                }
                else if (connectStruct.Task == UTL_SERDES_CONNECT_DC_TASK) {
                    if ( (*connectPathItr) == SERDES_DCL_DC_TO_DUT )
                        (*connectStateItr) = CONNECT_ON;
                    else 
                        (*connectStateItr) = CONNECT_OFF;
                }
            }                        
        }
        
        // HSI2x_Connect
        //-------------------------------------------------------------------------------
        HSI2x_ConnectPath::HSI2x_ConnectPath(int maxChannels) :
            UTL_PROPERTY_ENUM_PM1D<SERDES_CONNECT_PATH>(UTL_SERDES_PR_CONNECT_PATH,
                                                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                                    UTL_PROPERTY_WITHOUT_LOCAL_SS ),
                                                         maxChannels, SERDES_DISCONNECTED)
        {
            AddConstraint(SERDES_DCL_TO_DUT);
            AddConstraint(SERDES_DCL_AC_TO_DUT);
            AddConstraint(SERDES_DCL_DC_TO_DUT);
            AddConstraint(SERDES_DISCONNECTED);
        }
    } // PHX_HSI2X
} // LTXC
 
