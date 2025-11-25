#include "thor_cal_connections.h"
#include "include/dev/UTLDelayManager.h"


using namespace RFS;

THOR_CAL_CONNECTIONS::THOR_CAL_CONNECTIONS() :
    m_thorAdapter(NULL)
{

   m_portPairs[RX1]  = { PORT_CONNECTION(HPRF1,  4, 1, 1, RX_PATH) };
   m_portPairs[RX2]  = { PORT_CONNECTION(HPRF1, 10, 1, 1, RX_PATH) };
   m_portPairs[RX3]  = { PORT_CONNECTION(HPRF1, 16, 1, 1, RX_PATH) };
   m_portPairs[RX4]  = { PORT_CONNECTION(HPRF1,  6, 1, 1, RX_PATH) };
   m_portPairs[RX5]  = { PORT_CONNECTION(HPRF1, 32, 1, 1, RX_PATH) };
   m_portPairs[RX6]  = { PORT_CONNECTION(HPRF1, 18, 1, 1, RX_PATH) };
   m_portPairs[RX7]  = { PORT_CONNECTION(HPRF1, 28, 1, 1, RX_PATH) };
   m_portPairs[RX8]  = { PORT_CONNECTION(HPRF1, 22, 1, 1, RX_PATH) };
   m_portPairs[RX9]  = { PORT_CONNECTION(HPRF1, 24, 1, 1, RX_PATH) };
   m_portPairs[RX10] = { PORT_CONNECTION(HPRF1, 26, 1, 1, RX_PATH) };
   m_portPairs[RX11] = { PORT_CONNECTION(HPRF1, 20, 1, 1, RX_PATH) };
   m_portPairs[RX12] = { PORT_CONNECTION(HPRF1, 30, 1, 1, RX_PATH) };
   m_portPairs[RX13] = { PORT_CONNECTION(HPRF1, 12, 1, 1, RX_PATH) };
   m_portPairs[RX14] = { PORT_CONNECTION(HPRF1,  2, 1, 1, RX_PATH) };
   m_portPairs[RX15] = { PORT_CONNECTION(HPRF1,  8, 1, 1, RX_PATH) };
   m_portPairs[RX16] = { PORT_CONNECTION(HPRF1, 14, 1, 1, RX_PATH) };
   
   m_portPairs[TRX1] = { PORT_CONNECTION(HPRF1,  7,  5, 1, VECTOR_PATH) };
   m_portPairs[TRX2] = { PORT_CONNECTION(HPRF2, 15, 13, 2, VECTOR_PATH) };
   m_portPairs[TRX3] = { PORT_CONNECTION(HPRF3, 23, 21, 3, VECTOR_PATH) };
   m_portPairs[TRX4] = { PORT_CONNECTION(HPRF4, 31, 29, 4, VECTOR_PATH) };
   
   m_portPairs[HPRF2] = { PORT_CONNECTION(TRX2, 13, 15, 2, VECTOR_PATH) };
   m_portPairs[HPRF3] = { PORT_CONNECTION(TRX3, 21, 23, 3, VECTOR_PATH) };
   m_portPairs[HPRF4] = { PORT_CONNECTION(TRX4, 29, 31, 4, VECTOR_PATH) };
   
   m_portPairs[HPRF1] = { PORT_CONNECTION(RX1,  1,  4, 1, RX_PATH), 
                          PORT_CONNECTION(RX2,  1, 10, 1, RX_PATH),
                          PORT_CONNECTION(RX3,  1, 16, 1, RX_PATH),
                          PORT_CONNECTION(RX4,  1,  6, 1, RX_PATH),
                          PORT_CONNECTION(RX5,  1, 32, 1, RX_PATH),
                          PORT_CONNECTION(RX6,  1, 18, 1, RX_PATH),
                          PORT_CONNECTION(RX7,  1, 28, 1, RX_PATH),
                          PORT_CONNECTION(RX8,  1, 22, 1, RX_PATH),
                          PORT_CONNECTION(RX9,  1, 24, 1, RX_PATH),
                          PORT_CONNECTION(RX10, 1, 26, 1, RX_PATH),
                          PORT_CONNECTION(RX11, 1, 20, 1, RX_PATH),
                          PORT_CONNECTION(RX12, 1, 30, 1, RX_PATH),
                          PORT_CONNECTION(RX13, 1, 12, 1, RX_PATH),
                          PORT_CONNECTION(RX14, 1,  2, 1, RX_PATH),
                          PORT_CONNECTION(RX15, 1,  8, 1, RX_PATH),
                          PORT_CONNECTION(RX16, 1, 14, 1, RX_PATH),
                          PORT_CONNECTION(TRX1, 5,  7, 1, VECTOR_PATH) };
                          
    m_jconnections[HPRF1] = 9;
    m_jconnections[HPRF2] = 17;
    m_jconnections[HPRF3] = 25;
    m_jconnections[HPRF4] = 19;
    m_jconnections[TRX1] = 7;
    m_jconnections[TRX2] = 15;
    m_jconnections[TRX3] = 23;
    m_jconnections[TRX4] = 31;
    
    m_jconnectionsLP[HPRF1] = 5;
    m_jconnectionsLP[HPRF2] = 13;
    m_jconnectionsLP[HPRF3] = 21;
    m_jconnectionsLP[HPRF4] = 29;
    
    m_closestCalFactor[22] = 10;
    m_closestCalFactor[30] = 10;
    
    m_closestCalFactor[6] = 2;
    m_closestCalFactor[14] = 2;
    
    m_closestCalFactor[24] = 4;
    m_closestCalFactor[32] = 4;
    m_closestCalFactor[12] = 4;
    m_closestCalFactor[20] = 4;
    m_closestCalFactor[28] = 4;
    m_closestCalFactor[8] = 4;
    m_closestCalFactor[16] = 4;
    
    

}

