//<unitTestName>UT_MessageDriverInterface.cpp</unitTestName>
//<unitTestFiles>CSCMessageDriverInterface.cpp
//CSCMessageDriverInterface.h
//CSCTHConfigMap.cpp
//CSCTHConfigMap.h
//</unitTestFiles>

#include <iostream>

#if defined(RHEL3) && defined (DEVICE_CMI)
#include "p9656_lib_jungo.h"
#endif

#include "CSCMessageDriverInterface.h"
#include "CDeviceException.h"
#include "OutputImpl.h"
#include "CSCStreamHandler.h"

#include "CSCTracer.h"

#include "testerbus/instrument/InstrumentInfo.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

//const uint64_t CPU_SPEED = 2396087000; //  bonaire CPU Speed (hz)
const int numIteration = 500;

/*
#ifdef CSC_BENCHMARK_EN
CSCTracer sendMsgBench ("sendMsgBench");
#endif
*/

using namespace std;
using namespace LTXC;

csc::teOnlineMode testerMode;

int test_sendMessage()
{

    int status = 0;     // status 0 is OK , bigger than 1 wrong
    int module = 0;
    int slot   = 0;
    int maxData = 100;
    csc::teInstrumentType insType;
    int group  = 0;
    bool CRC = false;
    bool notifyOnCompletion = false;
    csc::UINT32 data[maxData];
    csc::UINT32 numData = 0;
    csc::UINT32 expectData = 0x5555;
    csc::UINT32 actualData = 0;
    cout << endl << endl <<"---------------------------------------------------------------------------" <<endl ;
    cout << "TESTING sendMessage(module, slot)" << endl;

    CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    if( pMsgDrvIF == 0 ){
        return( ++status );
    }

    std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    pMsgDrvIF->getTestHeadConfig( slotConfigMapVec );

    if( slotConfigMapVec.empty() ){
        cout << "TH config empty" << endl;
        return status;
    }

    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVec is " << dec << size << endl;

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {


        module  = i->get_m_module();
        slot    = i->get_m_slot();
        insType = i->get_m_instrumentType();

        if (insType == csc::keInstrumentType_DPS16)
        {
           // reset dps
           pMsgDrvIF->writeData(module,slot,0x8,0xff);
           // set active DPS configuration
           data[0] = expectData;
           numData = 1;
           pMsgDrvIF->sendMessage(module,slot,0xf,group,insType,CRC,notifyOnCompletion,data,numData);
           // set active signal group table
           numData = 3;
           data[0] = 0x20000;
           data[1] = 0x0;
           data[2] = 0xff;
           pMsgDrvIF->sendMessage(module,slot,0x41,group,insType,CRC,notifyOnCompletion,data,numData);
           // set active site DPS site table
           numData = 8;
           data[0] = 0x21000;
           data[1] = 0x1;
           data[2] = 0x2;
           data[3] = 0x4;
           data[4] = 0x8;
           data[5] = 0xf0;
           data[6] = 0x0;
           data[7] = 0x0;

           pMsgDrvIF->sendMessage(module,slot,0x41,group,insType,CRC,notifyOnCompletion,data,numData);
           
           // set qualify site
           numData = 1;
           data[0] = 0x1f;
           /*
           data[1] = 0x0;
           data[2] = 0x0;
           data[3] = 0x0;
           data[4] = 0x0;
           data[5] = 0x0;
           data[6] = 0x0;
           data[7] = 0x0;
           */
           for (int x=0; x<numIteration; x++) {
               CSCTRACER_TMRSTART( "sendMessage(module, slot)" );
               pMsgDrvIF->sendMessage(module,slot,0x40,group,insType,CRC,notifyOnCompletion,data,numData);
               CSCTRACER_TMREND( "sendMessage(module, slot)", "" );
           }
           // read back current configuration register
           actualData = pMsgDrvIF->readData(module,slot,0x90);

           if (testerMode == csc::keOffline)
              expectData = 0;
           if ((actualData & 0xffff) == expectData)  {
            cout << "test_sendMessage PASS" << endl;
           }
           else  {
            cout << "test_sendMessage *** FAIL *** " << endl;
           }

        }

    }
    cout << "---------------------------------------------------------------------------" <<endl ;

    return status;

}




