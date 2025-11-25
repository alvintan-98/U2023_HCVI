#ifndef HSIO_WAVEFORM_MANAGER_H
#define HSIO_WAVEFORM_MANAGER_H

#include <HsioSupport.h>
#include "hsio_sequence_manager.h"
#include "serdes/hsio/hsio_consts.h"

// Public enumerations

// ---------------------------------------------------------------------------

// Forward declaration
class HSIO_WAVEFORM;
class HSIO_SEND_WAVEFORM;
class HSIO_CAPTURE_WAVEFORM;
class HSIO_WAVEFORM_MANAGER;

// ---------------------------------------------------------------------------

//
// This class holds the data for hsio waveform definition
//

class HSIO_WAVEFORM {

public:
    HSIO_WAVEFORM (const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource);
    HSIO_WAVEFORM (const StringS &waveformName);
    virtual ~HSIO_WAVEFORM ();

    const char *getName () const;
    const UTL::PinML getPins () const;
    const unsigned int getNumSymbols () const;
    const HSIO_DATA_SOURCE_TYPE getDataSourceType() { return _dataSource; }
    void setDataSourceType(HSIO_DATA_SOURCE_TYPE dataSourceType) { _dataSource = dataSourceType; }

    virtual void setWaveformDataPatId (const int patId);
    virtual int  getWaveformDataPatId () const;
    virtual void setWaveformDataAddress (const int addr);
    virtual int  getWaveformDataAddress () const;
    UTL_SERDES_WAVEFORM *getSerdesWaveform (bool ReportError = true) const;
    UTL_SERDES_DATASET  *getSerdesDataset  (bool ReportError = true) const;

    // Pure virtual method, so no one could create instance of HSIO_WAVEFORM directly.
    virtual void debugDump (FILE *fp = stderr, int indent = 0) const = 0;

private:
    // no default constructor
    HSIO_WAVEFORM ();

    // no default copy constructor and default assignment operator
    HSIO_WAVEFORM (const HSIO_WAVEFORM &other);
    HSIO_WAVEFORM &operator= (const HSIO_WAVEFORM &other);

    // Private members of the class
    std::string _waveformName;
    HSIO_DATA_SOURCE_TYPE _dataSource;

/*     // HELP, Niraj: Temp. Duplicated definition of members from UTL_WAVEFORM (to be removed later) */
/*     PinML _pins; */
/*     unsigned int _symbolCount; */
}; // class HSIO_WAVEFORM

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//
// This class holds the data for hsio send waveform definition
//

class HSIO_SEND_WAVEFORM : public HSIO_WAVEFORM {

public:
    HSIO_SEND_WAVEFORM (const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource);
    HSIO_SEND_WAVEFORM (const StringS &waveformName);
    virtual ~HSIO_SEND_WAVEFORM ();

    virtual void setWaveformDataPatId (int patId);
    virtual int getWaveformDataPatId () const;
    virtual void setWaveformDataAddress (int addr);
    virtual int getWaveformDataAddress () const;

    virtual void debugDump (FILE *fp = stderr, int indent = 0) const;

private:
    // no default constructor
    HSIO_SEND_WAVEFORM ();

    // no default copy constructor and default assignment operator
    HSIO_SEND_WAVEFORM (const HSIO_SEND_WAVEFORM &other);
    HSIO_SEND_WAVEFORM &operator= (const HSIO_SEND_WAVEFORM &other);

    // Private members of the class

    // Master copy pattern id
    int _waveformDataPatId;
    // Master copy pattern address
    int _waveformDataAddr;
}; // class HSIO_SEND_WAVEFORM

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

//
// This class holds the data for hsio capture waveform definition
//

class HSIO_CAPTURE_WAVEFORM : public HSIO_WAVEFORM {

public:
    HSIO_CAPTURE_WAVEFORM (const StringS &waveformName, HSIO_DATA_SOURCE_TYPE dataSource);
    HSIO_CAPTURE_WAVEFORM (const StringS &waveformName);
    virtual ~HSIO_CAPTURE_WAVEFORM ();

    virtual void setWaveformDataPatId (int patId);
    virtual int getWaveformDataPatId () const;
    virtual void setWaveformDataAddress (int addr);
    virtual int getWaveformDataAddress () const;

    virtual void debugDump (FILE *fp = stderr, int indent = 0) const;

private:
    // no default constructor
    HSIO_CAPTURE_WAVEFORM ();

    // no default copy constructor and default assignment operator
    HSIO_CAPTURE_WAVEFORM (const HSIO_CAPTURE_WAVEFORM &other);
    HSIO_CAPTURE_WAVEFORM &operator= (const HSIO_CAPTURE_WAVEFORM &other);

    // Private members of the class
    // Master copy pattern id
    int _waveformDataPatId;
    // Master copy pattern address
    int _waveformDataAddr;

}; // class HSIO_CAPTURE_WAVEFORM

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
//
// This class implements a manager for HSIO_WAVEFORMs.
//

class HSIO_WAVEFORM_MANAGER {
public:
    // destructor of waveform manager (removes all submitted waveforms)
    ~HSIO_WAVEFORM_MANAGER ();

    // static method to returns singleton instance
    static HSIO_WAVEFORM_MANAGER *getInstance ();

    // add a new SendWaveform to the waveform map. If one with the same name already exists, replace it
    HSIO_WAVEFORM *addSendWaveform (const StringS &waveformName, const UnsignedM2D &dataArray, HsioMemoryType memoryType);

    // add a new CaptureWaveform to the waveform map. If one with the same name already exists, replace it
    HSIO_WAVEFORM *addCaptureWaveform (const StringS &waveformName);

    // add a new CaptureWaveform to the waveform map. If one with the same name already exists, replace it
    HSIO_WAVEFORM *addCaptureWaveform (const StringS &waveformName, HsioMemoryType memoryType);

    // add a new CaptureWaveform to the waveform map. If one with the same name already exists, replace it
    HSIO_WAVEFORM *addCaptureWaveform (const StringS &waveformName, const UnsignedM2D &expectArray, HsioMemoryType memoryType);

    // find the HSIO_WAVEFORM with this name, if any
    HSIO_WAVEFORM *findWaveform (const char * name) const;

    // remove the waveform with this name.
    bool removeWaveform (const char * name);

    // remove all waveforms
    bool removeAllWaveforms ();

    // Collect the waveform data
    bool collectWaveformData (const StringS &sequenceName, const StringS &waveformName, UnsignedM2D &data);

    void debugDump (FILE *fp = stderr, int indent = 0) const;

private:
    // Constructor made private since this object is suppose to be singleton
    HSIO_WAVEFORM_MANAGER ();

    // no default copy constructor and default assignment operator
    HSIO_WAVEFORM_MANAGER (const HSIO_WAVEFORM_MANAGER &other);
    HSIO_WAVEFORM_MANAGER &operator= (const HSIO_WAVEFORM_MANAGER &other);

    // Private members of the class
    typedef std::map<std::string, HSIO_WAVEFORM *> HSIO_WAVEFORM_Map;
    HSIO_WAVEFORM_Map _waveforms;

    static HSIO_WAVEFORM_MANAGER *_instance;
}; // class HSIO_WAVEFORM_MANAGER

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
#endif // #ifndef HSIO_WAVEFORM_MANAGER_H