void THOR_CAL_CONNECTIONS::Connect(RFS::LB_THOR* thorAdapter)
{
    m_thorAdapter = thorAdapter;
}

double THOR_CAL_CONNECTIONS::ReadPower(ThorPortS port, double frequency, double level, bool HPRF_LP, bool calibrated)
{
    UTL_DELAY_MANAGER::GetDelayManager()->WaitForSystem();
    
    int autoPort(0);
    if (!HPRF_LP) 
        autoPort = m_jconnections.at(port);
    else
        autoPort = m_jconnectionsLP.at(port);
        
    if (!SYS.TesterSimulated())
        LB_MAIN::LB().Meter().Measure(level, frequency, LB_MAIN::LB().MeterID(autoPort));
    double rfMeterMeasuredValue = 0.0;
    if (!SYS.TesterSimulated())
        LB_MAIN::LB().Meter().Read(rfMeterMeasuredValue, LB_MAIN::LB().MeterID(autoPort));
    
    double tempGain = 0;

    if (!SYS.TesterSimulated()){
        int numCharFactors = 4;
        SPFrequencies cal = LB_MAIN::LB().Factors().GetCharacterization(RF_AUTOCAL_POWER_SENSOR, &numCharFactors, unsigned(autoPort), -1, frequency, frequency);
        double tempFreq = frequency;
        double re = 1;
        double im = 0;
        if (cal.size())
        {
          re = cal.Get(tempFreq).Get((unsigned short)21).Re();
          im = cal.Get(tempFreq).Get((unsigned short)21).Im();
        }
        tempGain = 10*log10((re*re)+(im*im));
    }
    
    double thorLoss = 0;
    if (!SYS.TesterSimulated()){
        FloatS1D thorAdapterParams;
        m_thorAdapter->Factors()->GetSParams(port, autoPort, frequency, thorAdapterParams);
        double thorLossReal = thorAdapterParams[2];
        double thorLossImag = thorAdapterParams[3];
        thorLoss = 10*log10((thorLossReal*thorLossReal)+(thorLossImag*thorLossImag));
    }
    
    double power = rfMeterMeasuredValue;
    if(calibrated)
        power = rfMeterMeasuredValue - tempGain - thorLoss;
    
    return power;
}