// This function is very similar to above, except this overloaded sendMessage use
// device driver, instead of module and slot.
int test_sendMessage1()
{
    cout << endl << endl <<"---------------------------------------------------------------------------" <<endl ;
    cout << "TESTING sendMessage1(devicePter)" << endl;
    int status = 0;     // status 0 is OK , bigger than 1 wrong
    int module = 0;
    int slot   = 0;
    int maxData = 100;
    csc::teInstrumentType insType;
    int group  = 0;
    bool CRC = false;
    bool notifyOnCompletion = false;
    csc::UINT32 data[maxData];
    csc::UINT32 numData = 0;
    csc::UINT32 expectData = 0xaaaa;
    csc::UINT32 actualData = 0;

    CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    if( pMsgDrvIF == 0 ){
        return( ++status );
    }

    std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    pMsgDrvIF->getTestHeadConfig( slotConfigMapVec );

    if( slotConfigMapVec.empty() ){
        cout << "TH config empty" << endl;
        return status;
    }

    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVec is " << dec << size << endl;

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {


        module  = i->get_m_module();
        slot    = i->get_m_slot();
        insType = i->get_m_instrumentType();

        if (insType == csc::keInstrumentType_DPS16)
        {
           Core::InstrumentInfo const * instInfo(pMsgDrvIF->getInstInfoObj(module, slot));
           // reset dps
           pMsgDrvIF->writeData(module,slot,0x8,0xff);
           // set active DPS configuration
           data[0] = expectData;
           numData = 1;
           pMsgDrvIF->sendMessage(0xf, group, insType, CRC, notifyOnCompletion, data, numData, instInfo);
           // set active signal group table
           numData = 3;
           data[0] = 0x20000;
           data[1] = 0x0;
           data[2] = 0xff;
           pMsgDrvIF->sendMessage(0x41, group, insType, CRC, notifyOnCompletion, data, numData, instInfo);
           // set active site DPS site table
           numData = 8;
           data[0] = 0x21000;
           data[1] = 0x1;
           data[2] = 0x2;
           data[3] = 0x4;
           data[4] = 0x8;
           data[5] = 0xf0;
           data[6] = 0x0;
           data[7] = 0x0;
           pMsgDrvIF->sendMessage(0x41, group, insType, CRC, notifyOnCompletion, data, numData, instInfo);
           // set qualify site
           numData = 1;
           data[0] = 0x1f;
           /*
           data[1] = 0x0;
           data[2] = 0x0;
           data[3] = 0x0;
           data[4] = 0x0;
           data[5] = 0x0;
           data[6] = 0x0;
           data[7] = 0x0;
           */
           for (int y=0; y<numIteration; y++) {
               CSCTRACER_TMRSTART( "sendMessage(devicePter)" );
               pMsgDrvIF->sendMessage(0x40, group, insType, CRC, notifyOnCompletion, data, numData,instInfo);
               CSCTRACER_TMREND( "sendMessage(devicePter)", "" );
           }
           
           // read back current configuration register
           actualData = pMsgDrvIF->readData(module,slot,0x90);

           if (testerMode == csc::keOffline)
              expectData = 0;
           if ((actualData & 0xffff) == expectData)  {
            cout << "test_sendMessage1 PASS" << endl;
           }
           else  {
            cout << "test_sendMessage1 *** FAIL *** " << endl;
           }

        }

    }
    cout << "---------------------------------------------------------------------------" <<endl ;

    return status;
}

