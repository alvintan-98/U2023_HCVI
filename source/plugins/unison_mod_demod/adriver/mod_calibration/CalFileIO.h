#pragma once

#include <Unison.h>

#include "RfSubsystem.h"

namespace UTL {
    namespace APPS {

class CalFileIO
{
    public:
    CalFileIO( const PinM &srcPort,
                const StringS &wfmName, 
                const BoolS &splitMode , 
                const FloatS &rfFreq ,  
                const FloatS &srcFiltFreq,
                const CalOptions &opts
              );
              
    ~CalFileIO();

    CalFileIO(const CalFileIO& other) = default;
    CalFileIO& operator=(CalFileIO const& other) = default;

    CalFileIO(CalFileIO&& other) = default;
    CalFileIO& operator=(CalFileIO&& other) = default;

    bool DoesFileExist();
    void ReadFile(FloatM1D &iArray, FloatM1D &qArray);
    void WriteFile(FloatM1D &iArray, FloatM1D &qArray, FloatM &error);
    
    private:
    StringM m_waveFileName;
    StringS m_pathName;
    bool m_splitMode;
    std::map<unsigned, Sites> m_genMap;
    
    
};


UnsignedM GetGenNumsInternal (const PinM  &srcPort , const BoolS &splitMode, const CalOptions &opts );


    };
};