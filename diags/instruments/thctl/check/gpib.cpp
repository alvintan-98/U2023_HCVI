//*************************************************************************************
//*
//*          Confidential and Proprietary.  Copyright 2018 by LTXC,
//*                         Milpitas, California
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved
//*
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and associated
//*    documentation
//*
//*************************************************************************************
//*
//*************************************************************************************
#include <unistd.h>
#include <stdlib.h>
#include "gpib.h"
#include "TestIDRegistry.h"
#include "UDSDiagSupport.h"
#include "boost/lexical_cast.hpp"

using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC;

namespace {
  unsigned const MAX_COMMANDS = 9;
};

void Gpib48VPowerCycle::InitParams()
{
  if( DCVTrace )
    std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;

  AddCharParameter("num_commands", "num_commands",  static_cast<UnsignedS>(2));
  AddCharParameter("eos_data", "eos_data",  static_cast<UnsignedS>(GPIB_EOS_TERMINATE));
  AddCharParameter("eos_char", "eos_char",  static_cast<UnsignedS>(0xA));
  AddCharParameter("addr1", "addr1",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd1",   "cmd1",    static_cast<StringS>("TESTSITE 2;BIN 8"));
  AddCharParameter("sleep1", "sleep1",  static_cast<UnsignedS>(10));
  AddCharParameter("addr2", "addr2",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd2",   "cmd2",    static_cast<StringS>("TESTSITE 2;SetBin -1"));
  AddCharParameter("sleep2", "sleep2",  static_cast<UnsignedS>(10));

  for (unsigned i=2; i < MAX_COMMANDS; ++i) {
    std::string paramName = "addr" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(5));
    paramName = "cmd" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<StringS>(""));
    paramName = "sleep" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(0));
  }
}

void GpibLoadboardDown::InitParams()
{
  if( DCVTrace )
    std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;

  AddCharParameter("num_commands", "num_commands",  static_cast<UnsignedS>(2));
  AddCharParameter("eos_data", "eos_data",  static_cast<UnsignedS>(GPIB_EOS_TERMINATE));
  AddCharParameter("eos_char", "eos_char",  static_cast<UnsignedS>(0xA));
  AddCharParameter("addr1", "addr1",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd1",   "cmd1",    static_cast<StringS>("TESTSITE 2;BIN 3"));
  AddCharParameter("sleep1", "sleep1",  static_cast<UnsignedS>(10));
  AddCharParameter("addr2", "addr1",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd2",   "cmd1",    static_cast<StringS>("TESTSITE 2;SetBin -1"));
  AddCharParameter("sleep2", "sleep1",  static_cast<UnsignedS>(1));
  AddCharParameter("addr3", "addr2",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd3",   "cmd2",    static_cast<StringS>(""));
  AddCharParameter("sleep3", "sleep2",  static_cast<UnsignedS>(1));

  for (unsigned i=3; i < MAX_COMMANDS; ++i) {
    std::string paramName = "addr" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(5));
    paramName = "cmd" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<StringS>(""));
    paramName = "sleep" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(0));
  }
}

void GpibLoadboardUp::InitParams()
{
  if( DCVTrace )
    std::cout << std::endl << "Executing -> " << GetInternalName() << "::InitParams()" << std::endl;

  AddCharParameter("num_commands", "num_commands",  static_cast<UnsignedS>(2));
  AddCharParameter("eos_data", "eos_data",  static_cast<UnsignedS>(GPIB_EOS_TERMINATE));
  AddCharParameter("eos_char", "eos_char",  static_cast<UnsignedS>(0xA));
  AddCharParameter("addr1", "addr1",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd1",   "cmd1",    static_cast<StringS>("TESTSITE 2;SetBin 5"));
  AddCharParameter("sleep1", "sleep1",  static_cast<UnsignedS>(10));
  AddCharParameter("addr2", "addr1",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd2",   "cmd1",    static_cast<StringS>("TESTSITE 2;SetBin -1"));
  AddCharParameter("sleep2", "sleep1",  static_cast<UnsignedS>(1));
  AddCharParameter("addr3", "addr2",  static_cast<UnsignedS>(5));
  AddCharParameter("cmd3",   "cmd2",    static_cast<StringS>(""));
  AddCharParameter("sleep3", "sleep2",  static_cast<UnsignedS>(1));

  for (unsigned i=3; i < MAX_COMMANDS; ++i) {
    std::string paramName = "addr" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(5));
    paramName = "cmd" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<StringS>(""));
    paramName = "sleep" + boost::lexical_cast<std::string>(i+1);
    DCVAPI::DiagSupportAPI::AddCharParameter(paramName.c_str(), paramName.c_str(), static_cast<UnsignedS>(0));
  }
}