bool THOR_CAL_CONNECTIONS::ConnectLowPowerPathToMeter(ThorPortS port)
{
    bool arePortsConnected(false);
    if ( port == HPRF1 || port == HPRF2 || port == HPRF3 || port == HPRF4 )
    {
        unsigned swSetting = 0;
        unsigned autoSw = 9; //default connect 9 to PMeter
        switch(port) {
            case HPRF1:
            {
                swSetting = 1;
                autoSw = 5;
                break;
            }
            case HPRF2:
            {
                swSetting = 2;
                autoSw = 13;
                break;
            }
            case HPRF3:
            {
                swSetting = 3;
                autoSw = 21;
                break;
            }
            case HPRF4:
            {
                swSetting = 4;
                autoSw = 29;
                break;
            }
            default:
                break;
         }
        
        m_thorAdapter->Switches()->StartConnections();
        m_thorAdapter->Switches()->Connect(swSetting, VECTOR_PATH);
        m_thorAdapter->Switches()->EndConnections();
        
        LB_MAIN::LB().Switches().StartConnections();
        LB_MAIN::LB().Switches().Connect(RF_AUTOCAL_POWER_SENSOR, autoSw);
        LB_MAIN::LB().Switches().EndConnections();
        
        arePortsConnected = true;
    }
    else
        std::cout << "ERROR::Cannot connect " << port << " to Power Meter" << std::endl;
        
    return arePortsConnected;
}


bool THOR_CAL_CONNECTIONS::ConnectPortToMeter(ThorPortS port)
{
    bool arePortsConnected(false);
    if ( port == HPRF1 || port == HPRF2 || port == HPRF3 || port == HPRF4 )
    {
        unsigned swSetting = 0;
        unsigned autoSw = 9; //default connect 9 to PMeter
        switch(port) {
            case HPRF1:
            {
                swSetting = 1;
                autoSw = 9;
                break;
            }
            case HPRF2:
            {
                swSetting = 2;
                autoSw = 17;
                break;
            }
            case HPRF3:
            {
                swSetting = 3;
                autoSw = 25;
                break;
            }
            case HPRF4:
            {
                swSetting = 4;
                autoSw = 19;
                break;
            }
            default:
                break;
         }
        
        m_thorAdapter->Switches()->StartConnections();
        m_thorAdapter->Switches()->Connect(swSetting, POWER_SENSOR);
        m_thorAdapter->Switches()->EndConnections();
        
        LB_MAIN::LB().Switches().StartConnections();
        LB_MAIN::LB().Switches().Connect(RF_AUTOCAL_POWER_SENSOR, autoSw);
        LB_MAIN::LB().Switches().EndConnections();
        
        arePortsConnected = true;
    }
    else if ( port == TRX1 || port == TRX2 || port == TRX3 || port == TRX4 )
    {
        unsigned autoSw = 9; //default connect 9 to PMeter
        switch(port) {
            case TRX1:
            {
                autoSw = 7;
                break;
            }
            case TRX2:
            {
                autoSw = 15;
                break;
            }
            case TRX3:
            {
                autoSw = 23;
                break;
            }
            case TRX4:
            {
                autoSw = 31;
                break;
            }
            default:
                break;
         }
        
        LB_MAIN::LB().Switches().StartConnections();
        LB_MAIN::LB().Switches().Connect(RF_AUTOCAL_POWER_SENSOR, autoSw);
        LB_MAIN::LB().Switches().EndConnections();
        
        arePortsConnected = true;
    }
    else
        std::cout << "ERROR::Cannot connect " << port << " to Power Meter" << std::endl;
    
    return arePortsConnected;
}
        
bool THOR_CAL_CONNECTIONS::ConnectPorts(ThorPortS port1, ThorPortS port2, RF_AUTOCAL_CONNECT_MODE Mode)
{
    bool arePortsConnected(false);
    if(m_portPairs.count(port1) > 0)
    {
        std::vector<PORT_CONNECTION> ports = m_portPairs.at(port1);
        for (std::vector<PORT_CONNECTION>::iterator it=ports.begin(); it !=ports.end(); ++it)
        {
            ThorPortS connectPort = (*it).GetThorPort();
            if (connectPort == port2)
            {
                m_thorAdapter->Switches()->StartConnections();
                m_thorAdapter->Switches()->Connect((*it).GetSwitchNum(),(*it).GetPath());
                m_thorAdapter->Switches()->EndConnections();
                
                LB_MAIN::LB().Switches().StartConnections();
                LB_MAIN::LB().Switches().Connect(Mode, (*it).GetStartConnection(), (*it).GetEndConnection());
                LB_MAIN::LB().Switches().EndConnections();
                
                arePortsConnected = true;
            }
         }
     }
            
    return arePortsConnected;
}

