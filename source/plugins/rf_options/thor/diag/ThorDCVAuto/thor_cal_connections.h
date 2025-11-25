#pragma once

#include "thor_driver/Thor/thor.h"
#include "rf_lb_thor.h"
#include "rf_thor_switches.h"
#include "rf_lb_thor.h"
#include "thor_driver/SOLTMath/soltmath.h"


class PORT_CONNECTION
{
    public:
        PORT_CONNECTION(ThorPortS endPort, int autocalPort1, int autocalPort2, unsigned switchedPort, RFS::THOR_CAL_PATH path): 
        m_endPort(endPort), 
        m_node1(autocalPort1), 
        m_node2(autocalPort2), 
        m_switchPort(switchedPort),
        m_path(path) {};
        
        ThorPortS GetThorPort()        { return m_endPort;    }
        int       GetStartConnection() { return m_node1;      }
        int       GetEndConnection()   { return m_node2;      }
        unsigned   GetSwitchNum()      { return m_switchPort; }
        RFS::THOR_CAL_PATH GetPath()   { return m_path;       }
        
    private:
        ThorPortS m_endPort;
        int       m_node1;
        int       m_node2;
        RFS::THOR_CAL_PATH m_path;
        unsigned  m_switchPort;
};

class THOR_CAL_CONNECTIONS
{
    public:
        THOR_CAL_CONNECTIONS();
        void Connect(RFS::LB_THOR* thorAdapter);
        
        bool ConnectPortToMeter(ThorPortS port);
        bool ConnectLowPowerPathToMeter(ThorPortS port);
        bool ConnectPorts(ThorPortS port1, ThorPortS port2, RF_AUTOCAL_CONNECT_MODE Mode=RF_AUTOCAL_THRU);
        bool ConnectPortToStandard(ThorPortS port, RF_AUTOCAL_CONNECT_MODE Mode);
        double ReadPower(ThorPortS port, double frequency, double level, bool HPRF_LP=false, bool calibrated=true);
        double GetPathLoss(ThorPortS sourcePort, ThorPortS measPort, double frequency);
        void GetStandardCoef(ThorPortS port, RF_AUTOCAL_CONNECT_MODE std, double frequency, FloatS1D &coefficients);
        double GetApproximatePathLoss(int autoCalPort1, int autoCalPort2, double frequency);
        
        void MultiplyMatrix(FloatS1D firstMatrix, FloatS1D secondMatrix, FloatS1D& result);
        void GetSParams(FloatS1D& tParams, FloatS1D& sParams);
        void GetTParams(FloatS1D& sParams, FloatS1D& tParams);
        void ReverseParams(FloatS1D input, FloatS1D& reversedOutput);
        void GetThruCoef(ThorPortS sourcePort, ThorPortS measPort, double frequency, FloatS1D &coefficients, RF_AUTOCAL_CONNECT_MODE Mode=RF_AUTOCAL_THRU);
        
        void GetVNAThru(ThorPortS sourcePort, int code, double frequency, FloatS1D &coefficients);
        void GetVNAStandard(ThorPortS sourcePort, int code, double frequency, FloatS1D &coefficients);
        
    private:
        std::map<ThorPortS, std::vector<PORT_CONNECTION>> m_portPairs;
        std::map<ThorPortS, int> m_jconnections;
        std::map<ThorPortS, int> m_jconnectionsLP;
        RFS::LB_THOR *m_thorAdapter;
        
        std::map<int,int> m_closestCalFactor;
        
};

