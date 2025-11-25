//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LoadBoard.h
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#if _MSC_VER > 1000
#pragma once
#endif
#ifndef RF16LIB_LOADBOARD_H
#define RF16LIB_LOADBOARD_H


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "LoadBoardType.h"    // RF_LBType
#include "PortsSpF.h"
#include "support_lib/rf_support/rf32_autocal_utils.h"
#include "VectorZFlash.h"
#include "InventoryTag.h"
#include "LbSupport.h"      // LB_TYPE
#include "StringArray.h"
//#include "GOemTester.h"        // SYS_TYPE
//#include <stdlib.h>
//#include <ctype.h>
//#include <string.h>
//#include <stdio.h>
//#include <time.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS PortLookupTableInitializer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class PortLookupTableInitializer
{
  private:
  
    static bool m_initialized;
    void InitializeTables(int variation);

  public:

    PortLookupTableInitializer(int variation = 0)
    {
      if (!m_initialized)
      {
        InitializeTables(variation);
        m_initialized = true;
      }
    }
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS CLoadBoard
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class CLoadBoard : public CInventoryTag, public PortLookupTableInitializer
{
  public:

    enum CharacterizationFileTypes
    {
      portToOpen,
      portToShort,
      portTo50ohms,
      portTo75ohms,
      portToPort,
      portToPort10db,
      noiseSourceS11,
      portToNoiseSource,
      portToPowerSensor,
      portToExternalSource,         // rf32 but not rf16
      externalSourceToPowerSensor,  // rf32 but not rf16
      characterizationError
    };

    CLoadBoard();
    CLoadBoard(RF_LBType lbt, const string &pn, const string &ver, LB_TYPE dcvType, int variation);
    CLoadBoard(const CLoadBoard& x);
    virtual ~CLoadBoard() {}
    
    CLoadBoard& operator=(const CLoadBoard& x);
    
    void SetAutoLoadBoardContext(RF_LBType autoLoadBoardContext);
    void Rf32SetCharacterizationFileType(CLoadBoard::CharacterizationFileTypes theType, const char* usbDirectory, int ports);
    void clear();
    const CSpFarr GetPortCalData(unsigned int port) const;
    const CSpFarr GetPortCalData(unsigned int porta0to31, unsigned int portb0to31) const;
    bool LoadCalData(bool show_message = true);
    double extrapolate(double systemCalibrationFrequency, int numberOfBasisFrequencies, double *basisFrequencyArray, double *basisSParameterValueArray);

    CLoadBoard* clone() const             { return new CLoadBoard(*this); }
    RF_LBType GetType() const             { return lbtType; }
    void SetType(RF_LBType loadBoardType) { lbtType = loadBoardType; }
    //RF_LBType GetAutoLoadBoardContext() {return m_rf16AutoLoadBoardContext;}


  private:

    HwgString ConstructFileName(const char *filePrefix, unsigned loopIndex, unsigned NportsPerFile, int* port1, int* port2);
    void CopyS11ToLocalStruct(const VectorZData *zData, unsigned int NFreq, unsigned int first_port, unsigned int Nports);
    void CopySallToLocalStruct(const VectorZData *zData, unsigned int NFreq, int port1, int port2 = -1);
    bool ReadCalData(const char *filename_prfx, bool show_message = true);
    bool ReadCalDataFromFile(const char *dir, bool show_message = true);
    bool ReadCalDataFromFlash(bool show_message = true);

    RF_LBType lbtType;
    LB_TYPE dcvType;
    RF_LBType m_rf16AutoLoadBoardContext;
    CharacterizationFileTypes m_fileType;
    int m_ports;
    bool m_systemIsRf32;
    const char* m_usbDirectory;
    char m_rf16UsbDir[128];
    CPortsSpArr m_CalData;
};


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLASS CLoadBoardArray
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class CLoadBoardArray : public CInventoryTagArray
{
  public:
    CLoadBoardArray(SYS_TYPE st = SYS_UNKNOWN, TB_TYPE tbt = TB_UNKNOWN);
    CLoadBoardArray(const LstLBType &lstLBT, const CLoadBoardArray &arrLB);
    ~CLoadBoardArray() {}

    CLoadBoard* FindByType( RF_LBType type ) const;
    CLoadBoard* find( const CInventoryTag &x ) const;
    void GenerateNameArray( StrArr &arr ) const;
};

#endif