// This overload function emulates broadcast.  User passes in signal ID, dataPter, numData, and instrumentType) and
// API will send to every board of instrumentTYpe.
int test_sendMessage2()
{
    cout << endl << endl <<"---------------------------------------------------------------------------" <<endl ;
    cout <<  "TESTING sendMessage2(SignalId)" << endl;

    int status = 0;     // status 0 is OK , bigger than 1 wrong
    int module = 0;
    int slot   = 0;
    int maxData = 100;
    csc::teInstrumentType insType;
    int group  = 0;
    bool CRC = false;
    bool notifyOnCompletion = false;
    csc::UINT32 data[maxData];
    csc::UINT32 numData = 0;
    csc::UINT32 expectData = 0x7777;
    csc::UINT32 actualData = 0;

    CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    if( pMsgDrvIF == 0 ){
        return( ++status );
    }

    std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    pMsgDrvIF->getTestHeadConfig( slotConfigMapVec );

    if( slotConfigMapVec.empty() ){
        cout << "TH config empty" << endl;
        return status;
    }

    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVec is " << dec << size << endl;

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {

        module  = i->get_m_module();
        slot    = i->get_m_slot();
        insType = i->get_m_instrumentType();

        if (insType == csc::keInstrumentType_DPS16)
        {
           csc::UINT32 signalID= (csc::keInstrumentType_DPS16 << 24) | group;

           // reset dps
           pMsgDrvIF->writeData(module,slot,0x8,0xff);
           // set active DPS configuration
           data[0] = expectData;
           numData = 1;
           pMsgDrvIF->sendMessage(0xf, signalID, insType, CRC, notifyOnCompletion, data, numData);

           // set active signal group table
           numData = 3;
           data[0] = 0x20000;
           data[1] = 0x0;
           data[2] = 0xff;
           pMsgDrvIF->sendMessage(0x41, signalID, insType, CRC, notifyOnCompletion, data, numData);

           // set active site DPS site table
           numData = 8;
           data[0] = 0x21000;
           data[1] = 0x1;
           data[2] = 0x2;
           data[3] = 0x4;
           data[4] = 0x8;
           data[5] = 0xf0;
           data[6] = 0x0;
           data[7] = 0x0;
           pMsgDrvIF->sendMessage(0x41, signalID, insType, CRC, notifyOnCompletion, data, numData);

           // set qualify site
           numData = 1;
           data[0] = 0x1f;
           /*data[1] = 0x0;
           data[2] = 0x0;
           data[3] = 0x0;
           data[4] = 0x0;
           data[5] = 0x0;
           data[6] = 0x0;
           data[7] = 0x0;
           */
           for (int z=0; z<numIteration; z++) {
            CSCTRACER_TMRSTART( "sendMessage(signalID)" );
            pMsgDrvIF->sendMessage(0x40, signalID, insType, CRC, notifyOnCompletion, data, numData);
            CSCTRACER_TMREND( "sendMessage(signalID)", "" );
           }
           
           // read back current configuration register
           actualData = pMsgDrvIF->readData(module,slot,0x90);

           if (testerMode == csc::keOffline)
              expectData = 0;
           if ((actualData & 0xffff) == expectData)  {
            cout << "test_sendMessage2 PASS" << endl;
           }
           else  {
            cout << "test_sendMessage2 *** FAIL *** " << endl;
           }

        }

    }
    cout << "---------------------------------------------------------------------------" <<endl ;

    return status;

}