bool THOR_CAL_CONNECTIONS::ConnectPortToStandard(ThorPortS port, RF_AUTOCAL_CONNECT_MODE Mode)
{
    bool isPortConnected(false);
    if ( port == HPRF1 || port == HPRF2 || port == HPRF3 || port == HPRF4 )
    {
        unsigned swSetting = 0;
        unsigned autoSw = 9; //default connect 9 to Standard
        switch(port) {
            case HPRF1:
            {
                swSetting = 1;
                autoSw = 5;
                break;
            }
            case HPRF2:
            {
                swSetting = 2;
                autoSw = 13;
                break;
            }
            case HPRF3:
            {
                swSetting = 3;
                autoSw = 21;
                break;
            }
            case HPRF4:
            {
                swSetting = 4;
                autoSw = 29;
                break;
            }
            default:
                break;
         }
        
        m_thorAdapter->Switches()->StartConnections();
        m_thorAdapter->Switches()->Connect(swSetting, VECTOR_PATH);
        m_thorAdapter->Switches()->EndConnections();
        
        LB_MAIN::LB().Switches().StartConnections();
        LB_MAIN::LB().Switches().Connect(Mode, autoSw);
        LB_MAIN::LB().Switches().EndConnections();
        
        isPortConnected = true;
    }
    else if ( port == TRX1 || port == TRX2 || port == TRX3 || port == TRX4 )
    {
        unsigned autoSw = 9; //default connect 9 to PMeter
        switch(port) {
            case TRX1:
            {
                autoSw = 7;
                break;
            }
            case TRX2:
            {
                autoSw = 15;
                break;
            }
            case TRX3:
            {
                autoSw = 23;
                break;
            }
            case TRX4:
            {
                autoSw = 31;
                break;
            }
            default:
                break;
         }
        
        LB_MAIN::LB().Switches().StartConnections();
        LB_MAIN::LB().Switches().Connect(Mode, autoSw);
        LB_MAIN::LB().Switches().EndConnections();
        
        isPortConnected = true;
    }
    else
        std::cout << "ERROR::Cannot connect " << port << " to Standard" << std::endl;
    return isPortConnected;
}

double THOR_CAL_CONNECTIONS::GetPathLoss(ThorPortS sourcePort, ThorPortS measPort, double frequency)
{
    double pathLoss = 0;
    if(m_portPairs.count(sourcePort) > 0)
    {
        std::vector<PORT_CONNECTION> ports = m_portPairs.at(sourcePort);
        for (std::vector<PORT_CONNECTION>::iterator it=ports.begin(); it !=ports.end(); ++it)
        {
            ThorPortS connectPort = (*it).GetThorPort();
            if (connectPort == measPort)
            {
                //Get Sparameters from the rf autocal thru path
                double autoThruGain = 0;
                if (!SYS.TesterSimulated()){
                    int numCharFactors = 4;
                    SPFrequencies cal = LB_MAIN::LB().Factors().GetCharacterization(RF_AUTOCAL_THRU, &numCharFactors, (*it).GetStartConnection(), (*it).GetEndConnection(), frequency, frequency);
                    double tempFreq = frequency;
                    double re = 1;
                    double im = 0;
                    if (cal.size())
                    {
                        re = cal.Get(tempFreq).Get((unsigned short)21).Re();
                        im = cal.Get(tempFreq).Get((unsigned short)21).Im();
                        autoThruGain = 10*log10((re*re)+(im*im));
                    }
                    else
                        autoThruGain = GetApproximatePathLoss((*it).GetStartConnection(), (*it).GetEndConnection(), frequency);
                }
                
                //Get Sparameters from the thor source thru path
                FloatS1D thorAdapterParamsSource(4);
                if (!SYS.TesterSimulated())
                    m_thorAdapter->Factors()->GetSParams(sourcePort, (*it).GetStartConnection(), frequency, thorAdapterParamsSource);
                double thorLossRealSource = thorAdapterParamsSource[2];
                double thorLossImagSource = thorAdapterParamsSource[3];
                double thorLossSource = 10*log10((thorLossRealSource*thorLossRealSource)+(thorLossImagSource*thorLossImagSource));
                
                //Get Sparameters from the thor measure thru path
                FloatS1D thorAdapterParamsMeas(6);
                if (!SYS.TesterSimulated())
                    m_thorAdapter->Factors()->GetSParams(measPort, (*it).GetEndConnection(), frequency, thorAdapterParamsMeas);
                double thorLossRealMeas = thorAdapterParamsMeas[4];
                double thorLossImagMeas = thorAdapterParamsMeas[5];
                double thorLossMeas = 10*log10((thorLossRealMeas*thorLossRealMeas)+(thorLossImagMeas*thorLossImagMeas));
                
                pathLoss = thorLossSource + autoThruGain + thorLossMeas;
            }
         }
     }
     return pathLoss;
}