static void genericGpibTest(const utl_IPinML iPins)
{
    GenericDlog::useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("GPIB Misc Commands Chk");

    unsigned num_commands = 0;
    DCVAPI::DiagSupportAPI::GetCharParameter("num_commands", num_commands);
    // #define GPIB_EOS_TERMINATE 0x04
    unsigned eos_data = GPIB_EOS_TERMINATE;
    DCVAPI::DiagSupportAPI::GetCharParameter("eos_data", eos_data);
    unsigned eos_char = 0xA;
    DCVAPI::DiagSupportAPI::GetCharParameter("eos_char", eos_char);

    // Must copy string value immediately, in order to work around bug in
    // GetCharParameter.
    unsigned addr[MAX_COMMANDS];
    const char *_cmd;
    std::string cmd[MAX_COMMANDS];
    unsigned sleeptime[MAX_COMMANDS];
    for (unsigned i=0; i < MAX_COMMANDS; ++i) {
      std::string paramName = "addr" + boost::lexical_cast<std::string>(i+1);
      DCVAPI::DiagSupportAPI::GetCharParameter(paramName.c_str(), addr[i]);
      paramName = "cmd" + boost::lexical_cast<std::string>(i+1);
      DCVAPI::DiagSupportAPI::GetCharParameter(paramName.c_str(), _cmd);
      cmd[i] = std::string(_cmd);
      paramName = "sleep" + boost::lexical_cast<std::string>(i+1);
      DCVAPI::DiagSupportAPI::GetCharParameter(paramName.c_str(), sleeptime[i]);
    }

    // This code assumes / requires that all GPIB devices use the same EOS
    // settings.
    for (unsigned i=0; i < num_commands; ++i) {
      GPIB.Initialize(addr[i], eos_data, eos_char);
      bool present = GPIB.Detect(addr[i]);
      if (!present) {
        const utl_IPinML iPins = DiagSupportLib::GetTaskConfiguredPins();
        utl_IPinMLIter iPinItr = iPins.Begin();
        for ( ; !iPinItr.End(); ++iPinItr) {
          GenericDlog::DLogFailMessage((*iPinItr).GetBoardSlot(), 0, 0,
            "No GPIB device found at address",
            (boost::lexical_cast<std::string>(addr[i])).c_str());
        }
      }
      GPIB.SetTimeout(addr[i], 1.0);  // 1 sec
      GPIB.Talk(addr[i], "*IDN?");
      StringS id = GPIB.Listen(addr[i], 100 /*num char*/);
      cout << "GPIB device ID: " << id << endl ;
    }

    for (unsigned i=0; i < num_commands; ++i) {
      GPIB.Talk(addr[i], cmd[i].c_str());
      cout << cmd[i].c_str() << endl;
      sleep(sleeptime[i]);
      cout << "sleep " << (sleeptime[i]) << endl;
    }

    utl_IPinMLIter iPinItr = iPins.Begin();
    for ( ; !iPinItr.End(); ++iPinItr) {
      // THCTL has 1 pin per slot, so this pin loop should dlog just once per
      // slot.
      int slot = (*iPinItr).GetBoardSlot();
      GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
    }

    return ;
} // end Gpib48VPowerCycle::DCVTaskExecute()

void Gpib48VPowerCycle::DCVTaskExecute()
{
    const utl_IPinML iPins = GetTaskConfiguredPins();
    GenericDlog::useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("GPIB 48V Power Cycle Chk");
    genericGpibTest(iPins);
}

void GpibLoadboardDown::DCVTaskExecute()
{
    const utl_IPinML iPins = GetTaskConfiguredPins();
    GenericDlog::useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("GPIB Loadboard Down Chk");
    genericGpibTest(iPins);
}

void GpibLoadboardUp::DCVTaskExecute()
{
    const utl_IPinML iPins = GetTaskConfiguredPins();
    GenericDlog::useRegistry(localRegistry);
    GenericDlog::DLogTestTitle("GPIB Loadboard Up Chk");
    genericGpibTest(iPins);
}


UDSTASK_CLASS(Gpib48VPowerCycle)
UDSTASK_CLASS(GpibLoadboardDown)
UDSTASK_CLASS(GpibLoadboardUp)
