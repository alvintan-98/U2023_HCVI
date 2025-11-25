#ifndef _CSC_APG_RESOURCE_INTERFACE_H_
#define _CSC_APG_RESOURCE_INTERFACE_H_

#include <vector>
#include "CSCAPGResourcePerSignalInterface.h"

/**
 Description:
 \n The Algorithmic Pattern Generator (APG) Resource Interface class defines the interfaces
 allowing users to access the APG set/get counter groups,  loop counters, dgram and Uram load value filed 
 APIs. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to enable access to the APG Resource related API's.
 */
class CSCAPGResourceInterface 
{
   public:
       virtual ~CSCAPGResourceInterface() {}

       /**
       Retrieves the APG Resource Signal object for the specified signal name or signal group. 
       the signal name decides which slot to access
       \par synopsis cscTester->APGResource()->Signal(const std::string& name)
       \param [in] name - specified signal name
       \return CSCAPGResourceSignalInterface *
       \par Example 
       \code
       CSC::DMD::CSCAPGCounterGroup  cg;
       unsigned long z, y, x;
       CSCAPGResourceSignalInterface* apgRsSignal;

       apgRsSignal = cscTester->APGResource()->Signal("mySignal");
       apgReSignal->getAPGCounterGroupCounter(cg, z, y, x);

       // or combine them together
       cscTester->APGResource()->Signal("mySignal")->getAPGCounterGroupCounter(cg, z, y, x);
       \endcode
    */ 
    virtual CSCAPGResourcePerSignalInterface * Signal(const std::string &name) = 0;


      /**
        Set the specified data into corresponding counter group counter to hardware.
        \par synopsis cscTester->APGResource()->setAPGCounterGroupCounter(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long  z, const unsigned long y, const unsigned long x);
        \param [in] cg - specified counter group id, could be one of (CSC::DMD::APG_CGA, CSC::DMD::APG_CGB, CSC::DMD::APG_CGC, CSC::DMD::APG_CGD, CSC::DMD::APG_CGE, CSC::DMD::APG_CGF) 
        \param [in] z,y,x - the setting values
        \return void 
        \par Example
        \code
        unsigned long z, y, x;
        z=0xFF;
        y=0xFFFF;
        x=0xFFFF;
       * 
       // set values to hardware
        cscTester->APGResource()->setAPGCounterGroupCounter(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void setAPGCounterGroupCounter(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned int z, const unsigned int y, const unsigned int x) =0 ;

       /**
        Set the specified data into corresponding counter group index to hardware.
        \par synopsis cscTester->APGResource()->setAPGCounterGroupIdx(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long z, const unsigned long y, const unsigned long x);
        \param [in] cg - specified counter group id, could be one of (CSC::DMD::APG_CGA, CSC::DMD::APG_CGB, CSC::DMD::APG_CGC, CSC::DMD::APG_CGD, CSC::DMD::APG_CGE, CSC::DMD::APG_CGF) 
        \param [in] z,y,x - the setting values
        \return void 
        \par Example
        \code
        unsigned long z, y, x;
        z=0xFF;
        y=0xFFFF;
        x=0xFFFF;
        // set values to hardware
        cscTester->APGResource()->setAPGCounterGroupIdx(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void setAPGCounterGroupIdx(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned int z, const unsigned int y, const unsigned int x) =0 ;

      /**
        Set the specified data into corresponding counter group compare to hardware.
        \par synopsis cscTester->APGResource()->setAPGCounterGroupCmp(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long z, const unsigned long y, const unsigned long x);
        \param [in] cg - specified counter group id, could be one of (CSC::DMD::APG_CGA, CSC::DMD::APG_CGB, CSC::DMD::APG_CGC, CSC::DMD::APG_CGD, CSC::DMD::APG_CGE, CSC::DMD::APG_CGF) 
        \param [in] z,y,x - the setting values
        \return void 
        \par Example
        \code
        unsigned long z, y, x;
        z=0xFF;
        y=0xFFFF;
        x=0xFFFF;
        // set values to hardware
        cscTester->APGResource()->setAPGCounterGroupCmp(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void setAPGCounterGroupCmp(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned int z, const unsigned int y, const unsigned int x) =0 ;


      /**
        Set the specified data into corresponding counter group enable to hardware.
        \par synopsis cscTester->APGResource()->setAPGCounterGroupMsk(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long z, const unsigned long y, const unsigned long x);
        \param [in] cg - specified counter group id, could be one of (CSC::DMD::APG_CGA, CSC::DMD::APG_CGB, CSC::DMD::APG_CGC, CSC::DMD::APG_CGD, CSC::DMD::APG_CGE, CSC::DMD::APG_CGF) 
        \param [in] z,y,x - the setting values
        \return void 
        \par Example
        \code
        unsigned long z, y, x;
        z=0xFF;
        y=0xFFFF;
        x=0xFFFF;
        // set values to hardware
        cscTester->APGResource()->setAPGCounterGroupMsk(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void setAPGCounterGroupMsk(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned int z, const unsigned int y, const unsigned int x) =0 ;

      /**
        Set the specified data into corresponding counter group preset to hardware.
        \par synopsis cscTester->APGResource()->setAPGCounterGroupPre(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long z, const unsigned long y, const unsigned long x);
        \param [in] cg - specified counter group id, could be one of (CSC::DMD::APG_CGA, CSC::DMD::APG_CGB, CSC::DMD::APG_CGC, CSC::DMD::APG_CGD, CSC::DMD::APG_CGE, CSC::DMD::APG_CGF)
        \param [in] z,y,x - the setting values
        \return void 
        \par Example
        \code
        unsigned long z, y, x;
        z=0xFF;
        y=0xFFFF;
        x=0xFFFF;
 
        // set values to hardware
        cscTester->APGResource()->setAPGCounterGroupPRe(CSC::DMD::APG_CGB, z, y, x);
        \endcode
       */
       virtual void setAPGCounterGroupPre(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned int z, const unsigned int y, const unsigned int x) =0 ;

