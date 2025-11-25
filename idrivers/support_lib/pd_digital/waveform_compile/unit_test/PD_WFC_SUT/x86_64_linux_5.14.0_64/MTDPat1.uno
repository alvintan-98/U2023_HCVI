Unison:SyntaxRevision1709.1;

MTDPattern MTDPat1 {
    DomainGroup MTDGrp1 { // 4 domains; 200ns, 125ns, 100ns, 50ns; GCD 25ns, lcm 1000ns 
        PeriodRatio = 5;
	
        Domain D_5M { 
            DomainRatio = 8; // 200ns/GCD
        }
        Domain D_8M { 
            DomainRatio = 5; // 125ns/GCD
        }
        Domain D_10M { 
            DomainRatio = 4; // 100ns/GCD
        }
        Domain D_20M { 
            DomainRatio = 2; // 50ns/GCD
        }			
    }
}

Domain D_5M { // 5 cycles/ frame (frame period: 1000ns)
    Type Logic;
    PinList = "D_5MPins";
    PinUsage "D_5MPins" = PD;
    AliasMap LTXC_DigMap;
    Default WaveformTable T0;
 
    *LLLL*; "Frame 1 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 2 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 3 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 4 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    
    *LLLH*; "Frame 5 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;   
}// 5 frames with 5 cycles/frame

Domain D_8M { // 8 cycles/frame (frame period: 1000ns)
    Type Logic;
    PinList = "D_8MPins";
    PinUsage "D_8MPins" = PD;
    AliasMap LTXC_DigMap;
    Default WaveformTable T0;
    
    *LLLL*; "Frame 1 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 2 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 3 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 4 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    
    *LLLH*; "Frame 5 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
} // 5 frames with 8 cycles/frame

Domain D_10M { // 10 cycles/frame (frame period: 1000ns)
    Type Logic;
    PinList = "D_10MPins";
    PinUsage "D_10MPins" = PD;
    AliasMap LTXC_DigMap;
    Default WaveformTable T0;
    
    *LLLL*; "Frame 1 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 2 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 3 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 4 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    
    *LLLH*; "Frame 5 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
    
} // 5 frames with 10cycles/frame

Domain D_20M { // 20cycles/frame (frame period: 1000ns)
    Type Logic;
    PinList = "D_20MPins";
    PinUsage "D_20MPins" = PD;
    AliasMap LTXC_DigMap;
    Default WaveformTable T0;
    
    *LLLL*; "Frame 1 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;    
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    
    *LLLL*; "Frame 2 Start"
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;
    *LLLL*;    
    *LLLL*; 
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;
    
    *LLLH*; "Frame 3 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
    *LLLH*; 
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
    
    *LLLH*; "Frame 4 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
    *LLLH*; 
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;  
       
    *LLLH*; "Frame 5 Start"
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
    *LLLH*; 
    *LLLH*;
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;
    *LLLH*;     
    *LLLH*;
    *LLLH*;     
}// 5 frames with 20 cycles/frame
