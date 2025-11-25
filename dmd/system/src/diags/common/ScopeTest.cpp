/********************************************************** -*- C++ -*- **\
 * (c) Copyright 2003-2006 Credence Systems Corporation, unpublished work. *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Credence Systems Corp.  All use, disclosure, *
 *   and/or reproduction is prohibited unless authorized in writing by an  *
 *   officer of Credence Systems Corp.  All Rights Reserved.               *
\*************************************************************************/

/*! \file ScopeTest.cpp
 */

#include <iostream>
#include <string>
#include <sstream>
#include <math.h>

#include "CErrorException.h"

#include "Scope.h"
#include "TDS8000.h"

using namespace CSC::Diag::Scope;
using namespace CSC::Diag::TDS8000;
using namespace std;


void doTest()
{
    // Create a pointer to the TDS8000 scope object
    Scope *tekScope = new TDS8000();

    // Do some basic settings
    tekScope->setTriggerSource("INTClk");
    tekScope->setVerticalScale (7, 100.0e-3);
    tekScope->setHorizontalScale (1.0e-6);
    tekScope->setVerticalOffset (7, 510.0e-3);
    tekScope->setVerticalPosition (7, 0);
    tekScope->setHorizontalPosition (25.0e-9);
    tekScope->setTriggerLevel (20.0e-3);

    // Read the settings to see if the previous settings
    // are in effect.
    std::cout << "VScale = " << tekScope->getVerticalScale(7)
              << " HScale = " << tekScope->getHorizontalScale()
              << " VOffset = " << tekScope->getVerticalOffset(7)
              << " VPosition = " << tekScope->getVerticalPosition(7)
              << " HPosition = " << tekScope->getHorizontalPosition()
              << " TrgLevel = " << tekScope->getTriggerLevel() << std::endl;

    // Set up the scope for averge complete stop condition
    tekScope->writeScope("ACQUIRE:MODE AVERAGE");
    tekScope->writeScope("ACQUIRE:NUMAVG 64");
    tekScope->writeScope("ACQUIRE:STOPAFTER:MODE CONDITION");
    tekScope->writeScope("ACQUIRE:STOPAFTER:CONDITION AVGCOMP");

    // Do ten loops to verify whether the scope is synchronizingly
    // controlled.
    for (int i=0; i<10; i++){
        std::cout << std::endl << "Testing loop " << i << "..." << std::endl;

        // Command the scope to start sampling the data
        tekScope->clearData();
        tekScope->waitNotBusy();
        tekScope->run();
        tekScope->writeScope("*WAI");

        // Read back some basic level measurments
        double highLevel = tekScope->getHighLevel(7);
        double lowLevel = tekScope->getLowLevel(7);
        double highRef = 0.75*highLevel;
        double lowRef = 1.25*lowLevel;
        std::cout << "HighLevel = " << highLevel
                  << " LowLevel = " << lowLevel
                  << " HighRef = " << highRef
                  << " LowRef = " << lowRef << std::endl;


        // Read back some basic timing measurments
        std::cout << "PWidth = " << tekScope->getPositivePulseWidth(7, highRef, lowRef)
                  << " NWidth = " << tekScope->getNegativePulseWidth(7, highRef, lowRef)
                  << " PCross = " << tekScope->getPosCrossing(7, "FORWARD")
                  << " NCross = " << tekScope->getNegCrossing(7, "FORWARD") << std::endl;

        // Read the waveform data
        int recordLength = 1000;
        tekScope->setHorizontalRecordLength(recordLength);
        std::cout << "Record length = " << tekScope->getHorizontalRecordLength() << std::endl;
        std::vector<double>data(recordLength);
        tekScope->getWaveform(7, data, recordLength);
        for (int i=0; i<recordLength; i++){
            if ((i != 0) && (i%4) == 0)
                std::cout << std::endl;
            std::cout << data[i] << " ";
        }
    }

    delete tekScope;
}

int main()
{
    try{
        doTest();
    }
    catch (CSCErrorException &err) {
        cout << err.getMessage() << endl;
    }
    catch (CSCException &err) {
        cout << err.getMessage() << endl;
    }
    catch (exception &err){
        cout << err.what() << endl;
    }
    catch (...){
        cout << "unknown exception" << endl;
    }

    return 1;
}
