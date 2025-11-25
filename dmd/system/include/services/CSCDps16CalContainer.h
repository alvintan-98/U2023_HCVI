#pragma once
//
//**************************************************************
//
//  $Workfile:   CSCDps16CalContainer = r.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:    
//
//
//--------------------------------------------------------------
//
#ifndef __CSC_DPS16_CAL_CONTAINER_H__
#define __CSC_DPS16_CAL_CONTAINER_H__



#include "CSCDps16Eeprom.h"

static const int NUM_OF_DPS = 16;

typedef std::vector<unsigned int> EpromValueList;
typedef std::vector<unsigned int> AddressList;
typedef std::map<unsigned int, unsigned int> EpromAddressValueMap;

namespace Dps16Cal {

    const unsigned int PRINT_CAL_OFFSET_IN_HEX = 1;
    const unsigned int PRINT_CAL_GAIN_IN_HEX = 2;

    enum Dps16CalStatus {
	CalStat_noCalDataInEprom,
	CalStat_calDataGood,
	CalStat_calDataOutOfRevLevel,
    };

    const unsigned int calEEPROMDate          = 0x3284;
    const unsigned int calDataReadyInEPROM    = 0x5A5A;
    const unsigned int calDataRevision        = 0x0204;  // the higher 8 bit is board revision, and the lower 8 bit is Cal revision

    const int dpsCalPreambleSize              = 0x100;
    const unsigned int segmentSize            = 0x200;

    const unsigned int dpsCalStart            = 0x0;

    const int numOfWordsPerCalDate = 4;

    const int numOfNistRefValues = 6;
    const int numOfNistCalValues = numOfNistRefValues + numOfWordsPerCalDate + 10;

    enum Dps16NistCalOffset {
	nistRefStart           = dpsCalPreambleSize - numOfNistCalValues,
	nistCalDate            = nistRefStart,
	nistRef3v              = nistCalDate + numOfWordsPerCalDate,
	nistRefGrnd            ,
	nistRef3ohms           ,
	nistRef30ohms          ,
	nistRef3Kohms          ,
	nistRef30Kohms         ,
	spare1                 ,
	spare2        
    };

    enum Dps16CalOffset {
	adc4vGainAdrs              = 0x00,
	adc8vGainAdrs          ,
	forceVoltageGainAdrs   ,
	iclampGainAdrs         ,
	iclampOffsetAdrs       ,

	softCal200uAGainAdrs   ,
	softCal2mAGainAdrs     = softCal200uAGainAdrs + dps16::numSegment_200uA,
	softCal200mAGainAdrs   = softCal2mAGainAdrs   + dps16::numSegment_2mA,
	softCal2AGainAdrs      = softCal200mAGainAdrs + dps16::numSegment_200mA,

	adc4vOffsetAdrs        = softCal2AGainAdrs    + dps16::numSegment_2A,
	adc8vOffsetAdrs        ,
	forceVoltageOffsetAdrs ,

	softCal200uAOffsetAdrs ,
	softCal2mAOffsetAdrs   = softCal200uAOffsetAdrs + dps16::numSegment_200uA,
	softCal200mAOffsetAdrs = softCal2mAOffsetAdrs   + dps16::numSegment_2mA,
	softCal2AOffsetAdrs    = softCal200mAOffsetAdrs +  dps16::numSegment_200mA,
    
	softCal200uABoundaryAdrs = softCal2AOffsetAdrs      +  dps16::numSegment_2A,  
	softCal2mABoundaryAdrs   = softCal200uABoundaryAdrs +  dps16::numSegment_200uA,
	softCal200mABoundaryAdrs = softCal2mABoundaryAdrs   +  dps16::numSegment_2mA,
	softCal2ABoundaryAdrs    = softCal200mABoundaryAdrs +  dps16::numSegment_200mA,
      
