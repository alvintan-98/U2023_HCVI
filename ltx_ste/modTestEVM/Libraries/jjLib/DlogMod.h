
#ifndef DLOGMOD_H
#define DLOGMOD_H

#include <Unison.h>

/////////////////////////////////////////////////////////////


class DlogMod {
public:

    //---------------------------------------------------------------------------------
     DlogMod();
    ~DlogMod();

    void        DlogOnStart     (UnsignedS DlogModMode);
    void        ValueLS         (const BasicVar & TestValue, const IntS & TestNum, TMResultM & localTMResult);    
    void        Text            (const StringS  & Text);
    void        DlogOnStop      ();


//void    DlogNoPin   (IntS TestNum, FloatM  measured_ms , FloatS ll , FloatS hl, StringS dlgUnits , StringS dlgStr , StringS bin , BoolM orFailed);
//void    DlogText    (StringS dlgText);


    //---------------------------------------------------------------------------------

// variables
public:

    BoolS       m_useMyDlist;
    UnsignedS   m_DlogModMode;
    UnsignedS   TNUM_FW;
    UnsignedS   VAL_FW;
    UnsignedS   runNumber;

private:
    //---------------------------------------------------------------------------------
    StringS     DSTR;  // delimiter




};  // needs ";" at end of class

// ordinary functions :

extern DlogMod DLOGMOD;  // create global DLOGMOD


#endif //  DLOGMOD_H
