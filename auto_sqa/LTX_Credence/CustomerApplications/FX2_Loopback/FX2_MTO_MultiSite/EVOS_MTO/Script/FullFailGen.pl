     	#!/usr/local/bin/perl5
	
	# Generate DPM for Full Fails
     	
     	{ &MAIN; }
     	
     	sub MAIN {
     	   
     	   my $PinGroup  = FAa;
     	   my $SigHeader = "SH_".$PinGroup;
           my $out_file = " > MTO_DPM_FullFail_$PinGroup.evo";
	   my $NumBits = 16;   
     	  
           open(OUTFILE, $out_file);
       	 
    	   
    	   print OUTFILE "enVision:\"bl8:R14.0.1.WW1006:S3.6\"; /* 5.7 */\n";
    	   print OUTFILE "Pattern MTO_DPM_$PinGroup {\n";
    	   print OUTFILE "Type Dpm;\n";
    	   print OUTFILE "Default WaveformTable TS0_MTO;\n";
    	   print OUTFILE "Default SignalHeader $SigHeader;\n";
    	  
    	   my $tc = 0;
    	   for ($i = 0 ; $i < 2**$NumBits; $i++, $tc++) {   
    	     print OUTFILE "\n";
    	     
    	     if ($i == 0) {
    	        print OUTFILE "\$Start_MTO_DPM_$PinGroup\n";
    	     } 
    	     
    	     print OUTFILE "*";
    	     for ($j =0; $j < $NumBits; $j++){
    	         my $tmp = $i >> ($j);
    		 my $tmp2 = 1 & $tmp;
    	
    		if ($tmp2 == 0) {
    	           print OUTFILE "1";
    	        } else {
    		   print OUTFILE "0"
    	        }
    	     }
    	      print OUTFILE " XXXXXXXXXXXXXXXX* TS0 $SigHeader; \"$tc\"";
    	
    	  }
    	  
    	  print OUTFILE "\n\$End_MTO_DPM_$PinGroup\n";
    	  print OUTFILE "*XXXXXXXXXXXXXXXX  XXXXXXXXXXXXXXXX  * TS0 $SigHeader;\n";
    	
    	  print OUTFILE "}";     
    	}
    	
