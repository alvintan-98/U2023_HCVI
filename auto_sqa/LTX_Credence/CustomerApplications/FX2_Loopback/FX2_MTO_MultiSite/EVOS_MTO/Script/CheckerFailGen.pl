     	#!/usr/local/bin/perl5
	
	# Generate DPM for checker board Fails
     	
 my $NumBits = 16;   
 my $y_size = 8;
 my $PinGroup  = FAa;
 my $SigHeader = "SH_".$PinGroup;
 my $out_file = " > MTO_DPM_CheckerFail_$PinGroup.evo";

{ &MAIN; }
     	
 sub MAIN {
     	   
     	  
    open(OUTFILE, $out_file);
       	    	   
    print OUTFILE "enVision:\"bl8:R14.0.1.WW1006:S3.6\"; /* 5.7 */\n";
    print OUTFILE "Pattern MTO_DPM_$PinGroup {\n";
    print OUTFILE "Type Dpm;\n";
    print OUTFILE "Default WaveformTable TS0_MTO;\n";
    print OUTFILE "Default SignalHeader $SigHeader;\n";
    	  
    my $tc = 0;
	   
    for (my $i = 0 ; $i < 2**$NumBits; $i++, $tc++) {   
    	print OUTFILE "\n";
    	     
    	if ($i == 0) { print OUTFILE "\$Start_MTO_DPM_CheckerFail_$PinGroup\n";} 
	print OUTFILE "*";
        
	my $i_mod_stat = $i%2;
	my $y_addr = ( $i % (2**$y_size) );
	my $y_mod_stat = ($i/(2**$y_size)) %2;
        #print "\n$i\t$y_addr\t $y_mod_stat\t $i_mod_stat";

        if ($y_mod_stat == 0) {		
	  if ($i_mod_stat == 0) {   
 	     #print "\t bad";
             &build_bits($i, pass_bit);
	  }  
          else {
 	     #print "\t bad";
             &build_bits($i, fail_bit);
	  }
        } else {
	  if ($i_mod_stat == 0) {   
	     #print "\t bad";
             &build_bits($i, fail_bit);
	  }  
          else {
 	     #print "\t good";
             &build_bits($i, pass_bit);
	  }
       }
       print OUTFILE " XXXXXXXXXXXXXXXX* TS0 $SigHeader; \"$tc\"";
     } # for $i=0	 	 
    	  
     print OUTFILE "\n\$End_MTO_DPM_$PinGroup\n";
     print OUTFILE "*XXXXXXXXXXXXXXXX  XXXXXXXXXXXXXXXX  * TS0 $SigHeader;\n";    	
     print OUTFILE "}";     
}
    	

sub build_bits ($$){

   my $i = shift;
   my $bit_type = shift;
   #print "\nBit Type = $bit_type\t";
   #print "Data Value = $i \n";
   if($bit_type eq "fail_bit") {  
     for (my $j =0; $j < $NumBits; $j++){
        my $tmp = $i >> ($j);
	my $tmp2 = 1 & $tmp;
	#print $tmp2;
     
	if ($tmp2 == 0) {    ## failing bit
           print OUTFILE "1";
        } else {
	   print OUTFILE "0"
        } 
      } #for $j = 0
   } else {
     for (my $j =0; $j < $NumBits; $j++){
        my $tmp = $i >> ($j);
	my $tmp2 = 1 & $tmp;
	  if ($tmp2 == 0) {   ## passing bit
             print OUTFILE "0";
          } else {
	     print OUTFILE "1"
          }
      } #for $j = 0
   }   
}
