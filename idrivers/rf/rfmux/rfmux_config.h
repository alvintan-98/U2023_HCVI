/*
 * @file rfmux_config.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          01/08/2023           Created skeleton Idriver based on HMM.
 *
 */
#pragma once
#include "dev/UTLRFCommon.h"                // UTL::RF_BRICK
#include "config/xseries_rfmux/RFMUX_Globals.h"
#include <map>

namespace RFMUX
{
   const unsigned short RFMUX_REFPORT_START = 24;

  // max # of modules per brick
  const unsigned short RFMUX_PORT_MODULES = 8;
  
  const unsigned short RFMUX_FIRST_PORT = 33;
  
  const unsigned short RFMUX_MAX_PORTS = 64; //including overlayed 1..32
  
  //sections in each module (each section takes an RD pin as input)
  const unsigned short RFMUX_MODULE_SECTIONS = 2;
  
  const unsigned short RFMUX_MOD_PORTS_PER_SECTION = 4;
   
  inline UTL::RF_PORT RFMUX_SOURCE_QPM_FROM_PIN(int port) { return (UTL::RF_PORT)((((port - UTL::RF_PORT_1) / 2) % 4) + UTL::RF_PORT_1); }
  // returns QPM # of source RF instrument being used for a given RFMUX pin
  //example- RF33 uses RD8 source pin RF25, which is QPM#1, this function returns RF_PORT_1
  //         RF37 uses RD8 source pin RF29, which is QPM#3, this function returns RF_PORT_3
  //  Port     RFMUX_SOURCE_QPM_FROM_PIN(PORT)        Port    RFMUX_SOURCE_QPM_FROM_PIN(PORT) 
  // ------   --------------------------------       -----    --------------------------------
  //   33              1                              34              1
  //   41              1                              42              1
  //   49              1                              50              1
  //   57              1                              58              1
  //   37              3                              38              3
  //   45              3                              46              3
  //   53              3                              54              3
  //   61              3                              62              3
  //   35              2                              36              2
  //   43              2                              44              2
  //   51              2                              52              2
  //   59              2                              60              2
  //   39              4                              40              4
  //   47              4                              48              4
  //   55              4                              56              4
  //   63              4                              64              4


  inline int RFMUX_MODULE_SECTION_FROM_PIN (int port) 
  {
      // see table below
      switch(port % 8)
      {
          case 0:
          case 2:
          case 3:
          case 5:
            return 1;
          
          default:
            return 2;
      }
  }
  //returns Module Section #1 or #2 of module based on RFMUX pin
  //example- in module 1: in Section #1, RD8 pin 25 serves RF33, RF41, RF49, RF57, in Section #2, RD8 pin 29 serves pins RF37, RF45, RF53, RF61 
  // modules 1 and 4 are inverted to 2 and 3 (ex. P33 = MOD SECTION 2, but P35 = MOD_SECTION_1)
  //  Port     RFMUX_MODULE_SECTION_FROM_PIN(PORT)   Port      RFMUX_MODULE_SECTION_FROM_PIN
  // ------   -----------------------------------    -----    --------------------------------
  //   33              2                              34              1
  //   41              2                              42              1
  //   49              2                              50              1
  //   57              2                              58              1
  //   37              1                              38              2
  //   45              1                              46              2
  //   53              1                              54              2
  //   61              1                              62              2
  //   35              1                              36              2
  //   43              1                              44              2
  //   51              1                              52              2
  //   59              1                              60              2
  //   39              2                              40              1
  //   47              2                              48              1
  //   55              2                              56              1
  //   63              2                              64              1


  inline int RFMUX_MODULE_NUM_FROM_PIN(int port) { return (port % 2? 0 : 1) + (int)(RFMUX_SOURCE_QPM_FROM_PIN(port) % 2? 1 : 3); }
  //returns PME Module # that serves that pin (1 based)
  //  Port     RFMUX_MODULE_NUM_FROM_PIN(PORT)              Port      RFMUX_MODULE_NUM_FROM_PIN(PORT)       
  // ------   --------------------------------             ------    ---------------------------------
  //   33              1                                     34                2
  //   41              1                                     42                2
  //   49              1                                     50                2
  //   57              1                                     58                2
  //   37              1                                     38                2
  //   45              1                                     46                2
  //   53              1                                     54                2
  //   61              1                                     62                2
  //   35              3                                     36                4
  //   43              3                                     44                4
  //   51              3                                     52                4
  //   59              3                                     60                4
  //   39              3                                     40                4
  //   47              3                                     48                4
  //   55              3                                     56                4
  //   63              3                                     64                4