	adcCalDateAdrs         = softCal2ABoundaryAdrs    +  dps16::numSegment_2A,
	forcVoltageCalDateAdrs = adcCalDateAdrs + numOfWordsPerCalDate,
	iMeasureCalDateAdrs    = forcVoltageCalDateAdrs + numOfWordsPerCalDate,
	iClampCalDateAdrs      = iMeasureCalDateAdrs + numOfWordsPerCalDate,

	lastOffSetOfAdpsAdrs   = iClampCalDateAdrs + numOfWordsPerCalDate
     };

    const unsigned int dpsElementCalMemSize  = ( ( lastOffSetOfAdpsAdrs / 128 ) + 1 ) * 128;

    const unsigned int dpsCalDataSize =  dpsCalPreambleSize + (  dpsElementCalMemSize * dps16::numPhysicalDPS );

    enum Dps16CalDir {
	Dps16CalDirCalDataReady = 0,
	Dps16CalDirCalDataEEPROMDate,
	Dps16CalDirChkSum,
	Dps16CalDirCalRev,
	Dps16CalDirNistCalStart,
	Dps16CalDirADpsCalSize,
	Dps16CalDirADpsCalStart,
    };

}

class CSCDps16CalContainerInitalizer 
{
 public:
    CSCDps16CalContainerInitalizer ( );
};

class CalValue 
{
 public:
    CalValue ( ) {
	value      = 0xC5C5;
	epromValue = 0xD5D5;
	address    = 0x555555;
    }

    double value;
    unsigned int epromValue;
    unsigned int address;
};

class CSCDps16CalContainerBase 
{
 public:

    virtual ~CSCDps16CalContainerBase ( ) { }

    virtual void setCalValuesFromEprom ( const EpromValueList& vlaue ) = 0;

    virtual void writeCalValues ( CSCDps16Eeprom& dpsEeprom );

    virtual void print (std::ostream&  oStream ) { 
	oStream << "Print not done yet" << std::endl ;
    }

    void setCalDate   ( );

    void setCalDateFromEprom   (  const EpromValueList& vlaue );

    static void displayTime ( std::ostream&  oStream,
			      struct tm&     tmDate );

    static void getGmTime ( struct tm& tmDate );

    static void unPackTm ( struct tm& t, 
			   const std::vector<unsigned int>& tmPacked );

    static void packTm ( const struct tm& t,
			 std::vector<unsigned int>&  tmPacked );

    void getPackedCalDate ( EpromAddressValueMap& adrsValueMap ) const;
			 

    void print ( std::ostream&        oStream,
		 const std::string&   msg, 
		 const CalValue&      cal,
		 bool                 printEpromValue = true);

    void print ( std::ostream&  oStream,
		 double         calGain,
		 double         calOffset,
		 bool           printEndOfLine = true,
		 unsigned int   printFlagHex = 0);


 protected:
    CSCDps16CalContainerBase ( );

    void displayCalDate ( std::ostream&  oStream ) { 
	displayTime ( oStream, m_calDate );
    }


    unsigned int        toEpromAddress ( int index );

    virtual csc::UINT32 gainToEpromValue ( double gain, double gainMax );
    virtual csc::UINT32 offsetToEpromValue ( double offset, double offsetMax );

    virtual double      epromValueToGain ( csc::UINT32 gain, double gainMax );
    virtual double      epromValueToOffset ( csc::UINT32 offset, double offsetMax );

    virtual void        getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const = 0 ;

    void                setAddress ( int baseAddress );

private :
    struct tm                 m_calDate;
    std::vector<unsigned int> m_packedCalTime;
    int                       m_calDateAddressOffset;
};