      /**
        Set the specified data into corresponding loop counter to hardware.
        \par synopsis cscTester->APGResource()->setAPGLoopCounter(const CSC::DMD::CSCAPGCounterGroup cg, const unsigned long loopcnt);
        \param [in] lc - specified loop counter id, could be CSC::DMD::APG_LC0, CSC::DMD::APG_LC1, CSC::DMD::APG_LC2, CSC::DMD::APG_LC3
        \param [in] loopcnt - the setting value
        \return void 
        \par Example
        \code
        unsigned long loopcnt=1234;
        CSC::DMD::CSCAPGLoopCounter lc=CSC::DMD::APG_LC0;
       
        // set values to hardware
        cscTester->APGResource()->setAPGLoopCounter(lc, loopcnt);
        \endcode
       */
       virtual void setAPGLoopCounter(const CSC::DMD::CSCAPGLoopCounter lc, const unsigned int loopcnt)  =0;

       /** 
	   \brief \a This API is deprecated. Use alternate definition.
       **/
       virtual void setAPGDgramOutWord(const CSC::DMD::CSCAPGDG dg,const unsigned int addr, const unsigned int word)=0;

      /**
        Set the specified data into the corresponding DG ram Output data hardware.
        \par synopsis cscTester->APGResource()->setAPGDgramOutWord(const CSC::DMD::CSCAPGDG dg, const unsigned long addr, const unsigned long long word);
        \param [in] dg - specified DG ram  id, could be CSC::DMD::APG_DGA or CSC::DMD::APG_DGB
        \param [in] addr - address of the DG ram,  should be 0-63
        \param [in] word - the 36 bit setting value
        \return void 
        \par Example
        \code
        unsigned long long word=0x33;
        unsigned long addr=32;
        CSC::DMD::CSCAPGDG dg=CSC::DMD::APG_DGA;
       
	// set values to hardware
        cscTester->APGResource()->setAPGDgramOutWord(dg, addr, word);
        \endcode
      */
       virtual void setAPGDgramOutWord(const CSC::DMD::CSCAPGDG dg,const unsigned int addr, const unsigned long long word)=0;
 

       /**
        Set the specified data into the corresponding DG ram Input dataword hardware.
        \par synopsis cscTester->APGResource()->setAPGDgramInWord(const CSC::DMD::CSCAPGDG dg, const unsigned long addr, const unsigned long word);
        \param [in] dg - specified DG ram  id, could be CSC::DMD::APG_DGA or CSC::DMD::APG_DGB
        \param [in] addr - address of the DG ram,  should be 0-63
        \param [in] word - the 36 bit setting value
        \return void 
        \par Example
        \code
        unsigned long long word=0x3F;
        unsigned long addr=32;
        CSC::DMD::CSCAPGDG dg=CSC::DMD::APG_DGA;
       
       // set values to hardware
        cscTester->APGResource()->setAPGDgramInWord(dg, addr, word);
        \endcode
       */
       virtual void setAPGDgramInWord(const CSC::DMD::CSCAPGDG dg,const unsigned int addr, const unsigned long long word)=0;

      /**
        Set the specified data into corresponding Uram load value field.
        \par synopsis cscTester->APGResource()->setURAMLoadValField(const unsigned long addr, const  CSC::DMD::CSCUramLoadField field, const unsigned long val);
        \param [in]  field- could be one of (CSC::DMD::X_LOADFIELD, CSC::DMD::Y_LOADFIELD, CSC::DMD::Z_LOADFIELD)
        \param [in] addr - address of the Uram, should be 0-2047
        \param [in] val- the setting value 
        \return void 
        \par Example
        \code
        unsigned long val;
        unsigned long addr=32;
        CSC::DMD::CSCUramLoadField field=CSC::DMD::X_LOADFIELD;

        // set values to hardware
        cscTester->APGResource()->setURAMLoadValField(addr, field, val);
        \endcode
       */
       virtual void setURAMLoadValField(const unsigned int addr, const CSC::DMD::CSCUramLoadField field, const unsigned int val) =0 ;

       /**
        Retrieves concurrent cycle counter value from hardware.
        \par synopsis cscTester->APGResource()->getConcurrentCycleCount();
        \return unsigned long 
        \par Example
        \code
        cout << "Number of concurrent cycles = " << cscTester->APGResource()->getConcurrentCycleCount() << endl;
        \endcode
       */
       virtual unsigned int getConcurrentCycleCount() = 0;

       /**
        Retrieves APG tagged cycle counter value from hardware.
        \par synopsis cscTester->APGResource()->getTaggedCycleCount();
        \return unsigned long 
        \par Example
        \code
        cout << "Number of APG tagged cycles = " << cscTester->APGResource()->getTaggedCycleCount() << endl;
        \endcode
       */
       virtual unsigned int getTaggedCycleCount() = 0;

       /**
        Returns the concurrent cycle counter value of the first mismatch between tag counters.
        \par synopsis cscTester->APGResource()->getDiscrepantConcurrentCycle();
        \return unsigned long 
        \par Example
        \code
        cout << "Concurrent cycle counter value at the first mismatch = " << cscTester->APGResource()->getDiscrepantConcurrentCycle() << endl;
        \endcode
       */
       virtual unsigned int getDiscrepantConcurrentCycle() = 0;
};
#endif