  inline UTL::RF_PORT RFMUX_MOD_OUTPUT_FROM_PIN(int port) 
  { 
      int modNum = RFMUX_MODULE_NUM_FROM_PIN(port);     
       
      int result = ((port - 33) / 8) + 1;
      
      // invert if module 1 or 4 (see table below)
      if (modNum == 1 || modNum == 4)
         switch(result)
         {
            case 1:
                result = 4;
                break;
            case 2:
                result = 3;
                break;
            case 3:
                result = 2;
                break;
            case 4:
                result = 1;
                break;
         }
         
      return (UTL::RF_PORT)result;
  }
  //returns mux output leg # based on RFMUX pin (which output of mux section is used to serve given RFMUX pin)
  //  Port     RFMUX_MOD_OUTPUT_FROM_PIN(PORT)       Port     RFMUX_MOD_OUTPUT_FROM_PIN(PORT) 
  // ------   --------------------------------      ------   --------------------------------
  //   33              4                              34              1
  //   41              3                              42              2
  //   49              2                              50              3
  //   57              1                              58              4
  //   37              4                              38              1
  //   45              3                              46              2
  //   53              2                              54              3
  //   61              1                              62              4
  //   35              1                              36              4
  //   43              2                              44              3
  //   51              3                              52              2
  //   59              4                              60              1
  //   39              1                              40              4
  //   47              2                              48              3
  //   55              3                              56              2
  //   63              4                              64              1


    inline double GetNominalPathLossInternal(double freq, std::map<double, double>& pathLossTable)
    {
        double freq_before;
        double freq_after;
        double val_before;
        double val_after;

        // do linear interpolation if its not the exact freq point.
        std::map<double, double>::iterator it = pathLossTable.lower_bound(freq);
        if (it == pathLossTable.begin() || it->first == freq)
        {           
            return (it->second); 
        }
        if (it == pathLossTable.end())
        {
            --it;
            return (it->second);
        }

        freq_after = it->first;
        val_after = it->second;
        --it;
        freq_before = it->first;
        val_before = it->second;

        double interpolated_val = freq_before == freq_after ? val_before : val_before + (freq - freq_before) * ((val_after - val_before) / ((freq_after - freq_before)));
        return (interpolated_val);
    }

  
    inline double GetNominalPathLoss(double freq, bool splitMode, bool refPortOnly = false)
    {
        // this table from HW simulation for the Path Loss
        std::map<double, double> PortEXPNominalTableMux = {{10e6, -2.00}, {1e9, -3.00}, {3e9, -3.30}, {6e9, -4.00}, {9e9, -4.00}};
        std::map<double, double> PortEXPNominalTableSplit = {{10e6, -1.7}, {25e6, 3.0}, {1e9, 3.2}, {3e9, 2.8}, {6e9, 1.0}, {9e9, 1.0}};   
        std::map<double, double> RefPortsNominalTable = {{10e6, -0.7}, {1e9, -1.4}, {3e9, -1.6}, {6e9, -2.0}, {9e9, -3.3}};   

        double loss_P1_25 = 0; // nominal loss for port 25 to 32
        double loss_P33_64 = 0; // nominal loss for port 33 to 64

        std::map<double, double> pathLossTable ;
        if (splitMode)
            pathLossTable = PortEXPNominalTableSplit;
        else
            pathLossTable = PortEXPNominalTableMux;


        if(!refPortOnly)
        {
            loss_P33_64  = GetNominalPathLossInternal(freq, pathLossTable);
        }
        
        loss_P1_25  = GetNominalPathLossInternal(freq, RefPortsNominalTable);

        return (loss_P33_64 + loss_P1_25);
    }
}