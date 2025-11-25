#ifndef _CSC_APG_RESOURCEPERSIGNAL_INTERFACE_H_
#define _CSC_APG_RESOURCEPERSIGNAL_INTERFACE_H_

#include <vector>
#include "CscDmdApi.h"


/**
 Description:
 \n The Algorithmic Pattern Generator (APG) ResourceSignal Interface class defines the interfaces
 allowing users to access the APG set/get counter groups,  loop counters, dgram and Uram load value filed 
 APIs. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to enable access to the APG Resource related API's.
 */
class CSCAPGResourcePerSignalInterface 
{
   public:
       virtual ~CSCAPGResourcePerSignalInterface() {}

 
      /**
        Retrieves the specified counter group counter infomation from hardware. 
        \par synopsis cscTester->APGResource()->Signal()->getAPGCounterGroupCounter(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int y, unsigned int &x);
        \param [in] cg - specified counter group id
	\arg CSC::DMD::APG_CGA
	\arg CSC::DMD::APG_CGB
	\arg CSC::DMD::APG_CGC
	\arg CSC::DMD::APG_CGD
	\arg CSC::DMD::APG_CGE
	\arg CSC::DMD::APG_CGF 
        \param [out] z,y,x - the values read back from hardware 
        \return void 
        \par Example
        \code
        unsigned int z, y, x;

        // read back from hardware
        cscTester->APGResource-()->Signal("signame")->getAPGCounterGroupCounter(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void getAPGCounterGroupCounter(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x) =0 ;

 
      /**
        Retrieves the specified counter group compare infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGCounterGroupCmp(const CSC::DMD::CSCAPGCounterGroup cg,unsigned int &z, unsigned int &y,unsigned int &x);
        \param [in] cg - specified counter group id
	\arg CSC::DMD::APG_CGA
	\arg CSC::DMD::APG_CGB
	\arg CSC::DMD::APG_CGC
	\arg CSC::DMD::APG_CGD
	\arg CSC::DMD::APG_CGE
	\arg CSC::DMD::APG_CGF 
        \param [out] z,y,x - the values read back from hardware
        \return void 
        \par Example
        \code
        unsigned int z, y, x;

        // read back from hardware
        cscTester->APGResource()->Signal("signame")->getAPGCounterGroupCmp(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void getAPGCounterGroupCmp(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x) =0 ;


      /**
        Retrieves the specified counter group enable infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGCounterGroupIdx(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x);
        \param [in] cg - specified counter group id
	\arg CSC::DMD::APG_CGA
	\arg CSC::DMD::APG_CGB
	\arg CSC::DMD::APG_CGC
	\arg CSC::DMD::APG_CGD
	\arg CSC::DMD::APG_CGE
	\arg CSC::DMD::APG_CGF 
        \param [out] z,y,x - the values read back from hardware 
        \return void 
        \par Example
        \code
        unsigned int z, y, x;

        // read back from hardware
        cscTester->APGResource-()->Signal("signame")->getAPGCounterGroupIdx(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void getAPGCounterGroupIdx(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x)  =0;

       /**
        Retrieves the specified counter group enable infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGCounterGroupMsk(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x);
        \param [in] cg - specified counter group id
	\arg CSC::DMD::APG_CGA
	\arg CSC::DMD::APG_CGB
	\arg CSC::DMD::APG_CGC
	\arg CSC::DMD::APG_CGD
	\arg CSC::DMD::APG_CGE
	\arg CSC::DMD::APG_CGF 
        \param [out] z,y,x - the values read back from hardware 
        \return void 
        \par Example
        \code
        unsigned int z, y, x;

        // read back from hardware
        cscTester->APGResource-()->Signal("signame")->getAPGCounterGroupMsk(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void getAPGCounterGroupMsk(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x)  =0;

  
     /**
        Retrieves the specified counter group infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGCounterGroupPre(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x);
        \param [in] cg - specified counter group id
	\arg CSC::DMD::APG_CGA
	\arg CSC::DMD::APG_CGB
	\arg CSC::DMD::APG_CGC
	\arg CSC::DMD::APG_CGD
	\arg CSC::DMD::APG_CGE
	\arg CSC::DMD::APG_CGF 
        \param [out] z,y,x - the values read back from hardware
        \return void 
        \par Example
        \code
        unsigned int z, y, x;
         // read back from hardware
        cscTester->APGResource()->Signal("signame")->getAPGCounterGroupPre(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void getAPGCounterGroupPre(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &z, unsigned int &y, unsigned int &x)  =0;


     /**
        Retrieves the specified loop counter infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGLoopCounter(const CSC::DMD::CSCAPGCounterGroup cg, unsigned int &loopcnt);
        \param [in] lc - specified loop counter id
	\arg CSC::DMD::APG_LC0
	\arg CSC::DMD::APG_LC1
	\arg CSC::DMD::APG_LC2
	\arg CSC::DMD::APG_LC3 
        \param [out] loopcnt- the values read back from hardware
        \return void 
        \par Example
        \code
        unsigned int loopcnt;
        CSC::DMD::CSCAPGLoopCounter lc=CSC::DMD::APG_LC0;

        // read back from hardware
        cscTester->APGResource()->Signal("signame")->getAPGLoopCounter(lc, loopcnt);
        \endcode
       */
       virtual void getAPGLoopCounter(const CSC::DMD::CSCAPGLoopCounter lc, unsigned int &loopcnt) =0 ;

