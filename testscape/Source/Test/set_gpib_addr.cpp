#include <stdio.h>
#include "../IDrivers/Sba/Sba.h"
#include "StepDll.h"
#include "../IDrivers/Gpib/GpibIDriver.h"

//BOOL testing = FALSE;

const char *gpibAddrRequest = ":SYST:COMM:GPIB:ADDR?";
const char *gpibAddrSetTemplate = ":SYST:COMM:GPIB:ADDR %u";
  

void CheckGeneratorErrors(unsigned int gpibAddress/*, unsigned int gpibCtrl*/)
{
  char response_string[256] = "";

  GpibTalk(gpibAddress, ":SYST:ERR?");
  StiSba::WaitmSec (50);
  GpibListen(gpibAddress, response_string, 20);

  if (!*response_string || strstr(response_string, "No error")) 
    printf("No errors detected\n");
  else
    printf("Erorrs detected: %s\n", response_string);
  
  printf("\n");
  return ;
}

void CheckGeneratorAttenuators(unsigned int gpibAddress/*, unsigned int gpibCtrl*/)
{
  const char *cmd_template = ":DIAG:INFO:CCO:ATT%d?";
  char gpib_string[21] = "";
  char response_string[21] = "";
  
  printf("\n\nChecking generators relay counters...\n");
  
  for (int i=1; i<7; i++) {
    sprintf(gpib_string, cmd_template, i);
    GpibTalk(gpibAddress, gpib_string);
    StiSba::WaitmSec (5);
    GpibListen(gpibAddress, response_string, 20);
    printf("The counter on relay #%d is %s\n", i, response_string);
  }

  printf("\n");
}

BOOL IsCorrectAddr(unsigned int gpibAddress, char *response_string)
{
  char addrStr[20] = "";

  if (GpibTalk(gpibAddress, gpibAddrRequest)==STISTATUS_OK) { 
    StiSba::WaitmSec(5);
    GpibListen(gpibAddress, response_string, 50);
  }
  else
    *response_string = '\0';

  if (!*response_string)
    return FALSE;

  sprintf(addrStr, "%u", gpibAddress);
  return strstr(response_string, addrStr)!=NULL;
}

unsigned int QueryGpibAddress()
{
  const unsigned int default_addr = 28;
  unsigned int current_addr = 0;
  char response_string[50] = "";

  // First check if generator is set to factory default address 28

  if (IsCorrectAddr(default_addr, response_string))
    return default_addr;

  printf("\nScanning for GPIB address\n");
    
  for (current_addr = 1; current_addr < 31; current_addr++) {
    //    printf("%u\n", current_addr);
    GpibSetTimeOut(current_addr, 0.5);
      
    if (IsCorrectAddr(current_addr, response_string)) {
      printf("\nCurrent device address is %u\n", current_addr);
      return current_addr;
    }
  }

  printf("Error: can not determine current device address\n");
  return 0;
}

BOOL IsAddrValid(unsigned int gpibAddress)
{
    switch (gpibAddress) {
    case 1: case 10: case 11: case 12: case 13: case 14: case 15: case 6: case 7:
      return TRUE;
    default: 
      return FALSE;
    }
}

void SetAddress(unsigned int gpibAddress = 0)
{
  unsigned int current_addr = 0;
  unsigned int switched_num = 0;

  char response_string[50] = "";
  
  char gpib_string_set[50] = "";  
  char buff[50];

  if (!IsAddrValid(gpibAddress)) {
    printf("Error: address %u is not supported.\n", gpibAddress);
    gpibAddress = 0;
  }

  while (!gpibAddress) {
    printf("Enter the GPIB address to be set OR Q to quit> " );
    if (!scanf("%49s", buff)) {
      printf("Error: can not read input string\n");
      continue;
    }
    if (! *buff) 
      continue;
      
    if (*buff == 'q' || *buff == 'Q') {
      return ;
    }

    if (!sscanf(buff, "%u", &gpibAddress)) {
      printf("Error: invalid input\n");
      continue;
    }

    if (!IsAddrValid(gpibAddress)) {
      printf("Error: address %u is not supported.\n", gpibAddress);
      gpibAddress = 0;
    }
  }

  current_addr = QueryGpibAddress();
  if (!current_addr) 
    return ;

  sprintf(gpib_string_set, gpibAddrSetTemplate, gpibAddress);
     
  GpibTalk(current_addr, gpib_string_set);
  // Now gpib address is set to user input
  StiSba::WaitmSec(500);
    
  // Verify setting
  if (IsCorrectAddr(gpibAddress, response_string)) {
    sscanf(response_string, "%u", &switched_num);
    printf("The GPIB address is now set to %u\n", switched_num);

    CheckGeneratorAttenuators(gpibAddress);
    CheckGeneratorErrors(gpibAddress);
  }
  else
    printf("Error: could not set GPIB address %u", gpibAddress);

  return;
}

int main (int argc , char *argv[])
{
  unsigned int gpibAddress = 0;
  int ret = 0;

  SbiOpen();
  Gpib0Init ();
  if (argc==2) {
    if (argv[1][0]=='-') 
      switch (argv[1][1]) {
      case 'q':
	QueryGpibAddress();
	break;
      default:
	printf("Usage: \n\t%s [address] \tto set GPIB address\n\t%s -q \tto query GPIB address\n", argv[0], argv[0]);
	ret = 1;
      }
    else {
      if (sscanf(argv[1],"%u",&gpibAddress)) 
	SetAddress(gpibAddress);
      else {
	printf("Usage: \n\t%s [address] \tto set GPIB address\n\t%s -q \t\tto query GPIB address\n", argv[0], argv[0]);
	ret = 1;
      }
    }
  }
  else
    SetAddress();

  SbiClose ();
  
  return ret;
}