class CSCDps16ImeasureCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16ImeasureCalContainer ( int addressOffset );

    ~CSCDps16ImeasureCalContainer (  ) { }

    void setToDefault ( );

    void setOneRangeCalValues ( dps16::MeasSourceCal currentRange,
				const std::vector<double>& gain,
				const std::vector<double>& offset,
				const std::vector<double>& boundary );

    void getOneRangeCalValues ( dps16::MeasSourceCal currentRange,
				std::vector<double>& gain,
				std::vector<double>& offset,
				std::vector<double>& boundary ) const;

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream,
		 int            whichOne );

    static void startUpInit( );

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );
    int  currentRangeToCurrentRangeIndex (  dps16::MeasSourceCal currentRange ) const;

 private:
    CSCDps16ImeasureCalContainer ( );

 private:
    int	        m_addressOffset;
    CalValue    m_gainCurrent[ dps16::numOfCurrentRanges ][ dps16::maxSegment ];
    CalValue    m_offsetCurrent[ dps16::numOfCurrentRanges ][ dps16::maxSegment ] ;
    CalValue    m_boundary_Current[ dps16::numOfCurrentRanges ][ dps16::maxSegment ];

    const static std::string rangeName[ dps16::numOfCurrentRanges ];

    const static int gainAddress [ dps16::numOfCurrentRanges ];
    const static int offsetAddress [ dps16::numOfCurrentRanges ];
    const static int boundaryAddress [ dps16::numOfCurrentRanges ];

    const static int    maxSegment[ dps16::numOfCurrentRanges ];
    const static double boundaryMax [ dps16::numOfCurrentRanges ];
    const static double offsetMax [ dps16::numOfCurrentRanges ];
    const static double gainMax [ dps16::numOfCurrentRanges ];

    static std::map<dps16::MeasSourceCal, int> m_measSrcCalToIndexMap;
};


class CSCDps16IClampCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16IClampCalContainer ( int addressOffset );

    ~CSCDps16IClampCalContainer (  ) { }

    void setToDefault ( );

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setCalValues ( double gain, 
			double offset );

    void getCalValues ( double& gain, 
			double& offset ) const;

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );

 private:
    CSCDps16IClampCalContainer (  );

 private:
    int	        m_addressOffset;
    CalValue    m_iClampGain;
    CalValue    m_iClampOffset;
};

class CSCDps16VForceCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16VForceCalContainer ( int addressOffset );

    ~CSCDps16VForceCalContainer (  ) { }

    void setToDefault ( );

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setCalValues ( double gain, 
			double offset );

    void getCalValues ( double& gain, 
			double& offset ) const;

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );
		 

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );

 private:
    CSCDps16VForceCalContainer (  );

 private:
    int	        m_addressOffset;
    CalValue    m_VForceGain;
    CalValue    m_VForceOffset;
};

class CSCDps16AdcCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16AdcCalContainer ( int addressOffset );

    ~CSCDps16AdcCalContainer (  ) { }

    void setToDefault ( );

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setCalValues ( double vm4vGainCal, 
			double vm4vOffsetCal,
			double vm8vGainCal, 
			double vm8vOffsetCal );

    void getCalValues ( double& vm4vGainCal, 
			double& vm4vOffsetCal,
			double& vm8vGainCal, 
			double& vm8vOffsetCal ) const;

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );

 private:
    CSCDps16AdcCalContainer (  );

 private:
    int	       m_addressOffset;

    CalValue   m_v4AdcGain;
    CalValue   m_v4AdcOffset;

    CalValue   m_v8AdcGain;
    CalValue   m_v8AdcOffset;

};


class CSCDps16VreferenceCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16VreferenceCalContainer ( int addressOffset );

    ~CSCDps16VreferenceCalContainer ( ) { }

    void setToDefault ( );

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setCalValues ( double ref3v, 
			double refGnd );

    void getCalValues ( double& ref3v, 
			double& refGnd ) const;

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );

 private:
    CSCDps16VreferenceCalContainer (  );

 private:
    int	        m_addressOffset;
    CalValue    m_ref3v;
    CalValue    m_refGrnd;

};

class CSCDps16RreferenceCalContainer : public CSCDps16CalContainerBase 
{
 public:
    CSCDps16RreferenceCalContainer ( int addressOffset );

    ~CSCDps16RreferenceCalContainer (  ) { }

    void setToDefault ( );

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setCalValues ( double ref3ohms, double ref30ohms, 
			double ref3Kohms, double ref30Kohms );