    /**
        Retrieves the specified DG ram out word infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGDgramOutWord(const CSC::DMD::CSCAPGDG dg, unsigned int addr, unsigned int &word);
        \param [in] dg - specified DG ram  id, could be CSC::DMD::APG_DGA or CSC::DMD::APG_DGB 
        \param [in] addr - address of the DG ram , should be 0-63
        \param [out] word- the 36 bit value read back from hardware 
        \return void 
        \par Example
        \code
        unsigned int word;
        unsigned int addr=32;
        CSC::DMD::CSCAPGDG dg=CSC::DMD::APG_DGA;
        // read back from hardware
        cscTester->APGResource()->Signal("signame")->getAPGDGramOutWord(dg, addr, word);
        \endcode
       */
       virtual void getAPGDgramOutWord(const CSC::DMD::CSCAPGDG dg, const unsigned int addr, unsigned int &word) =0 ;


    /**
        Retrieves the specified DG ram input dataword infomation from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getAPGDgramInaWord(const CSC::DMD::CSCAPGDG dg, addr, &word);
        \param [in] dg - specified DG ram  id, could be CSC::DMD::APG_DGA or CSC::DMD::APG_DGB 
        \param [in] addr - address of the DG ram , should be 0-63
        \param [out] word - the 36 bit value read back from hardware 
        \return void 
        \par Example
        \code
        unsigned int word;
        unsigned int addr=32;
        CSC::DMD::CSCAPGDG dg=CSC::DMD::APG_DGA;
        // read back from hardware
        cscTester->APGResource()->Signal("signame")->getAPGDGramInputDataWord(dg, addr, word);
        \endcode
       */
       virtual void getAPGDgramInWord(const CSC::DMD::CSCAPGDG dg, const unsigned int addr, unsigned int &word) =0 ;


   /**
        Retrieves the specified Uram load value field infomation from hardware.
        \par synopsis cscTester->APGResource()->->Signal()->getURMLoadValField(const unsigned int addr, const CSC::DMD::CSCUramLoadField field, unsigned int &val);
        \param [in]  field- could be one of (CSC::DMD::X_LOADFIELD, CSC::DMD::Y_LOADFIELD, CSC::DMD::Z_LOADFIELD)
        \param [in] addr - address of the Uram, should be 0-2047
        \param [out] val- the values get back from hardware 
        \return void 
        \par Example
        \code
        unsigned int val;
        unsigned int addr=32;
        CSC::DMD::CSCUramLoadField field=CSC::DMD::X_LOADFIELD;
   
        // read back from hardware
        cscTester->APGResource()->Signal("signame")->getURAMLoadValField( addr, field, val);
        \endcode
       */
       virtual void getURAMLoadValField(const unsigned int addr, const CSC::DMD::CSCUramLoadField field, unsigned int &val) =0 ;

   /**
        Retrieves concurrent cycle counter value from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getConcurrentCycleCount();
        \return unsigned int 
        \par Example
        \code
        cout << "Number of concurrent cycles = " << cscTester->APGResource()->Signal("signame")->getConcurrentCycleCount() << endl;
        \endcode
       */
       virtual unsigned int getConcurrentCycleCount() = 0;

   /**
        Retrieves APG tagged cycle counter value from hardware.
        \par synopsis cscTester->APGResource()->Signal()->getTaggedCycleCount();
        \return unsigned int 
        \par Example
        \code
        cout << "Number of APG tagged cycles = " << cscTester->APGResource()->Signal("signame")->getTaggedCycleCount() << endl;
        \endcode
       */
       virtual unsigned int getTaggedCycleCount() = 0;

   /**
        Returns the concurrent cycle counter value of the first mismatch between tag counters.
        \par synopsis cscTester->APGResource()->Signal()->getDiscrepantConcurrentCycle();
        \return unsigned int 
        \par Example
        \code
        cout << "Concurrent cycle counter value at the first mismatch = " << cscTester->APGResource()->Signal("signame")->getDiscrepantConcurrentCycle() << endl;
        \endcode
       */
    virtual unsigned int getDiscrepantConcurrentCycle() = 0;
};
#endif