void THOR_CAL_CONNECTIONS::GetStandardCoef(ThorPortS port, RF_AUTOCAL_CONNECT_MODE std, double frequency, FloatS1D &coefficients)
{
    int autoPort(0);
    if ( port == HPRF1 || port == HPRF2 || port == HPRF3 || port == HPRF4 )
        autoPort = m_jconnectionsLP[port];
    else if ( port == TRX1 || port == TRX2 || port == TRX3 || port == TRX4 )
        autoPort = m_jconnections[port];
        
    coefficients.Resize(2);
        
    double re = 1;
    double im = 0;
    if (!SYS.TesterSimulated()){
        int numCharFactors = 1;
        SPFrequencies cal = LB_MAIN::LB().Factors().GetCharacterization(std, &numCharFactors, autoPort, -1, frequency, frequency);
        double tempFreq = frequency;
        if (cal.size())
        {
            re = cal.Get(tempFreq).Get((unsigned short)1).Re();
            im = cal.Get(tempFreq).Get((unsigned short)1).Im();
        }
    }
    
    FloatS1D thorAdapterParams;
    if (!SYS.TesterSimulated())
        m_thorAdapter->Factors()->GetSParams(port, autoPort, frequency, thorAdapterParams);
    
    //Translate measure plane to thor port
    FloatS1D S11(2), S21(2), S12(2), GammaDut(2), S22(2), unity(2);
    S11[0] = thorAdapterParams[0];
    S11[1] = thorAdapterParams[1];
    S21[0] = thorAdapterParams[2];
    S21[1] = thorAdapterParams[3];
    S12[0] = thorAdapterParams[4];
    S12[1] = thorAdapterParams[5];
    S22[0] = thorAdapterParams[6];
    S22[1] = thorAdapterParams[7];
    GammaDut[0] = re;
    GammaDut[1] = im;
    unity[0] = 1;
    unity[1] = 0;

    //std::cout << "Frequency " << frequency << "S11: " << S11[0] << ":" << S11[1] << " S12: " << S12[0] << ":" << S12[1] << " S21: " << S21[0] << ":" << S21[1] << " S22: " << S22[0] << ":" << S22[1] << std::endl;
    //std::cout << "Gamma: " << GammaDut[0] << ":" << GammaDut[1] << std::endl;
    FloatS1D num = MATH.ComplexMultiply(MATH.ComplexMultiply(S12, S21), GammaDut);
    FloatS1D denom = unity - MATH.ComplexMultiply(S22, GammaDut);
    coefficients = S11 + MATH.ComplexDivide(num, denom);
    
}

void THOR_CAL_CONNECTIONS::GetTParams(FloatS1D& sParams, FloatS1D& tParams)
{
    tParams.Resize(8);
    FloatS1D S11(2), S21(2), S12(2), S22(2), unity(2);
    unity[0] = 1;
    unity[1] = 0;
    S11[0] = sParams[0];
    S11[1] = sParams[1];
    S21[0] = sParams[2];
    S21[1] = sParams[3];
    S12[0] = sParams[4];
    S12[1] = sParams[5];
    S22[0] = sParams[6];
    S22[1] = sParams[7];
    
    FloatS1D T11(2), T21(2), T12(2), T22(2);
    
    FloatS1D det(2);
    det = MATH.ComplexMultiply(S11, S22) - MATH.ComplexMultiply(S12, S21);
    
    T11 = MATH.ComplexDivide(-1.0*det, S21);
    T12 = MATH.ComplexDivide(S11, S21);
    T21 = MATH.ComplexDivide(-1.0*S22, S21);
    T22 = MATH.ComplexDivide(unity, S21);
    
    tParams[0] = T11[0];
    tParams[1] = T11[1];
    tParams[2] = T21[0];
    tParams[3] = T21[1];
    tParams[4] = T12[0];
    tParams[5] = T12[1];
    tParams[6] = T22[0];
    tParams[7] = T22[1];
    
    
}

