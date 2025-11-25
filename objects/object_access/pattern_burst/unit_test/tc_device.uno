Unison:SyntaxRevision1909.3;

/* 
   Adapterboard object name format:

      <FVLB>_Site<n>_<XSeries>_<FirstChan> ...

         Where: FVLB      =  FVLB1 or FVLB2
                Site<n>   =  Site number
                XSeries   =  The XSeries required for the site; choices are
                               FXn  (can either be FX1 or FX2)
                               FX2
                               FXHS
                FirstChan =  The first channel of the site

      The "Site<n>_<XSeries>_<FirstChan>" clause is repeated for supported site.
*/
   


__AdapterBoard FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB1_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot47.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot47.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_2; __SlotChannel[4] = Slot47.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot47.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot47.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot47.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot47.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot47.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot50.DP_0; __SlotChannel[4] = Slot51.DP_0; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot51.DP_1; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot50.DP_2; __SlotChannel[4] = Slot51.DP_2; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot50.DP_3; __SlotChannel[4] = Slot51.DP_3; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot51.DP_4; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot51.DP_5; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot51.DP_6; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot51.DP_7; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot47.DP_8; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot47.DP_9; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot47.DP_10; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot47.DP_11; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot47.DP_12; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot47.DP_13; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot47.DP_14; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot47.DP_15; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot51.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot51.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot51.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot51.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot51.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot51.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot50.DP_14; __SlotChannel[4] = Slot51.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot51.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB1_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot48.DP_0; __SlotChannel[3] = Slot80.DP_0; __SlotChannel[4] = Slot112.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot48.DP_1; __SlotChannel[3] = Slot80.DP_1; __SlotChannel[4] = Slot112.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot48.DP_2; __SlotChannel[3] = Slot80.DP_2; __SlotChannel[4] = Slot112.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot48.DP_3; __SlotChannel[3] = Slot80.DP_3; __SlotChannel[4] = Slot112.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot48.DP_4; __SlotChannel[3] = Slot80.DP_4; __SlotChannel[4] = Slot112.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot48.DP_5; __SlotChannel[3] = Slot80.DP_5; __SlotChannel[4] = Slot112.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot48.DP_6; __SlotChannel[3] = Slot80.DP_6; __SlotChannel[4] = Slot112.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot48.DP_7; __SlotChannel[3] = Slot80.DP_7; __SlotChannel[4] = Slot112.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot50.DP_0; __SlotChannel[3] = Slot82.DP_0; __SlotChannel[4] = Slot114.DP_0; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot50.DP_1; __SlotChannel[3] = Slot82.DP_1; __SlotChannel[4] = Slot114.DP_1; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot50.DP_2; __SlotChannel[3] = Slot82.DP_2; __SlotChannel[4] = Slot114.DP_2; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot50.DP_3; __SlotChannel[3] = Slot82.DP_3; __SlotChannel[4] = Slot114.DP_3; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot50.DP_4; __SlotChannel[3] = Slot82.DP_4; __SlotChannel[4] = Slot114.DP_4; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot50.DP_5; __SlotChannel[3] = Slot82.DP_5; __SlotChannel[4] = Slot114.DP_5; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot50.DP_6; __SlotChannel[3] = Slot82.DP_6; __SlotChannel[4] = Slot114.DP_6; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot50.DP_7; __SlotChannel[3] = Slot82.DP_7; __SlotChannel[4] = Slot114.DP_7; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot48.DP_8; __SlotChannel[3] = Slot80.DP_8; __SlotChannel[4] = Slot112.DP_8; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot48.DP_9; __SlotChannel[3] = Slot80.DP_9; __SlotChannel[4] = Slot112.DP_9; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot48.DP_10; __SlotChannel[3] = Slot80.DP_10; __SlotChannel[4] = Slot112.DP_10; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot48.DP_11; __SlotChannel[3] = Slot80.DP_11; __SlotChannel[4] = Slot112.DP_11; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot48.DP_12; __SlotChannel[3] = Slot80.DP_12; __SlotChannel[4] = Slot112.DP_12; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot48.DP_13; __SlotChannel[3] = Slot80.DP_13; __SlotChannel[4] = Slot112.DP_13; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot48.DP_14; __SlotChannel[3] = Slot80.DP_14; __SlotChannel[4] = Slot112.DP_14; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot48.DP_15; __SlotChannel[3] = Slot80.DP_15; __SlotChannel[4] = Slot112.DP_15; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot50.DP_8; __SlotChannel[3] = Slot82.DP_8; __SlotChannel[4] = Slot114.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot50.DP_9; __SlotChannel[3] = Slot82.DP_9; __SlotChannel[4] = Slot114.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot50.DP_10; __SlotChannel[3] = Slot82.DP_10; __SlotChannel[4] = Slot114.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot50.DP_11; __SlotChannel[3] = Slot82.DP_11; __SlotChannel[4] = Slot114.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot50.DP_12; __SlotChannel[3] = Slot82.DP_12; __SlotChannel[4] = Slot114.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot50.DP_13; __SlotChannel[3] = Slot82.DP_13; __SlotChannel[4] = Slot114.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot50.DP_14; __SlotChannel[3] = Slot82.DP_14; __SlotChannel[4] = Slot114.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot50.DP_15; __SlotChannel[3] = Slot82.DP_15; __SlotChannel[4] = Slot114.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXHS_0064_Site2_FXHS_0096_Site3_FXHS_0192_Site4_FXHS_0224 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_0; __SlotChannel[2] = Slot13.DP_0; __SlotChannel[3] = Slot46.DP_0; __SlotChannel[4] = Slot45.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_1; __SlotChannel[2] = Slot13.DP_1; __SlotChannel[3] = Slot46.DP_1; __SlotChannel[4] = Slot45.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_2; __SlotChannel[2] = Slot13.DP_2; __SlotChannel[3] = Slot46.DP_2; __SlotChannel[4] = Slot45.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_3; __SlotChannel[2] = Slot13.DP_3; __SlotChannel[3] = Slot46.DP_3; __SlotChannel[4] = Slot45.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_4; __SlotChannel[2] = Slot13.DP_4; __SlotChannel[3] = Slot46.DP_4; __SlotChannel[4] = Slot45.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_5; __SlotChannel[2] = Slot13.DP_5; __SlotChannel[3] = Slot46.DP_5; __SlotChannel[4] = Slot45.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_6; __SlotChannel[2] = Slot13.DP_6; __SlotChannel[3] = Slot46.DP_6; __SlotChannel[4] = Slot45.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_7; __SlotChannel[2] = Slot13.DP_7; __SlotChannel[3] = Slot46.DP_7; __SlotChannel[4] = Slot45.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_8; __SlotChannel[2] = Slot13.DP_8; __SlotChannel[3] = Slot46.DP_8; __SlotChannel[4] = Slot45.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_9; __SlotChannel[2] = Slot13.DP_9; __SlotChannel[3] = Slot46.DP_9; __SlotChannel[4] = Slot45.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_10; __SlotChannel[2] = Slot13.DP_10; __SlotChannel[3] = Slot46.DP_10; __SlotChannel[4] = Slot45.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_11; __SlotChannel[2] = Slot13.DP_11; __SlotChannel[3] = Slot46.DP_11; __SlotChannel[4] = Slot45.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_12; __SlotChannel[2] = Slot13.DP_12; __SlotChannel[3] = Slot46.DP_12; __SlotChannel[4] = Slot45.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_13; __SlotChannel[2] = Slot13.DP_13; __SlotChannel[3] = Slot46.DP_13; __SlotChannel[4] = Slot45.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_14; __SlotChannel[2] = Slot13.DP_14; __SlotChannel[3] = Slot46.DP_14; __SlotChannel[4] = Slot45.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot14.DP_15; __SlotChannel[2] = Slot13.DP_15; __SlotChannel[3] = Slot46.DP_15; __SlotChannel[4] = Slot45.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_0; __SlotChannel[2] = Slot21.DP_0; __SlotChannel[3] = Slot52.DP_0; __SlotChannel[4] = Slot53.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_1; __SlotChannel[2] = Slot21.DP_1; __SlotChannel[3] = Slot52.DP_1; __SlotChannel[4] = Slot53.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_2; __SlotChannel[2] = Slot21.DP_2; __SlotChannel[3] = Slot52.DP_2; __SlotChannel[4] = Slot53.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_3; __SlotChannel[2] = Slot21.DP_3; __SlotChannel[3] = Slot52.DP_3; __SlotChannel[4] = Slot53.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_4; __SlotChannel[2] = Slot21.DP_4; __SlotChannel[3] = Slot52.DP_4; __SlotChannel[4] = Slot53.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_5; __SlotChannel[2] = Slot21.DP_5; __SlotChannel[3] = Slot52.DP_5; __SlotChannel[4] = Slot53.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_6; __SlotChannel[2] = Slot21.DP_6; __SlotChannel[3] = Slot52.DP_6; __SlotChannel[4] = Slot53.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_7; __SlotChannel[2] = Slot21.DP_7; __SlotChannel[3] = Slot52.DP_7; __SlotChannel[4] = Slot53.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_8; __SlotChannel[2] = Slot21.DP_8; __SlotChannel[3] = Slot52.DP_8; __SlotChannel[4] = Slot53.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_9; __SlotChannel[2] = Slot21.DP_9; __SlotChannel[3] = Slot52.DP_9; __SlotChannel[4] = Slot53.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_10; __SlotChannel[2] = Slot21.DP_10; __SlotChannel[3] = Slot52.DP_10; __SlotChannel[4] = Slot53.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_11; __SlotChannel[2] = Slot21.DP_11; __SlotChannel[3] = Slot52.DP_11; __SlotChannel[4] = Slot53.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_12; __SlotChannel[2] = Slot21.DP_12; __SlotChannel[3] = Slot52.DP_12; __SlotChannel[4] = Slot53.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_13; __SlotChannel[2] = Slot21.DP_13; __SlotChannel[3] = Slot52.DP_13; __SlotChannel[4] = Slot53.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_14; __SlotChannel[2] = Slot21.DP_14; __SlotChannel[3] = Slot52.DP_14; __SlotChannel[4] = Slot53.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FXHS" }; __SlotChannel[1] = Slot20.DP_15; __SlotChannel[2] = Slot21.DP_15; __SlotChannel[3] = Slot52.DP_15; __SlotChannel[4] = Slot53.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot46.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot52.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot45.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot53.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0064_Site4_FXn_0096 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXn_0128_Site4_FXn_0160 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot48.DP_0; __SlotChannel[4] = Slot47.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot48.DP_1; __SlotChannel[4] = Slot47.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot48.DP_2; __SlotChannel[4] = Slot47.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot48.DP_3; __SlotChannel[4] = Slot47.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot48.DP_4; __SlotChannel[4] = Slot47.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot48.DP_5; __SlotChannel[4] = Slot47.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot48.DP_6; __SlotChannel[4] = Slot47.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot48.DP_7; __SlotChannel[4] = Slot47.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot48.DP_8; __SlotChannel[4] = Slot47.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot48.DP_9; __SlotChannel[4] = Slot47.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot48.DP_10; __SlotChannel[4] = Slot47.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot48.DP_11; __SlotChannel[4] = Slot47.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot48.DP_12; __SlotChannel[4] = Slot47.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot48.DP_13; __SlotChannel[4] = Slot47.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot48.DP_14; __SlotChannel[4] = Slot47.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot48.DP_15; __SlotChannel[4] = Slot47.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot50.DP_0; __SlotChannel[4] = Slot51.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot50.DP_1; __SlotChannel[4] = Slot51.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot50.DP_2; __SlotChannel[4] = Slot51.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot50.DP_3; __SlotChannel[4] = Slot51.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot50.DP_4; __SlotChannel[4] = Slot51.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot50.DP_5; __SlotChannel[4] = Slot51.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot50.DP_6; __SlotChannel[4] = Slot51.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot50.DP_7; __SlotChannel[4] = Slot51.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot50.DP_8; __SlotChannel[4] = Slot51.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot50.DP_9; __SlotChannel[4] = Slot51.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot50.DP_10; __SlotChannel[4] = Slot51.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot50.DP_11; __SlotChannel[4] = Slot51.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot50.DP_12; __SlotChannel[4] = Slot51.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot50.DP_13; __SlotChannel[4] = Slot51.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot50.DP_14; __SlotChannel[4] = Slot51.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot50.DP_15; __SlotChannel[4] = Slot51.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot47.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot51.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FXn_0128_Site3_FXn_0256_Site4_FXn_0384 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot48.DP_0; __SlotChannel[3] = Slot80.DP_0; __SlotChannel[4] = Slot112.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot48.DP_1; __SlotChannel[3] = Slot80.DP_1; __SlotChannel[4] = Slot112.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot48.DP_2; __SlotChannel[3] = Slot80.DP_2; __SlotChannel[4] = Slot112.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot48.DP_3; __SlotChannel[3] = Slot80.DP_3; __SlotChannel[4] = Slot112.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot48.DP_4; __SlotChannel[3] = Slot80.DP_4; __SlotChannel[4] = Slot112.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot48.DP_5; __SlotChannel[3] = Slot80.DP_5; __SlotChannel[4] = Slot112.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot48.DP_6; __SlotChannel[3] = Slot80.DP_6; __SlotChannel[4] = Slot112.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot48.DP_7; __SlotChannel[3] = Slot80.DP_7; __SlotChannel[4] = Slot112.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot48.DP_8; __SlotChannel[3] = Slot80.DP_8; __SlotChannel[4] = Slot112.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot48.DP_9; __SlotChannel[3] = Slot80.DP_9; __SlotChannel[4] = Slot112.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot48.DP_10; __SlotChannel[3] = Slot80.DP_10; __SlotChannel[4] = Slot112.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot48.DP_11; __SlotChannel[3] = Slot80.DP_11; __SlotChannel[4] = Slot112.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot48.DP_12; __SlotChannel[3] = Slot80.DP_12; __SlotChannel[4] = Slot112.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot48.DP_13; __SlotChannel[3] = Slot80.DP_13; __SlotChannel[4] = Slot112.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot48.DP_14; __SlotChannel[3] = Slot80.DP_14; __SlotChannel[4] = Slot112.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot48.DP_15; __SlotChannel[3] = Slot80.DP_15; __SlotChannel[4] = Slot112.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot50.DP_0; __SlotChannel[3] = Slot82.DP_0; __SlotChannel[4] = Slot114.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot50.DP_1; __SlotChannel[3] = Slot82.DP_1; __SlotChannel[4] = Slot114.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot50.DP_2; __SlotChannel[3] = Slot82.DP_2; __SlotChannel[4] = Slot114.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot50.DP_3; __SlotChannel[3] = Slot82.DP_3; __SlotChannel[4] = Slot114.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot50.DP_4; __SlotChannel[3] = Slot82.DP_4; __SlotChannel[4] = Slot114.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot50.DP_5; __SlotChannel[3] = Slot82.DP_5; __SlotChannel[4] = Slot114.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot50.DP_6; __SlotChannel[3] = Slot82.DP_6; __SlotChannel[4] = Slot114.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot50.DP_7; __SlotChannel[3] = Slot82.DP_7; __SlotChannel[4] = Slot114.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot50.DP_8; __SlotChannel[3] = Slot82.DP_8; __SlotChannel[4] = Slot114.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot50.DP_9; __SlotChannel[3] = Slot82.DP_9; __SlotChannel[4] = Slot114.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot50.DP_10; __SlotChannel[3] = Slot82.DP_10; __SlotChannel[4] = Slot114.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot50.DP_11; __SlotChannel[3] = Slot82.DP_11; __SlotChannel[4] = Slot114.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot50.DP_12; __SlotChannel[3] = Slot82.DP_12; __SlotChannel[4] = Slot114.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot50.DP_13; __SlotChannel[3] = Slot82.DP_13; __SlotChannel[4] = Slot114.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot50.DP_14; __SlotChannel[3] = Slot82.DP_14; __SlotChannel[4] = Slot114.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot50.DP_15; __SlotChannel[3] = Slot82.DP_15; __SlotChannel[4] = Slot114.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FXn_0032_Site3_FXHS_0064_Site4_FXHS_0096 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2,FXHS" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FX2_0512_Site2_FX2_0640_Site3_FX2_0768_Site4_FX2_0896 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_16; __SlotChannel[2] = Slot48.DP_16; __SlotChannel[3] = Slot80.DP_16; __SlotChannel[4] = Slot112.DP_16; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_17; __SlotChannel[2] = Slot48.DP_17; __SlotChannel[3] = Slot80.DP_17; __SlotChannel[4] = Slot112.DP_17; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_18; __SlotChannel[2] = Slot48.DP_18; __SlotChannel[3] = Slot80.DP_18; __SlotChannel[4] = Slot112.DP_18; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_19; __SlotChannel[2] = Slot48.DP_19; __SlotChannel[3] = Slot80.DP_19; __SlotChannel[4] = Slot112.DP_19; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_20; __SlotChannel[2] = Slot48.DP_20; __SlotChannel[3] = Slot80.DP_20; __SlotChannel[4] = Slot112.DP_20; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_21; __SlotChannel[2] = Slot48.DP_21; __SlotChannel[3] = Slot80.DP_21; __SlotChannel[4] = Slot112.DP_21; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_22; __SlotChannel[2] = Slot48.DP_22; __SlotChannel[3] = Slot80.DP_22; __SlotChannel[4] = Slot112.DP_22; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_23; __SlotChannel[2] = Slot48.DP_23; __SlotChannel[3] = Slot80.DP_23; __SlotChannel[4] = Slot112.DP_23; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_24; __SlotChannel[2] = Slot48.DP_24; __SlotChannel[3] = Slot80.DP_24; __SlotChannel[4] = Slot112.DP_24; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_25; __SlotChannel[2] = Slot48.DP_25; __SlotChannel[3] = Slot80.DP_25; __SlotChannel[4] = Slot112.DP_25; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_26; __SlotChannel[2] = Slot48.DP_26; __SlotChannel[3] = Slot80.DP_26; __SlotChannel[4] = Slot112.DP_26; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_27; __SlotChannel[2] = Slot48.DP_27; __SlotChannel[3] = Slot80.DP_27; __SlotChannel[4] = Slot112.DP_27; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_28; __SlotChannel[2] = Slot48.DP_28; __SlotChannel[3] = Slot80.DP_28; __SlotChannel[4] = Slot112.DP_28; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_29; __SlotChannel[2] = Slot48.DP_29; __SlotChannel[3] = Slot80.DP_29; __SlotChannel[4] = Slot112.DP_29; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_30; __SlotChannel[2] = Slot48.DP_30; __SlotChannel[3] = Slot80.DP_30; __SlotChannel[4] = Slot112.DP_30; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_31; __SlotChannel[2] = Slot48.DP_31; __SlotChannel[3] = Slot80.DP_31; __SlotChannel[4] = Slot112.DP_31; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_16; __SlotChannel[2] = Slot50.DP_16; __SlotChannel[3] = Slot82.DP_16; __SlotChannel[4] = Slot114.DP_16; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_17; __SlotChannel[2] = Slot50.DP_17; __SlotChannel[3] = Slot82.DP_17; __SlotChannel[4] = Slot114.DP_17; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_18; __SlotChannel[2] = Slot50.DP_18; __SlotChannel[3] = Slot82.DP_18; __SlotChannel[4] = Slot114.DP_18; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_19; __SlotChannel[2] = Slot50.DP_19; __SlotChannel[3] = Slot82.DP_19; __SlotChannel[4] = Slot114.DP_19; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_20; __SlotChannel[2] = Slot50.DP_20; __SlotChannel[3] = Slot82.DP_20; __SlotChannel[4] = Slot114.DP_20; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_21; __SlotChannel[2] = Slot50.DP_21; __SlotChannel[3] = Slot82.DP_21; __SlotChannel[4] = Slot114.DP_21; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_22; __SlotChannel[2] = Slot50.DP_22; __SlotChannel[3] = Slot82.DP_22; __SlotChannel[4] = Slot114.DP_22; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_23; __SlotChannel[2] = Slot50.DP_23; __SlotChannel[3] = Slot82.DP_23; __SlotChannel[4] = Slot114.DP_23; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_24; __SlotChannel[2] = Slot50.DP_24; __SlotChannel[3] = Slot82.DP_24; __SlotChannel[4] = Slot114.DP_24; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_25; __SlotChannel[2] = Slot50.DP_25; __SlotChannel[3] = Slot82.DP_25; __SlotChannel[4] = Slot114.DP_25; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_26; __SlotChannel[2] = Slot50.DP_26; __SlotChannel[3] = Slot82.DP_26; __SlotChannel[4] = Slot114.DP_26; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_27; __SlotChannel[2] = Slot50.DP_27; __SlotChannel[3] = Slot82.DP_27; __SlotChannel[4] = Slot114.DP_27; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_28; __SlotChannel[2] = Slot50.DP_28; __SlotChannel[3] = Slot82.DP_28; __SlotChannel[4] = Slot114.DP_28; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_29; __SlotChannel[2] = Slot50.DP_29; __SlotChannel[3] = Slot82.DP_29; __SlotChannel[4] = Slot114.DP_29; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_30; __SlotChannel[2] = Slot50.DP_30; __SlotChannel[3] = Slot82.DP_30; __SlotChannel[4] = Slot114.DP_30; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_31; __SlotChannel[2] = Slot50.DP_31; __SlotChannel[3] = Slot82.DP_31; __SlotChannel[4] = Slot114.DP_31; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_16 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_17 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_18 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_19 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_21 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_23 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_24 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_25 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_26 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_27 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_29 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_31 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_16 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_17 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_18 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_19 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_21 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_23 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_24 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_25 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_26 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_27 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_29 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot48.DP_31 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot50.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_16 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_17 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_18 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_19 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_21 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_23 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_24 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_25 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_26 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_27 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_29 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot80.DP_31 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot82.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_16 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_17 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_18 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_19 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_21 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_23 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_24 = __Expression { __String = "12.85155ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_25 = __Expression { __String = "12.85065ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_26 = __Expression { __String = "78.67863ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_27 = __Expression { __String = "79.38045ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_29 = __Expression { __String = "90.06579ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot112.DP_31 = __Expression { __String = "12.85803ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot114.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
}

__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FX2_0544_Site3_FXn_0064_Site4_FX2_0608 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_16; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_16; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_17; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_17; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_18; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_18; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_19; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_19; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_20; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_20; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_21; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_21; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_22; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_22; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_23; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_23; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_24; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_24; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_25; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_25; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_26; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_26; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_27; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_27; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_28; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_28; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_29; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_29; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_30; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_30; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_31; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_31; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_16; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_16; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_17; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_17; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_18; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_18; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_19; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_19; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_20; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_20; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_21; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_21; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_22; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_22; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_23; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_23; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_24; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_24; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_25; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_25; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_26; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_26; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_27; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_27; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_28; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_28; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_29; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_29; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_30; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_30; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_31; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_31; }
    }
    __MaxSite = 4;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_16 = __Expression { __String = "12.85722ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_17 = __Expression { __String = "12.85371ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_18 = __Expression { __String = "79.20117ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_19 = __Expression { __String = "78.95304ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_20 = __Expression { __String = "69.48531ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_21 = __Expression { __String = "90.33102ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_22 = __Expression { __String = "12.85776ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_23 = __Expression { __String = "12.85299ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_24 = __Expression { __String = "12.85722ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_25 = __Expression { __String = "12.85371ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_26 = __Expression { __String = "79.20117ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_27 = __Expression { __String = "78.95304ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_28 = __Expression { __String = "69.48531ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_29 = __Expression { __String = "90.33102ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_30 = __Expression { __String = "12.85776ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_31 = __Expression { __String = "12.85299ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_16 = __Expression { __String = "12.85713ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_17 = __Expression { __String = "12.85362ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_18 = __Expression { __String = "79.20117ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_19 = __Expression { __String = "78.95295ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_20 = __Expression { __String = "69.48531ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_21 = __Expression { __String = "90.33093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_22 = __Expression { __String = "12.85767ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_23 = __Expression { __String = "12.85299ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_24 = __Expression { __String = "12.85713ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_25 = __Expression { __String = "12.85362ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_26 = __Expression { __String = "79.20117ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_27 = __Expression { __String = "78.95295ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_28 = __Expression { __String = "69.48531ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_29 = __Expression { __String = "90.33093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_30 = __Expression { __String = "12.85767ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_31 = __Expression { __String = "12.85299ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_16 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_17 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_18 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_19 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_20 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_21 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_22 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_23 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_24 = __Expression { __String = "12.85146ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_25 = __Expression { __String = "12.85047ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_26 = __Expression { __String = "78.67854ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_27 = __Expression { __String = "79.38036ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_28 = __Expression { __String = "69.55605ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_29 = __Expression { __String = "90.06570ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_30 = __Expression { __String = "12.85200ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_31 = __Expression { __String = "12.85785ps+LB_Length"; __Type = s; }
}
__AdapterBoard FVLB2_Site1_FXn_0000_Site2_FXn_0032 {
    __Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = "4"; __XCoord = (0,4); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = "5"; __XCoord = (0,5); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = "6"; __XCoord = (0,6); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = "7"; __XCoord = (0,7); __Shape = 16; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = "8"; __XCoord = (0,8); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = "9"; __XCoord = (0,9); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = "10"; __XCoord = (0,10); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = "11"; __XCoord = (0,11); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = "12"; __XCoord = (0,12); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = "13"; __XCoord = (0,13); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = "14"; __XCoord = (0,14); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = "15"; __XCoord = (0,15); __Shape = 16; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = "16"; __XCoord = (0,16); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = "17"; __XCoord = (0,17); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = "18"; __XCoord = (0,18); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = "19"; __XCoord = (0,19); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = "20"; __XCoord = (0,20); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = "21"; __XCoord = (0,21); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = "22"; __XCoord = (0,22); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = "23"; __XCoord = (0,23); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = "24"; __XCoord = (0,24); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = "25"; __XCoord = (0,25); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = "26"; __XCoord = (0,26); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = "27"; __XCoord = (0,27); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = "28"; __XCoord = (0,28); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = "29"; __XCoord = (0,29); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = "30"; __XCoord = (0,30); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = "31"; __XCoord = (0,31); __Shape = 16; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; }
    }
    __MaxSite = 2;
    __SlotChannelCal Slot16.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_4 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_7 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_12 = __Expression { __String = "12.84984ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot16.DP_15 = __Expression { __String = "37.38150ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_3 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_11 = __Expression { __String = "46.72458ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot18.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_0 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_6 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_8 = __Expression { __String = "18.88038ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_14 = __Expression { __String = "33.33798ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot15.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_3 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_5 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_6 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_7 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_11 = __Expression { __String = "47.77398ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_13 = __Expression { __String = "12.85461ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_14 = __Expression { __String = "33.33222ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot19.DP_15 = __Expression { __String = "37.23084ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot14.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_1 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_2 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_3 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_4 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_9 = __Expression { __String = "17.72595ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_10 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_11 = __Expression { __String = "46.88226ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_12 = __Expression { __String = "12.84948ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot20.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_1 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_2 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_3 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_4 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_5 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_6 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_7 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_9 = __Expression { __String = "17.73909ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_10 = __Expression { __String = "17.73387ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_11 = __Expression { __String = "47.77389ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_12 = __Expression { __String = "12.85596ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_13 = __Expression { __String = "12.85452ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_14 = __Expression { __String = "33.33213ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot13.DP_15 = __Expression { __String = "37.23093ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_0 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_1 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_2 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_3 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_4 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_5 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_6 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_7 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_8 = __Expression { __String = "18.88029ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_9 = __Expression { __String = "17.72604ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_10 = __Expression { __String = "17.73918ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_11 = __Expression { __String = "46.88235ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_12 = __Expression { __String = "12.84930ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_13 = __Expression { __String = "12.84885ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_14 = __Expression { __String = "33.33789ps+LB_Length"; __Type = s; }
    __SlotChannelCal Slot21.DP_15 = __Expression { __String = "37.38159ps+LB_Length"; __Type = s; }
}

__AdapterBoard FVLB2_6sites {
    __Pin { __Name = P027; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; }
    }
    __Pin { __Name = P001; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; }
    }
    __Pin { __Name = P030; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; }
    }
    __Pin { __Name = P002; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; }
    }
    __Pin { __Name = P017; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; }
    }
    __Pin { __Name = P003; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; }
    }
    __Pin { __Name = P005; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; }
    }
    __Pin { __Name = P006; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; }
    }
    __Pin { __Name = P007; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; }
    }
    __Pin { __Name = P028; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; }
    }
    __Pin { __Name = P026; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; }
    }
    __Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; }
    }
    __Pin { __Name = P015; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; }
    }
    __Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; }
    }
    __Pin { __Name = P031; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; }
    }
    __Pin { __Name = P009; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; }
    }
    __Pin { __Name = P010; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; }
    }
    __Pin { __Name = P011; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; }
    }
    __Pin { __Name = P012; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; }
    }
    __Pin { __Name = P013; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; }
    }
    __Pin { __Name = P004; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; }
    }
    __Pin { __Name = P014; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; }
    }
    __Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; }
    }
    __Pin { __Name = P018; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; }
    }
    __Pin { __Name = P020; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; }
    }
    __Pin { __Name = P021; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; }
    }
    __Pin { __Name = P022; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; }
    }
    __Pin { __Name = P023; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; }
    }
    __Pin { __Name = P024; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; }
    }
    __Pin { __Name = P025; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; }
    }
    __Pin { __Name = P029; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; }
    }
    __MaxSite = 6;
}
__AdapterBoard FVLB2_6sites_1to1 {
    __Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; }
    }
    __Pin { __Name = P009; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; }
    }
    __Pin { __Name = P010; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; }
    }
    __Pin { __Name = P011; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; }
    }
    __Pin { __Name = P012; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; }
    }
    __Pin { __Name = P013; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; }
    }
    __Pin { __Name = P014; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; }
    }
    __Pin { __Name = P015; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; }
    }
    __Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; }
    }
    __Pin { __Name = P017; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; }
    }
    __Pin { __Name = P018; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; }
    }
    __Pin { __Name = P019; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; }
    }
    __Pin { __Name = P020; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; }
    }
    __Pin { __Name = P021; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; }
    }
    __Pin { __Name = P022; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; }
    }
    __Pin { __Name = P023; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; }
    }
    __Pin { __Name = P024; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; }
    }
    __MaxSite = 6;
}
__AdapterBoard FVLB1_6sites_1to1 {
    __Pin { __Name = P000; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; __SlotChannel[2] = Slot15.DP_0; __SlotChannel[3] = Slot14.DP_0; __SlotChannel[4] = Slot13.DP_0; __SlotChannel[5] = Slot48.DP_0; __SlotChannel[6] = Slot47.DP_0; }
    }
    __Pin { __Name = P001; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_1; __SlotChannel[2] = Slot15.DP_1; __SlotChannel[3] = Slot14.DP_1; __SlotChannel[4] = Slot13.DP_1; __SlotChannel[5] = Slot48.DP_1; __SlotChannel[6] = Slot47.DP_1; }
    }
    __Pin { __Name = P002; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_2; __SlotChannel[2] = Slot15.DP_2; __SlotChannel[3] = Slot14.DP_2; __SlotChannel[4] = Slot13.DP_2; __SlotChannel[5] = Slot48.DP_2; __SlotChannel[6] = Slot47.DP_2; }
    }
    __Pin { __Name = P003; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_3; __SlotChannel[2] = Slot15.DP_3; __SlotChannel[3] = Slot14.DP_3; __SlotChannel[4] = Slot13.DP_3; __SlotChannel[5] = Slot48.DP_3; __SlotChannel[6] = Slot47.DP_3; }
    }
    __Pin { __Name = P004; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_4; __SlotChannel[2] = Slot15.DP_4; __SlotChannel[3] = Slot14.DP_4; __SlotChannel[4] = Slot13.DP_4; __SlotChannel[5] = Slot48.DP_4; __SlotChannel[6] = Slot47.DP_4; }
    }
    __Pin { __Name = P005; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_5; __SlotChannel[2] = Slot15.DP_5; __SlotChannel[3] = Slot14.DP_5; __SlotChannel[4] = Slot13.DP_5; __SlotChannel[5] = Slot48.DP_5; __SlotChannel[6] = Slot47.DP_5; }
    }
    __Pin { __Name = P006; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_6; __SlotChannel[2] = Slot15.DP_6; __SlotChannel[3] = Slot14.DP_6; __SlotChannel[4] = Slot13.DP_6; __SlotChannel[5] = Slot48.DP_6; __SlotChannel[6] = Slot47.DP_6; }
    }
    __Pin { __Name = P007; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_out_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_7; __SlotChannel[2] = Slot15.DP_7; __SlotChannel[3] = Slot14.DP_7; __SlotChannel[4] = Slot13.DP_7; __SlotChannel[5] = Slot48.DP_7; __SlotChannel[6] = Slot47.DP_7; }
    }
    __Pin { __Name = P008; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_0; __SlotChannel[2] = Slot19.DP_0; __SlotChannel[3] = Slot20.DP_0; __SlotChannel[4] = Slot21.DP_0; __SlotChannel[5] = Slot50.DP_0; __SlotChannel[6] = Slot51.DP_0; }
    }
    __Pin { __Name = P009; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_1; __SlotChannel[2] = Slot19.DP_1; __SlotChannel[3] = Slot20.DP_1; __SlotChannel[4] = Slot21.DP_1; __SlotChannel[5] = Slot50.DP_1; __SlotChannel[6] = Slot51.DP_1; }
    }
    __Pin { __Name = P010; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_2; __SlotChannel[2] = Slot19.DP_2; __SlotChannel[3] = Slot20.DP_2; __SlotChannel[4] = Slot21.DP_2; __SlotChannel[5] = Slot50.DP_2; __SlotChannel[6] = Slot51.DP_2; }
    }
    __Pin { __Name = P011; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_3; __SlotChannel[2] = Slot19.DP_3; __SlotChannel[3] = Slot20.DP_3; __SlotChannel[4] = Slot21.DP_3; __SlotChannel[5] = Slot50.DP_3; __SlotChannel[6] = Slot51.DP_3; }
    }
    __Pin { __Name = P012; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_4; __SlotChannel[2] = Slot19.DP_4; __SlotChannel[3] = Slot20.DP_4; __SlotChannel[4] = Slot21.DP_4; __SlotChannel[5] = Slot50.DP_4; __SlotChannel[6] = Slot51.DP_4; }
    }
    __Pin { __Name = P013; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_5; __SlotChannel[2] = Slot19.DP_5; __SlotChannel[3] = Slot20.DP_5; __SlotChannel[4] = Slot21.DP_5; __SlotChannel[5] = Slot50.DP_5; __SlotChannel[6] = Slot51.DP_5; }
    }
    __Pin { __Name = P014; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_6; __SlotChannel[2] = Slot19.DP_6; __SlotChannel[3] = Slot20.DP_6; __SlotChannel[4] = Slot21.DP_6; __SlotChannel[5] = Slot50.DP_6; __SlotChannel[6] = Slot51.DP_6; }
    }
    __Pin { __Name = P015; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_in_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_7; __SlotChannel[2] = Slot19.DP_7; __SlotChannel[3] = Slot20.DP_7; __SlotChannel[4] = Slot21.DP_7; __SlotChannel[5] = Slot50.DP_7; __SlotChannel[6] = Slot51.DP_7; }
    }
    __Pin { __Name = P016; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_8; __SlotChannel[2] = Slot15.DP_8; __SlotChannel[3] = Slot14.DP_8; __SlotChannel[4] = Slot13.DP_8; __SlotChannel[5] = Slot48.DP_8; __SlotChannel[6] = Slot47.DP_8; }
    }
    __Pin { __Name = P017; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_9; __SlotChannel[2] = Slot15.DP_9; __SlotChannel[3] = Slot14.DP_9; __SlotChannel[4] = Slot13.DP_9; __SlotChannel[5] = Slot48.DP_9; __SlotChannel[6] = Slot47.DP_9; }
    }
    __Pin { __Name = P018; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_10; __SlotChannel[2] = Slot15.DP_10; __SlotChannel[3] = Slot14.DP_10; __SlotChannel[4] = Slot13.DP_10; __SlotChannel[5] = Slot48.DP_10; __SlotChannel[6] = Slot47.DP_10; }
    }
    __Pin { __Name = P019; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_11; __SlotChannel[2] = Slot15.DP_11; __SlotChannel[3] = Slot14.DP_11; __SlotChannel[4] = Slot13.DP_11; __SlotChannel[5] = Slot48.DP_11; __SlotChannel[6] = Slot47.DP_11; }
    }
    __Pin { __Name = P020; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_12; __SlotChannel[2] = Slot15.DP_12; __SlotChannel[3] = Slot14.DP_12; __SlotChannel[4] = Slot13.DP_12; __SlotChannel[5] = Slot48.DP_12; __SlotChannel[6] = Slot47.DP_12; }
    }
    __Pin { __Name = P021; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_13; __SlotChannel[2] = Slot15.DP_13; __SlotChannel[3] = Slot14.DP_13; __SlotChannel[4] = Slot13.DP_13; __SlotChannel[5] = Slot48.DP_13; __SlotChannel[6] = Slot47.DP_13; }
    }
    __Pin { __Name = P022; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_14; __SlotChannel[2] = Slot15.DP_14; __SlotChannel[3] = Slot14.DP_14; __SlotChannel[4] = Slot13.DP_14; __SlotChannel[5] = Slot48.DP_14; __SlotChannel[6] = Slot47.DP_14; }
    }
    __Pin { __Name = P023; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_15; __SlotChannel[2] = Slot15.DP_15; __SlotChannel[3] = Slot14.DP_15; __SlotChannel[4] = Slot13.DP_15; __SlotChannel[5] = Slot48.DP_15; __SlotChannel[6] = Slot47.DP_15; }
    }
    __Pin { __Name = P024; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_8; __SlotChannel[2] = Slot19.DP_8; __SlotChannel[3] = Slot20.DP_8; __SlotChannel[4] = Slot21.DP_8; __SlotChannel[5] = Slot50.DP_8; __SlotChannel[6] = Slot51.DP_8; }
    }
    __Pin { __Name = P025; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_9; __SlotChannel[2] = Slot19.DP_9; __SlotChannel[3] = Slot20.DP_9; __SlotChannel[4] = Slot21.DP_9; __SlotChannel[5] = Slot50.DP_9; __SlotChannel[6] = Slot51.DP_9; }
    }
    __Pin { __Name = P026; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_10; __SlotChannel[2] = Slot19.DP_10; __SlotChannel[3] = Slot20.DP_10; __SlotChannel[4] = Slot21.DP_10; __SlotChannel[5] = Slot50.DP_10; __SlotChannel[6] = Slot51.DP_10; }
    }
    __Pin { __Name = P027; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_11; __SlotChannel[2] = Slot19.DP_11; __SlotChannel[3] = Slot20.DP_11; __SlotChannel[4] = Slot21.DP_11; __SlotChannel[5] = Slot50.DP_11; __SlotChannel[6] = Slot51.DP_11; }
    }
    __Pin { __Name = P028; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_12; __SlotChannel[2] = Slot19.DP_12; __SlotChannel[3] = Slot20.DP_12; __SlotChannel[4] = Slot21.DP_12; __SlotChannel[5] = Slot50.DP_12; __SlotChannel[6] = Slot51.DP_12; }
    }
    __Pin { __Name = P029; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_13; __SlotChannel[2] = Slot19.DP_13; __SlotChannel[3] = Slot20.DP_13; __SlotChannel[4] = Slot21.DP_13; __SlotChannel[5] = Slot50.DP_13; __SlotChannel[6] = Slot51.DP_13; }
    }
    __Pin { __Name = P030; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_14; __SlotChannel[2] = Slot19.DP_14; __SlotChannel[3] = Slot20.DP_14; __SlotChannel[4] = Slot21.DP_14; __SlotChannel[5] = Slot50.DP_14; __SlotChannel[6] = Slot51.DP_14; }
    }
    __Pin { __Name = P031; __Ppid = ""; __XCoord = (0,0); __Shape = 0; __PinType = pwt_bid_pt; 
        __Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot18.DP_15; __SlotChannel[2] = Slot19.DP_15; __SlotChannel[3] = Slot20.DP_15; __SlotChannel[4] = Slot21.DP_15; __SlotChannel[5] = Slot50.DP_15; __SlotChannel[6] = Slot51.DP_15; }
    }
    __MaxSite = 6;
}

__PinGroup AllIns {
    __Group = __Expression { __String = "P008+P009+P010+P011+P012+P013+P014+P015"; }
}
__PinGroup AllOuts {
    __Group = __Expression { __String = "P000+P001+P002+P003+P004+P005+P006+P007"; }
}
__PinGroup AllBids {
    __Group = __Expression { __String = "P016+P017+P018+P019+P020+P021+P022+P023+P024+P025+P026+P027+P028+P029+P030+P031"; }
}
__PinGroup AllPinsSorted {
    __Group = __Expression { __String = "P008+P000+P009+P001+P010+P002+P011+P003+P012+P004+P013+P005+P014+P006+P015+P007+P024+P016+P025+P017+P026+P018+P027+P019+P028+P020+P029+P021+P030+P022+P031+P023"; }
}
__PinGroup AllPins {
    __Group = __Expression { __String = "AllOuts+AllIns+AllBids"; }
}
__PinType null_pt {
    __Type = NullPin;
}
__PinType pwt_in_pt {
    __Type = DigitalPin;
}
__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__PinType pwt_bid_pt {
    __Type = DigitalPin;
}