int test_MessageDriverInterface1()
{

    unsigned long *pBuffer;
    unsigned int numDword = 0x40;

    int status = 0;     // status 0 is OK , bigger than 1 wrong
    CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    if( pMsgDrvIF == 0 ){
        return( ++status );
    }

    std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    pMsgDrvIF->getTestHeadConfig( slotConfigMapVec );

    if( slotConfigMapVec.empty() ){
        cout << "TH config empty" << endl;
        return status;
    }

    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVec is " << dec << size << endl;

    int module = 0;
    int slot   = 0;
    int insType= 0;
    unsigned long madAddr      = 0x08;
    unsigned long writeData = 0xAA;
    unsigned long readData  = 0x00;

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {


        module  = i->get_m_module();
        slot    = i->get_m_slot();
        insType = i->get_m_instrumentType();
        if (insType == csc::keInstrumentType_DPS16)
        {
          madAddr = 0x38;
        }

        pMsgDrvIF->writeData(module, slot, madAddr, writeData);
        readData = pMsgDrvIF->readData(module, slot, madAddr);

        // check to see if readback data == original data
        if (readData != writeData) {
           cerr << "read error @" << readData << " on module "
                << module << " slot " << slot << endl;
           return (++status);
        }

        Core::InstrumentInfo const * instInfo(pMsgDrvIF->getInstInfoObj( module, slot));
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
        Core::RegisterBus & pciBus(instInfo->getInstr().getBus().getRegisterBus("DmdCfgBus"));
        Core::RegisterBus & plxBus(instInfo->getInstr().getBus().getRegisterBus("Plx9656"));
 
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        unsigned long tempAddr(madAddr);
        unsigned long tempWrite(writeData + 1);
        unsigned long tempRead(0);

        reg.setRegisterBus( dmdBus );
        reg.write(tempAddr, tempWrite);

        readData = pMsgDrvIF->readData(module, slot, madAddr);

        if( readData != tempWrite ){
            cerr << "error with DevIO" << endl;
            return (++status);
        }

        // Todd Nguyen  (Testing PCI/Local Reg Read/Write)

        // checking out PCI configuration register
        reg.setRegisterBus( pciBus );
        tempAddr = 0x0;
        tempRead = reg.read(tempAddr);
        cout << "Device/Vendor ID = 0x "<< hex << tempRead << endl;

        // checking out plx local register
        reg.setRegisterBus( plxBus );
        tempAddr = 0x0;
        tempRead = reg.read(tempAddr);
        cout << "Space 0 Range = 0x " << hex << tempRead << endl;

        tempWrite = 0xffe00000;
        reg.write(tempAddr, tempWrite);

        unsigned long temp = reg.read(tempAddr);

        if (temp != tempWrite)
            cout << "Fail reading space 0 range.." << endl;

        // restore
        reg.write(tempAddr, readData);

        // testing Read/Modify/Write
        writeData = 0x5555;
        pMsgDrvIF->writeData(module, slot, madAddr, writeData);
        tempWrite = 0xaaaa;
        unsigned long dataMask = 0x0f0f;
        tempAddr = madAddr;

        tempRead = reg.read(tempAddr);
        tempRead &= ~dataMask;
        tempRead |= (tempWrite & dataMask);
        reg.write(tempAddr, tempRead);

        readData = pMsgDrvIF->readData(module, slot, madAddr);
        if (readData != 0x5a5a)
        {
            cout << "Read Modify Write failed ..." << endl;
            return(++status);
        }

        // testing busrt mode on DPS
        if (insType == csc::keInstrumentType_DPS16)
        {
            // create a buffer of 256 bytes
            pBuffer = (unsigned long *)malloc(sizeof(unsigned long)*numDword);
            // fill buffer with data
            for(unsigned int i = 0; i < numDword; i++)
                pBuffer[i] = 0xaaaaaaaa;
            tempAddr = 0x100000;

            reg.setRegisterBus( dmdBus );
            Cosmos::ArrayOfInt data((int*) pBuffer, numDword, false);
            //reg.postMemBlkWrite(tempAddr, data);
            for(int i(0); i < data.size(); ++i)
                reg.write(tempAddr + i*4, data[i]);

            // clear data buffer
            for(unsigned int i = 0; i < numDword; i++)
                pBuffer[i] = 0x0;

            //reg.postMemBlkRead(tempAddr, data);
            for(int i(0); i < data.size(); ++i)
                data[i] = reg.read(tempAddr + i*4);

            // check data
            for(unsigned int i = 0; i < numDword; i++)
                if (pBuffer[i] != 0xffffaaaa)
                   cout << "address = 0x" << hex << 0x100000+i*4 << " exptected = 0xffffaaaa  "
                        << "actual = 0x" << pBuffer[i] << endl;
        }
    }
    return status;
}