void THOR_CAL_CONNECTIONS::GetSParams(FloatS1D& tParams, FloatS1D& sParams)
{
    sParams.Resize(8);
    FloatS1D T11(2), T21(2), T12(2), T22(2), unity(2);
    unity[0] = 1;
    unity[1] = 0;
    T11[0] = tParams[0];
    T11[1] = tParams[1];
    T21[0] = tParams[2];
    T21[1] = tParams[3];
    T12[0] = tParams[4];
    T12[1] = tParams[5];
    T22[0] = tParams[6];
    T22[1] = tParams[7];
    
    FloatS1D S11(2), S21(2), S12(2), S22(2);
    
    FloatS1D det(2);
    det = MATH.ComplexMultiply(T11, T22) - MATH.ComplexMultiply(T12, T21);
    
    S11 = MATH.ComplexDivide(T12, T22);
    S12 = MATH.ComplexDivide(det, T22);
    S21 = MATH.ComplexDivide(unity, T22);
    S22 = MATH.ComplexDivide(-1.0*T21, T22);
    
    sParams[0] = S11[0];
    sParams[1] = S11[1];
    sParams[2] = S21[0];
    sParams[3] = S21[1];
    sParams[4] = S12[0];
    sParams[5] = S12[1];
    sParams[6] = S22[0];
    sParams[7] = S22[1];
    
    
}

void THOR_CAL_CONNECTIONS::MultiplyMatrix(FloatS1D firstMatrix, FloatS1D secondMatrix, FloatS1D& result)
{
    FloatS1D A11(2), A21(2), A12(2), A22(2);
    A11[0] = firstMatrix[0];
    A11[1] = firstMatrix[1];
    A21[0] = firstMatrix[2];
    A21[1] = firstMatrix[3];
    A12[0] = firstMatrix[4];
    A12[1] = firstMatrix[5];
    A22[0] = firstMatrix[6];
    A22[1] = firstMatrix[7];
    
    FloatS1D B11(2), B21(2), B12(2), B22(2);
    B11[0] = secondMatrix[0];
    B11[1] = secondMatrix[1];
    B21[0] = secondMatrix[2];
    B21[1] = secondMatrix[3];
    B12[0] = secondMatrix[4];
    B12[1] = secondMatrix[5];
    B22[0] = secondMatrix[6];
    B22[1] = secondMatrix[7];
    
    FloatS1D C11(2), C21(2), C12(2), C22(2);
    C11 = MATH.ComplexMultiply(A11, B11) + MATH.ComplexMultiply(A12, B21);
    C12 = MATH.ComplexMultiply(A11, B12) + MATH.ComplexMultiply(A12, B22);
    C21 = MATH.ComplexMultiply(A21, B11) + MATH.ComplexMultiply(A22, B21);
    C22 = MATH.ComplexMultiply(A21, B12) + MATH.ComplexMultiply(A22, B22);
    
    result.Resize(8);
    result[0] = C11[0];
    result[1] = C11[1];
    result[2] = C21[0];
    result[3] = C21[1];
    result[4] = C12[0];
    result[5] = C12[1];
    result[6] = C22[0];
    result[7] = C22[1];
}

void THOR_CAL_CONNECTIONS::ReverseParams(FloatS1D input, FloatS1D& reversedOutput)
{
    reversedOutput.Resize(8);
    reversedOutput[0] = input[6];
    reversedOutput[1] = input[7];
    reversedOutput[2] = input[4];
    reversedOutput[3] = input[5];
    reversedOutput[4] = input[2];
    reversedOutput[5] = input[3];
    reversedOutput[6] = input[0];
    reversedOutput[7] = input[1];
}