    void getCalValues ( double& ref3ohms, double& ref30ohms, 
			double& ref3Kohms, double& ref30Kohms ) const;

    virtual void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );

 protected:
    void setAddress ( );
    void convertToEpromValues ( );
    void convertFromEpromValues ( );

 private:
    CSCDps16RreferenceCalContainer (  );

 private:
    int	         m_addressOffset;

    CalValue     m_ref3ohms;
    CalValue     m_ref30ohms;
    CalValue     m_ref3Kohms;
    CalValue     m_ref30Kohms;

};

class CSCDps16AdpsCalContainer 
{

 public:
    CSCDps16AdpsCalContainer ( int dpsNum );

    void setCalsToDefaultValues (  );

    void print ( std::ostream&  oStream,
		 bool           printEpromValue );

    void print ( std::ostream&  oStream );

    void printAdcCal ( std::ostream&  oStream );

    void printVforceCal ( std::ostream&  oStream );
			  
    void printIClampCal ( std::ostream&  oStream ); 

    void printImeasCal ( std::ostream&  oStream,
			 int                  whichOne );

    void getEpromCalValuesAndAddress ( EpromAddressValueMap& adrsValueMap ) const;

    void setCalValuesFromEprom ( const EpromValueList& vlaue );

    void setAdcCalDate ( );

    void setAdcCal ( double v4AdcCal, 
		     double v4AdcOffsetCal,
		     double v8AdcGainCal, 
		     double v8AdcOffsetCal );
  
    void getAdcCal ( double& v4AdcCal, 
		     double& v4AdcOffsetCal,
		     double& v8AdcGainCal, 
		     double& v8AdcOffsetCal ) const;

    void writeAdcCal ( CSCDps16Eeprom& dpsEeprom );

    void setVforceCalDate ( );

    void setVforceCal ( double vForceGain, 
			double vForceOffset );

    void getVforceCal ( double& vforceGain, 
			double& vforceOffset ) const;

    void writeVforceCal ( CSCDps16Eeprom& dpsEeprom );

    void setIClampCalDate ( );

    void setIClampCal ( double iclampGain, 
			double iclampOffset );

    void getIClampCal ( double& iclampGain, 
			double& iclampOffset ) const;

    void writeIClampCal ( CSCDps16Eeprom& dpsEeprom );

    void setImeasureCalDate ( );

    void setImeasureSgmentCal ( dps16::MeasSourceCal currentRange,
				const std::vector<double>& gain,
				const std::vector<double>& offset,
				const std::vector<double>& boundary );

    void getImeasureSgmentCal ( dps16::MeasSourceCal currentRange,
				std::vector<double>& gain,
				std::vector<double>& offset,
				std::vector<double>& boundary ) const;

    void writeImeasureCal ( CSCDps16Eeprom& dpsEeprom );

    unsigned int addressOffset ( ) { return m_addressOffset; }

 protected:
  
 private:
    CSCDps16AdpsCalContainer ( );

    int                              m_dpsNumber;
    int			             m_addressOffset;

    CSCDps16VForceCalContainer       m_vForceCal;
    CSCDps16IClampCalContainer       m_iClampCal;
    CSCDps16AdcCalContainer          m_adcCal;
    CSCDps16ImeasureCalContainer     m_iMeasureCal;

};

class CSCDps16CalContainer 
{
 public:
    typedef std::vector<CSCDps16AdpsCalContainer*> ADpsCalContainersList;

    CSCDps16CalContainer(csc::UINT32 slot);
    ~CSCDps16CalContainer ( );

    void initCal ( bool saveCalData = true );

    Dps16Cal::Dps16CalStatus readCal ( );


    void printCal ( std::ostream&  oStream,
		    bool           perDps = false );
    
    void setCalsToDefaultValues ( );

    void setNistCalDate ( unsigned int dpssCaled );

    void setAdcCalDate ( unsigned int dpssCaled );

    void setVforceCalDate ( unsigned int dpssCaled );