int test_MessageDriverInterface()
{
    int status = 0;   // 0 means pass
    int module, slot;

    // First, test the constructor.
    // Since xtor's can't return a status, all we can do here is instantiate it.
    // Later on, we'll test it indirectly via other function calls.
    CSCMessageDriverInterface  *myMsgDrvr = 0;
    myMsgDrvr = CSCMessageDriverInterface::getInstance();

    if (myMsgDrvr == 0)  {
        status++;
    }

    vector<CSCTHConfigMap::SlotConfigMap>   slotConfigMapVec;
    vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    myMsgDrvr->getTestHeadConfig( slotConfigMapVec );


    cout << endl << endl <<"---------------------------------------------------------------------------" <<endl ;
    cout <<  "Testing MessageDriverInterface writeData and readData. " << endl;
    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVecs is " << dec << size << endl;

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {
       unsigned long addr = 8;
       unsigned long data = 0xaa;
       unsigned long readback;
       int insType = 0;

       module = i->get_m_module();
       slot   = i->get_m_slot();
       insType = i->get_m_instrumentType();

       if ((insType == csc::keInstrumentType_DPS16) || (insType == csc::keInstrumentType_DPin96))
       {
         addr = 0x38;
       }
   
       cout << "writing data 0x" << hex << data << " to addr 0x" << hex << addr << " on module "
            << module << " slot " << slot << endl;
       myMsgDrvr->writeData(module, slot, addr, data);   // address, data
       readback = myMsgDrvr->readData(module, slot, addr);   // address, data


       // check to see if readback data == original data
       if (testerMode == csc::keOffline)
         data = 0;
       if (readback != data) {
          cout << "readback error " << readback << " on module "
               << module << " slot " << slot << endl;
           status++;
       }
    }

    if ( myMsgDrvr ) {
        delete myMsgDrvr;
        myMsgDrvr = 0;
    }
    if (status == 0)  {
        cout << "test_MessageDriverInterface PASS" << endl;
    }
    else  {
        cout << "test_MessageDriverInterface *** FAIL *** " << endl;
    }
    cout << "---------------------------------------------------------------------------" <<endl ;

    return(status);
}