void THOR_CAL_CONNECTIONS::GetThruCoef(ThorPortS sourcePort, ThorPortS measPort, double frequency, FloatS1D &coefficients, RF_AUTOCAL_CONNECT_MODE Mode)
{
    if(m_portPairs.count(sourcePort) > 0)
    {
        std::vector<PORT_CONNECTION> ports = m_portPairs.at(sourcePort);
        for (std::vector<PORT_CONNECTION>::iterator it=ports.begin(); it !=ports.end(); ++it)
        {
            ThorPortS connectPort = (*it).GetThorPort();
            if (connectPort == measPort)
            {
            
                FloatS1D autoCalParams(8);
                if (!SYS.TesterSimulated()){
                    //Get Sparameters from the rf autocal thru path
                    int numCharFactors = 4;
                    SPFrequencies cal = LB_MAIN::LB().Factors().GetCharacterization(Mode, &numCharFactors, (*it).GetStartConnection(), (*it).GetEndConnection(), frequency, frequency);
                    double tempFreq = frequency;
                    if (cal.size())
                    {
                        autoCalParams[0] = cal.Get(tempFreq).Get((unsigned short)11).Re();
                        autoCalParams[1] = cal.Get(tempFreq).Get((unsigned short)11).Im();
                        autoCalParams[2] = cal.Get(tempFreq).Get((unsigned short)21).Re();
                        autoCalParams[3] = cal.Get(tempFreq).Get((unsigned short)21).Im();
                        autoCalParams[4] = cal.Get(tempFreq).Get((unsigned short)12).Re();
                        autoCalParams[5] = cal.Get(tempFreq).Get((unsigned short)12).Im();
                        autoCalParams[6] = cal.Get(tempFreq).Get((unsigned short)22).Re();
                        autoCalParams[7] = cal.Get(tempFreq).Get((unsigned short)22).Im();
                    }
                }else{
                    autoCalParams[0] = 1;
                    autoCalParams[1] = 0;
                    autoCalParams[2] = 1;
                    autoCalParams[3] = 0;
                    autoCalParams[4] = 1;
                    autoCalParams[5] = 0;
                    autoCalParams[6] = 1;
                    autoCalParams[7] = 0;
                }
                
                FloatS1D thorAdapterPath1(8), thorAdapterPath2(8);
                if (!SYS.TesterSimulated()){
                    m_thorAdapter->Factors()->GetSParams(sourcePort, (*it).GetStartConnection(), frequency, thorAdapterPath1);
                    m_thorAdapter->Factors()->GetSParams(connectPort, (*it).GetEndConnection(), frequency, thorAdapterPath2);
                }
                
                FloatS1D thorPath2Reversed(8);
                ReverseParams(thorAdapterPath2, thorPath2Reversed);
                
                FloatS1D T1(8), T2(8), T3(8), Tfinal(8), Ttemp;
                GetTParams(thorAdapterPath1, T1);
                GetTParams(autoCalParams, T2);
                GetTParams(thorPath2Reversed, T3);
                
                MultiplyMatrix(T1, T2, Ttemp);
                MultiplyMatrix(Ttemp, T3, Tfinal);
                GetSParams(Tfinal, coefficients);
            /*
            std::cout << "Thor HPRF " << sourcePort << " coef at Freq " << frequency << " S11: " << thorAdapterPath1[0] << "," << thorAdapterPath1[1] << std::endl;
            std::cout << " S21: " << thorAdapterPath1[2] << "," << thorAdapterPath1[3] << std::endl;
            std::cout << " S12: " << thorAdapterPath1[4] << "," << thorAdapterPath1[5] << std::endl;
            std::cout << " S22: " << thorAdapterPath1[6] << "," << thorAdapterPath1[7] << std::endl;
            
            std::cout << "Autocal at Freq " << frequency << " S11: " << autoCalParams[0] << "," << autoCalParams[1] << std::endl;
            std::cout << " S21: " << autoCalParams[2] << "," << autoCalParams[3] << std::endl;
            std::cout << " S12: " << autoCalParams[4] << "," << autoCalParams[5] << std::endl;
            std::cout << " S22: " << autoCalParams[6] << "," << autoCalParams[7] << std::endl;
            
            std::cout << "Thor TRX " << connectPort << " at Freq " << frequency << " S11: " << thorAdapterPath2[0] << "," << thorAdapterPath2[1] << std::endl;
            std::cout << " S21: " << thorAdapterPath2[2] << "," << thorAdapterPath2[3] << std::endl;
            std::cout << " S12: " << thorAdapterPath2[4] << "," << thorAdapterPath2[5] << std::endl;
            std::cout << " S22: " << thorAdapterPath2[6] << "," << thorAdapterPath2[7] << std::endl;
            
            std::cout << "Transfer 1 at Freq " << frequency << " T11: " << T1[0] << "," << T1[1] << std::endl;
            std::cout << " T21: " << T1[2] << "," << T1[3] << std::endl;
            std::cout << " T12: " << T1[4] << "," << T1[5] << std::endl;
            std::cout << " T22: " << T1[6] << "," << T1[7] << std::endl;
            
            std::cout << "Transfer 2 at Freq " << frequency << " T11: " << T2[0] << "," << T2[1] << std::endl;
            std::cout << " T21: " << T2[2] << "," << T2[3] << std::endl;
            std::cout << " T12: " << T2[4] << "," << T2[5] << std::endl;
            std::cout << " T22: " << T2[6] << "," << T2[7] << std::endl;
            
            std::cout << "Transfer 3 at Freq " << frequency << " T11: " << T3[0] << "," << T3[1] << std::endl;
            std::cout << " T21: " << T3[2] << "," << T3[3] << std::endl;
            std::cout << " T12: " << T3[4] << "," << T3[5] << std::endl;
            std::cout << " T22: " << T3[6] << "," << T3[7] << std::endl;
            
            std::cout << "Transfer Final at Freq " << frequency << " T11: " << Tfinal[0] << "," << Tfinal[1] << std::endl;
            std::cout << " T21: " << Tfinal[2] << "," << Tfinal[3] << std::endl;
            std::cout << " T12: " << Tfinal[4] << "," << Tfinal[5] << std::endl;
            std::cout << " T22: " << Tfinal[6] << "," << Tfinal[7] << std::endl;
            
            std::cout << "Coefficient at Freq " << frequency << " S11: " << coefficients[0] << "," << coefficients[1] << std::endl;
            std::cout << " S21: " << coefficients[2] << "," << coefficients[3] << std::endl;
            std::cout << " S12: " << coefficients[4] << "," << coefficients[5] << std::endl;
            std::cout << " S22: " << coefficients[6] << "," << coefficients[7] << std::endl;
            */
            
            }
         }
     }
    
}


