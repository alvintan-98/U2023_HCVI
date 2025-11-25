#ifndef XS_DSP_CAPTURE_H
#define XS_DSP_CAPTURE_H

// ***************************************************************************** 
// XS_DSPCapt.h
// ***************************************************************************** 
#include "UnisonDriver.h"
#include <vector>

class XS_DSPCapt { 
 public:
    XS_DSPCapt(DigitalCaptureTypeS type, const PinML &pins, const StringS &name, const UnsignedS &maxWords, 
	       const UnsignedS &wordSize, const WordOrientationS &orient,
	       const StringS &captureRef);
    ~XS_DSPCapt();    

    bool debugDump(FILE* fp) const;

    // get functions for private member variables
    const DigitalCaptureTypeS& getType() const { return _type; }
    const PinML& getPins() const { return _pins; }
    const StringS& getName() const { return _name; }
    const StringS &getCaptureRef() const { return _captureRef; }
    const unsigned int getMaxWordCount() const { return _maxWordCount; }
    const unsigned int getWordSize() const { return _wordSize; }
    const WordOrientationS& getOrientation() const { return _orient; }

    // set functions for private member variables
    void setMaxWordCount(unsigned int wc) { _maxWordCount = wc; }
    void setWordSize(unsigned int ws) { _wordSize = ws; }
    void setOrientation(WordOrientationS o) { _orient = o; }

    // services this class provides
    void  readDSPCapture(UnsignedM1D &captureData, UnsignedS &offset, UnsignedS &length);
    void  readDSPCaptureCount(UnsignedM &retWordCount);
    void  waitForDSPCapture(const double &timeout, BoolM &timeoutStatus);  

 private:

    DigitalCaptureTypeS _type; // DIGITAL_CAPTURE_PARALLEL, DIGITAL_CAPTURE_SERIAL
    PinML _pins;
    StringS _name;
    StringS _captureRef;
    unsigned int _maxWordCount;
    unsigned int _wordSize;
    WordOrientationS _orient; // WORD_MSB_FIRST, WORD_LSB_FIRST     
};

//
// This class implements a manager for DSPCapts.
//

class XS_DSPCaptMgr {

 public:
    ~XS_DSPCaptMgr();

    bool debugDump(FILE* fp) const;

    // returns singleton instance
    static XS_DSPCaptMgr * getInstance(); 
                                                                            
    XS_DSPCapt * findDSPCapt(const StringS & name);

    XS_DSPCapt * addDSPCapt(DigitalCaptureTypeS type, const PinML &pins, const StringS& name, 
			    const StringS &captureRef, const UnsignedS &maxWords,
			    const UnsignedS &wordSize, const WordOrientationS &orient);
                                                         
    void  getDSPCaptureNames(StringS1D &name);
                                                                            
    void  getDSPCaptureInfo(const StringS& name, DigitalCaptureInfoStruct &value);
                                                                            
    void  clearDSPCaptureMap(const StringS& name = UTL_VOID);            

    void  startDSPCapture(const StringS1D &Names, const UnsignedS1D &offset, 
			   const UnsignedS1D &maxWords);
 private:
    // singleton
    XS_DSPCaptMgr();

    // no copies allowed
    XS_DSPCaptMgr(const XS_DSPCaptMgr &);
    XS_DSPCaptMgr & operator=(const XS_DSPCaptMgr &);

    typedef std::map<StringS, XS_DSPCapt*> XS_DSPCaptMap;
    XS_DSPCaptMap _dspCapts;

    static XS_DSPCaptMgr * _instance;
};

#endif // XS_DSP_CAPTURE_H