    void setIClampCalDate ( unsigned int dpssCaled );

    void setImeasureCalDate ( unsigned int dpssCaled );

    void setNistRref ( double ref3ohm,  double ref30ohm,
		       double ref3Kohm, double ref30Kohm);

    void getNistRref ( double& ref3ohm,  double& ref30ohm,
		       double& ref3Kohm, double& ref30Kohm) const;

    void setNistVref ( double ref3v, double refGrnd );

    void getNistVref ( double& ref3v, double& refGrnd ) const;

    void writeNistCal ( );

    void setAdcCal ( const std::vector<double>& v4measureCal, 
		     const std::vector<double>& v4measureOffsetCal,
		     const std::vector<double>& v8measureGainCal, 
		     const std::vector<double>& v8measureOffsetCal );

    void getAdcCal ( int dpsNum,
		     double& v4measureCal, 
		     double& v4measureOffsetCal,
		     double& v8measureGainCal, 
		     double& v8measureOffsetCal ) const;

    void getAdcCal ( std::vector<double>& v4measureCal, 
		     std::vector<double>& v4measureOffsetCal,
		     std::vector<double>& v8measureGainCal, 
		     std::vector<double>& v8measureOffsetCal ) const;

    void writeAdcCal ( );

    void setVforceCal ( const std::vector<double>& vforceGain, 
			const std::vector<double>& vforceOffset );

    void getVforceCal ( int dpsNum,
			double& vforceGain, 
			double& vforceOffset ) const;

    void getVforceCal ( std::vector<double>& vforceGain, 
			std::vector<double>& vforceOffset ) const;

    void setIClampCal ( const std::vector<double>& iclampGain, 
			const std::vector<double>& iclampOffset );

    void getIClampCal ( int dpsNum,
			double& iclampGain, 
			double& iclampOffset ) const;

    void getIClampCal ( std::vector<double>& iclampGain, 
			std::vector<double>& iclampOffset ) const;

    void writeVforceCal ( );
    
    void writeIClampCal (  );

    void setAdpsImeasureSgmentCal ( int dpsNum,
				    dps16::MeasSourceCal currentRange,
				    const std::vector<double>& gain,
				    const std::vector<double>& offset,
				    const std::vector<double>& boundary );

    void getAdpsImeasureSgmentCal ( int dpsNum,
				    dps16::MeasSourceCal currentRange,
				    std::vector<double>& gain,
				    std::vector<double>& offset,
				    std::vector<double>& boundary ) const;

    void writeImeasureCal ( );

 protected:

    void writeCalToEeprom ( );

    void writePreamble ( );

    Dps16Cal::Dps16CalStatus checkIfCalDataInEprom ( );

    typedef  std::vector<double> arrayOfVectors[ NUM_OF_DPS ];
    void displaySegmentedCal ( const std::string& calTitle,
			       arrayOfVectors& gain,
			       arrayOfVectors& offset,
			       arrayOfVectors& boundary,
			       int numberOfSegments );

 private:
    CSCDps16CalContainer ( );

    void printPerDps ( std::ostream&  oStream );

    void print ( std::ostream&  oStream );

    void displayAdcCalHeader ( std::ostream&  oStream ); 
    
    void displayVforceCalHeader ( std::ostream&  oStream,
				  const std::string&   calType );

    void displayImeasureCalHeader1 ( std::ostream&  oStream,
				     const std::string&   col1,
				     const std::string&   col2 );

 private:
    Dps16Cal::Dps16CalStatus m_calStatus;

    bool                     m_testerOnLine;
    int			     m_slot;

    unsigned int 	     m_calRev;

    CSCDps16Eeprom	    *m_dpsEeprom;
    ADpsCalContainersList    m_dpsCalContainers;

    CSCDps16VreferenceCalContainer*   m_vRefCal;
    CSCDps16RreferenceCalContainer*   m_rRefCal;
};
  
#endif // __CSC_DPS16_CAL_CONTAINER_H__