double THOR_CAL_CONNECTIONS::GetApproximatePathLoss(int autoCalPort1, int autoCalPort2, double frequency)
{
    double autoThruGain = 0;
    if (autoCalPort1 == 1 || autoCalPort2 == 1)
    {
        int port1(1), port2;
        if(autoCalPort1 == 1)
            port2 = m_closestCalFactor.at(autoCalPort2);
        else
            port2 = m_closestCalFactor.at(autoCalPort1);
        
        if (!SYS.TesterSimulated()){
            int numCharFactors = 4;
            SPFrequencies cal = LB_MAIN::LB().Factors().GetCharacterization(RF_AUTOCAL_THRU, &numCharFactors, port1, port2, frequency, frequency);
            double tempFreq = frequency;
            double re = 1;
            double im = 0;
            if (cal.size())
            {
                re = cal.Get(tempFreq).Get((unsigned short)21).Re();
                im = cal.Get(tempFreq).Get((unsigned short)21).Im();
            }
            autoThruGain = 10*log10((re*re)+(im*im));
        }
    }
    return autoThruGain;
}


void THOR_CAL_CONNECTIONS::GetVNAThru(ThorPortS sourcePort, int code, double frequency, FloatS1D &coefficients)
{
    FloatS1D tempCoef(8);
    coefficients.Resize(8);
    if (!SYS.TesterSimulated())
        m_thorAdapter->Factors()->GetSParams(sourcePort, code, frequency, tempCoef);
    FloatS1D output;
    ReverseParams(tempCoef, coefficients);
}

void THOR_CAL_CONNECTIONS::GetVNAStandard(ThorPortS sourcePort, int code, double frequency, FloatS1D &coefficients)
{
    FloatS1D tempCoef(8), output(8);
    coefficients.Resize(2);
    std::cout << "Frequency " << frequency << " code" << code << std::endl;
    if (!SYS.TesterSimulated())
        m_thorAdapter->Factors()->GetSParams(sourcePort, code, frequency, tempCoef);
    tempCoef.Print();
    if((sourcePort == HPRF3) || (sourcePort == HPRF4))
    {
        ReverseParams(tempCoef, output);
        coefficients[0] = output[0];
        coefficients[1] = output[1];
    }
    else
    {
        coefficients[0] = tempCoef[0];
        coefficients[1] = tempCoef[1];
    }
}




