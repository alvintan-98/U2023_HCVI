#include "curi_mocked.h"
#include <stdlib.h>

curi_mocked::~curi_mocked()
{
    if(instance)
        delete instance;
}

curi_mocked::curi_mocked()
{
     m_active = getenv("MOCK_CURI_VALUES")?true:false;
     if(m_active)
     {
          m_RobotNames.push_back("AETRIUM TR1400T GPIB");
          m_RobotNames.push_back("AETRIUM TR5800 GPIB");
          m_RobotNames.push_back("ASECO S200 GPIB");
          m_RobotNames.push_back("Aetrium 55V16");
          m_RobotNames.push_back("Aetrium 55Vx MEMS MS");
          m_RobotNames.push_back("Aetrium 55Vx MEMS SP");
          m_RobotNames.push_back("Aetrium 55v8");
          m_RobotNames.push_back("Aetrium 55v8 GPIB");
          m_RobotNames.push_back("Aetrium TR Series");
          m_RobotNames.push_back("Aetrium TTL Pos Binning");
          m_RobotNames.push_back("Aseco");
          m_RobotNames.push_back("DELTA PARALLEL");
          m_RobotNames.push_back("Delta 1688");
          m_RobotNames.push_back("Delta Castle");
          m_RobotNames.push_back("Delta Flex");
          m_RobotNames.push_back("Delta MATRiX H16A8 NoRemapping");
          m_RobotNames.push_back("Delta MATRiX H16A8 WithRemapping");
          m_RobotNames.push_back("Delta MATRiX H4A4 NoRemapping");
          m_RobotNames.push_back("Delta MATRiX H8A8 NoRemapping");
          m_RobotNames.push_back("DeltaEdge GPIB");
          m_RobotNames.push_back("DeltaFlex GPIB");
          m_RobotNames.push_back("EG2001 GPIB");
          m_RobotNames.push_back("EG20xx GPIB");
          m_RobotNames.push_back("EG20xx Serial");
          m_RobotNames.push_back("EG4080 GPIB");
          m_RobotNames.push_back("EG4080 GPIB OCR");
          m_RobotNames.push_back("EG4080 GPIB OCR WAFERID");
          m_RobotNames.push_back("EG4080 SSP GPIB");
          m_RobotNames.push_back("EG4090 GPIB");
          m_RobotNames.push_back("EG40xx Serial");
          m_RobotNames.push_back("EH3300");
          m_RobotNames.push_back("EXATRON 800 PARALLEL");
          m_RobotNames.push_back("EXATRON GPIB");
          m_RobotNames.push_back("Electroglas Series");
          m_RobotNames.push_back("Epson NS Series");
          m_RobotNames.push_back("Epson Series");
          m_RobotNames.push_back("Epson Series Prologix");
          m_RobotNames.push_back("GPIB-4863");
          m_RobotNames.push_back("Geringer");
          m_RobotNames.push_back("Geringer Direct");
          m_RobotNames.push_back("Geringer Master");
          m_RobotNames.push_back("HT-7045 QRCode");
          m_RobotNames.push_back("HT8080");
          m_RobotNames.push_back("Ismeca GPIB");
          m_RobotNames.push_back("Ismeca M32");
          m_RobotNames.push_back("Ismeca NT16");
          m_RobotNames.push_back("Ismeca NX16 FB");
          m_RobotNames.push_back("Ismeca NX16 non-FB");
          m_RobotNames.push_back("Ismeca NX32");
          m_RobotNames.push_back("Ismeca NX32 FB");
          m_RobotNames.push_back("Ismeca NX32 PTB FB");
          m_RobotNames.push_back("Ismeca NX32 non-FB");
          m_RobotNames.push_back("Ismeca NX32LT");
          m_RobotNames.push_back("Ismeca NX32W FB");
          m_RobotNames.push_back("Ismeca NX32W non-FB");
          m_RobotNames.push_back("Ismeca NX32WLT");
          m_RobotNames.push_back("Ismeca NY20");
          m_RobotNames.push_back("Ismeca NY32");
          m_RobotNames.push_back("Ismeca NY32W");
          m_RobotNames.push_back("Ismeca Serial");
          m_RobotNames.push_back("KLA Integrator");
          m_RobotNames.push_back("MCE NHZ2655 GPIB");
          m_RobotNames.push_back("MCE NHZ2855 GPIB");
          m_RobotNames.push_back("MCT");
          m_RobotNames.push_back("MCT IP Tapestry");
          m_RobotNames.push_back("MCT IP Tapestry No Mapping");
          m_RobotNames.push_back("MCT IP Tapestry TL");
          m_RobotNames.push_back("MCT Tapestry FT");
          m_RobotNames.push_back("MCT Tapestry FT and QA");
          m_RobotNames.push_back("MCT Tapestry QA");
          m_RobotNames.push_back("MCTTapestry GPIB");
          m_RobotNames.push_back("MS ICS GPIB");
          m_RobotNames.push_back("MS ICS2 GPIB");
          m_RobotNames.push_back("MT InStrip 3468 204");
          m_RobotNames.push_back("MT InStrip 3672 216");
          m_RobotNames.push_back("MT2168");
          m_RobotNames.push_back("MT93XX");
          m_RobotNames.push_back("MULTITEST 9308 GPIB");
          m_RobotNames.push_back("MULTITEST 9928 GPIB");
          m_RobotNames.push_back("Mirae 5500");
          m_RobotNames.push_back("MultiTest 9510");
          m_RobotNames.push_back("NS7000");
          m_RobotNames.push_back("NorthWave");
          m_RobotNames.push_back("P849 Protocol");
          m_RobotNames.push_back("PM3050 2");
          m_RobotNames.push_back("RASCO SO1000 GPIB");
          m_RobotNames.push_back("Rasco JUPITER");
          m_RobotNames.push_back("Rasco Panther Steady State 1");
          m_RobotNames.push_back("Rasco Panther Steady State 2");
          m_RobotNames.push_back("Rasco SATURN");
          m_RobotNames.push_back("Rasco SO1000");
          m_RobotNames.push_back("Rasco SO2000");
          m_RobotNames.push_back("Rasco SO2000DT");
          m_RobotNames.push_back("Rasco SO3000");
          m_RobotNames.push_back("Rasco SO3000 Steady State 1");
          m_RobotNames.push_back("Rasco SO3000 Steady State 2");
          m_RobotNames.push_back("Rasco Series");
          m_RobotNames.push_back("Rasco Steady State 1");
          m_RobotNames.push_back("Rasco Steady State 2");
          m_RobotNames.push_back("SE Probe");
          m_RobotNames.push_back("SE Serial");
          m_RobotNames.push_back("SEIKO EPSON GPIB");
          m_RobotNames.push_back("SEIKO EPSON GPIB RETEST");
          m_RobotNames.push_back("SEIKO EPSON GPIB SP");
          m_RobotNames.push_back("SPEA_H3580");
          m_RobotNames.push_back("SRM");
          m_RobotNames.push_back("SRM S248 GPIB");
          m_RobotNames.push_back("SRM XHD 328");
          m_RobotNames.push_back("SRM206");
          m_RobotNames.push_back("SYNAX1201 GPIB");
          m_RobotNames.push_back("Seiko");
          m_RobotNames.push_back("Semics Opus 3");
          m_RobotNames.push_back("Simeca");
          m_RobotNames.push_back("Simulate Probe");
          m_RobotNames.push_back("Simulator");
          m_RobotNames.push_back("Summit 12K");
          m_RobotNames.push_back("Sunbird");
          m_RobotNames.push_back("Swift");
          m_RobotNames.push_back("Symtek");
          m_RobotNames.push_back("Synax");
          m_RobotNames.push_back("Synax 1701 GPIB");
          m_RobotNames.push_back("TEL P8 GPIB");
          m_RobotNames.push_back("TEL Series");
          m_RobotNames.push_back("TEL Series v2");
          m_RobotNames.push_back("TESEC 3270IH GPIB");
          m_RobotNames.push_back("TESEC 3270IH GPIB 9");
          m_RobotNames.push_back("TESEC 3270IH GPIB 9 SMH");
          m_RobotNames.push_back("TRIPOD TT9100 PARALLEL");
          m_RobotNames.push_back("TSK UF Series");
          m_RobotNames.push_back("TSK UF200 GPIB");
          m_RobotNames.push_back("TSKAPM90A GPIB");
          m_RobotNames.push_back("Takaya1800W");
          m_RobotNames.push_back("TechWing");
          m_RobotNames.push_back("Tel Series Prologix");
          m_RobotNames.push_back("Tesec");
          m_RobotNames.push_back("Tesec9710");
          m_RobotNames.push_back("Tritas");
          m_RobotNames.push_back("UF 2000 exQ");
          m_RobotNames.push_back("UHIB Accesio LLevel Binary");
          m_RobotNames.push_back("UHIB Accesio LPulse Parallel");
          m_RobotNames.push_back("UHIB LLevel Binary");
          m_RobotNames.push_back("UHIB LPulse Parallel");
          m_RobotNames.push_back("UHIB1");
          m_RobotNames.push_back("UHIB2");
          m_RobotNames.push_back("UHIB3");
          m_RobotNames.push_back("UHIB4");
          m_RobotNames.push_back("YM6401");
          m_RobotNames.push_back("aetrium 5050 QTS");
          m_RobotNames.push_back("aetrium V6");
          m_RobotNames.push_back("sh3000 direct");
          m_RobotNames.push_back("sqb_protocol direct 1");
          m_RobotNames.push_back("sqb_protocol direct 2");
          m_RobotNames.push_back("sqb_protocol direct 3");
          m_RobotNames.push_back("sqb_protocol direct 4");
          m_RobotNames.push_back("sqb_protocol direct 5");
          m_RobotNames.push_back("testedge direct");
          m_RobotNames.push_back("uf_tel direct");
     }
}

curi_mocked* curi_mocked::instance = 0;
curi_mocked* curi_mocked::GetInstance()
{
    if (instance == 0)
        instance = new curi_mocked();
    return instance;
}
