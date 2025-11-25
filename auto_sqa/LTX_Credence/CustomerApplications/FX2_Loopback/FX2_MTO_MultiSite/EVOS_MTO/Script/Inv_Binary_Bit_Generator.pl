#!/usr/local/bin/perl5

{ &MAIN; }

sub MAIN {
   
   my $NumBits = 16;
   print "enVision:\"bl8:R14.0.1.WW1006:S3.6\"; /* 5.7 */\n";
   print "Pattern MTO_DPM_FAa {\n";
   print "Type Dpm;\n";
   print "Default WaveformTable TS0_MTO;\n";
   print "Default SignalHeader SH_FAa;\n";
  
   my $tc = 0;
   for ($i = 0 ; $i < 2**$NumBits; $i++, $tc++) {   
     print "\n";
     
     if ($i == 0) {
        print "\$Start_MTO_DPM_FaA\n";
     } 
     
     print "*XXXXXXXXXXXXXXXX  ";     
     for ($j =0; $j < $NumBits; $j++){
         my $tmp = $i >> ($j);
	 my $tmp2 = 1 & $tmp;
	 #printf("%d\t%d\t%d\n",$i,$tmp, $tmp2);
	if ($tmp2 == 0) {
           print "0";
        } else {
	   print "1"
        }
     }
      print "  * TS0; \"$tc\"";

  }
  
  print "\n\$End_MTO_DPM_FAa\n";
  print "*XXXXXXXXXXXXXXXX  XXXXXXXXXXXXXXXX  * TS0 SH_FAa;\n";

  print "}";     
}