// This test is checking out DPIN96 PageMode(read/write/burst)
int test_MessageDriverInterface4()
{
    unsigned long *pBuffer;
    unsigned int numDword = 9;
    unsigned int pageSel = 0x0;
    unsigned nError = 0;

    int status = 0;     // status 0 is OK , bigger than 1 wrong
    CSCMessageDriverInterface  *pMsgDrvIF = CSCMessageDriverInterface::getInstance();
    if( pMsgDrvIF == 0 ){
        return( ++status );
    }

    std::vector<CSCTHConfigMap::SlotConfigMap>  slotConfigMapVec;
    std::vector<CSCTHConfigMap::SlotConfigMap>::iterator   i;
    pMsgDrvIF->getTestHeadConfig( slotConfigMapVec );

    if( slotConfigMapVec.empty() ){
        cout << "TH config empty" << endl;
        return status;
    }

    unsigned int size = slotConfigMapVec.size();
    cout << "size of slotConfigMapVec is " << dec << size << endl;

    int module = 0;
    int slot   = 0;
    int insType= 0;
    unsigned long madAddr   = 0x08;
    unsigned long writeData = 0xAA;
    unsigned long readData  = 0x00;
    unsigned int cnt = 0;

    // create a buffer of 2K bytes
    pBuffer = (unsigned long *)malloc(sizeof(unsigned long)*numDword);

    for ( i = slotConfigMapVec.begin(); i != slotConfigMapVec.end(); i++ )  {
        module  = i->get_m_module();
        slot    = i->get_m_slot();
        insType = i->get_m_instrumentType();
        if ((insType == csc::keInstrumentType_DPS16) || (insType == csc::keInstrumentType_DPin96))
        {
          madAddr = 0x38;
        }

        pMsgDrvIF->writeData(module, slot, madAddr, writeData);
        readData = pMsgDrvIF->readData(module, slot, madAddr);

        // check to see if readback data == original data
        if (readData != writeData) {
           cerr << "read error @" << readData << " on module "
                << module << " slot " << slot << endl;
           return (++status);
        }

        if ((insType == csc::keInstrumentType_DPin96) && (readData == writeData))
          cout << " BI register access passed ..\n";

        Core::InstrumentInfo const * instInfo(pMsgDrvIF->getInstInfoObj( module, slot));
        Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
        Core::RegisterBus & pciBus(instInfo->getInstr().getBus().getRegisterBus("DmdCfgBus"));
        Core::RegisterBus & plxBus(instInfo->getInstr().getBus().getRegisterBus("Plx9656"));

        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register &reg(hwc.getRegister());

        unsigned long tempAddr(madAddr);
        unsigned long tempWrite(writeData + 1);
        unsigned long tempRead(0);

        reg.setRegisterBus( dmdBus );
        reg.write(tempAddr, tempWrite);

        readData = pMsgDrvIF->readData(module, slot, madAddr);

        if( readData != tempWrite ){
            cerr << "error devIO" << endl;
            return (++status);
        }

        // Todd Nguyen  (Testing PCI/Local Reg Read/Write)

        // checking out PCI configuration register
        reg.setRegisterBus( pciBus );
        tempAddr = 0x0;
        tempRead = reg.read(tempAddr);
        cout << "Device/Vendor ID = 0x "<< hex << tempRead << endl;

        // checking out plx local register
        reg.setRegisterBus( plxBus );
        tempAddr = 0x0;
        tempRead = reg.read(tempAddr);
        cout << "Space 0 Range = 0x " << hex << tempRead << endl;

        tempWrite = 0xffe00000;
        reg.write(tempAddr, tempWrite);

        unsigned long temp = reg.read(tempAddr);

        if (temp != tempWrite)
            cout << "Fail reading space 0 range.." << endl;

        // restore
        reg.write(tempAddr, readData);

        // testing Read/Modify/Write
        writeData = 0x5555;
        pMsgDrvIF->writeData(module, slot, madAddr, writeData);
        tempWrite = 0xaaaa;
        unsigned long dataMask = 0x0f0f;
        tempAddr = madAddr;

        tempRead = reg.read(tempAddr);
        tempRead &= ~dataMask;
        tempRead |= (tempWrite & dataMask);
        reg.write(tempAddr, tempRead);

        readData = pMsgDrvIF->readData(module, slot, madAddr);
        if (readData != 0x5a5a)
        {
          cout << "Read Modify Write failed ..." << endl;
          return(++status);
        }

        // testing busrt mode on DPS
        if (insType == csc::keInstrumentType_DPS16)
        {
            // fill buffer with data
            for(cnt = 0; cnt < numDword; cnt++)
                pBuffer[cnt] = 0xaaaaaaaa;
            tempAddr = 0x100000;

            reg.setRegisterBus( dmdBus );
            Cosmos::ArrayOfInt data((int*) pBuffer, numDword, false);
            //reg.postMemBlkWrite(tempAddr, data);
            for(int i(0); i < data.size(); ++i)
                reg.write(tempAddr + i*4, data[i]);
 
            // clear data buffer
            for(cnt = 0; cnt < numDword; cnt++)
                pBuffer[cnt] = 0x0;

            //reg.postMemBlkRead(tempAddr, data);
            for(int i(0); i < data.size(); ++i)
                data[i] = reg.read(tempAddr + i*4);

            // check data
            for(cnt = 0; cnt < numDword; cnt++)
                if (pBuffer[cnt] != 0xffffaaaa)
                    cout << "address = 0x" << hex << 0x100000+cnt*4 << " exptected = 0xffffaaaa  "
                         << "actual = 0x" << pBuffer[cnt] << endl;
        }

        // Testing DPIN96 page mode
        if (insType == csc::keInstrumentType_DPin96)
        {
            // write to IC page
            madAddr = 0x800004;  // IC_CH_REG
            writeData = 0x55;
            pageSel = 0x04;  // sel IC page
            pMsgDrvIF->writeData(module, slot, madAddr, writeData,pageSel);
            readData = pMsgDrvIF->readData(module, slot, madAddr,pageSel);

            if (readData != writeData)
            {
                cout << "IC Expected 0x" << hex << writeData << "  Actual 0x" << hex << readData << endl;
            }
            else
                cout << "Passed IC register access passed..\n";

            // write to omni_0 register 
            madAddr = 0x800044;  // PG_CYC_CNTR
            writeData = 0x5555aaaa;
            pageSel = 0x0;  // sel Omni_0 page
            pMsgDrvIF->writeData(module, slot, madAddr, writeData,pageSel);
            readData = pMsgDrvIF->readData(module, slot, madAddr,pageSel);

            if (readData != writeData)
            {
                cout << "Omni_0 Expected 0x" << hex << writeData << "  Actual 0x" << hex << readData << endl;
            }
            else
               cout << "Passed Omni_0 register access passed..\n";

            // write to MC_0 register 
            madAddr = 0x80300C;  // MC_DM_ADR_MAX
            writeData = 0xaaaa5555;
            pageSel = 0x8;  // sel MC_0 page
            pMsgDrvIF->writeData(module, slot, madAddr, writeData,pageSel);
            readData = pMsgDrvIF->readData(module, slot, madAddr,pageSel);

            if (readData != writeData)
            {
                cout << "MC_0 Expected 0x" << hex << writeData << "  Actual 0x" << hex << readData << endl;
            }
            else
                cout << "Passed MC_0 register access passed..\n";
          
            // Memory Burst write/read   (OMNI_0,)
            pageSel = 0x0;

            // fill buffer with data
            for(cnt = 0; cnt < numDword; cnt++)
                pBuffer[cnt] = 0xbbbbaaaa;
            tempAddr = 0x864000; // Omni_0, pg_uram9
            pMsgDrvIF->pageBurstWrite(module, slot, pageSel, tempAddr, numDword, pBuffer);

            // fill buffer with 0
            for(cnt = 0; cnt < numDword; cnt++)
                pBuffer[cnt] = 0x0;
            pMsgDrvIF->pageBurstRead(module, slot, pageSel, tempAddr, numDword, pBuffer);

            // check data here...
            // fill buffer with data
            for(cnt = 0; cnt < numDword; cnt++)
                if (pBuffer[cnt] != 0xbbbbaaaa)
                {
                    nError++;
                    cout << "Address 0x" << (tempAddr + cnt*4) << " Error Expected = 0xbbbbaaaa" 
                         << "  Actual = 0x" << hex << pBuffer[cnt] << endl;
                }
            if (!nError)
                cout << "Burst mode passed" << endl;
            else
                cout << "Burst mode failed and number of errors is " << nError << endl;
        }
    }
    return status;
}

