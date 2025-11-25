/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <map>
#include <vector>
#include "prismConnectStates.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/phx_prism/PRISMGlobals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include <iomanip>      // std::setw

using namespace LTXC;
using namespace PHX_PRISM;
using namespace SEG1::PRISM;

namespace LTXC
{
    namespace PHX_PRISM
    {
        typedef std::pair<PRISM_CONNECTION, PRISM_CONNECTION> ConnectPair; // pair<oldConnectState, newConnectState>
        typedef std::vector<unsigned int> RegisterValues;
        typedef std::pair <RegisterValues, PRISM_CONNECTION> RegAndCache;

        const unsigned int disconnect     = DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0x0 (0000b): Disconnect current path
        const unsigned int connectDspSE   = DUT_CONNECT_DUT_CON_WE | ((0x9 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0x9 (1001b): Connect DUT to DSP SE
        const unsigned int connectAlt     = DUT_CONNECT_DUT_CON_WE | ((0xA << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xA (1010b): Connect DUT to ALT SE
        const unsigned int connectLbSE    = DUT_CONNECT_DUT_CON_WE | ((0xB << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xB (1011b): Loopback connection SE
        const unsigned int connectDspDiff = DUT_CONNECT_DUT_CON_WE | ((0xD << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xD (1101b): Connect DUT to DSP DIFF
        const unsigned int connectLbDiff  = DUT_CONNECT_DUT_CON_WE | ((0xF << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xF (1111b): Loopback connection DIFF

        struct ConnectionStruct {
            const RegisterValues registerValues;
            const PRISM_CONNECTION newCacheValue;
            const bool extValWarning;
            ConnectionStruct(const RegisterValues registerValues, const PRISM_CONNECTION newCacheValue, const bool extValWarning) :
                registerValues(registerValues), newCacheValue(newCacheValue), extValWarning(extValWarning)
            { /* Intentionally left blank */ }
        };

        std::map<ConnectPair, ConnectionStruct> altConnectionTable =
              // Previous state = DISCONNECT                              AP    |     AN    |     BP    |    BN        newCache  extVal?
            { {ConnectPair(DISCONNECT, ALT_AP),    ConnectionStruct({connectAlt,      0    ,      0    ,     0     },    ALT_AP, false) },
              {ConnectPair(DISCONNECT, ALT_AN),    ConnectionStruct({     0    , connectAlt,      0    ,     0     },    ALT_AN, false) },
              {ConnectPair(DISCONNECT, ALT_BP),    ConnectionStruct({     0    ,      0    , connectAlt,     0     },    ALT_BP, false) },
              {ConnectPair(DISCONNECT, ALT_BN),    ConnectionStruct({     0    ,      0    ,      0    , connectAlt},    ALT_BN, false) },
              {ConnectPair(DISCONNECT, ALT_AP_AN), ConnectionStruct({connectAlt, connectAlt,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(DISCONNECT, ALT_BP_BN), ConnectionStruct({     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, false) },
              {ConnectPair(DISCONNECT, ALT_AP_BN), ConnectionStruct({connectAlt,      0    ,      0    , connectAlt}, ALT_AP_BN, false) },
              {ConnectPair(DISCONNECT, ALT_BP_AN), ConnectionStruct({     0    , connectAlt, connectAlt,     0     }, ALT_BP_AN, false) },
              // ----- Previous connection: DSP -----
              // Previous state = DSP_AP_SE                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_AP_SE, ALT_AP),     ConnectionStruct( {connectAlt,      0    ,      0    ,     0     },    ALT_AP, true) },
              {ConnectPair(DSP_AP_SE, ALT_AN),     ConnectionStruct( {disconnect, connectAlt,      0    ,     0     },    ALT_AN, true) },
              {ConnectPair(DSP_AP_SE, ALT_BP),     ConnectionStruct( {disconnect,      0    , connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(DSP_AP_SE, ALT_BN),     ConnectionStruct( {disconnect,      0    ,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_AP_SE, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt,      0    ,     0     }, ALT_AP_AN, true) },
              {ConnectPair(DSP_AP_SE, ALT_BP_BN),  ConnectionStruct( {disconnect,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_AP_SE, ALT_AP_BN),  ConnectionStruct( {connectAlt,      0    ,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_AP_SE, ALT_BP_AN),  ConnectionStruct( {disconnect, connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = DSP_AN_SE                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_AN_SE, ALT_AP),     ConnectionStruct( {connectAlt, disconnect,          0,          0},    ALT_AP, true) },
              {ConnectPair(DSP_AN_SE, ALT_AN),     ConnectionStruct( {         0, connectAlt,          0,          0},    ALT_AN, true) },
              {ConnectPair(DSP_AN_SE, ALT_BP),     ConnectionStruct( {         0, disconnect, connectAlt,          0},    ALT_BP, true) },
              {ConnectPair(DSP_AN_SE, ALT_BN),     ConnectionStruct( {         0, disconnect,          0, connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_AN_SE, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt,          0,          0}, ALT_AP_AN, true) },
              {ConnectPair(DSP_AN_SE, ALT_BP_BN),  ConnectionStruct( {         0, disconnect, connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_AN_SE, ALT_AP_BN),  ConnectionStruct( {connectAlt, disconnect,          0, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_AN_SE, ALT_BP_AN),  ConnectionStruct( {         0, connectAlt, connectAlt,          0}, ALT_BP_AN, true) },
              // Previous state = DSP_BP_SE                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_BP_SE, ALT_AP),     ConnectionStruct( {connectAlt,      0    , disconnect,     0     },    ALT_AP, true) },
              {ConnectPair(DSP_BP_SE, ALT_AN),     ConnectionStruct( {     0    , connectAlt, disconnect,     0     },    ALT_AN, true) },
              {ConnectPair(DSP_BP_SE, ALT_BP),     ConnectionStruct( {     0    ,      0    , connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(DSP_BP_SE, ALT_BN),     ConnectionStruct( {     0    ,      0    , disconnect, connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_BP_SE, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt, disconnect,     0     }, ALT_AP_AN, true) },
              {ConnectPair(DSP_BP_SE, ALT_BP_BN),  ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_BP_SE, ALT_AP_BN),  ConnectionStruct( {connectAlt,      0    , disconnect, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_BP_SE, ALT_BP_AN),  ConnectionStruct( {     0    , connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = DSP_BN_SE                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_BN_SE, ALT_AP),     ConnectionStruct( {connectAlt,      0    ,      0    , disconnect},    ALT_AP, true) },
              {ConnectPair(DSP_BN_SE, ALT_AN),     ConnectionStruct( {     0    , connectAlt,      0    , disconnect},    ALT_AN, true) },
              {ConnectPair(DSP_BN_SE, ALT_BP),     ConnectionStruct( {     0    ,      0    , connectAlt, disconnect},    ALT_BP, true) },
              {ConnectPair(DSP_BN_SE, ALT_BN),     ConnectionStruct( {     0    ,      0    ,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_BN_SE, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt,      0    , disconnect}, ALT_AP_AN, true) },
              {ConnectPair(DSP_BN_SE, ALT_BP_BN),  ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_BN_SE, ALT_AP_BN),  ConnectionStruct( {connectAlt,      0    ,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_BN_SE, ALT_BP_AN),  ConnectionStruct( {     0    , connectAlt, connectAlt, disconnect}, ALT_BP_AN, true) },
              // Previous state = DSP_A_DIFF                               AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_A_DIFF, ALT_AP),    ConnectionStruct( {connectAlt, disconnect,      0    ,     0     },    ALT_AP, true) },
              {ConnectPair(DSP_A_DIFF, ALT_AN),    ConnectionStruct( {disconnect, connectAlt,      0    ,     0     },    ALT_AN, true) },
              {ConnectPair(DSP_A_DIFF, ALT_BP),    ConnectionStruct( {disconnect, disconnect, connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(DSP_A_DIFF, ALT_BN),    ConnectionStruct( {disconnect, disconnect,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_A_DIFF, ALT_AP_AN), ConnectionStruct( {connectAlt, connectAlt,      0    ,     0     }, ALT_AP_AN, true) },
              {ConnectPair(DSP_A_DIFF, ALT_BP_BN), ConnectionStruct( {disconnect, disconnect, connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_A_DIFF, ALT_AP_BN), ConnectionStruct( {connectAlt, disconnect,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_A_DIFF, ALT_BP_AN), ConnectionStruct( {disconnect, connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = DSP_B_DIFF                               AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(DSP_B_DIFF, ALT_AP),    ConnectionStruct( {connectAlt,      0    , disconnect, disconnect},    ALT_AP, true) },
              {ConnectPair(DSP_B_DIFF, ALT_AN),    ConnectionStruct( {     0    , connectAlt, disconnect, disconnect},    ALT_AN, true) },
              {ConnectPair(DSP_B_DIFF, ALT_BP),    ConnectionStruct( {     0    ,      0    , connectAlt, disconnect},    ALT_BP, true) },
              {ConnectPair(DSP_B_DIFF, ALT_BN),    ConnectionStruct( {     0    ,      0    , disconnect, connectAlt},    ALT_BN, true) },
              {ConnectPair(DSP_B_DIFF, ALT_AP_AN), ConnectionStruct( {connectAlt, connectAlt, disconnect, disconnect}, ALT_AP_AN, true) },
              {ConnectPair(DSP_B_DIFF, ALT_BP_BN), ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(DSP_B_DIFF, ALT_AP_BN), ConnectionStruct( {connectAlt,      0    , disconnect, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(DSP_B_DIFF, ALT_BP_AN), ConnectionStruct( {     0    , connectAlt, connectAlt, disconnect}, ALT_BP_AN, true) },
              // ----- Previous connection: Loopback -----
              // Previous state = LB_AP_SE                                 AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_AP_SE, ALT_AP),      ConnectionStruct( {connectAlt,      0    ,      0    ,     0     },    ALT_AP, true) },
              {ConnectPair(LB_AP_SE, ALT_AN),      ConnectionStruct( {disconnect, connectAlt,      0    ,     0     },    ALT_AN, true) },
              {ConnectPair(LB_AP_SE, ALT_BP),      ConnectionStruct( {disconnect,      0    , connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(LB_AP_SE, ALT_BN),      ConnectionStruct( {disconnect,      0    ,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_AP_SE, ALT_AP_AN),   ConnectionStruct( {connectAlt, connectAlt,      0    ,     0     }, ALT_AP_AN, true) },
              {ConnectPair(LB_AP_SE, ALT_BP_BN),   ConnectionStruct( {disconnect,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_AP_SE, ALT_AP_BN),   ConnectionStruct( {connectAlt,      0    ,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_AP_SE, ALT_BP_AN),   ConnectionStruct( {disconnect, connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = LB_AN_SE                                 AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_AN_SE, ALT_AP),      ConnectionStruct( {connectAlt, disconnect,          0,          0},    ALT_AP, true) },
              {ConnectPair(LB_AN_SE, ALT_AN),      ConnectionStruct( {         0, connectAlt,          0,          0},    ALT_AN, true) },
              {ConnectPair(LB_AN_SE, ALT_BP),      ConnectionStruct( {         0, disconnect, connectAlt,          0},    ALT_BP, true) },
              {ConnectPair(LB_AN_SE, ALT_BN),      ConnectionStruct( {         0, disconnect,          0, connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_AN_SE, ALT_AP_AN),   ConnectionStruct( {connectAlt, connectAlt,          0,          0}, ALT_AP_AN, true) },
              {ConnectPair(LB_AN_SE, ALT_BP_BN),   ConnectionStruct( {         0, disconnect, connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_AN_SE, ALT_AP_BN),   ConnectionStruct( {connectAlt, disconnect,          0, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_AN_SE, ALT_BP_AN),   ConnectionStruct( {         0, connectAlt, connectAlt,          0}, ALT_BP_AN, true) },
              // Previous state = LB_BP_SE                                 AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_BP_SE, ALT_AP),      ConnectionStruct( {connectAlt,      0    , disconnect,     0     },    ALT_AP, true) },
              {ConnectPair(LB_BP_SE, ALT_AN),      ConnectionStruct( {     0    , connectAlt, disconnect,     0     },    ALT_AN, true) },
              {ConnectPair(LB_BP_SE, ALT_BP),      ConnectionStruct( {     0    ,      0    , connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(LB_BP_SE, ALT_BN),      ConnectionStruct( {     0    ,      0    , disconnect, connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_BP_SE, ALT_AP_AN),   ConnectionStruct( {connectAlt, connectAlt, disconnect,     0     }, ALT_AP_AN, true) },
              {ConnectPair(LB_BP_SE, ALT_BP_BN),   ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_BP_SE, ALT_AP_BN),   ConnectionStruct( {connectAlt,      0    , disconnect, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_BP_SE, ALT_BP_AN),   ConnectionStruct( {     0    , connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = LB_BN_SE                                 AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_BN_SE, ALT_AP),      ConnectionStruct( {connectAlt,      0    ,      0    , disconnect},    ALT_AP, true) },
              {ConnectPair(LB_BN_SE, ALT_AN),      ConnectionStruct( {     0    , connectAlt,      0    , disconnect},    ALT_AN, true) },
              {ConnectPair(LB_BN_SE, ALT_BP),      ConnectionStruct( {     0    ,      0    , connectAlt, disconnect},    ALT_BP, true) },
              {ConnectPair(LB_BN_SE, ALT_BN),      ConnectionStruct( {     0    ,      0    ,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_BN_SE, ALT_AP_AN),   ConnectionStruct( {connectAlt, connectAlt,      0    , disconnect}, ALT_AP_AN, true) },
              {ConnectPair(LB_BN_SE, ALT_BP_BN),   ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_BN_SE, ALT_AP_BN),   ConnectionStruct( {connectAlt,      0    ,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_BN_SE, ALT_BP_AN),   ConnectionStruct( {     0    , connectAlt, connectAlt, disconnect}, ALT_BP_AN, true) },
              // Previous state = LB_A_DIFF                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_A_DIFF, ALT_AP),     ConnectionStruct( {connectAlt, disconnect,      0    ,     0     },    ALT_AP, true) },
              {ConnectPair(LB_A_DIFF, ALT_AN),     ConnectionStruct( {disconnect, connectAlt,      0    ,     0     },    ALT_AN, true) },
              {ConnectPair(LB_A_DIFF, ALT_BP),     ConnectionStruct( {disconnect, disconnect, connectAlt,     0     },    ALT_BP, true) },
              {ConnectPair(LB_A_DIFF, ALT_BN),     ConnectionStruct( {disconnect, disconnect,      0    , connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_A_DIFF, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt,      0    ,     0     }, ALT_AP_AN, true) },
              {ConnectPair(LB_A_DIFF, ALT_BP_BN),  ConnectionStruct( {disconnect, disconnect, connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_A_DIFF, ALT_AP_BN),  ConnectionStruct( {connectAlt, disconnect,      0    , connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_A_DIFF, ALT_BP_AN),  ConnectionStruct( {disconnect, connectAlt, connectAlt,     0     }, ALT_BP_AN, true) },
              // Previous state = LB_B_DIFF                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(LB_B_DIFF, ALT_AP),     ConnectionStruct( {connectAlt,      0    , disconnect, disconnect},    ALT_AP, true) },
              {ConnectPair(LB_B_DIFF, ALT_AN),     ConnectionStruct( {     0    , connectAlt, disconnect, disconnect},    ALT_AN, true) },
              {ConnectPair(LB_B_DIFF, ALT_BP),     ConnectionStruct( {     0    ,      0    , connectAlt, disconnect},    ALT_BP, true) },
              {ConnectPair(LB_B_DIFF, ALT_BN),     ConnectionStruct( {     0    ,      0    , disconnect, connectAlt},    ALT_BN, true) },
              {ConnectPair(LB_B_DIFF, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt, disconnect, disconnect}, ALT_AP_AN, true) },
              {ConnectPair(LB_B_DIFF, ALT_BP_BN),  ConnectionStruct( {     0    ,      0    , connectAlt, connectAlt}, ALT_BP_BN, true) },
              {ConnectPair(LB_B_DIFF, ALT_AP_BN),  ConnectionStruct( {connectAlt,      0    , disconnect, connectAlt}, ALT_AP_BN, true) },
              {ConnectPair(LB_B_DIFF, ALT_BP_AN),  ConnectionStruct( {     0    , connectAlt, connectAlt, disconnect}, ALT_BP_AN, true) },
              // ----- Previous connection: ALT -----
              // Previous state = ALT_AP                                   AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_AP, ALT_AP),        ConnectionStruct( {     0    ,      0    ,      0    ,     0     },    ALT_AP, false) },
              {ConnectPair(ALT_AP, ALT_AN),        ConnectionStruct( {     0    , connectAlt,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AP, ALT_BP),        ConnectionStruct( {disconnect,      0    , connectAlt,     0     },    ALT_BP,  true) },
              {ConnectPair(ALT_AP, ALT_BN),        ConnectionStruct( {     0    ,      0    ,      0    , connectAlt}, ALT_AP_BN, false) },
              {ConnectPair(ALT_AP, ALT_AP_AN),     ConnectionStruct( {     0    , connectAlt,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AP, ALT_BP_BN),     ConnectionStruct( {disconnect,      0    , connectAlt, connectAlt}, ALT_BP_BN,  true) },
              {ConnectPair(ALT_AP, ALT_AP_BN),     ConnectionStruct( {     0    ,      0    ,      0    , connectAlt}, ALT_AP_BN, false) },
              {ConnectPair(ALT_AP, ALT_BP_AN),     ConnectionStruct( {disconnect, connectAlt, connectAlt,     0     }, ALT_BP_AN,  true) },
              // Previous state = ALT_AN                                   AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_AN, ALT_AP),        ConnectionStruct( {connectAlt,      0    ,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AN, ALT_AN),        ConnectionStruct( {     0    ,      0    ,      0    ,     0     },    ALT_AN, false) },
              {ConnectPair(ALT_AN, ALT_BP),        ConnectionStruct( {     0    ,      0    , connectAlt,     0     }, ALT_BP_AN, false) },
              {ConnectPair(ALT_AN, ALT_BN),        ConnectionStruct( {     0    , disconnect,      0    , connectAlt},    ALT_BN,  true) },
              {ConnectPair(ALT_AN, ALT_AP_AN),     ConnectionStruct( {connectAlt,      0    ,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AN, ALT_BP_BN),     ConnectionStruct( {     0    , disconnect, connectAlt, connectAlt}, ALT_BP_BN,  true) },
              {ConnectPair(ALT_AN, ALT_AP_BN),     ConnectionStruct( {connectAlt, disconnect,      0    , connectAlt}, ALT_AP_BN,  true) },
              {ConnectPair(ALT_AN, ALT_BP_AN),     ConnectionStruct( {     0    ,      0    , connectAlt,     0     }, ALT_BP_AN, false) },
              // Previous state = ALT_BP                                   AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_BP, ALT_AP),        ConnectionStruct( {connectAlt,      0    , disconnect,     0     },    ALT_AP,  true) },
              {ConnectPair(ALT_BP, ALT_AN),        ConnectionStruct( {     0    , connectAlt,      0    ,     0     }, ALT_BP_AN, false) },
              {ConnectPair(ALT_BP, ALT_BP),        ConnectionStruct( {     0    ,      0    ,      0    ,     0     },    ALT_BP, false) },
              {ConnectPair(ALT_BP, ALT_BN),        ConnectionStruct( {     0    ,      0    ,      0    , connectAlt}, ALT_BP_BN, false) },
              {ConnectPair(ALT_BP, ALT_AP_AN),     ConnectionStruct( {connectAlt, connectAlt, disconnect,     0     }, ALT_AP_AN,  true) },
              {ConnectPair(ALT_BP, ALT_BP_BN),     ConnectionStruct( {     0    ,      0    ,      0    , connectAlt}, ALT_BP_BN, false) },
              {ConnectPair(ALT_BP, ALT_AP_BN),     ConnectionStruct( {connectAlt,      0    , disconnect, connectAlt}, ALT_AP_BN,  true) },
              {ConnectPair(ALT_BP, ALT_BP_AN),     ConnectionStruct( {     0    , connectAlt,      0    ,     0     }, ALT_BP_AN, false) },
              // Previous state = ALT_BN                                   AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_BN, ALT_AP),        ConnectionStruct( {connectAlt,      0    ,      0    ,     0     }, ALT_AP_BN, false) },
              {ConnectPair(ALT_BN, ALT_AN),        ConnectionStruct( {     0    , connectAlt,      0    , disconnect},    ALT_AN,  true) },
              {ConnectPair(ALT_BN, ALT_BP),        ConnectionStruct( {     0    ,      0    , connectAlt,     0     }, ALT_BP_BN, false) },
              {ConnectPair(ALT_BN, ALT_BN),        ConnectionStruct( {     0    ,      0    ,      0    ,     0     },    ALT_BN, false) },
              {ConnectPair(ALT_BN, ALT_AP_AN),     ConnectionStruct( {connectAlt, connectAlt,      0    , disconnect}, ALT_AP_AN,  true) },
              {ConnectPair(ALT_BN, ALT_BP_BN),     ConnectionStruct( {     0    ,      0    , connectAlt,     0     }, ALT_BP_BN, false) },
              {ConnectPair(ALT_BN, ALT_AP_BN),     ConnectionStruct( {connectAlt,      0    ,      0    ,     0     }, ALT_AP_BN, false) },
              {ConnectPair(ALT_BN, ALT_BP_AN),     ConnectionStruct( {     0    , connectAlt, connectAlt, disconnect}, ALT_BP_AN,  true) },
              // Previous state = ALT_AP_AN                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_AP_AN, ALT_AP),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AP_AN, ALT_AN),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AP_AN, ALT_BP),     ConnectionStruct( {disconnect,      0    , connectAlt,     0     }, ALT_BP_AN,  true) },
              {ConnectPair(ALT_AP_AN, ALT_BN),     ConnectionStruct( {     0    , disconnect,      0    , connectAlt}, ALT_AP_BN,  true) },
              {ConnectPair(ALT_AP_AN, ALT_AP_AN),  ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_AN, false) },
              {ConnectPair(ALT_AP_AN, ALT_BP_BN),  ConnectionStruct( {disconnect, disconnect, connectAlt, connectAlt}, ALT_BP_BN,  true) },
              {ConnectPair(ALT_AP_AN, ALT_AP_BN),  ConnectionStruct( {     0    , disconnect,      0    , connectAlt}, ALT_AP_BN,  true) },
              {ConnectPair(ALT_AP_AN, ALT_BP_AN),  ConnectionStruct( {disconnect,      0    , connectAlt,     0     }, ALT_BP_AN,  true) },
              // Previous state = ALT_BP_BN                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_BP_BN, ALT_AP),     ConnectionStruct( {connectAlt,      0    , disconnect,     0     }, ALT_AP_BN,  true) },
              {ConnectPair(ALT_BP_BN, ALT_AN),     ConnectionStruct( {     0    , connectAlt,      0    , disconnect}, ALT_BP_AN,  true) },
              {ConnectPair(ALT_BP_BN, ALT_BP),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_BP_BN, false) },
              {ConnectPair(ALT_BP_BN, ALT_BN),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_BP_BN, false) },
              {ConnectPair(ALT_BP_BN, ALT_AP_AN),  ConnectionStruct( {connectAlt, connectAlt, disconnect, disconnect}, ALT_AP_AN,  true) },
              {ConnectPair(ALT_BP_BN, ALT_BP_BN),  ConnectionStruct( {     0    ,      0    ,      0    ,      0    }, ALT_BP_BN, false) },
              {ConnectPair(ALT_BP_BN, ALT_AP_BN),  ConnectionStruct( {connectAlt,      0    , disconnect,      0    }, ALT_AP_BN,  true) },
              {ConnectPair(ALT_BP_BN, ALT_BP_AN),  ConnectionStruct( {     0    , connectAlt,      0    , disconnect}, ALT_BP_AN,  true) },
              // Previous state = ALT_AP_BN                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_AP_BN, ALT_AP),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_BN, false) },
              {ConnectPair(ALT_AP_BN, ALT_AN),     ConnectionStruct( {     0    , connectAlt,      0    , disconnect}, ALT_AP_AN,  true) },
              {ConnectPair(ALT_AP_BN, ALT_BP),     ConnectionStruct( {disconnect,      0    , connectAlt,     0     }, ALT_BP_BN,  true) },
              {ConnectPair(ALT_AP_BN, ALT_BN),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_BN, false) },
              {ConnectPair(ALT_AP_BN, ALT_AP_AN),  ConnectionStruct( {     0    , connectAlt,      0    , disconnect}, ALT_AP_AN,  true) },
              {ConnectPair(ALT_AP_BN, ALT_BP_BN),  ConnectionStruct( {disconnect,      0    , disconnect,     0     }, ALT_BP_BN,  true) },
              {ConnectPair(ALT_AP_BN, ALT_AP_BN),  ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_AP_BN, false) },
              {ConnectPair(ALT_AP_BN, ALT_BP_AN),  ConnectionStruct( {disconnect, connectAlt, connectAlt, disconnect}, ALT_BP_AN,  true) },
              // Previous state = ALT_BP_AN                                AP    |     AN    |     BP    |    BN        newCache  extVal?
              {ConnectPair(ALT_BP_AN, ALT_AP),     ConnectionStruct( {connectAlt,      0    , disconnect,     0     }, ALT_AP_AN,  true) },
              {ConnectPair(ALT_BP_AN, ALT_AN),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_BP_AN, false) },
              {ConnectPair(ALT_BP_AN, ALT_BP),     ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_BP_AN, false) },
              {ConnectPair(ALT_BP_AN, ALT_BN),     ConnectionStruct( {     0    , disconnect,      0    , connectAlt}, ALT_BP_BN,  true) },
              {ConnectPair(ALT_BP_AN, ALT_AP_AN),  ConnectionStruct( {connectAlt,      0    , disconnect,     0     }, ALT_AP_AN,  true) },
              {ConnectPair(ALT_BP_AN, ALT_BP_BN),  ConnectionStruct( {     0    , disconnect,      0    , connectAlt}, ALT_BP_BN,  true) },
              {ConnectPair(ALT_BP_AN, ALT_AP_BN),  ConnectionStruct( {connectAlt, disconnect, disconnect, connectAlt}, ALT_AP_BN,  true) },
              {ConnectPair(ALT_BP_AN, ALT_BP_AN),  ConnectionStruct( {     0    ,      0    ,      0    ,     0     }, ALT_BP_AN, false) }
            };

        PRISM_CONNECTION const unused = DISCONNECT;
        std::map<ConnectPair, ConnectionStruct> dspConnectionTable =
              // Previous state = DISCONNECT                                  AP      |      AN       |      BP      |      BN          unused  extVal?
            { {ConnectPair(DISCONNECT, DSP_AP_SE),  ConnectionStruct( { connectDspSE ,       0       ,       0       ,      0        }, unused, false) },
              {ConnectPair(DISCONNECT, DSP_AN_SE),  ConnectionStruct( {       0      ,  connectDspSE ,       0       ,      0        }, unused, false) },
              {ConnectPair(DISCONNECT, DSP_BP_SE),  ConnectionStruct( {       0      ,       0       ,  connectDspSE ,      0        }, unused, false) },
              {ConnectPair(DISCONNECT, DSP_BN_SE),  ConnectionStruct( {       0      ,       0       ,       0       ,  connectDspSE }, unused, false) },
              {ConnectPair(DISCONNECT, DSP_A_DIFF), ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused, false) },
              {ConnectPair(DISCONNECT, DSP_B_DIFF), ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused, false) },
              // Previous state = DSP_AP_SE                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(DSP_AP_SE, DSP_AP_SE),   ConnectionStruct( {       0      ,       0       ,       0       ,      0        }, unused, false) },
              {ConnectPair(DSP_AP_SE, DSP_AN_SE),   ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(DSP_AP_SE, DSP_BP_SE),   ConnectionStruct( {  disconnect  ,       0       ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(DSP_AP_SE, DSP_BN_SE),   ConnectionStruct( {  disconnect  ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(DSP_AP_SE, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(DSP_AP_SE, DSP_B_DIFF),  ConnectionStruct( {  disconnect  ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = DSP_AN_SE                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(DSP_AN_SE, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,      0        }, unused,  true) },
              {ConnectPair(DSP_AN_SE, DSP_AN_SE),   ConnectionStruct( {       0      ,       0       ,       0       ,      0        }, unused, false) },
              {ConnectPair(DSP_AN_SE, DSP_BP_SE),   ConnectionStruct( {       0      ,   disconnect  ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(DSP_AN_SE, DSP_BN_SE),   ConnectionStruct( {       0      ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(DSP_AN_SE, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(DSP_AN_SE, DSP_B_DIFF),  ConnectionStruct( {       0      ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = DSP_BP_SE                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(DSP_BP_SE, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(DSP_BP_SE, DSP_AN_SE),   ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(DSP_BP_SE, DSP_BP_SE),   ConnectionStruct( {       0      ,       0       ,       0       ,      0        }, unused, false) },
              {ConnectPair(DSP_BP_SE, DSP_BN_SE),   ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(DSP_BP_SE, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(DSP_BP_SE, DSP_B_DIFF),  ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = DSP_BN_SE                                   AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(DSP_BN_SE, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,       0       ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_BN_SE, DSP_AN_SE),   ConnectionStruct( {       0      ,  connectDspSE ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_BN_SE, DSP_BP_SE),   ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_BN_SE, DSP_BN_SE),   ConnectionStruct( {       0      ,       0       ,       0       ,       0       }, unused, false) },
              {ConnectPair(DSP_BN_SE, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_BN_SE, DSP_B_DIFF),  ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = DSP_A_DIFF                                  AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(DSP_A_DIFF, DSP_AP_SE),  ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,       0       }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, DSP_AN_SE),  ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,       0       }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, DSP_BP_SE),  ConnectionStruct( {  disconnect  ,   disconnect  ,  connectDspSE ,       0       }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, DSP_BN_SE),  ConnectionStruct( {  disconnect  ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, DSP_A_DIFF), ConnectionStruct( {       0      ,       0       ,       0       ,       0       }, unused, false) },
              {ConnectPair(DSP_A_DIFF, DSP_B_DIFF), ConnectionStruct( {  disconnect  ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = DSP_B_DIFF                                  AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(DSP_B_DIFF, DSP_AP_SE),  ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, DSP_AN_SE),  ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, DSP_BP_SE),  ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, DSP_BN_SE),  ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, DSP_A_DIFF), ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, DSP_B_DIFF), ConnectionStruct( {       0      ,       0       ,       0       ,       0       }, unused, false) },
              // Previous state = LB_AP_SE                                    AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(LB_AP_SE, DSP_AP_SE),    ConnectionStruct( { connectDspSE ,       0       ,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AP_SE, DSP_AN_SE),    ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AP_SE, DSP_BP_SE),    ConnectionStruct( {  disconnect  ,       0       ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(LB_AP_SE, DSP_BN_SE),    ConnectionStruct( {  disconnect  ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_AP_SE, DSP_A_DIFF),   ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AP_SE, DSP_B_DIFF),   ConnectionStruct( {  disconnect  ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = LB_AN_SE                                    AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(LB_AN_SE, DSP_AP_SE),    ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AN_SE, DSP_AN_SE),    ConnectionStruct( {       0      ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AN_SE, DSP_BP_SE),    ConnectionStruct( {       0      ,   disconnect  ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(LB_AN_SE, DSP_BN_SE),    ConnectionStruct( {       0      ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_AN_SE, DSP_A_DIFF),   ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(LB_AN_SE, DSP_B_DIFF),   ConnectionStruct( {       0      ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = LB_BP_SE                                    AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(LB_BP_SE, DSP_AP_SE),    ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(LB_BP_SE, DSP_AN_SE),    ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(LB_BP_SE, DSP_BP_SE),    ConnectionStruct( {       0      ,       0       ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(LB_BP_SE, DSP_BN_SE),    ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_BP_SE, DSP_A_DIFF),   ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(LB_BP_SE, DSP_B_DIFF),   ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = LB_BN_SE                                    AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(LB_BN_SE, DSP_AP_SE),    ConnectionStruct( { connectDspSE ,       0       ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_BN_SE, DSP_AN_SE),    ConnectionStruct( {       0      ,  connectDspSE ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_BN_SE, DSP_BP_SE),    ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_BN_SE, DSP_BN_SE),    ConnectionStruct( {       0      ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_BN_SE, DSP_A_DIFF),   ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_BN_SE, DSP_B_DIFF),   ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = LB_A_DIFF                                   AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(LB_A_DIFF, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,       0       }, unused,  true) },
              {ConnectPair(LB_A_DIFF, DSP_AN_SE),   ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,       0       }, unused,  true) },
              {ConnectPair(LB_A_DIFF, DSP_BP_SE),   ConnectionStruct( {  disconnect  ,   disconnect  ,  connectDspSE ,       0       }, unused,  true) },
              {ConnectPair(LB_A_DIFF, DSP_BN_SE),   ConnectionStruct( {  disconnect  ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_A_DIFF, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,       0       }, unused,  true) },
              {ConnectPair(LB_A_DIFF, DSP_B_DIFF),  ConnectionStruct( {  disconnect  ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = LB_B_DIFF                                   AP      |      AN       |      BP      |       BN         unused  extVal?
              {ConnectPair(LB_B_DIFF, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_B_DIFF, DSP_AN_SE),   ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_B_DIFF, DSP_BP_SE),   ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_B_DIFF, DSP_BN_SE),   ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(LB_B_DIFF, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(LB_B_DIFF, DSP_B_DIFF),  ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_AP                                      AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_AP, DSP_AP_SE),      ConnectionStruct( { connectDspSE ,       0       ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP, DSP_AN_SE),      ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP, DSP_BP_SE),      ConnectionStruct( {  disconnect  ,       0       ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP, DSP_BN_SE),      ConnectionStruct( {  disconnect  ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_AP, DSP_A_DIFF),     ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP, DSP_B_DIFF),     ConnectionStruct( {  disconnect  ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_AN                                      AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_AN, DSP_AP_SE),      ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AN, DSP_AN_SE),      ConnectionStruct( {       0      ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AN, DSP_BP_SE),      ConnectionStruct( {       0      ,   disconnect  ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(ALT_AN, DSP_BN_SE),      ConnectionStruct( {       0      ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_AN, DSP_A_DIFF),     ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AN, DSP_B_DIFF),     ConnectionStruct( {       0      ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_BP                                      AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_BP, DSP_AP_SE),      ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP, DSP_AN_SE),      ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP, DSP_BP_SE),      ConnectionStruct( {       0      ,       0       ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP, DSP_BN_SE),      ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_BP, DSP_A_DIFF),     ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP, DSP_B_DIFF),     ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_BN                                      AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_BN, DSP_AP_SE),      ConnectionStruct( { connectDspSE ,       0       ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BN, DSP_AN_SE),      ConnectionStruct( {       0      ,  connectDspSE ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BN, DSP_BP_SE),      ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BN, DSP_BN_SE),      ConnectionStruct( {       0      ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_BN, DSP_A_DIFF),     ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BN, DSP_B_DIFF),     ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_AP_AN                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_AP_AN, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,   disconnect  ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP_AN, DSP_AN_SE),   ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP_AN, DSP_BP_SE),   ConnectionStruct( {  disconnect  ,   disconnect  ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP_AN, DSP_BN_SE),   ConnectionStruct( {  disconnect  ,   disconnect  ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_AP_AN, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,      0        }, unused,  true) },
              {ConnectPair(ALT_AP_AN, DSP_B_DIFF),  ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_BP_BN                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_BP_BN, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,       0       ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BP_BN, DSP_AN_SE),   ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BP_BN, DSP_BP_SE),   ConnectionStruct( {       0      ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BP_BN, DSP_BN_SE),   ConnectionStruct( {       0      ,       0       ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_BP_BN, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_BP_BN, DSP_B_DIFF),  ConnectionStruct( {       0      ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_AP_BN                                   AP      |      AN       |      BP      |      BN          unused  extVal?
              {ConnectPair(ALT_AP_BN, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,       0       ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_AP_BN, DSP_AN_SE),   ConnectionStruct( {  disconnect  ,  connectDspSE ,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_AP_BN, DSP_BP_SE),   ConnectionStruct( {  disconnect  ,       0       ,  connectDspSE ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_AP_BN, DSP_BN_SE),   ConnectionStruct( {  disconnect  ,       0       ,       0       ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_AP_BN, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,       0       ,   disconnect  }, unused,  true) },
              {ConnectPair(ALT_AP_BN, DSP_B_DIFF),  ConnectionStruct( {  disconnect  ,       0       , connectDspDiff, connectDspDiff}, unused,  true) },
              // Previous state = ALT_BP_AN                                   AP      |      AN       |      BP      |      BN          unused   extVal?
              {ConnectPair(ALT_BP_AN, DSP_AP_SE),   ConnectionStruct( { connectDspSE ,   disconnect  ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP_AN, DSP_AN_SE),   ConnectionStruct( {       0      ,  connectDspSE ,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP_AN, DSP_BP_SE),   ConnectionStruct( {       0      ,   disconnect  ,  connectDspSE ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP_AN, DSP_BN_SE),   ConnectionStruct( {       0      ,   disconnect  ,   disconnect  ,  connectDspSE }, unused,  true) },
              {ConnectPair(ALT_BP_AN, DSP_A_DIFF),  ConnectionStruct( {connectDspDiff, connectDspDiff,   disconnect  ,      0        }, unused,  true) },
              {ConnectPair(ALT_BP_AN, DSP_B_DIFF),  ConnectionStruct( {       0      ,   disconnect  , connectDspDiff, connectDspDiff}, unused,  true) }
            };

        std::map<ConnectPair, ConnectionStruct> lbConnectionTable =
              // Previous state = DISCONNECT                               AP      |      AN       |      BP      |      BN        unused  extVal?
            { {ConnectPair(DISCONNECT, LB_AP_SE),  ConnectionStruct( { connectLbSE ,       0      ,       0      ,      0       }, unused, false) },
              {ConnectPair(DISCONNECT, LB_AN_SE),  ConnectionStruct( {       0     ,  connectLbSE ,       0      ,      0       }, unused, false) },
              {ConnectPair(DISCONNECT, LB_BP_SE),  ConnectionStruct( {       0     ,       0      ,  connectLbSE ,      0       }, unused, false) },
              {ConnectPair(DISCONNECT, LB_BN_SE),  ConnectionStruct( {       0     ,       0      ,       0      ,  connectLbSE }, unused, false) },
              {ConnectPair(DISCONNECT, LB_A_DIFF), ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused, false) },
              {ConnectPair(DISCONNECT, LB_B_DIFF), ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused, false) },
              // Previous state = DSP_AP_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(DSP_AP_SE, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AP_SE, LB_AN_SE),   ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AP_SE, LB_BP_SE),   ConnectionStruct( {  disconnect ,       0      ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(DSP_AP_SE, LB_BN_SE),   ConnectionStruct( {  disconnect ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_AP_SE, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AP_SE, LB_B_DIFF),  ConnectionStruct( {  disconnect ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = DSP_AN_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(DSP_AN_SE, LB_AP_SE),   ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AN_SE, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AN_SE, LB_BP_SE),   ConnectionStruct( {       0     ,   disconnect ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(DSP_AN_SE, LB_BN_SE),   ConnectionStruct( {       0     ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_AN_SE, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(DSP_AN_SE, LB_B_DIFF),  ConnectionStruct( {       0     ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = DSP_BP_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(DSP_BP_SE, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(DSP_BP_SE, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(DSP_BP_SE, LB_BP_SE),   ConnectionStruct( {       0     ,       0      ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(DSP_BP_SE, LB_BN_SE),   ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_BP_SE, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(DSP_BP_SE, LB_B_DIFF),  ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = DSP_BN_SE                                AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(DSP_BN_SE, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_BN_SE, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_BN_SE, LB_BP_SE),   ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_BN_SE, LB_BN_SE),   ConnectionStruct( {       0     ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_BN_SE, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_BN_SE, LB_B_DIFF),  ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = DSP_A_DIFF                               AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(DSP_A_DIFF, LB_AP_SE),  ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,       0      }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, LB_AN_SE),  ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,       0      }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, LB_BP_SE),  ConnectionStruct( {  disconnect ,   disconnect ,  connectLbSE ,       0      }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, LB_BN_SE),  ConnectionStruct( {  disconnect ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, LB_A_DIFF), ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,       0      }, unused,  true) },
              {ConnectPair(DSP_A_DIFF, LB_B_DIFF), ConnectionStruct( {  disconnect ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = DSP_B_DIFF                               AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(DSP_B_DIFF, LB_AP_SE),  ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, LB_AN_SE),  ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, LB_BP_SE),  ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, LB_BN_SE),  ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, LB_A_DIFF), ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(DSP_B_DIFF, LB_B_DIFF), ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_AP_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(LB_AP_SE, LB_AP_SE),    ConnectionStruct( {       0     ,       0      ,       0      ,      0       }, unused, false) },
              {ConnectPair(LB_AP_SE, LB_AN_SE),    ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(LB_AP_SE, LB_BP_SE),    ConnectionStruct( {  disconnect ,       0      ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(LB_AP_SE, LB_BN_SE),    ConnectionStruct( {  disconnect ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(LB_AP_SE, LB_A_DIFF),   ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(LB_AP_SE, LB_B_DIFF),   ConnectionStruct( {  disconnect ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_AN_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(LB_AN_SE, LB_AP_SE),    ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,      0       }, unused,  true) },
              {ConnectPair(LB_AN_SE, LB_AN_SE),    ConnectionStruct( {       0     ,       0      ,       0      ,      0       }, unused, false) },
              {ConnectPair(LB_AN_SE, LB_BP_SE),    ConnectionStruct( {       0     ,   disconnect ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(LB_AN_SE, LB_BN_SE),    ConnectionStruct( {       0     ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(LB_AN_SE, LB_A_DIFF),   ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(LB_AN_SE, LB_B_DIFF),   ConnectionStruct( {       0     ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_BP_SE                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(LB_BP_SE, LB_AP_SE),    ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(LB_BP_SE, LB_AN_SE),    ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(LB_BP_SE, LB_BP_SE),    ConnectionStruct( {       0     ,       0      ,       0      ,      0       }, unused, false) },
              {ConnectPair(LB_BP_SE, LB_BN_SE),    ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(LB_BP_SE, LB_A_DIFF),   ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(LB_BP_SE, LB_B_DIFF),   ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_BN_SE                                AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(LB_BN_SE, LB_AP_SE),    ConnectionStruct( { connectLbSE ,       0      ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(LB_BN_SE, LB_AN_SE),    ConnectionStruct( {       0     ,  connectLbSE ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(LB_BN_SE, LB_BP_SE),    ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(LB_BN_SE, LB_BN_SE),    ConnectionStruct( {       0     ,       0      ,       0      ,       0      }, unused, false) },
              {ConnectPair(LB_BN_SE, LB_A_DIFF),   ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(LB_BN_SE, LB_B_DIFF),   ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_A_DIFF                               AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(LB_A_DIFF, LB_AP_SE),   ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,       0      }, unused,  true) },
              {ConnectPair(LB_A_DIFF, LB_AN_SE),   ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,       0      }, unused,  true) },
              {ConnectPair(LB_A_DIFF, LB_BP_SE),   ConnectionStruct( {  disconnect ,   disconnect ,  connectLbSE ,       0      }, unused,  true) },
              {ConnectPair(LB_A_DIFF, LB_BN_SE),   ConnectionStruct( {  disconnect ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(LB_A_DIFF, LB_A_DIFF),  ConnectionStruct( {       0     ,       0      ,       0      ,       0      }, unused, false) },
              {ConnectPair(LB_A_DIFF, LB_B_DIFF),  ConnectionStruct( {  disconnect ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = LB_B_DIFF                               AP      |      AN       |      BP      |       BN        unused  extVal?
              {ConnectPair(LB_B_DIFF, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(LB_B_DIFF, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(LB_B_DIFF, LB_BP_SE),   ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(LB_B_DIFF, LB_BN_SE),   ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(LB_B_DIFF, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(LB_B_DIFF, LB_B_DIFF),  ConnectionStruct( {       0     ,       0      ,       0      ,       0      }, unused, false) },
              // Previous state = ALT_AP                                   AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_AP, LB_AP_SE),      ConnectionStruct( { connectLbSE ,       0      ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP, LB_AN_SE),      ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP, LB_BP_SE),      ConnectionStruct( {  disconnect ,       0      ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP, LB_BN_SE),      ConnectionStruct( {  disconnect ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_AP, LB_A_DIFF),     ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP, LB_B_DIFF),     ConnectionStruct( {  disconnect ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_AN                                   AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_AN, LB_AP_SE),      ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AN, LB_AN_SE),      ConnectionStruct( {       0     ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AN, LB_BP_SE),      ConnectionStruct( {       0     ,   disconnect ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(ALT_AN, LB_BN_SE),      ConnectionStruct( {       0     ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_AN, LB_A_DIFF),     ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AN, LB_B_DIFF),     ConnectionStruct( {       0     ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_BP                                   AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_BP, LB_AP_SE),      ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP, LB_AN_SE),      ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP, LB_BP_SE),      ConnectionStruct( {       0     ,       0      ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP, LB_BN_SE),      ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_BP, LB_A_DIFF),     ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP, LB_B_DIFF),     ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_BN                                   AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_BN, LB_AP_SE),      ConnectionStruct( { connectLbSE ,       0      ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BN, LB_AN_SE),      ConnectionStruct( {       0     ,  connectLbSE ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BN, LB_BP_SE),      ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BN, LB_BN_SE),      ConnectionStruct( {       0     ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_BN, LB_A_DIFF),     ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BN, LB_B_DIFF),     ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_AP_AN                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_AP_AN, LB_AP_SE),   ConnectionStruct( { connectLbSE ,   disconnect ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP_AN, LB_AN_SE),   ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP_AN, LB_BP_SE),   ConnectionStruct( {  disconnect ,   disconnect ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP_AN, LB_BN_SE),   ConnectionStruct( {  disconnect ,   disconnect ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_AP_AN, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,      0       }, unused,  true) },
              {ConnectPair(ALT_AP_AN, LB_B_DIFF),  ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_BP_BN                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_BP_BN, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BP_BN, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BP_BN, LB_BP_SE),   ConnectionStruct( {       0     ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BP_BN, LB_BN_SE),   ConnectionStruct( {       0     ,       0      ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_BP_BN, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_BP_BN, LB_B_DIFF),  ConnectionStruct( {       0     ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_AP_BN                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_AP_BN, LB_AP_SE),   ConnectionStruct( { connectLbSE ,       0      ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_AP_BN, LB_AN_SE),   ConnectionStruct( {  disconnect ,  connectLbSE ,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_AP_BN, LB_BP_SE),   ConnectionStruct( {  disconnect ,       0      ,  connectLbSE ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_AP_BN, LB_BN_SE),   ConnectionStruct( {  disconnect ,       0      ,       0      ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_AP_BN, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,       0      ,   disconnect }, unused,  true) },
              {ConnectPair(ALT_AP_BN, LB_B_DIFF),  ConnectionStruct( {  disconnect ,       0      , connectLbDiff, connectLbDiff}, unused,  true) },
              // Previous state = ALT_BP_AN                                AP      |      AN       |      BP      |      BN        unused  extVal?
              {ConnectPair(ALT_BP_AN, LB_AP_SE),   ConnectionStruct( { connectLbSE ,   disconnect ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP_AN, LB_AN_SE),   ConnectionStruct( {       0     ,  connectLbSE ,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP_AN, LB_BP_SE),   ConnectionStruct( {       0     ,   disconnect ,  connectLbSE ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP_AN, LB_BN_SE),   ConnectionStruct( {       0     ,   disconnect ,   disconnect ,  connectLbSE }, unused,  true) },
              {ConnectPair(ALT_BP_AN, LB_A_DIFF),  ConnectionStruct( {connectLbDiff, connectLbDiff,   disconnect ,      0       }, unused,  true) },
              {ConnectPair(ALT_BP_AN, LB_B_DIFF),  ConnectionStruct( {       0     ,   disconnect , connectLbDiff, connectLbDiff}, unused,  true) }
            };
    } // end namespace PHX_PRISM
} // end namespace LTXC

namespace {
    std::string const statusConnectBusy("CONNECT_BUSY"); // dut/vcm relay connect busy
    int const usTimeoutMaxConnectBusy(100000); // large timeout, never should occur unless FW is broken

    const StringS printConnection(const utl_PinSRec &pin, const PRISM_CONNECTION connectState) {
        const ChannelResources &rsrcs = PrismAdapterboardSupport::getInstance()->GetChannelResources(pin);
        StringS msg("");
        switch (connectState) {
            case DSP_AP_SE:
                msg = "DSP Single-Ended " + rsrcs.APpin;
                break;
            case DSP_AN_SE:
                msg = "DSP Single-Ended " + rsrcs.ANpin;
                break;
            case DSP_BP_SE:
                msg = "DSP Single-Ended " + rsrcs.BPpin;
                break;
            case DSP_BN_SE:
                msg = "DSP Single-Ended " + rsrcs.BNpin;
                break;
            case DSP_A_DIFF:
                msg = "DSP Differential " + rsrcs.APpin + ", " + rsrcs.ANpin;
                break;
            case DSP_B_DIFF:
                msg = "DSP Differential " + rsrcs.BPpin + ", " + rsrcs.BNpin;
                break;
            case LB_AP_SE:
                msg = "Loopback Single-Ended " + rsrcs.APpin;
                break;
            case LB_AN_SE:
                msg = "Loopback Single-Ended " + rsrcs.ANpin;
                break;
            case LB_BP_SE:
                msg = "Loopback Single-Ended " + rsrcs.BPpin;
                break;
            case LB_BN_SE:
                msg = "Loopback Single-Ended " + rsrcs.BNpin;
                break;
            case LB_A_DIFF:
                msg = "Loopback Differential " + rsrcs.APpin + ", " + rsrcs.ANpin;
                break;
            case LB_B_DIFF:
                msg = "Loopback Differential " + rsrcs.BPpin + ", " + rsrcs.BNpin;
                break;
            case ALT_AP:
                msg = "Alternate " + rsrcs.APpin + "/" + rsrcs.ALTPpin;
                break;
            case ALT_AN:
                msg = "Alternate " + rsrcs.ANpin + "/" + rsrcs.ALTNpin;
                break;
            case ALT_BP:
                msg = "Alternate " + rsrcs.BPpin + "/" + rsrcs.ALTPpin;
                break;
            case ALT_BN:
                msg = "Alternate " + rsrcs.BNpin + "/" + rsrcs.ALTNpin;
                break;
            case ALT_AP_AN:
                msg = "Alternate " + rsrcs.APpin + "/" + rsrcs.ALTPpin + ", " + rsrcs.ANpin + "/" + rsrcs.ALTNpin;
                break;
            case ALT_BP_BN:
                msg = "Alternate " + rsrcs.BPpin + "/" + rsrcs.ALTPpin + ", " + rsrcs.BNpin + "/" + rsrcs.ALTNpin;
                break;
            case ALT_AP_BN:
                msg = "Alternate " + rsrcs.APpin + "/" + rsrcs.ALTPpin + ", " + rsrcs.BNpin + "/" + rsrcs.ALTNpin;
                break;
            case ALT_BP_AN:
                msg = "Alternate " + rsrcs.BPpin + "/" + rsrcs.ALTPpin + ", " + rsrcs.ANpin + "/" + rsrcs.ALTNpin;
                break;
            default:
                break;
        }
        return msg;
    }

}


PRISMIndexer *PrismConnectState::indexerChannel = NULL;
int PrismConnectState::hwTypeAwg = 0;
int PrismConnectState::hwTypeDig = 0;

PrismConnectState::PrismConnectState (int maxResourcesPerBucket) :
    UTL_PROPERTY_ENUM_PM1D<PRISM_CONNECTION> (-1, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DISCONNECT, *indexerChannel),
    isSim(Core::TesterBus::TesterItf::isSimMode())
{
    /* Intentionally left blank */
}

void PrismConnectState::CreateChIndexer(int HwTypeAwg, int HwTypeDig, int HwTypeAwgAlt, int HwTypeDigAlt, int HwTypeAwgVcm, int HwTypeDigVcm, int HwTypeAwgVcmAlt, int HwTypeDigVcmAlt)
{
    Core::Resource PRISMrsrc(UTL_PHX_BOARD_NAME_PRISM);
    PrismConnectState::indexerChannel = new PRISMIndexer(PRISMrsrc.getInstrTypeInfo());
    PrismConnectState::indexerChannel->RegisterHwTypes(HwTypeAwg, HwTypeDig, HwTypeAwgAlt, HwTypeDigAlt, HwTypeAwgVcm, HwTypeDigVcm, HwTypeAwgVcmAlt, HwTypeDigVcmAlt);
    PrismConnectState::hwTypeAwg = HwTypeAwg;
    PrismConnectState::hwTypeDig = HwTypeDig;
}

PrismConnectState* PrismConnectState::getInstance()
{
    static PrismConnectState* prConnectState = new PrismConnectState(LTXC::Core::TesterBusIf().getUserSystemTranslator().getMaxPhysicalSlotsPerCage() * (MAX_CHANNELS_PER_BOARD_AWGPRISM + MAX_CHANNELS_PER_BOARD_DIGPRISM));
    return prConnectState;
}

PRISM_CONNECTION PrismConnectState::GetCurrentConnectCache(const utl_PinSRec& pin) const
{
    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
    PRISM_CONNECTION connectState (GetCache(instance));
    return connectState;
}

PRISM_CONNECTION PrismConnectState::GetCorrespondingDigConnectCache(const utl_PinSRec& pin) const
{
    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin) + MAX_CHANNELS_PER_BOARD_AWGPRISM;
    PRISM_CONNECTION connectState (GetCache(instance));
    return connectState;
}

PRISM_CONNECTION PrismConnectState::GetCorrespondingAwgConnectCache(const utl_PinSRec& pin) const
{
    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin) - MAX_CHANNELS_PER_BOARD_DIGPRISM;
    PRISM_CONNECTION connectState (GetCache(instance));
    return connectState;
}

// For one AWG pinSRec, look through given DIG pins and determine if there is a corresponding DIG pin
//     OR
// For one DIG pinSRec, look through given AWG pins and determine if there is a corresponding AWG pin
bool FindCorrespondingPin(const utl_PinSRec &oneRec, const utl_IPinML &otherPins, const bool isDiff)
{
    int oneInst(oneRec.GetInstance());
    int oneChannel(oneRec.GetBoardChannel());
    for (utl_IPinMLIter piter = otherPins.Begin(); !piter.End(); ++piter) {
        const utl_PinSRec &twoRec = *piter;
        int twoInst(twoRec.GetInstance());
        int twoChannel(twoRec.GetBoardChannel());
        if (isDiff) {
            if ((oneChannel == twoChannel) && ((oneInst & 0x2) == (twoInst & 0x2)))
                return true;
        }
        else { // single-ended
            if ((oneChannel == twoChannel) && ((oneInst & 0x3) == (twoInst & 0x3)))
                return true;
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// Called from DSP.Connect Validate method to validate both AWG and DIG together
// ----------------------------------------------------------------------------
bool PrismConnectState::ValidateConnection(const PinML& curPins, const UTL_GENERIC_STRUCT& value)
{
    utl_IPinML iAwgPins(UTL_GetInternalPinML(curPins));
    iAwgPins.DisableInvalidPins();
    utl_IPinML iDigPins(iAwgPins);
    utl_IPinML pins(iAwgPins);
    iAwgPins.SetFilter(utl_HWAttr(PrismConnectState::hwTypeAwg));
    iDigPins.SetFilter(utl_HWAttr(PrismConnectState::hwTypeDig));
    pins.SetFilter(utl_HWAttr(std::vector<int>{PrismConnectState::hwTypeAwg, PrismConnectState::hwTypeDig}));

    // get reference to struct
    const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

    // Check to ensure only scalar Path value passed down by DSP.Connect()/DSP.Disconnect() API
    if (st.Path.GetDataConfig() != SV_SCALAR_S) {
        std::ostringstream s;
        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute " << ((st.Task == UTL_DSP_CONNECT_TASK) ? "DSP.Connect()" : "DSP.Disconnect()") << " API. Non scalar Path parameter value detected. Only supports scalar Path parameter value.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Path", st.Path, "Mode", st.Mode, "Method", st.Method, __FILE__, __LINE__);
        return false;
    }

    switch (st.Task) {
        case UTL_DSP_DISCONNECT_TASK: {
            if (st.Path != DSP_TO_DUT && st.Path != DSP_LOOPBACK) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSPConnectPath = " << strstr(st.Path.GetText(), "") << " is not supported in DSP.Disconnect() API.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }

            // Verify that disconnecting AWG loopback does not leave DIG connected in loopback mode
            if (st.Path == DSP_LOOPBACK) {
                utl_IPinMLIter apin;
                for (apin = iAwgPins.Begin(); !apin.End(); ++apin) { // awg pins only
                    PRISM_CONNECTION digCon = GetCorrespondingDigConnectCache(*apin);
                    if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE || digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
                        // check if corresponding DIG pin is also passed in for disconnect
                        const utl_PinSRec &aRec = *apin;
                        const bool isDiff = (digCon == LB_A_DIFF || digCon == LB_B_DIFF);
                        if (!FindCorrespondingPin(aRec, iDigPins, isDiff)) {
                            std::ostringstream s;
                            s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Disconnect() API. Invalid attempt to disconnect DSP_LOOPBACK for AWG while the corresponding DIG channel is still connected in the DSP_LOOPBACK path.\n"
                                                          << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                          << "1. Connect AWG before connecting DIG\n"
                                                          << "2. Disconnect DIG before disconnecting AWG";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Path", st.Path, __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            }

            break;
        }
        case UTL_DSP_CONNECT_TASK: {

            // Validate Path, Method, and Mode
            if (st.Path != DSP_TO_DUT && st.Path != DSP_LOOPBACK) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSPConnectPath = " << strstr(st.Path.GetText(), "") << " is not supported in DSP.Connect() API.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
            if (st.Method != CONNECT_REPLACE) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": ConnectMethod = " << strstr(st.Method.GetText(), "") << " is not supported in DSP.Connect() API.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }
            if (st.Mode != DSP_MODE_SE && st.Mode != DSP_MODE_DIFF) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": DSPConnectMode = " << strstr(st.Mode.GetText(), "") << " is not supported in DSP.Connect() API.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
                return false;
            }

            std::ostringstream s;
            // Awg channel iterator
            for (AwgChannelGroupIter chItr(iAwgPins.GetFilteredTesterBusResource()); !chItr.atEnd(); ++chItr) {
                const Core::Resource& channelRsrcs(*chItr);
                if (st.Mode == DSP_MODE_SE) {
                    // Only one resource per channel can be connected
                    if (channelRsrcs.getNumResourceItems() > 1) {
                        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid attempt to connect multiple resources from one channel.\n"
                                                      << "Only a single resource from the resource group for each channel can be connected at a time in single-ended mode.\n"
                                                      << "AWG channel resource group: AWG_#_AP, AWG_#_AN, AWG_#_BP, or AWG_#_BN\n";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                        return false;
                    }
                }
                else if (st.Mode == DSP_MODE_DIFF) {
                    // Cannot pass A and B pins for the same channel
                    static Core::Resource rsrcA("PRISM_AWG_A");
                    static Core::Resource rsrcB("PRISM_AWG_B");
                    if (rsrcA.hasIntersect(channelRsrcs) && rsrcB.hasIntersect(channelRsrcs)) {
                        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid resource combination.\n"
                                                      << "Only one of the following resource groups from each channel can be connected at a time in differential mode.\n"
                                                      << "AWG channel resource groups: AWG_#_AP+AWG_#_AN or AWG_#_BP+AWG_#_BN\n";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                        return false;
                    }
                }
            }
            // Dig channel iterator
            for (DigChannelGroupIter chItr(iDigPins.GetFilteredTesterBusResource()); !chItr.atEnd(); ++chItr) {
                const Core::Resource& channelRsrcs(*chItr);
                if (st.Mode == DSP_MODE_SE) {
                    // Only one resource per channel can be connected
                    if (channelRsrcs.getNumResourceItems() > 1) {
                        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid attempt to connect multiple resources from one channel.\n"
                                                      << "Only a single resource from the resource group for each channel can be connected at a time in single-ended mode.\n"
                                                      << "DIG channel resource group: DIG_#_AP, DIG_#_AN, DIG_#_BP, or DIG_#_BN\n";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                        return false;
                    }
                }
                else if (st.Mode == DSP_MODE_DIFF) {
                    // Cannot pass A and B pins for the same channel
                    static Core::Resource rsrcA("PRISM_DIG_A");
                    static Core::Resource rsrcB("PRISM_DIG_B");
                    if (rsrcA.hasIntersect(channelRsrcs) && rsrcB.hasIntersect(channelRsrcs)) {
                        s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid resource combination.\n"
                                                      << "Only one of the following resource groups from each channel can be connected at a time in differential mode.\n"
                                                      << "DIG channel resource groups: DIG_#_AP+DIG_#_AN or DIG_#_BP+DIG_#_BN\n";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                        return false;
                    }
                }
            }

            // Verify that connecting DSP_TO_DUT does not leave DIG connected in loopback mode
            if (st.Path != DSP_LOOPBACK) {
                utl_IPinMLIter apin;
                for (apin = iAwgPins.Begin(); !apin.End(); ++apin) { // awg only
                    PRISM_CONNECTION digCon = GetCorrespondingDigConnectCache(*apin);
                    if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE || digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
                        const utl_PinSRec &aRec = *apin;
                        const bool isDiff = (digCon == LB_A_DIFF || digCon == LB_B_DIFF);
                        if (!FindCorrespondingPin(aRec, iDigPins, isDiff)) {
                            std::ostringstream s;
                            s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API for Path=" << st.Path 
                                                          << ", which will result in disconnection of DSP_LOOPBACK for AWG while the corresponding DIG channel is connected in the DSP_LOOPBACK path.\n"
                                                          << "Disconnect corresponding DIG channel from DSP_LOOPBACK path before connecting AWG to DSP_TO_DUT path.\n"
                                                          << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                          << "1. Connect AWG before connecting DIG\n"
                                                          << "2. Disconnect DIG before disconnecting AWG";
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            }
            else { // if (st.Path == DSP_LOOPBACK)
                // If connecting DIG loopback, AWG loopback must already be connected
                utl_IPinMLIter dpin;
                for (dpin = iDigPins.Begin(); !dpin.End(); ++dpin) { // dig only
                    const utl_PinSRec &sRec = *dpin;
                    const int instance = sRec.GetInstance();
                    PRISM_CONNECTION awgCon = GetCorrespondingAwgConnectCache(sRec);
                    if (st.Mode == DSP_MODE_SE) {
                        if ((PrismSupport::isAPpin(instance) && (awgCon != LB_AP_SE)) ||
                            (PrismSupport::isANpin(instance) && (awgCon != LB_AN_SE)) ||
                            (PrismSupport::isBPpin(instance) && (awgCon != LB_BP_SE)) ||
                            (PrismSupport::isBNpin(instance) && (awgCon != LB_BN_SE))) 
                        {
                            const utl_PinSRec &dRec = *dpin;
                            if (!FindCorrespondingPin(dRec, iAwgPins, false)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid attempt to connect DSP_LOOPBACK in single-ended mode for DIG while the corresponding AWG channel is not connected in DSP_LOOPBACK single-ended mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                    }
                    else if (st.Mode == DSP_MODE_DIFF) {
                        if ((PrismSupport::isAPpin(instance) && (awgCon != LB_A_DIFF)) ||
                            (PrismSupport::isANpin(instance) && (awgCon != LB_A_DIFF)) ||
                            (PrismSupport::isBPpin(instance) && (awgCon != LB_B_DIFF)) ||
                            (PrismSupport::isBNpin(instance) && (awgCon != LB_B_DIFF)))
                        {
                            const utl_PinSRec &dRec = *dpin;
                            if (!FindCorrespondingPin(dRec, iAwgPins, true)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API. Invalid attempt to connect DSP_LOOPBACK in differential mode for DIG while the corresponding AWG channel is not connected in DSP_LOOPBACK differential mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                    }
                }

                // If connecting AWG in loopback, make sure it's not a different mode than DIG
                // This code block would only be needed if there is AWG channel without DIG
                utl_IPinMLIter apin;
                for (apin = iAwgPins.Begin(); !apin.End(); ++apin) { // awg only
                    int const instance(apin->GetInstance());
                    PRISM_CONNECTION digCon = GetCorrespondingDigConnectCache(*apin);
                    if (st.Mode == DSP_MODE_DIFF) {
                        if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE) {
                            const utl_PinSRec &aRec = *apin;
                            if (!FindCorrespondingPin(aRec, iDigPins, true)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API in Loopback Differential mode while the corresponding DIG channel is connected in Loopback Single-ended mode.\n"
                                                              << "Disconnect corresponding DIG channel from Loopback Single-ended mode before connecting AWG in Loopback Differential mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                        else if (((PrismSupport::isAPpin(instance) || PrismSupport::isANpin(instance)) && digCon == LB_B_DIFF) || 
                                 ((PrismSupport::isBPpin(instance) || PrismSupport::isBNpin(instance)) && digCon == LB_A_DIFF))
                        {
                            const utl_PinSRec &aRec = *apin;
                            if (!FindCorrespondingPin(aRec, iDigPins, true)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API in Loopback mode while the corresponding DIG channel is connected in Loopback mode through a different port.\n"
                                                              << "Disconnect corresponding DIG channel from Loopback mode before connecting AWG pin " << (apin->GetPinName()) << " in Loopback mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                    }
                    else if (st.Mode == DSP_MODE_SE) {
                        if (digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
                            const utl_PinSRec &aRec = *apin;
                            if (!FindCorrespondingPin(aRec, iDigPins, false)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API in Loopback Single-ended mode while the corresponding DIG channel is connected in Loopback Differential mode.\n"
                                                              << "Disconnect corresponding DIG channel from Loopback Differential mode before connecting AWG in Loopback Single-ended mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                        else if ((PrismSupport::isAPpin(instance) && (digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE)) ||
                                 (PrismSupport::isANpin(instance) && (digCon == LB_AP_SE || digCon == LB_BP_SE || digCon == LB_BN_SE)) ||
                                 (PrismSupport::isBPpin(instance) && (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BN_SE)) ||
                                 (PrismSupport::isBNpin(instance) && (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE)))
                        {
                            const utl_PinSRec &aRec = *apin;
                            if (!FindCorrespondingPin(aRec, iDigPins, false)) {
                                std::ostringstream s;
                                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Connect(Pins, Path, Mode) API in Loopback mode while the corresponding DIG channel is connected in Loopback mode through a different port.\n"
                                                              << "Disconnect corresponding DIG channel from Loopback mode before connecting AWG pin " << (apin->GetPinName()) << " in Loopback mode.\n"
                                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                                              << "1. Connect AWG before connecting DIG\n"
                                                              << "2. Disconnect DIG before disconnecting AWG";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, "Mode", st.Mode, "Path", st.Path, __FILE__, __LINE__);
                                return false;
                            }
                        }
                    }
                }
            }

            break;
        }
        default:
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (PRISM/DSP_CONNECT)", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          return false;
    }
    return true;
}

bool PrismConnectState::ValidateAwgInitialize(const PinML& curPins, const utl_IPinML &awgPins)
{
    // Verify that initializing (disconnecting) AWG does not leave DIG connected in loopback mode
    // UNLESS corresponding DIG pin is passed in to the same API call
    utl_IPinML iDigPins(UTL_GetInternalPinML(curPins));
    iDigPins.DisableInvalidPins();
    iDigPins.SetFilter(utl_HWAttr(PrismConnectState::hwTypeDig));
    utl_IPinMLIter apin;
    for (apin = awgPins.Begin(); !apin.End(); ++apin) {
        PRISM_CONNECTION digCon = GetCorrespondingDigConnectCache(*apin);
        if (digCon == LB_AP_SE || digCon == LB_AN_SE || digCon == LB_BP_SE || digCon == LB_BN_SE || digCon == LB_A_DIFF || digCon == LB_B_DIFF) {
            const utl_PinSRec &aRec = *apin;
            int awgChannel(aRec.GetBoardChannel());
            bool foundCorrectDigPin(false);
            for (utl_IPinMLIter dpin = iDigPins.Begin(); (!dpin.End() && !foundCorrectDigPin); ++dpin) {
                const utl_PinSRec &dRec = *dpin;
                int digChannel(dRec.GetBoardChannel());
                if (awgChannel == digChannel)
                    foundCorrectDigPin = true;
            }

            if (!foundCorrectDigPin) {
                std::ostringstream s;
                s << UTL_PHX_BOARD_NAME_PRISM << ": Failed to execute DSP.Initialize() API. Invalid attempt to disconnect DSP_LOOPBACK for AWG while the corresponding DIG channel is still connected in the DSP_LOOPBACK path.\n"
                                              << "Required order of connection/disconnection for DSP_LOOPBACK path:\n"
                                              << "1. Connect AWG before connecting DIG\n"
                                              << "2. Disconnect DIG before disconnecting AWG";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str(), UTL_VOID, NO_SITES, "Pins", curPins, __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

// ----------------------------------------------------------------------------
// Called from DSP.Initialize() and DSP.Disconnect() (when InstrToMatrix = false)
// Parameters are AWG pins. Initialize the whole channel connection
// ----------------------------------------------------------------------------
void PrismConnectState::InitializeAwgConnections(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    // Initialize every pin and write to each register regardless of previous state
    std::vector<int> usedChannels;
    for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++) {
        const utl_PinSRec &pin(*iter);
        Core::SitelessHwResource channelRsrcs;
        Core::ResourceItem const &rItem(PrismConfigSupport::getChannelFirstRsrcItem(pin.GetTesterBusResourceItem()));
        if (std::find(usedChannels.begin(), usedChannels.end(), rItem.getRsrcNum()) == usedChannels.end()) {
            usedChannels.push_back(rItem.getRsrcNum()); // only do it once per channel
            AwgChannelGroupIter awgChItr(rItem);
            awgChItr.getGroupRsrc(channelRsrcs);
            // Disconnect all 4 (AP,AN,BP,BN) for the channel that is passed in
            reg.setResource(channelRsrcs);
            PrismSupport::CheckAwgDacs(reg, "InitializeAwgConnections");
            if (isSim) reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
            reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller

            int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
            SetCache(instance, DISCONNECT);
        }
    }
}


// ----------------------------------------------------------------------------
// Called from DSP.Initialize() and DSP.Disconnect() (when InstrToMatrix = false)
// Parameters are DIG pins. Initialize the whole channel connection
// ----------------------------------------------------------------------------
void PrismConnectState::InitializeDigConnections(const utl_IPinML& pins)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    // Initialize every pin and write to each register regardless of previous state
    std::vector<int> usedChannels;
    for (utl_IPinMLIter iter = pins.Begin(); !iter.End(); iter++) {
        const utl_PinSRec &pin(*iter);
        Core::SitelessHwResource channelRsrcs;
        Core::ResourceItem const &rItem(PrismConfigSupport::getChannelFirstRsrcItem(pin.GetTesterBusResourceItem()));
        if (std::find(usedChannels.begin(), usedChannels.end(), rItem.getRsrcNum()) == usedChannels.end()) {
            usedChannels.push_back(rItem.getRsrcNum()); // Only do it once per channel
            DigChannelGroupIter digChItr(rItem);
            digChItr.getGroupRsrc(channelRsrcs);
            // Disconnect all 4 (AP,AN,BP,BN) for the channel that is passed in
            reg.setResource(channelRsrcs);
            PrismSupport::CheckDigDacs(reg, "InitializeDigConnections");
            if (isSim) reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
            reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller

            int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
            SetCache(instance, DISCONNECT);
        }
    }
}


// ----------------------------------------------------------------------------
// Called from MATRIX driver, parameter is one AWG PinSRec
// This method connects the DSP pin to its ALT connection
// ----------------------------------------------------------------------------
void PrismConnectState::WriteConnectAwgDspToAlt(const utl_PinSRec& pin)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
    int unisonInstance = pin.GetInstance();

    PRISM_CONNECTION oldConnectState (GetCache(instance));
    PRISM_CONNECTION newConnectState;

    // Construct the new connect state
    if      (PrismSupport::isAPpin(unisonInstance)) newConnectState = ALT_AP;
    else if (PrismSupport::isANpin(unisonInstance)) newConnectState = ALT_AN;
    else if (PrismSupport::isBPpin(unisonInstance)) newConnectState = ALT_BP;
    else if (PrismSupport::isBNpin(unisonInstance)) newConnectState = ALT_BN;

    // Now look up old state and new state, and write corresponding value to register.
    ConnectPair connectPair = {oldConnectState, newConnectState};
    std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = altConnectionTable.find(connectPair);
    if (mapIter == altConnectionTable.end())
        return; // key does not exist in map

    const ConnectionStruct &conStruct = mapIter->second;
    const RegisterValues& regVals = conStruct.registerValues;

    if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in MATRIX.Connect() API.\nAlternate connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
        UTL_ReportExtValidationWarning(stm.str().c_str());
    }

    if (isSim) {
        Core::SitelessHwResource channelRsrcs;
        AwgChannelGroupIter awgChItr(pin.GetTesterBusResourceItem());
        awgChItr.getGroupRsrc(channelRsrcs);
        int idx(-1);
        for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
            ++idx;
            if (regVals[idx] == 0)
                continue;
            else {
                reg.setResource(*rsrcItr);
                reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                reg.write(DUT_CONNECT, regVals[idx]);
            }
        }
    }
    else { // not in simulation
        reg.setResource(pin.GetTesterBusResourceItem());
        PrismSupport::CheckAwgDacs(reg, "WriteConnectAwgDspToAlt");
        reg.write(DUT_CONNECT, DUT_CONNECT_DUT_CON_WE | ((0xA << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)); // 0xA (1010b): Connect DUT to ALT SE
        status.append(reg, usTimeoutMaxConnectBusy); // append status poller
    }
    SetCache(instance, conStruct.newCacheValue);
}

// ----------------------------------------------------------------------------
// Called from MATRIX driver, parameter is one DIG PinSRec
// This method connects the DSP pin to its ALT connection
// ----------------------------------------------------------------------------
void PrismConnectState::WriteConnectDigDspToAlt(const utl_PinSRec& pin)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
    int unisonInstance = pin.GetInstance();

    PRISM_CONNECTION oldConnectState (GetCache(instance));
    PRISM_CONNECTION newConnectState;

    // Construct the new connect state
    if      (PrismSupport::isAPpin(unisonInstance)) newConnectState = ALT_AP;
    else if (PrismSupport::isANpin(unisonInstance)) newConnectState = ALT_AN;
    else if (PrismSupport::isBPpin(unisonInstance)) newConnectState = ALT_BP;
    else if (PrismSupport::isBNpin(unisonInstance)) newConnectState = ALT_BN;

    // Now look up old state and new state, and write corresponding value to register.
    ConnectPair connectPair = {oldConnectState, newConnectState};
    std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = altConnectionTable.find(connectPair);
    if (mapIter == altConnectionTable.end())
        return; // key does not exist in map

    const ConnectionStruct &conStruct = mapIter->second;
    const RegisterValues& regVals = conStruct.registerValues;

    if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        std::ostringstream stm;
        stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in MATRIX.Connect() API.\nAlternate connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
        UTL_ReportExtValidationWarning(stm.str().c_str());
    }

    if (isSim) {
        Core::SitelessHwResource channelRsrcs;
        DigChannelGroupIter digChItr(pin.GetTesterBusResourceItem());
        digChItr.getGroupRsrc(channelRsrcs);
        int idx(-1);
        for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
            ++idx;
            if (regVals[idx] == 0)
                continue;
            else {
                reg.setResource(*rsrcItr);
                reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                reg.write(DUT_CONNECT, regVals[idx]);
            }
        }
    }
    else { // not in simulation
        reg.setResource(pin.GetTesterBusResourceItem());
        PrismSupport::CheckDigDacs(reg, "WriteConnectDigDspToAlt");
        reg.write(DUT_CONNECT, DUT_CONNECT_DUT_CON_WE | ((0xA << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)); // 0xA (1010b): Connect DUT to ALT SE
        status.append(reg, usTimeoutMaxConnectBusy); // append status poller
    }
    SetCache(instance, conStruct.newCacheValue);
}


// ---------------------------------------------------------------------
// Called from MATRIX driver, parameter is one AWG ALT PinSRec.
// This method disconnects DUT to ALT connections.
// If ALTP is passed in, AP and BP are disconnected. If ALTN is passed in, AN and BN are disconnected.
// ---------------------------------------------------------------------
void PrismConnectState::WriteDisconnectAwgDspToAlt(const utl_PinSRec& pin)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    AwgAltChannelGroupIter awgAltChItr(pin.GetTesterBusResourceItem());
    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
    int unisonInstance = pin.GetInstance();
    PRISM_CONNECTION oldConnectState(GetCache(instance));

    if (isSim && ((oldConnectState == DISCONNECT) || (oldConnectState == DSP_AP_SE) || (oldConnectState == DSP_AN_SE) || (oldConnectState == DSP_BP_SE) || (oldConnectState == DSP_BN_SE) || (oldConnectState == DSP_A_DIFF) || (oldConnectState == DSP_B_DIFF) || (oldConnectState == LB_AP_SE) || (oldConnectState == LB_AN_SE) || (oldConnectState == LB_BP_SE) || (oldConnectState == LB_BN_SE) || (oldConnectState == LB_A_DIFF) || (oldConnectState == LB_B_DIFF)))
        return;
    if (PrismSupport::isPpin(unisonInstance)) {
        // disconnect AP and BP
        Core::SitelessHwResource channelPRsrcs;
        awgAltChItr.getGroupPRsrc(channelPRsrcs);
        reg.setResource(channelPRsrcs);
        PrismSupport::CheckAwgDacs(reg, "WriteDisconnectAwgDspToAlt");
        reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x2 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
        if ((oldConnectState == ALT_AP) || (oldConnectState == ALT_BP))
            SetCache(instance, DISCONNECT);
        else if ((oldConnectState == ALT_AP_AN) || (oldConnectState == ALT_BP_AN))
            SetCache(instance, ALT_AN);
        else if ((oldConnectState == ALT_AP_BN) || (oldConnectState == ALT_BP_BN))
            SetCache(instance, ALT_BN);
    }
    else {
        // disconnect AN and BN
        Core::SitelessHwResource channelNRsrcs;
        awgAltChItr.getGroupNRsrc(channelNRsrcs);
        reg.setResource(channelNRsrcs);
        PrismSupport::CheckAwgDacs(reg, "WriteDisconnectAwgDspToAlt");
        reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x2 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
        if ((oldConnectState == ALT_AN) || (oldConnectState == ALT_BN))
            SetCache(instance, DISCONNECT);
        else if ((oldConnectState == ALT_AP_AN) || (oldConnectState == ALT_AP_BN))
            SetCache(instance, ALT_AP);
        else if ((oldConnectState == ALT_BP_BN) || (oldConnectState == ALT_BP_AN))
            SetCache(instance, ALT_BP);
    }
    status.append(reg, usTimeoutMaxConnectBusy); // append status poller
}


// ---------------------------------------------------------------------
// Called from MATRIX driver, parameter is one DIG ALT PinSRec.
// This method disconnects DUT to ALT connections.
// If ALTP is passed in, AP and BP are disconnected. If ALTN is passed in, AN and BN are disconnected.
// ---------------------------------------------------------------------
void PrismConnectState::WriteDisconnectDigDspToAlt(const utl_PinSRec& pin)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    DigAltChannelGroupIter digAltChItr(pin.GetTesterBusResourceItem());
    int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
    int unisonInstance = pin.GetInstance();
    PRISM_CONNECTION oldConnectState(GetCache(instance));

    if (isSim && ((oldConnectState == DISCONNECT) || (oldConnectState == DSP_AP_SE) || (oldConnectState == DSP_AN_SE) || (oldConnectState == DSP_BP_SE) || (oldConnectState == DSP_BN_SE) || (oldConnectState == DSP_A_DIFF) || (oldConnectState == DSP_B_DIFF) || (oldConnectState == LB_AP_SE) || (oldConnectState == LB_AN_SE) || (oldConnectState == LB_BP_SE) || (oldConnectState == LB_BN_SE) || (oldConnectState == LB_A_DIFF) || (oldConnectState == LB_B_DIFF)))
        return;
    if (PrismSupport::isPpin(unisonInstance)) {
        // disconnect AP and BP
        Core::SitelessHwResource channelPRsrcs;
        digAltChItr.getGroupPRsrc(channelPRsrcs);
        reg.setResource(channelPRsrcs);
        PrismSupport::CheckDigDacs(reg, "WriteDisconnectDigDspToAlt");
        reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x2 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
        if ((oldConnectState == ALT_AP) || (oldConnectState == ALT_BP))
            SetCache(instance, DISCONNECT);
        else if ((oldConnectState == ALT_AP_AN) || (oldConnectState == ALT_BP_AN))
            SetCache(instance, ALT_AN);
        else if ((oldConnectState == ALT_AP_BN) || (oldConnectState == ALT_BP_BN))
            SetCache(instance, ALT_BN);
    }
    else {
        // disconnect AN and BN
        Core::SitelessHwResource channelNRsrcs;
        digAltChItr.getGroupNRsrc(channelNRsrcs);
        reg.setResource(channelNRsrcs);
        PrismSupport::CheckDigDacs(reg, "WriteDisconnectDigDspToAlt");
        reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x2 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON)));
        if ((oldConnectState == ALT_AN) || (oldConnectState == ALT_BN))
            SetCache(instance, DISCONNECT);
        else if ((oldConnectState == ALT_AP_AN) || (oldConnectState == ALT_AP_BN))
            SetCache(instance, ALT_AP);
        else if ((oldConnectState == ALT_BP_BN) || (oldConnectState == ALT_BP_AN))
            SetCache(instance, ALT_BP);
    }
    status.append(reg, usTimeoutMaxConnectBusy); // append status poller
}


// -------------------------------------------------------------------------------------
// Called from MATRIX driver, parameter is one DSP PinSRec.
// Called from both GetConnectState(PinA, PinB) and GetConnectState(Pins)
// In sim, reads cache and determines connect state. In hardware, reads register.
// -------------------------------------------------------------------------------------
void PrismConnectState::ReadConnectDspPinDspToAlt(const utl_PinSRec& pin, bool &connected) const
{
    connected = false; // default to not connected
    if (isSim) {
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION currentConnectState (GetCache(instance));

        //   AP    ->     ALT_AP, ALT_AP_AN, ALT_AP_BN
        //   AN    ->     ALT_AN, ALT_AP_AN, ALT_BP_AN
        //   BP    ->     ALT_BP, ALT_BP_BN, ALT_BP_AN
        //   BN    ->     ALT_BN, ALT_BP_BN, ALT_AP_BN

        if (PrismSupport::isAPpin(unisonInstance))
            connected = (currentConnectState == ALT_AP) || (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_AP_BN);
        else if (PrismSupport::isANpin(unisonInstance))
            connected = (currentConnectState == ALT_AN) || (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_BP_AN);
        else if (PrismSupport::isBPpin(unisonInstance))
            connected = (currentConnectState == ALT_BP) || (currentConnectState == ALT_BP_BN) || (currentConnectState == ALT_BP_AN);
        else if (PrismSupport::isBNpin(unisonInstance))
            connected = (currentConnectState == ALT_BN) || (currentConnectState == ALT_BP_BN) || (currentConnectState == ALT_AP_BN);
    }
    else { // not in simulation
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());
        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int dspReg = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_CON) >> DUT_CONNECT_DUT_CON_OFFSET;
        connected = (dspReg == 0xA);
    }
}


// --------------------------------------------------------------------------------------------
// Called from MATRIX driver, parameter is one AWG ALT PinSRec.
// If ALTP is passed in, checks if either AP or BP are connected to ALTP.
// If ALTN is passed in, checks if either AN or BN are connected to ALTN.
// --------------------------------------------------------------------------------------------
void PrismConnectState::ReadConnectAwgAltPinDspToAlt(const utl_PinSRec& pin, bool &connected) const
{
    connected = false;
    int unisonInstance = pin.GetInstance();

    //   ALTP  ->     ALT_AP, ALT_BP, ALT_AP_AN, ALT_BP_BN, ALT_AP_BN, ALT_BP_AN
    //   ALTN  ->     ALT_AN, ALT_BN, ALT_AP_AN, ALT_BP_BN, ALT_AP_BN, ALT_BP_AN

    if (isSim) {
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        PRISM_CONNECTION currentConnectState (GetCache(instance));

        if (PrismSupport::isPpin(unisonInstance)) { // ALTP
            connected = ((currentConnectState == ALT_AP   ) || (currentConnectState == ALT_BP   ) ||
                         (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_BP_BN) ||
                         (currentConnectState == ALT_AP_BN) || (currentConnectState == ALT_BP_AN));
        }
        else { // ALTN
            connected = ((currentConnectState == ALT_AN   ) || (currentConnectState == ALT_BN   ) ||
                         (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_BP_BN) ||
                         (currentConnectState == ALT_AP_BN) || (currentConnectState == ALT_BP_AN));
        }
    }
    else { // not in simulation
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        AwgAltChannelGroupIter awgAltChItr(pin.GetTesterBusResourceItem());
        Core::SitelessHwResource channelRsrcs;
        // get DSP AP, BP or DSP AN, BN resources for this channel
        if (PrismSupport::isPpin(unisonInstance)) awgAltChItr.getGroupPRsrc(channelRsrcs); // AP, BP
        else                                      awgAltChItr.getGroupNRsrc(channelRsrcs); // AN, BN

        // If ALT is connected to either of the two resources, it should return CONNECT_ON
        for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
            reg.setResource(*rsrcItr);
            unsigned int altReg = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_CON) >> DUT_CONNECT_DUT_CON_OFFSET;
            if (altReg == 0xA) {
                connected = true;
                break;
            }
        }
    }
}


// --------------------------------------------------------------------------------------------
// Called from MATRIX driver, parameter is one DIG ALT PinSRec.
// If ALTP is passed in, checks if either AP or BP are connected to ALTP.
// If ALTN is passed in, checks if either AN or BN are connected to ALTN.
// --------------------------------------------------------------------------------------------
void PrismConnectState::ReadConnectDigAltPinDspToAlt(const utl_PinSRec& pin, bool &connected) const
{
    connected = false;
    int unisonInstance = pin.GetInstance();

    //   ALTP  ->     ALT_AP, ALT_BP, ALT_AP_AN, ALT_BP_BN, ALT_AP_BN, ALT_BP_AN
    //   ALTN  ->     ALT_AN, ALT_BN, ALT_AP_AN, ALT_BP_BN, ALT_AP_BN, ALT_BP_AN

    if (isSim) {
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        PRISM_CONNECTION currentConnectState (GetCache(instance));

        if (PrismSupport::isPpin(unisonInstance)) { // ALTP
            connected = ((currentConnectState == ALT_AP   ) || (currentConnectState == ALT_BP   ) ||
                         (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_BP_BN) ||
                         (currentConnectState == ALT_AP_BN) || (currentConnectState == ALT_BP_AN));
        }
        else { // ALTN
            connected = ((currentConnectState == ALT_AN   ) || (currentConnectState == ALT_BN   ) ||
                         (currentConnectState == ALT_AP_AN) || (currentConnectState == ALT_BP_BN) ||
                         (currentConnectState == ALT_AP_BN) || (currentConnectState == ALT_BP_AN));
        }
    }
    else { // not in simulation
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        DigAltChannelGroupIter digAltChItr(pin.GetTesterBusResourceItem());
        Core::SitelessHwResource channelRsrcs;
        // get DSP AP, BP or DSP AN, BN resources for this channel
        if (PrismSupport::isPpin(unisonInstance)) digAltChItr.getGroupPRsrc(channelRsrcs); // AP, BP
        else                                      digAltChItr.getGroupNRsrc(channelRsrcs); // AN, BN

        // If ALT is connected to either of the two resources, it should return CONNECT_ON
        for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
            reg.setResource(*rsrcItr);
            unsigned int altReg = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_CON) >> DUT_CONNECT_DUT_CON_OFFSET;
            if (altReg == 0xA) {
                connected = true;
                break;
            }
        }
    }
}


// --------------------------------------------------------------------------------------------
// Called from AWG DSP driver, parameters are AWG pins and Connect mode.
// In sim, writes new cache value. In hardware, writes to register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::WriteConnectAwgDspToDut(const utl_IPinML& pins, const DSPConnectModeS& mode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));
        PRISM_CONNECTION newConnectState;
        std::string modeStr;

        if (mode == DSP_MODE_SE) {
            modeStr = "Single-Ended";
            if (PrismSupport::isAPpin(unisonInstance))
                newConnectState = DSP_AP_SE;
            else if (PrismSupport::isANpin(unisonInstance))
                newConnectState = DSP_AN_SE;
            else if (PrismSupport::isBPpin(unisonInstance))
                newConnectState = DSP_BP_SE;
            else if (PrismSupport::isBNpin(unisonInstance))
                newConnectState = DSP_BN_SE;
        }
        else if (mode == DSP_MODE_DIFF) {
            modeStr = "Differential";
            if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance)) // A DIFF
                newConnectState = DSP_A_DIFF;
            else if (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance)) // B DIFF
                newConnectState = DSP_B_DIFF;
        }

        // Now look up old state and new state, and write corresponding value to register.
        ConnectPair connectPair = {oldConnectState, newConnectState};
        std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = dspConnectionTable.find(connectPair);
        if (mapIter == dspConnectionTable.end())
            return; // key does not exist in map
        const ConnectionStruct &conStruct = mapIter->second;
        const RegisterValues &regVals = conStruct.registerValues;

        if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::ostringstream stm;
            stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Connect() API.\nDSP " << modeStr << " connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
            UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        if (isSim) {
            AwgChannelGroupIter awgChItr(pin.GetTesterBusResourceItem());
            Core::SitelessHwResource channelRsrcs;
            awgChItr.getGroupRsrc(channelRsrcs);
            int idx(-1);
            // Write to all 4 AP, AN, BP, BN resource registers depending on the table
            for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
                ++idx;
                if (regVals[idx] == 0)
                    continue;
                else {
                    reg.setResource(*rsrcItr);
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, regVals[idx]);
                }
            }
        }
        else { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckAwgDacs(reg, "WriteConnectAwgDspToDut");
            unsigned int regValue = DUT_CONNECT_DUT_CON_WE;
            if (mode == DSP_MODE_SE)
                regValue |= ((0x9 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0x9 (1001b): Connect DUT to DSP SE
            else if (mode == DSP_MODE_DIFF)
                regValue |= ((0xD << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xD (1101b): Connect DUT to DSP DIFF
            reg.write(DUT_CONNECT, regValue);
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        // Update the cache with newConnectState
        SetCache(instance, newConnectState);
    }
}


// --------------------------------------------------------------------------------------------
// Called from DIG DSP driver, parameters are DIG pins and Connect mode. Path is DSP_TO_DUT.
// In sim, writes new cache value. In hardware, writes to register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::WriteConnectDigDspToDut(const utl_IPinML& pins, const DSPConnectModeS& mode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));
        PRISM_CONNECTION newConnectState;
        std::string modeStr;

        if (mode == DSP_MODE_SE) {
            modeStr = "Single-Ended";
            if (PrismSupport::isAPpin(unisonInstance))
                newConnectState = DSP_AP_SE;
            else if (PrismSupport::isANpin(unisonInstance))
                newConnectState = DSP_AN_SE;
            else if (PrismSupport::isBPpin(unisonInstance))
                newConnectState = DSP_BP_SE;
            else if (PrismSupport::isBNpin(unisonInstance))
                newConnectState = DSP_BN_SE;
        }
        else if (mode == DSP_MODE_DIFF) {
            modeStr = "Differential";
            if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance)) // A DIFF
                newConnectState = DSP_A_DIFF;
            else if (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance)) // B DIFF
                newConnectState = DSP_B_DIFF;
        }

        // Now look up old state and new state, and write corresponding value to register.
        ConnectPair connectPair = {oldConnectState, newConnectState};
        std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = dspConnectionTable.find(connectPair);
        if (mapIter == dspConnectionTable.end())
            return; // key does not exist in map
        const ConnectionStruct &conStruct = mapIter->second;
        const RegisterValues &regVals = conStruct.registerValues;

        if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::ostringstream stm;
            stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Connect() API.\nDSP " << modeStr << " connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
            UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        if (isSim) {
            DigChannelGroupIter digChItr(pin.GetTesterBusResourceItem());
            Core::SitelessHwResource channelRsrcs;
            digChItr.getGroupRsrc(channelRsrcs);
            int idx(-1);
            // Write to all 4 AP, AN, BP, BN resource registers depending on the table
            for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
                ++idx;
                if (regVals[idx] == 0)
                    continue;
                else {
                    reg.setResource(*rsrcItr);
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, regVals[idx]);
                }
            }
        }
        else { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckDigDacs(reg, "WriteConnectDigDspToDut");
            unsigned int regValue = DUT_CONNECT_DUT_CON_WE;
            if (mode == DSP_MODE_SE)
                regValue |= ((0x9 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0x9 (1001b): Connect DUT to DSP SE
            else if (mode == DSP_MODE_DIFF)
                regValue |= ((0xD << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xD (1101b): Connect DUT to DSP DIFF
            reg.write(DUT_CONNECT, regValue);
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        // Update the cache with newConnectState
        SetCache(instance, newConnectState);
    }
}


// --------------------------------------------------------------------------------------------
// Called from AWG DSP driver, parameters are AWG pins and Connect mode. Path is DSP_LOOPBACK.
// In sim, writes new cache value. In hardware, writes to register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::WriteConnectAwgLoopback(const utl_IPinML& pins, const DSPConnectModeS& mode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));
        PRISM_CONNECTION newConnectState;
        std::string modeStr;

        if (mode == DSP_MODE_SE) {
            modeStr = "Single-Ended";
            if (PrismSupport::isAPpin(unisonInstance))
                newConnectState = LB_AP_SE;
            else if (PrismSupport::isANpin(unisonInstance))
                newConnectState = LB_AN_SE;
            else if (PrismSupport::isBPpin(unisonInstance))
                newConnectState = LB_BP_SE;
            else if (PrismSupport::isBNpin(unisonInstance))
                newConnectState = LB_BN_SE;
        }
        else if (mode == DSP_MODE_DIFF) {
            modeStr = "Differential";
            if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance)) // A DIFF
                newConnectState = LB_A_DIFF;
            if (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance)) // B DIFF
                newConnectState = LB_B_DIFF;
        }

        // Now look up old state and new state, and write corresponding value to register.
        ConnectPair connectPair = {oldConnectState, newConnectState};
        std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = lbConnectionTable.find(connectPair);
        if (mapIter == lbConnectionTable.end())
            return; // key does not exist in map
        const ConnectionStruct &conStruct = mapIter->second;
        const RegisterValues &regVals = conStruct.registerValues;

        if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::ostringstream stm;
            stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Connect() API.\nLoopback " << modeStr << " connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
            UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        if (isSim) {
            AwgChannelGroupIter awgChItr(pin.GetTesterBusResourceItem());
            Core::SitelessHwResource channelRsrcs;
            awgChItr.getGroupRsrc(channelRsrcs);
            int idx(-1);
            // Write to all 4 AP, AN, BP, BN resource registers depending on the table
            for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
                ++idx;
                if (regVals[idx] == 0)
                    continue;
                else {
                    reg.setResource(*rsrcItr);
                    reg.write(DUT_CONNECT, regVals[idx]);
                    if ((newConnectState == LB_A_DIFF) || (newConnectState == LB_B_DIFF))
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_HI_WE); // open cal hi/lo relays
                    else if ((newConnectState == LB_AP_SE) || (newConnectState == LB_BP_SE))
                        reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | CAL_REL_CAL_HI_WE); // open cal hi relay (& close cal lo)
                    else if ((newConnectState == LB_AN_SE) || (newConnectState == LB_BN_SE))
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // open cal lo relay (& close cal hi)
                }
            }
        }
        else { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckAwgDacs(reg, "WriteConnectAwgLoopback");
            unsigned int regValue = DUT_CONNECT_DUT_CON_WE;
            if (mode == DSP_MODE_SE)
                regValue |= ((0xB << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xB (1011b): Loopback connection SE
            else if (mode == DSP_MODE_DIFF)
                regValue |= ((0xF << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xF (1111b): Loopback connection DIFF
            reg.write(DUT_CONNECT, regValue);
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        // Update the cache with newConnectState
        SetCache(instance, newConnectState);
    }
}


// --------------------------------------------------------------------------------------------
// Called from DIG DSP driver, parameters are DIG pins and Connect mode. Path is DSP_LOOPBACK.
// In sim, writes new cache value. In hardware, writes to register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::WriteConnectDigLoopback(const utl_IPinML& pins, const DSPConnectModeS& mode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));
        PRISM_CONNECTION newConnectState;
        std::string modeStr;

        if (mode == DSP_MODE_SE) {
            modeStr = "Single-Ended";
            if (PrismSupport::isAPpin(unisonInstance))
                newConnectState = LB_AP_SE;
            else if (PrismSupport::isANpin(unisonInstance))
                newConnectState = LB_AN_SE;
            else if (PrismSupport::isBPpin(unisonInstance))
                newConnectState = LB_BP_SE;
            else if (PrismSupport::isBNpin(unisonInstance))
                newConnectState = LB_BN_SE;
        }
        else if (mode == DSP_MODE_DIFF) {
            modeStr = "Differential";
            if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance)) // A DIFF
                newConnectState = LB_A_DIFF;
            if (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance)) // B DIFF
                newConnectState = LB_B_DIFF;
        }

        // Now look up old state and new state, and write corresponding value to register.
        ConnectPair connectPair = {oldConnectState, newConnectState};
        std::map<ConnectPair, ConnectionStruct>::const_iterator mapIter = lbConnectionTable.find(connectPair);
        if (mapIter == lbConnectionTable.end())
            return; // key does not exist in map
        const ConnectionStruct &conStruct = mapIter->second;
        const RegisterValues &regVals = conStruct.registerValues;

        if (conStruct.extValWarning && UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::ostringstream stm;
            stm << UTL_PHX_BOARD_NAME_PRISM << ": Warning in DSP.Connect() API.\nLoopback " << modeStr << " connection of " << pin.GetPinName() << " disconnects the previous connection of " << printConnection(pin, oldConnectState) << "." << std::endl;
            UTL_ReportExtValidationWarning(stm.str().c_str());
        }

        if (isSim) {
            DigChannelGroupIter digChItr(pin.GetTesterBusResourceItem());
            Core::SitelessHwResource channelRsrcs;
            digChItr.getGroupRsrc(channelRsrcs);
            int idx(-1);
            // Write to all 4 AP, AN, BP, BN resource registers depending on the table
            for (Core::RsrcItemIter rsrcItr(channelRsrcs); !rsrcItr.atEnd(); ++rsrcItr) {
                ++idx;
                if (regVals[idx] == 0)
                    continue;
                else {
                    reg.setResource(*rsrcItr);
                    reg.write(DUT_CONNECT, regVals[idx]);
                    if ((newConnectState == LB_A_DIFF) || (newConnectState == LB_B_DIFF))
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | CAL_REL_CAL_HI_WE); // open cal hi/lo relays
                    else if ((newConnectState == LB_AP_SE) || (newConnectState == LB_BP_SE))
                        reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | CAL_REL_CAL_HI_WE); // open cal hi relay (& close cal lo)
                    else if ((newConnectState == LB_AN_SE) || (newConnectState == LB_BN_SE))
                        reg.write(CAL_REL, CAL_REL_CAL_LO_WE | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // open cal lo relay (& close cal hi)
                }
            }
        }
        else { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckDigDacs(reg, "WriteConnectDigLoopback");
            unsigned int regValue = DUT_CONNECT_DUT_CON_WE;
            if (mode == DSP_MODE_SE)
                regValue |= ((0xB << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xB (1011b): Loopback connection SE
            else if (mode == DSP_MODE_DIFF)
                regValue |= ((0xF << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON); // 0xF (1111b): Loopback connection DIFF
            reg.write(DUT_CONNECT, regValue);
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        // Update the cache with newConnectState
        SetCache(instance, newConnectState);
    }
}


// ------------------------------------------------------------------------------------------------
// Called from AWG DSP driver, parameters are AWG pins and Connect path.
// In sim, checks old value of cache and sets cache accordingly. On hardware, writes to register.
// ------------------------------------------------------------------------------------------------
void PrismConnectState::WriteDisconnectAwgDsp(const utl_IPinML& pins, const DSPConnectPathS& path)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        bool disconnectAction(false);
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));

        if (!isSim) { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckAwgDacs(reg, "WriteDisconnectAwgDsp");
            reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((((path == DSP_TO_DUT) ? 0x1 : 0x3) << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x1: Disconnect DSP path and 0x3: Disconnect Loopback path
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        else if (oldConnectState == DISCONNECT)
            continue;

        if (path == DSP_TO_DUT) {
            if ((PrismSupport::isAPpin(unisonInstance) && (oldConnectState == DSP_AP_SE)) ||
                (PrismSupport::isANpin(unisonInstance) && (oldConnectState == DSP_AN_SE)) ||
                (PrismSupport::isBPpin(unisonInstance) && (oldConnectState == DSP_BP_SE)) ||
                (PrismSupport::isBNpin(unisonInstance) && (oldConnectState == DSP_BN_SE)))
            {
                disconnectAction = true;
                if (isSim) {
                    reg.setResource(pin.GetTesterBusResourceItem());
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
            else if (((oldConnectState == DSP_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                     ((oldConnectState == DSP_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))))
            {
                disconnectAction = true;
                if (isSim) {
                    Core::SitelessHwResource channelRsrcs;
                    AwgChannelGroupIter awgChItr(pin.GetTesterBusResourceItem());
                    // If DIFF mode, need to disconnect both P and N
                    if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))
                        awgChItr.getGroupARsrc(channelRsrcs);
                    else
                        awgChItr.getGroupBRsrc(channelRsrcs);
                    reg.setResource(channelRsrcs);
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
        }
        else if (path == DSP_LOOPBACK) {
            if ((PrismSupport::isAPpin(unisonInstance) && (oldConnectState == LB_AP_SE)) ||
                (PrismSupport::isANpin(unisonInstance) && (oldConnectState == LB_AN_SE)) ||
                (PrismSupport::isBPpin(unisonInstance) && (oldConnectState == LB_BP_SE)) ||
                (PrismSupport::isBNpin(unisonInstance) && (oldConnectState == LB_BN_SE)))
            {
                disconnectAction = true;
                if (isSim) {
                    reg.setResource(pin.GetTesterBusResourceItem());
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
            else if (((oldConnectState == LB_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                     ((oldConnectState == LB_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))))
            {
                disconnectAction = true;
                if (isSim) {
                    Core::SitelessHwResource channelRsrcs;
                    AwgChannelGroupIter awgChItr(pin.GetTesterBusResourceItem());
                    // If DIFF mode, need to disconnect both P and N
                    if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))
                        awgChItr.getGroupARsrc(channelRsrcs);
                    else
                        awgChItr.getGroupBRsrc(channelRsrcs);
                    reg.setResource(channelRsrcs);
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
        }
        if (disconnectAction) {
            // Update the cache with new disconnect state on both HW and sim
            SetCache(instance, DISCONNECT);
        }
    }
}


// ------------------------------------------------------------------------------------------------
// Called from DIG DSP driver, parameters are DIG pins and Connect path.
// In sim, checks old value of cache and sets cache accordingly. On hardware, writes to register.
// ------------------------------------------------------------------------------------------------
void PrismConnectState::WriteDisconnectDigDsp(const utl_IPinML& pins, const DSPConnectPathS& path)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg (hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, statusConnectBusy);

    for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ++ipin) {
        const utl_PinSRec& pin = *ipin;
        bool disconnectAction(false);
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION oldConnectState (GetCache(instance));

        if (!isSim) { // not in simulation
            reg.setResource(pin.GetTesterBusResourceItem());
            PrismSupport::CheckDigDacs(reg, "WriteDisconnectDigDsp");
            reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((((path == DSP_TO_DUT) ? 0x1 : 0x3) << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x1: Disconnect DSP path and 0x3: Disconnect Loopback path
            status.append(reg, usTimeoutMaxConnectBusy); // append status poller
        }
        else if (oldConnectState == DISCONNECT)
            continue;

        if (path == DSP_TO_DUT) {
            if ((PrismSupport::isAPpin(unisonInstance) && (oldConnectState == DSP_AP_SE)) ||
                (PrismSupport::isANpin(unisonInstance) && (oldConnectState == DSP_AN_SE)) ||
                (PrismSupport::isBPpin(unisonInstance) && (oldConnectState == DSP_BP_SE)) ||
                (PrismSupport::isBNpin(unisonInstance) && (oldConnectState == DSP_BN_SE)))
            {
                disconnectAction = true;
                if (isSim) {
                    reg.setResource(pin.GetTesterBusResourceItem());
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
            else if (((oldConnectState == DSP_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                     ((oldConnectState == DSP_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))))
            {
                disconnectAction = true;
                if (isSim) {
                    Core::SitelessHwResource channelRsrcs;
                    DigChannelGroupIter digChItr(pin.GetTesterBusResourceItem());
                    // If DIFF mode, need to disconnect both P and N
                    if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))
                        digChItr.getGroupARsrc(channelRsrcs);
                    else
                        digChItr.getGroupBRsrc(channelRsrcs);
                    reg.setResource(channelRsrcs);
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
        }
        else if (path == DSP_LOOPBACK) {
            if ((PrismSupport::isAPpin(unisonInstance) && (oldConnectState == LB_AP_SE)) ||
                (PrismSupport::isANpin(unisonInstance) && (oldConnectState == LB_AN_SE)) ||
                (PrismSupport::isBPpin(unisonInstance) && (oldConnectState == LB_BP_SE)) ||
                (PrismSupport::isBNpin(unisonInstance) && (oldConnectState == LB_BN_SE)))
            {
                disconnectAction = true;
                if (isSim) {
                    reg.setResource(pin.GetTesterBusResourceItem());
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
            else if (((oldConnectState == LB_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                     ((oldConnectState == LB_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))))
            {
                disconnectAction = true;
                if (isSim) {
                    Core::SitelessHwResource channelRsrcs;
                    DigChannelGroupIter digChItr(pin.GetTesterBusResourceItem());
                    // If DIFF mode, need to disconnect both P and N
                    if (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))
                        digChItr.getGroupARsrc(channelRsrcs);
                    else
                        digChItr.getGroupBRsrc(channelRsrcs);
                    reg.setResource(channelRsrcs);
                    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
                    reg.write(DUT_CONNECT, (DUT_CONNECT_DUT_CON_WE | ((0x0 << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON))); // 0x0: Disconnect current path
                }
            }
        }
        if (disconnectAction) {
            // Update the cache with new disconnect state on both HW and sim
            SetCache(instance, DISCONNECT);
        }
    }
}

// --------------------------------------------------------------------------------------------
// Called from DSP driver, for DSP.GetConnectState()
// In sim, reads cache to see if connected. On hardware, reads register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::ReadConnectStateDsp(const utl_PinSRec& pin, const DSPConnectPathS& path, bool &connected) const
{
    connected = false;
    if (isSim) {
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION currentConnectState (GetCache(instance));

        if (path == DSP_TO_DUT) {
            connected = ((PrismSupport::isAPpin(unisonInstance) && ((currentConnectState == DSP_AP_SE) || (currentConnectState == DSP_A_DIFF))) ||
                         (PrismSupport::isANpin(unisonInstance) && ((currentConnectState == DSP_AN_SE) || (currentConnectState == DSP_A_DIFF))) ||
                         (PrismSupport::isBPpin(unisonInstance) && ((currentConnectState == DSP_BP_SE) || (currentConnectState == DSP_B_DIFF))) ||
                         (PrismSupport::isBNpin(unisonInstance) && ((currentConnectState == DSP_BN_SE) || (currentConnectState == DSP_B_DIFF))));
        }
        else if (path == DSP_LOOPBACK) {
            connected = ((PrismSupport::isAPpin(unisonInstance) && ((currentConnectState == LB_AP_SE) || (currentConnectState == LB_A_DIFF))) ||
                         (PrismSupport::isANpin(unisonInstance) && ((currentConnectState == LB_AN_SE) || (currentConnectState == LB_A_DIFF))) ||
                         (PrismSupport::isBPpin(unisonInstance) && ((currentConnectState == LB_BP_SE) || (currentConnectState == LB_B_DIFF))) ||
                         (PrismSupport::isBNpin(unisonInstance) && ((currentConnectState == LB_BN_SE) || (currentConnectState == LB_B_DIFF))));
        }
    }
    else {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int dspReg = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_CON) >> DUT_CONNECT_DUT_CON_OFFSET;
        connected = (((path == DSP_TO_DUT)   && ((dspReg == 0x9) || (dspReg == 0xD))) ||
                     ((path == DSP_LOOPBACK) && ((dspReg == 0xB) || (dspReg == 0xF))));
    }
}


// --------------------------------------------------------------------------------------------
// Called from DSP driver, for DSP.GetConnectMode()
// In sim, reads cache to see if connected in DIFF or SE. On hardware, reads register.
// --------------------------------------------------------------------------------------------
void PrismConnectState::ReadConnectModeDsp(const utl_PinSRec& pin, const DSPConnectPathS& path, bool &connectModeIsDiff) const
{
    // API doc says "data returned is irrelevant if there is no connection established
    // Our behavior: return default value of DSP_MODE_SE if the pin is not connected
    connectModeIsDiff = false;

    if (isSim) {
        int instance = PrismConnectState::indexerChannel->GetPinInstance(pin);
        int unisonInstance = pin.GetInstance();
        PRISM_CONNECTION currentConnectState (GetCache(instance));

        if (path == DSP_TO_DUT)
            connectModeIsDiff = (((currentConnectState == DSP_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                                 ((currentConnectState == DSP_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))));
        else if (path == DSP_LOOPBACK)
            connectModeIsDiff = (((currentConnectState == LB_A_DIFF) && (PrismSupport::isAPpin(unisonInstance) || PrismSupport::isANpin(unisonInstance))) ||
                                 ((currentConnectState == LB_B_DIFF) && (PrismSupport::isBPpin(unisonInstance) || PrismSupport::isBNpin(unisonInstance))));
    }
    else {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg (hwc.getRegister());

        reg.setResource(pin.GetTesterBusResourceItem());
        unsigned int dspReg = (reg.read(DUT_CONNECT) & DUT_CONNECT_DUT_CON) >> DUT_CONNECT_DUT_CON_OFFSET;
        connectModeIsDiff = (((path == DSP_TO_DUT) && (dspReg == 0xD)) || ((path == DSP_LOOPBACK) && (dspReg == 0xF)));
    }
}

// ---------------------------------------------------------------------------

void  PrismConnectState::DumpCache() const
{
    std::cout << "Note: Cache is dumped per installed board, 1st 8 are AWG channels, 2nd 8 are DIG channels" << std::endl;
    std::cout << "State:   0 = DISCONNECT                                                      " << std::endl;
    std::cout << "         1 = DSP_AP_SE,     2 = DSP_AN_SE,    3 = DSP_BP_SE,    4 = DSP_BN_SE" << std::endl;
    std::cout << "         5 = DSP_A_DIFF,    6 = DSP_B_DIFF                                   " << std::endl;
    std::cout << "         7 = LB_AP_SE,      8 = LB_AN_SE,     9 = LB_BP_SE,    10 = LB_BN_SE " << std::endl;
    std::cout << "        11 = LB_A_DIFF,    12 = LB_B_DIFF                                    " << std::endl;
    std::cout << "        13 = ALT_AP,       14 = ALT_AN,      15 = ALT_BP,      16 = ALT_BN   " << std::endl;
    std::cout << "        17 = ALT_AP_AN,    18 = ALT_BP_BN,   19 = ALT_AP_BN,   20 = ALT_BP_AN" << std::endl;
    std::cout << std::endl;
    const UTL_PROPERTY_PINBASE_INDEXER &indexer = GetIndexer();
    int numCacheInst = indexer.GetNumInstances(1);
    int mod16rows = numCacheInst / 16;
    for (int row = 0; row < mod16rows; ++row) {
        std::cout << "[Board " << std::setw(2) << row << "] ";
        for (int awgcol = 0; awgcol < 8; ++awgcol) {
            int cacheInst = row*16 + awgcol + 0;
            if (cacheInst < numCacheInst) {
                int value = GetCache(cacheInst);
                std::cout << std::setw(2) << value << ", ";
            }
        }
        std::cout << "    ";
        for (int digcol = 0; digcol < 8; ++digcol) {
            int cacheInst = row*16 + 8 + digcol;
            if (cacheInst < numCacheInst) {
                int value = GetCache(cacheInst);
                std::cout << std::setw(2) << value << ", ";
            }
        }
        std::cout << std::endl;
    }
}

// ---------------------------------------------------------------------------