int main()
{
   int status = 0;   // 0 means PASS


#if defined(CSC_BENCHMARK_EN)
   double CPU_SPEED = 2395.902; // MHz    for curacao
#endif
   CSCTRACER_SETCLKRATE( CPU_SPEED ); // MHz

   /*
   #ifdef CSC_BENCHMARK_EN
       sendMsgBench.Normalize( CPU_SPEED );
   #endif
   */    
   
   CSCOutputImpl *msg = CSCOutputImpl::getInstance();
   CSCOutputHandler *streamHandler = new CSCStreamHandler;

   msg->addHandler(streamHandler);

   try {
     CSCTHConfigMap* configMap = CSCTHConfigMap::getInstance();
     CSCTesterMode* tmode = CSCTesterMode::getInstance();
     testerMode = tmode->getTesterMode();
     cout << "TesterMode is " << testerMode << endl;

     // Temporary...Todd..
    // status |= test_MessageDriverInterface4();

     // verifies sendMessage with module and slot flavor
     status |= test_sendMessage();

     // verifies sendMessage with devicePter flavor
     status |= test_sendMessage1();

     //verifies sendMessage with signalID flavor. This emulates broadcast.
     status |= test_sendMessage2();

     status |= test_MessageDriverInterface();

     // This is needed only to suppress a compiler warning about
     // unused variables.  There's no need to delete an instance
     // of a singleton class.
     delete configMap;
   }
   catch (CSCErrorException& e) {
      msg->output(csc::Error_T, e.getMessage().data());
   }



   cout << endl <<endl ;
   if (status == 0)  {
      cout << "UT_MessageDriverInterface PASS" << endl;
    }
    else  {
      cout << "UT_MessageDriverInterface *** FAIL *** " << endl;
    }
    return(status);

}

