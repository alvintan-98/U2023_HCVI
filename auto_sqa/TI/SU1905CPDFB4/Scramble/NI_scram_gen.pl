#!/usr/local/bin/perl

        system("clear"); 
	system("banner   .Niagara");
        system("banner   .Scramble");
        system("banner   .Generator");
        system("sleep 1");
	
	while ( $exit == 0) {
        system("clear");

    print "\n\n";
    print "\t#############################################\n";
    print "\t##          NI Scramble Menu               ##\n";
    print "\t#############################################\n";
    print "\t##                                         ##\n";
    print "\t##             1) Dcache                   ##\n";
    print "\t##             2) Icache                   ##\n";
    print "\t##             3) L2Data                   ##\n";
    print "\t##             4) L2Tag                    ##\n";
    print "\t##             5) L2VUAD                   ##\n";
    print "\t##                                         ##\n";
    print "\t#############################################\n";
    print "\t##                                         ##\n";
    print "\t##             0) Exit                     ##\n";
    print "\t##                                         ##\n";
    print "\t#############################################\n";
    print "\n\n\tSelect Array: ";
  $Array_input = <STDIN> ;
  chomp($Array_input);
  
  if ($Array_input == 0) { $exit = 1 ; goto end_program1;  }

  if ($Array_input == 1) {
    print "\t#############################################\n";
    print "\t##           NI Dcache  Menu               ##\n";
    print "\t#############################################\n";
    print "\t##                                         ##\n";
    print "\t##                                         ##\n";
    print "\t##             0) Core 0 & Core 4          ##\n";
    print "\t##             1) Core 1 & Core 5          ##\n";
    print "\t##             2) Core 2 & Core 6          ##\n";
    print "\t##             3) Core 3 & Core 7          ##\n";
    print "\t##                                         ##\n";
    print "\t#############################################\n";
    }


  if ($Array_input == 2) {
    print "\t#############################################\n";
    print "\t##           NI Icache  Menu               ##\n";
    print "\t#############################################\n";
    print "\t##                                         ##\n";
    print "\t##             0) Core 0 & Core 4          ##\n";
    print "\t##             1) Core 1 & Core 5          ##\n";
    print "\t##             2) Core 2 & Core 6          ##\n";
    print "\t##             3) Core 3 & Core 7          ##\n";
    print "\t##                                         ##\n";
    print "\t#############################################\n";
    }
    

if ($Array_input == 3) {
   print "\t#############################################\n";
   print "\t##           NI L2 Data Menu               ##\n";
   print "\t#############################################\n";
   print "\t##                                         ##\n";
   print "\t##        1) Scdata 0 Sub Bank 0 & 2       ##\n";
   print "\t##        2) Scdata 0 Sub Bank 1 & 3       ##\n";
   print "\t##        3) Scdata 1 Sub Bank 0 & 2       ##\n";
   print "\t##        4) Scdata 1 Sub Bank 1 & 3       ##\n";
   print "\t##        5) Scdata 2 Sub Bank 0 & 2       ##\n";
   print "\t##        6) Scdata 2 Sub Bank 1 & 3       ##\n";
   print "\t##        7) Scdata 3 Sub Bank 0 & 2       ##\n";
   print "\t##        8) Scdata 3 Sub Bank 1 & 3       ##\n";
   print "\t##        9) ALL                           ##\n";
   print "\t##                                         ##\n";
   print "\t#############################################\n";
   }
   
if ($Array_input == 4) {
   print "\t#############################################\n";
   print "\t##           NI L2 Tag  Menu               ##\n";
   print "\t#############################################\n";
   print "\t##                                         ##\n";
   print "\t##             1) Sctag 0                  ##\n";
   print "\t##             2) Sctag 1                  ##\n";
   print "\t##             3) Sctag 2                  ##\n";
   print "\t##             4) Sctag 3                  ##\n";
   print "\t##                                         ##\n";
   print "\t#############################################\n";
   }


if ($Array_input == 5) {
   print "\t#############################################\n";
   print "\t##           NI L2 VUAD Menu               ##\n";
   print "\t#############################################\n";
   print "\t##                                         ##\n";
   print "\t##             1) L2vuad 0                 ##\n";
   print "\t##             2) L2vuad 1                 ##\n";
   print "\t##             3) L2vuad 2                 ##\n";
   print "\t##             4) L2vuad 3                 ##\n";
   print "\t##                                         ##\n";
   print "\t#############################################\n";
   }

 print "\n\n\tSelect Sparc Core: ";
 $Core_input = <STDIN> ;
 chomp($Core_input);
 print "\n\n";

$Core_input =  $Core_input  ;

if ( ($Array_input == 1) || ($Array_input == 2) ) {

if (($Core_input == 0) || ($Core_input == 4)) { 
   	print "\t########################\n";
	print "\t##                    ##\n";
	print "\t##       #######      ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##       #####        ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##                    ##\n";
   	print "\t########################\n";
   	print "\tGenerating";
}

if (($Core_input == 2) || ($Core_input == 6)) { 
   	print "\t########################\n";
	print "\t##                    ##\n";
	print "\t##       #######      ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##         #####      ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##                    ##\n";
   	print "\t########################\n";
   	print "\tGenerating";

}
if (($Core_input == 1) || ($Core_input == 5)) { 
   	print "\t########################\n";
	print "\t##                    ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##       #####        ##\n";
	print "\t##       #            ##\n";
	print "\t##       #            ##\n";
	print "\t##       #######      ##\n";
	print "\t##                    ##\n";
   	print "\t########################\n";
   	print "\tGenerating";
}
if (($Core_input == 3) || ($Core_input == 7)) { 
   	print "\t########################\n";
	print "\t##                    ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##         #####      ##\n";
	print "\t##             #      ##\n";
	print "\t##             #      ##\n";
	print "\t##       #######      ##\n";
	print "\t##                    ##\n";
   	print "\t########################\n";
   	print "\tGenerating";
}	
} # Not L2data or L2tag



if ( $Array_input == 1)	{  &Dcache($Core_input) ;   } # Select Dcache Array
if ( $Array_input == 2)	{  &Icache($Core_input) ;   } # Select Icache Array
if ( $Array_input == 3)	{  &L2Data($Core_input) ;   } # Select L2Data Array
if ( $Array_input == 4)	{  &L2tag($Core_input)  ;   } # Select L2Tag Array
if ( $Array_input == 5)	{  &L2vuad($Core_input) ;   } # Select L2vuad Array



       end_program1:
       	print "\tExiting Scramble Generator....\n";

} #Exit while loop


sub Dcache {
######################################################################################################
###                        Dcache to [Way,Word,Byte Select] Array		   		   ###
######################################################################################################


if ( ($Core_input == 0)  || ($Core_input == 4) ) { open ( OUTFILE, "> ./Dcache_sparc04.scram" ) || die "couldnt open Dcache_sparc04.scram scramble file" ; }
if ( ($Core_input == 2)  || ($Core_input == 6) ) { open ( OUTFILE, "> ./Dcache_sparc26.scram" ) || die "couldnt open Dcache_sparc26.scram scramble file" ; }
if ( ($Core_input == 1)  || ($Core_input == 5) ) { open ( OUTFILE, "> ./Dcache_sparc15.scram" ) || die "couldnt open Dcache_sparc15.scram scramble file" ; }
if ( ($Core_input == 3)  || ($Core_input == 7) ) { open ( OUTFILE, "> ./Dcache_sparc37.scram" ) || die "couldnt open Dcache_sparc37.scram scramble file" ; }
if (( $Array_input == 1) && ($Core_input == 0)) { print " Generating Dcache Core0 & 4 Scramble...\n"; }
if (( $Array_input == 1) && ($Core_input == 1)) { print " Generating Dcache Core1 & 5 Scramble...\n"; }
if (( $Array_input == 1) && ($Core_input == 2)) { print " Generating Dcache Core2 & 6 Scramble...\n"; }
if (( $Array_input == 1) && ($Core_input == 3)) { print " Generating Dcache Core3 & 7 Scramble...\n"; }

@dcache_col_lookup_table = ( 
		[
	    #  d=0,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,31
		[1,9,17,25,33,41,49,57,73,81,89,97,105,113,121,129,145,153,161,169,177,185,193,201,217,225,233,241,249,257,265,273],    # y=0    x = 0
		[5,13,21,29,37,45,53,61,77,85,93,101,109,117,125,133,149,157,165,173,181,189,197,205,221,229,237,245,253,261,269,277],  # y=1
			],
		[
		[0,8,16,24,32,40,48,56,72,80,88,96,104,112,120,128,144,152,160,168,176,184,192,200,216,224,232,240,248,256,264,272],    # y=0	 x = 1
		[4,12,20,28,36,44,52,60,76,84,92,100,108,116,124,132,148,156,164,172,180,188,196,204,220,228,236,244,252,260,268,276],  # y=1
			],
		[
		[3,11,19,27,35,43,51,59,75,83,91,99,107,115,123,131,147,155,163,171,179,187,195,203,219,227,235,243,251,259,267,275],   # y=0	 x = 2
		[7,15,23,31,39,47,55,63,79,87,95,103,111,119,127,135,151,159,167,175,183,191,199,207,223,231,239,247,255,263,271,279],  # y=1
			],
		[
		[2,10,18,26,34,42,50,58,74,82,90,98,106,114,122,130,146,154,162,170,178,186,194,202,218,226,234,242,250,258,266,274],   # y=0	 x = 3
		[6,14,22,30,38,46,54,62,78,86,94,102,110,118,126,134,150,158,166,174,182,190,198,206,222,230,238,246,254,262,270,278],  # y=1
			]
		);
		
		
	##################################################################################################
	## 						Scramble Header 		        	##
	##################################################################################################
     printf ( OUTFILE "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n" );
     printf ( OUTFILE "1024\t2\t32\t256\t288\n" );
    
	for ( $y_counter = 0 ; $y_counter < 2 ; $y_counter++)
		{
		$y = $y_counter	;			
		for ( $d_counter = 0 ; $d_counter < 32 ; $d_counter++)
			{
			$d = $d_counter;				
			    for ( $x_counter = 0 ; $x_counter < 1024 ; $x_counter++)
				{
				$x = $x_counter;
		##################################################
		## 		Way Calculation     		##
		##################################################
			  $way_temp = $x_counter & 0x300;
			  $way_temp = $way_temp % 255;
			  if ( $way_temp == 2 ) { $x_Way_MBS = 0; $x_Way_LBS = 0;}
			  if ( $way_temp == 3 ) { $x_Way_MBS = 2; $x_Way_LBS = 1;}
			  if ( $way_temp == 0 ) { $x_Way_MBS = 0; $x_Way_LBS = 0;}
			  if ( $way_temp == 1 ) { $x_Way_MBS = 2; $x_Way_LBS = 1;}
			  
			  
		##################################################
		## 		Word Calculation     		##
		##################################################
			  $word = $x_counter & 0x80;
			  $word = $word % 127;
			  #$word = $word ^ 0x01 ;
		##################################################
		## 		Calculation for X index 	##
		##################################################
		
		$x_index = $x_Way_MBS + $word ;
			  
		##########################################################################################
		## 					Row Calculation     				##
		##########################################################################################
		## 	Adjust Row Phyical Direction  		##
		## 	Shify way0/1 down 128   		##
		##################################################
		## 	         	         ^    127       ##
		## 	         	         |              ##
		## 	         	         |     0        ##
		##################################################
		## 	         	         |     0        ##
		## 	         	         |              ##
		## 	         	         V    127       ##
		##################################################
		$Row_temp = $x_counter & 0x7f;
	
		######################################################
		##	     	     #######  #######		    ##
		## Sparc0    	     #              #	     Sparc2 ##
		## Sparc4     	     #              #	     Sparc6 ##
		##	     	     #####      #####		    ##
		##	     	     #              #		    ##
		##	     	     #              #		    ##
		##	     	     #              #		    ##
		######################################################
		
		if ( ($Core_input == 0)  || ($Core_input == 2) || ($Core_input == 4) || ($Core_input == 6)   )    { #print "Selected Dcache Core0,2,4,6. Row Orientation\n" ;
		if ( $way_temp < 2 ) { $Row_value = $Row_temp + 128; }
		 else { $Row_value = 127 - $Row_temp; }
       		}
		######################################################
		
		######################################################
		##	     	     #      	    #		    ##
		## Sparc1     	     #      	    #	     Sparc3 ##
		## Sparc5     	     #      	    #	     Sparc7 ##
		##	     	     #####  	#####		    ##
		##	     	     #      	    #		    ##
		##	     	     #      	    #		    ##
		##	     	     #######  #######		    ##
		######################################################
		if ( ($Core_input == 1)  || ($Core_input == 3) || ($Core_input == 5) || ($Core_input == 7)   )    { #print "Selected Dcache Core0,2,4,6. Row Orientation\n" ;
		if ( $way_temp > 1 ) { $Row_value = $Row_temp + 128; }
		 else { $Row_value = 127 - $Row_temp; }
		 #$Row_value = 255 - $Row_value
       		}
		######################################################
	
		##########################################################################################
		## 					Col Calculation     				##
		##########################################################################################
		## 	Adjust Col Phyical Direction  		##
		## 280 -------------------------------------> 0 ##
		##################################################
		$Col_temp = $dcache_col_lookup_table[$x_index][$y_counter][$d_counter];
		
		######################################################
		##	     	     #######  #         	    ##
		## Sparc0     	     #        #              Sparc1 ##
		## Sparc4     	     #        #              Sparc5 ##
		##	     	     #####    #####	            ##
		##	     	     #        #         	    ##
		##	     	     #        #         	    ##
		## 287	     	     #        #######	          0 ##
		######################################################
		if ( ($Core_input == 0)  || ($Core_input == 1) || ($Core_input == 4) || ($Core_input == 5)   )    { #print "Selected Dcache Core0,1,4,5. Col Orientation\n" ;
			  $Col_value = 287 - $Col_temp; 	    
       		}
		
		######################################################
		
		######################################################
		##	     	     #######	    #		    ##
		## Sparc2    	    	   #	    #	     Sparc3 ##
		## Sparc6     	    	   #	    #	     Sparc7 ##
		##	     	       #####	#####		    ##
		##	     	    	   #	    #		    ##
		##	     	    	   #	    #		    ##
		## 0	     	    	   #  #######		287 ##
		######################################################
		if ( ($Core_input == 2)  || ($Core_input == 3) || ($Core_input == 6) || ($Core_input == 7)   )    { #print "Selected Dcache Core2,3,6,7. Col Orientation\n" ;
			  $Col_value = $Col_temp;		    
       		}
		######################################################
			
			  #print "x\ty\td\tarray_value\n";
			  #print "$x_index\t$y\t$d\tRow\t$Col_temp\n";
			  printf ( OUTFILE "$x_counter\t$y_counter\t$d_counter\t$Row_value\t$Col_value\n" );

			        } # X Counter loop
                        } # Data Counter loop
                 } # Y Counter loop
	     close(OUTFILE);
   	     print "\tDONE.....\n";
}



sub Icache {
######################################################################################################
###                       LDcache to [Way,Word,Byte Select] Array		   		   ###
######################################################################################################


if ( ($Core_input == 0)  || ($Core_input == 4) ) { open ( OUTFILE, "> ./Icache_sparc04.scram" ) || die "couldnt open Icache_sparc04.scram scramble file" ; }
if ( ($Core_input == 2)  || ($Core_input == 6) ) { open ( OUTFILE, "> ./Icache_sparc26.scram" ) || die "couldnt open Icache_sparc26.scram scramble file" ; }
if ( ($Core_input == 1)  || ($Core_input == 5) ) { open ( OUTFILE, "> ./Icache_sparc15.scram" ) || die "couldnt open Icache_sparc15.scram scramble file" ; }
if ( ($Core_input == 3)  || ($Core_input == 7) ) { open ( OUTFILE, "> ./Icache_sparc37.scram" ) || die "couldnt open Icache_sparc37.scram scramble file" ; }
if (( $Array_input == 2) && ($Core_input == 0)) { print " Generating Icache Core0 & 4 Scramble...\n"; }
if (( $Array_input == 2) && ($Core_input == 1)) { print " Generating Icache Core1 & 5 Scramble...\n"; }
if (( $Array_input == 2) && ($Core_input == 2)) { print " Generating Icache Core2 & 6 Scramble...\n"; }
if (( $Array_input == 2) && ($Core_input == 3)) { print " Generating Icache Core3 & 7 Scramble...\n"; }
		
	##################################################################################################
	## 						Scramble Header 		        	##
	##################################################################################################
     printf ( OUTFILE "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n" );
     printf ( OUTFILE "4096\t2\t32\t512\t272\n" );
    
	for ( $y_counter = 0 ; $y_counter < 2 ; $y_counter++)
		{
		$y = $y_counter	;			
		for ( $d_counter = 0 ; $d_counter < 32 ; $d_counter++)
			{
			$d = $d_counter;				
			    for ( $x_counter = 0 ; $x_counter < 4096 ; $x_counter++)
				{
				$x = $x_counter;
		##################################################
		## 		Way Calculation     		##
		##################################################
			  $way_init = $x_counter & 0xC00;
			  $way = $way_init % 1023;
			  
			  
		##################################################
		## 		Word Calculation     		##
		##################################################
			  $word_init = $x_counter & 0x380;
			  $word = $word_init % 127;
			  			  
		##########################################################################################
		## 					Row Calculation     				##
		##########################################################################################
		## 	Adjust Row Phyical Direction  		##
		## 	                                        ##
		##################################################
		## 	         	         |     127      ##
		## Way 0        	         |              ##
		## 	         	         ^     0        ##
		##################################################
		## 	         	         |     127      ##
		## Way 1        	         |              ##
		## 	         	         ^     0        ##
		##################################################
		## 	         	         |     127      ##
		## Way 2        	         |              ##
		## 	         	         ^     0        ##
		##################################################
		## 	         	         |     127      ##
		## Way 3        	         |              ##
		## 	         	         ^     0        ##
		##################################################
		
		$Row_init = ( ( $way * 128 ) + ( $x_counter & 0x7f ) ) ;

	
		######################################################
		##	     	     #######  #######		    ##
		## Sparc0    	     #              #	     Sparc2 ##
		## Sparc4     	     #              #	     Sparc6 ##
		##	     	     #####      #####		    ##
		##	     	     #              #		    ##
		##	     	     #              #		    ##
		##	     	     #              #		    ##
		######################################################
		
		if ( ($Core_input == 0)  || ($Core_input == 2) || ($Core_input == 4) || ($Core_input == 6)   )    { #print "Selected Icache Core0,2,4,6. Row Orientation\n" ;
		$Row_init = ( ( $way * 128 ) + ( 127 - ( $x_counter & 0x7f ) ) ) ;
		 $Row_final =  $Row_init;       		
       		}
		######################################################
		
		######################################################
		##	     	     #      	    #		    ##
		## Sparc1     	     #      	    #	     Sparc3 ##
		## Sparc5     	     #      	    #	     Sparc7 ##
		##	     	     #####  	#####		    ##
		##	     	     #      	    #		    ##
		##	     	     #      	    #		    ##
		##	     	     #######  #######		    ##
		######################################################
		if ( ($Core_input == 1)  || ($Core_input == 3) || ($Core_input == 5) || ($Core_input == 7)   )    { #print "Selected Icache Core1,3,5,7. Row Orientation\n" ;
		$Row_init = ( ( $way * 128 ) + ( 127 - ( $x_counter & 0x7f ) ) ) ;
		$Row_final =  511 - $Row_init;       		
		}
		######################################################
	
		##########################################################################################
		## 					Col Calculation     				##
		##########################################################################################
		## 	Adjust Col Phyical Direction  		##
		## 0 -------------------------------------> 271 ##
		##################################################
		$d_init = $d_counter ;
		if ( ( $y_counter == 1) && ( $d_counter == 0 ) ) { $d_init = 32 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 1 ) ) { $d_init = 33 ; }
		if ( ( $y_counter == 1) && ( $d_counter > 1 ) ) { goto dont_print ; }
		
		if ( $word == 0 ) { $col_index = 0 ; }
		if ( $word == 1 ) { $col_index = 4 ; }
		if ( $word == 2 ) { $col_index = 2 ; }
		if ( $word == 3 ) { $col_index = 6 ; }
		if ( $word == 4 ) { $col_index = 1 ; }
		if ( $word == 5 ) { $col_index = 5 ; }
		if ( $word == 6 ) { $col_index = 3 ; }
		if ( $word == 7 ) { $col_index = 7 ; }
		$Col_init = ( ( $d_init * 8 ) + $col_index ) ;
		
		######################################################
		##	     	     #######  #         	    ##
		## Sparc0     	     #        #              Sparc1 ##
		## Sparc4     	     #        #              Sparc5 ##
		##	     	     #####    #####	            ##
		##	     	     #        #         	    ##
		##	     	     #        #         	    ##
		## 0	     	     #        #######	        271 ##
		######################################################
		if ( ($Core_input == 0)  || ($Core_input == 1) || ($Core_input == 4) || ($Core_input == 5)   )    { #print "Selected Dcache Core0,1,4,5. Col Orientation\n" ;
		$Col_final =  $Col_init; 	    
       		}
		
		######################################################
		
		######################################################
		##	     	     #######	    #		    ##
		## Sparc2    	    	   #	    #	     Sparc3 ##
		## Sparc6     	    	   #	    #	     Sparc7 ##
		##	     	       #####	#####		    ##
		##	     	    	   #	    #		    ##
		##	     	    	   #	    #		    ##
		## 271	     	    	   #  #######		0   ##
		######################################################
		if ( ($Core_input == 2)  || ($Core_input == 3) || ($Core_input == 6) || ($Core_input == 7)   )    { #print "Selected Dcache Core2,3,6,7. Col Orientation\n" ;
		$Col_final =  271 - $Col_init; 	    
       		}
		
		######################################################
		$Row_value = $Row_final ;
		$Col_value = $Col_final ;
		######################################################
			
			  #print "x\ty\td\tarray_value\n";
			  #print "$x_index\t$y\t$d\tRow\t$Col_init\n";
			  printf ( OUTFILE "$x_counter\t$y_counter\t$d_counter\t$Row_value\t$Col_value\n" );
			  dont_print:
			        } # X Counter loop
                        } # Data Counter loop
                 } # Y Counter loop
	     close(OUTFILE);
   	     print "\tDONE.....\n";
}

sub L2Data {
######################################################################################################
###                        L2Data to [Way,Word,High/Low] Array		   		           ###
######################################################################################################
####################################################################################################
## 	         	     #       		####			#       		  ##
## 	         	     #       		####			#       		  ##
## 	         	   ###     		####			###     		  ##
## 	         	     #       		####			#       		  ##
## 	         	######       ScData0	####			######       ScData2	  ##
####################################################################################################
## 	         	######       		####			######       		  ##
## 	         	     #       		####			#       		  ##
## 	         	   ###     		####			###     		  ##
## 	         	     #       		####			#       		  ##
## 	         	     #       ScData1	####			#            ScData3	  ##
####################################################################################################

		######################################################
		##	     	     ####### #  #######		    ##
		## Scdata3    	     #       #  #      	 Scdata3    ##
		## Sub Bank 3  	     #       #  #      	 Sub Bank 1 ##
		##	     	     #####   #  #####  		    ##
		##	     	     #       #  #      		    ##
		##	     	     #       #  #      		    ##
		## 624	     	     #       #  #      		  0 ##
		######################################################
		##	     	     #       #        #  	    ##
		## Scdata3           #	     #        #  Scdata3    ##
		## Sub Bank 2	     #	     #        #  Sub Bank 0 ##
		##	     	     #####   #    #####  	    ##
		##	     	     #       #        #  	    ##
		##	     	     #       #        #  	    ##
		## 624	     	     ######  #   ######  	  0 ##
		######################################################

if ( ($Core_input == 1)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata0.scram" ) || die "couldnt open L2Data_subblock02_scdata0.scram scramble file" ; }
if ( ($Core_input == 2)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata0.scram" ) || die "couldnt open L2Data_subblock13_scdata0.scram scramble file" ; }
if ( ($Core_input == 3)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata1.scram" ) || die "couldnt open L2Data_subblock02_scdata1.scram scramble file" ; }
if ( ($Core_input == 4)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata1.scram" ) || die "couldnt open L2Data_subblock13_scdata1.scram scramble file" ; }
if ( ($Core_input == 5)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata2.scram" ) || die "couldnt open L2Data_subblock02_scdata2.scram scramble file" ; }
if ( ($Core_input == 6)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata2.scram" ) || die "couldnt open L2Data_subblock13_scdata2.scram scramble file" ; }
if ( ($Core_input == 7)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata3.scram" ) || die "couldnt open L2Data_subblock02_scdata3.scram scramble file" ; }
if ( ($Core_input == 8)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata3.scram" ) || die "couldnt open L2Data_subblock13_scdata3.scram scramble file" ; }

if (( $Array_input == 3) && ($Core_input == 1)) { print " Generating L2Data Scdata0 & Sub Bank 0 & 2 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 2)) { print " Generating L2Data Scdata0 & Sub Bank 1 & 3 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 3)) { print " Generating L2Data Scdata1 & Sub Bank 0 & 2 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 4)) { print " Generating L2Data Scdata1 & Sub Bank 1 & 3 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 5)) { print " Generating L2Data Scdata2 & Sub Bank 0 & 2 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 6)) { print " Generating L2Data Scdata2 & Sub Bank 1 & 3 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 7)) { print " Generating L2Data Scdata3 & Sub Bank 0 & 2 Scramble...\n"; }
if (( $Array_input == 3) && ($Core_input == 8)) { print " Generating L2Data Scdata3 & Sub Bank 1 & 3 Scramble...\n"; }

if ( ($Core_input == 9)   ) {

	for ( $file_counter = 0 ; $file_counter < 8 ; $file_counter++)
         {

	if ( ($file_counter == 0)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata0.scram" ) || die "couldnt open L2Data_subblock02_scdata0.scram scramble file" ; }
	if ( ($file_counter == 1)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata0.scram" ) || die "couldnt open L2Data_subblock13_scdata0.scram scramble file" ; }
	if ( ($file_counter == 2)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata1.scram" ) || die "couldnt open L2Data_subblock02_scdata1.scram scramble file" ; }
	if ( ($file_counter == 3)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata1.scram" ) || die "couldnt open L2Data_subblock13_scdata1.scram scramble file" ; }
	if ( ($file_counter == 4)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata2.scram" ) || die "couldnt open L2Data_subblock02_scdata2.scram scramble file" ; }
	if ( ($file_counter == 5)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata2.scram" ) || die "couldnt open L2Data_subblock13_scdata2.scram scramble file" ; }
	if ( ($file_counter == 6)   ) { open ( OUTFILE, "> ./L2Data_subblock02_scdata3.scram" ) || die "couldnt open L2Data_subblock02_scdata3.scram scramble file" ; }
	if ( ($file_counter == 7)   ) { open ( OUTFILE, "> ./L2Data_subblock13_scdata3.scram" ) || die "couldnt open L2Data_subblock13_scdata3.scram scramble file" ; }


        }

}


	##################################################################################################
	## 						Scramble Header 		        	##
	##################################################################################################
     printf ( OUTFILE "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n" );
     printf ( OUTFILE "49152\t2\t32\t3072\t624\n" );
    
	for ( $y_counter = 0 ; $y_counter < 2 ; $y_counter++)
		{
		$y = $y_counter	;			
		for ( $d_counter = 0 ; $d_counter < 32 ; $d_counter++)
			{
			$d = $d_counter;				
			    for ( $x_counter = 0 ; $x_counter < 49152 ; $x_counter++)
				{
				$x = $x_counter;
		##################################################
		## 		Way Calculation     		##
		##################################################
			  $way_init = $x_counter & 0xF000 ;
			  $way = $way_init % 4095;
		if ( $way > 11 ) { goto end_of_routine ; }
			  
		##################################################
		## 		Word Calculation     		##
		##################################################
			  $word_init = $x_counter & 0xC00;
			  $word = $word_init % 1023;
			  			  
		####################################################################################################
		## 					Row Calculation     		     		          ##
		####################################################################################################
		## 	                          Adjust Row Phyical Direction  		 	          ##
		## 	                                  per Sub Bank     	    	                          ##
		####################################################################################################
			  $row_dir_way = ( $way % 2 ) ;
			  #print "The way  is $way and row direction equal to $row_dir_way.\n" ;
		####################################################################################################
		## 	Sub Bank 1      and 	Sub Bank 3      #### 	Sub Bank 0      and 	Sub Bank 2        ##
		####################################################################################################
		## 	         	##       |     255      ####			  ##	   |	 255	  ##
		## Way 0        	##       |              #### Way 11		  ##	     |  	  ##
		## 	         	##	 ^     0	####			  ##	   ^	 0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 1        	##	 |		#### Way 10		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		## 	         	##	 |     255	####			  ##	   ^	 255	  ##
		## Way 2        	##	 |		#### Way 9		  ##	   |		  ##
		## 	         	##	 ^     0	####			  ##	   ^	 0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 3        	##	 |		#### Way 8		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		## 	         	##       |     255      ####			  ##	   |	 255	  ##
		## Way 4        	##       |              #### Way 7		  ##	    |  	          ##
		## 	         	##       ^     0        ####			  ##	    ^     0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 5        	##	 |		#### Way 6		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		## 	         	##	 |     255	####			  ##	   ^	 255	  ##
		## Way 6        	##	 |		#### Way 5		  ##	   |		  ##
		## 	         	##	 ^     0	####			  ##	   ^	 0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 7        	##	 |		#### Way 4		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		## 	         	##       |     255      ####			  ##	   |	 255	  ##
		## Way 8        	##       |              #### Way 3		  ##	     |  	  ##
		## 	         	##       ^     0        ####			  ##	     ^     0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 9        	##	 |		#### Way 2		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		## 	         	##	 |     255	####			  ##	   ^	 255	  ##
		## Way 10        	##	 |		#### Way 1		  ##	   |		  ##
		## 	         	##	 ^     0	####			  ##	   ^	 0	  ##
		####################################################################################################
		## 	         	##	 |     0	####			  ##	   |	 0	  ##
		## Way 11        	##	 |		#### Way 0		  ##	   |		  ##
		## 	         	##	 ^     255	####			  ##	   ^	 255	  ##
		####################################################################################################
		
		$Row_init =  $x_counter & 0xFF ;
		if ( $row_dir_way == 0 ) { $Row_init = 255 - $Row_init ; }
		$Row_value = ( ( $way * 256 ) + $Row_init ) ;
		
		######################################################
		##             Scdata/Sub Bank Row Flipping         ##
		######################################################
		
		if ( $Core_input == 8 )    { $Row_value = $Row_value ;  	} #print "Scdata3 Sub Block 1 & 3 No Flip Reference Orientation\n" ;
		if ( $Core_input == 7 )    { $Row_value = 3071 - $Row_value ; 	} #print "Scdata3 Sub Block 0 & 2\n" ;
		if ( $Core_input == 6 )    { $Row_value = 3071 - $Row_value ; 	} #print "Scdata2 Sub Block 1 & 3\n" ;
		if ( $Core_input == 5 )    { $Row_value = $Row_value ; 		} #print "Scdata2 Sub Block 0 & 2\n" ;
		if ( $Core_input == 4 )    { $Row_value = $Row_value ;  	} #print "Scdata1 Sub Block 1 & 3\n" ;
		if ( $Core_input == 3 )    { $Row_value = 3071 - $Row_value ; 	} #print "Scdata1 Sub Block 0 & 2\n" ;
		if ( $Core_input == 2 )    { $Row_value = 3071 - $Row_value ; 	} #print "Scdata0 Sub Block 1 & 3\n" ;
		if ( $Core_input == 1 )    { $Row_value = $Row_value ;	 	} #print "Scdata0 Sub Block 0 & 2\n" ;
	
		##########################################################################################
		## 					Col Calculation     				##
		##########################################################################################
		$d_init = $d_counter ;
		$Col_init = $x_counter & 0x300 ;
		$Col_init = $Col_init % 255 ;
		
		if ( ( $y_counter == 1) && ( $d_counter == 0 ) ) { $d_init = 32 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 1 ) ) { $d_init = 33 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 2 ) ) { $d_init = 34 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 3 ) ) { $d_init = 35 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 4 ) ) { $d_init = 36 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 5 ) ) { $d_init = 37 ; }
		if ( ( $y_counter == 1) && ( $d_counter == 6 ) ) { $d_init = 38 ; }
		
		if ( ( $y_counter == 1) && ( $d_counter > 6  ) ) { goto end_of_routine ; }
		
		if ( ( $word == 3 ) && ( $y_counter == 0) ) { $slice_init = ( $d_counter * 8 ) ; }
		if ( ( $word == 1 ) && ( $y_counter == 0) ) { $slice_init = ( ( $d_counter * 8 ) + 4 ) ; }
		if ( ( $word == 2 ) && ( $y_counter == 0) ) { $slice_init = ( ( $d_counter * 8 ) + 312 ) ; }
		if ( ( $word == 0 ) && ( $y_counter == 0) ) { $slice_init = ( ( $d_counter * 8 ) + 316 ) ; }
		
		if ( ( $word == 3 ) && ( $y_counter == 1) ) { $slice_init = ( $d_init * 8 ) ; }
		if ( ( $word == 1 ) && ( $y_counter == 1) ) { $slice_init = ( ( $d_init * 8 ) + 4 ) ; }
		if ( ( $word == 2 ) && ( $y_counter == 1) ) { $slice_init = ( ( $d_init * 8 ) + 312 ) ; }
		if ( ( $word == 0 ) && ( $y_counter == 1) ) { $slice_init = ( ( $d_init * 8 ) + 316 ) ; }
		
		########################################################
		## Reverse slice/col direction for Base Orientation F ##
		########################################################
		## 	Adjust Col Phyical Direction  		##
		## 623 -------------------------------------> 0 ##
		##                  Base Orientation            ##
		##################################################
		
		$slice_value = 620 - $slice_init ;
		$Col_init =  $Col_init ;
		if ( ( $word == 2 ) ||  ( $word == 0 ) ) { $Col_init = 3 - $Col_init ; }
		$Col_value = ( $Col_init  + $slice_value ) ;
		
		######################################################
		##             Scdata/Sub Bank Col Flipping         ##
		######################################################
		
		if ( $Core_input == 8 )    { $Col_value = $Col_value ;  	} #print "Scdata3 Sub Block 1 & 3 No Flip Reference Orientation\n" ;
		if ( $Core_input == 7 )    { $Col_value = $Col_value ; 		} #print "Scdata3 Sub Block 0 & 2\n" ;
		if ( $Core_input == 6 )    { $Col_value = $Col_value ; 		} #print "Scdata2 Sub Block 1 & 3\n" ;
		if ( $Core_input == 5 )    { $Col_value = $Col_value ; 		} #print "Scdata2 Sub Block 0 & 2\n" ;
		if ( $Core_input == 4 )    { $Col_value = 623 - $Col_value ;  	} #print "Scdata1 Sub Block 1 & 3\n" ;
		if ( $Core_input == 3 )    { $Col_value = 623 - $Col_value ; 	} #print "Scdata1 Sub Block 0 & 2\n" ;
		if ( $Core_input == 2 )    { $Col_value = 623 - $Col_value ; 	} #print "Scdata0 Sub Block 1 & 3\n" ;
		if ( $Core_input == 1 )    { $Col_value = 623 - $Col_value ;	} #print "Scdata0 Sub Block 0 & 2\n" ;
		
		######################################################
			
			  #print "x\ty\td\tarray_value\n";
			  #print "$x_index\t$y\t$d\tRow\t$Col_init\n";
			  printf ( OUTFILE "$x_counter\t$y_counter\t$d_counter\t$Row_value\t$Col_value\n" );
			  dont_print:
			        } # X Counter loop
                        } # Data Counter loop
                 } # Y Counter loop
			  end_of_routine:
	     close(OUTFILE);
   	     print "\tDONE.....\n";
}

sub L2tag {
######################################################################################################
###                        L2tag to [Way,Set,Bank] Array		   		           ###
######################################################################################################
####################################################################################################
## 	         	     #       		####			#       		  ##
## 	         	     #       		####			#       		  ##
## 	         	   ###     		####			###     		  ##
## 	         	     #       		####			#       		  ##
## 	         	######       Sctag0	####			######       ScDtag2	  ##
####################################################################################################
## 	         	######       		####			######       		  ##
## 	         	     #       		####			#       		  ##
## 	         	   ###     		####			###     		  ##
## 	         	     #       		####			#       		  ##
## 	         	     #       Sctag1	####			#            Sctag3	  ##
####################################################################################################

		#####################################################################
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##   Sctag3 W0 #   Sctag3 W1     ##    Sctag3 W6    #  Sctag3 W7   ##
		#####################################################################
		#b27                            b0 |b0                            b27 
		#####################################################################
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##   Sctag3 W0 #   Sctag3 W1     ##    Sctag3 W6    #  Sctag3 W7   ##
		#####################################################################
		#col 223                     col 0 |col 0                     col 223
		#####################################################################
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##   Sctag3 W2 #   Sctag3 W3     ##    Sctag3 W8    #  Sctag3 W9   ##
		#####################################################################
		#####################################################################
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##   Sctag3 W2 #   Sctag3 W3     ##    Sctag3 W8    #  Sctag3 W9   ##
		#####################################################################
		#####################################################################
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##   Sctag3 W4 #   Sctag3 W5     ##    Sctag3 W10   #  Sctag3 W11  ##
		#####################################################################
		#####################################################################
		##     #       #     #         0 ## 0	      #     # 	     #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #       #     #           ##	      #     #        #     ##
		##     #####   #     #####       ##	  #####     #    #####     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     #       #     #           ##	      #     # 	     #     ##
		##     ####### #     ####### 128 ## 128 #######     #  #######     ##
		##   Sctag3 W4 #   Sctag3 W5     ##    Sctag3 W10   #  Sctag3 W11  ##
		#####################################################################




if ( ($Core_input == 1)   ) { open ( OUTFILE, "> ./L2Tag_scdata0.scram" ) || die "couldnt open L2Tag_scdata0.scram scramble file" ; }
if ( ($Core_input == 2)   ) { open ( OUTFILE, "> ./L2Tag_scdata1.scram" ) || die "couldnt open L2Tag_scdata1.scram scramble file" ; }
if ( ($Core_input == 3)   ) { open ( OUTFILE, "> ./L2Tag_scdata2.scram" ) || die "couldnt open L2Tag_scdata2.scram scramble file" ; }
if ( ($Core_input == 4)   ) { open ( OUTFILE, "> ./L2Tag_scdata3.scram" ) || die "couldnt open L2Tag_scdata3.scram scramble file" ; }

if (( $Array_input == 4) && ($Core_input == 1)) { print " Generating L2tag Sctag0 Scramble...\n"; }
if (( $Array_input == 4) && ($Core_input == 2)) { print " Generating L2tag Sctag1 Scramble...\n"; }
if (( $Array_input == 4) && ($Core_input == 3)) { print " Generating L2tag Sctag2 Scramble...\n"; }
if (( $Array_input == 4) && ($Core_input == 4)) { print " Generating L2tag Sctag3 Scramble...\n"; }

	##################################################################################################
	## 						Scramble Header 		        	##
	##################################################################################################
     printf ( OUTFILE "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n" );
     printf ( OUTFILE "12288\t1\t28\t768\t448\n" );
    
	for ( $y_counter = 0 ; $y_counter < 1 ; $y_counter++)
		{
		$y = $y_counter	;			
		for ( $d_counter = 0 ; $d_counter < 28 ; $d_counter++)
			{
			$d = $d_counter;				
			    for ( $x_counter = 0 ; $x_counter < 16384 ; $x_counter++)
				{
				$x = $x_counter;
		##################################################
		## 		Way Calculation     		##
		##################################################
			  $way_init = $x_counter & 0x3C00 ;
			  $way = $way_init % 1023;			  
			  #print "The way init   is $way_init .\n" ;
			  #print "The way  is $way .\n" ;
		if ( $way > 11 ) { goto dont_print ; }
		##################################################
		##         Way Top/Bottom Calculation     	##
		##################################################
			  $way_topbot_init = $x_counter & 0x200 ;
			  $way_topbot = $way_topbot_init % 511;
			  			  
		####################################################################################################
		## 					Row Calculation     		     		          ##
		####################################################################################################
		## 	                          Adjust Row Phyical Direction  		 	          ##
		## 	                                  per Sub Bank     	    	                          ##
		####################################################################################################
			  $row_dir_way = $way_topbot ;
			  #print "The way  is $way and row direction equal to $row_dir_way.\n" ;
			  
		$Row_init =  $x_counter & 0x7F ;
		if ( $row_dir_way == 0 ) { $Row_init = 127 - $Row_init ; }
			
		if ( ( $way_topbot == 0 ) && ( $way == 0 ) ) { $Row_value = $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 1 ) ) { $Row_value = $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 6 ) ) { $Row_value = $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 7 ) ) { $Row_value = $Row_init ; }
		
		if ( ( $way_topbot == 1 ) && ( $way == 0 ) ) { $Row_value = 128 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 1 ) ) { $Row_value = 128 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 6 ) ) { $Row_value = 128 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 7 ) ) { $Row_value = 128 + $Row_init ; }
		
		if ( ( $way_topbot == 0 ) && ( $way == 2 ) ) { $Row_value = 256 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 3 ) ) { $Row_value = 256 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 8 ) ) { $Row_value = 256 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 9 ) ) { $Row_value = 256 + $Row_init ; }
		
		if ( ( $way_topbot == 1 ) && ( $way == 2 ) ) { $Row_value = 384 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 3 ) ) { $Row_value = 384 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 8 ) ) { $Row_value = 384 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 9 ) ) { $Row_value = 384 + $Row_init ; }
		
		if ( ( $way_topbot == 0 ) && ( $way == 4 ) ) { $Row_value = 512 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 5 ) ) { $Row_value = 512 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 10 ) ) { $Row_value = 512 + $Row_init ; }
		if ( ( $way_topbot == 0 ) && ( $way == 11 ) ) { $Row_value = 512 + $Row_init ; }
		
		if ( ( $way_topbot == 1 ) && ( $way == 4 ) ) { $Row_value = 640 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 5 ) ) { $Row_value = 640 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 10 ) ) { $Row_value = 640 + $Row_init ; }
		if ( ( $way_topbot == 1 ) && ( $way == 11 ) ) { $Row_value = 640 + $Row_init ; }
		
		######################################################
		##                  Sctag Row Mirrors               ##
		######################################################
		
		if ( $Core_input == 4 )    { $Row_value = $Row_value ;  	        } #print "Sctag3 \n" ;
		if ( $Core_input == 3 )    { $Row_value = 767 - $Row_value ;       	} #print "Sctag2 \n" ;
		if ( $Core_input == 2 )    { $Row_value = $Row_value ; 	                } #print "Sctag1 \n" ;
		if ( $Core_input == 1 )    { $Row_value = 767 - $Row_value ;	 	} #print "Sctag0 \n" ;
	
		##########################################################################################
		## 					Col Calculation     				##
		##########################################################################################
		$d_init = $d_counter ;
		$Col_init = $x_counter & 0x180 ;
		$Col_init = $Col_init % 127 ;
		
		########################################################
		## Reverse slice/col direction for Base Orientation F ##
		########################################################
		## 	Adjust Col Phyical Direction  		##
		## 223 -------------------------------------> 0 ##
		##                  Base Orientation            ##
		##################################################
		$slice_init =  ( $d_counter * 8 ) + ( 4 * ( $way % 2 ) )  ; 
		
		## $slice_value = 447 - $slice_init ;
		$slice_value = $slice_init ;
		$Col_value = ( $Col_init  + $slice_value ) ;
		
		if ( $way > 5 ) { $Col_value = 224 + $Col_value ;  }
		if ( $way < 6 ) { $Col_value = 223 - $Col_value ;  }
		
		######################################################
		##                  Sctag Col mirrors               ##
		######################################################
		
		if ( $Core_input == 4 )    { $Col_value = $Col_value ;  	} #print "Sctag3  \n" ;
		if ( $Core_input == 3 )    { $Col_value = $Col_value ;  	} #print "Sctag2  \n" ;
		if ( $Core_input == 2 )    { $Col_value = 447 - $Col_value ; 	} #print "Sctag1  \n" ;
		if ( $Core_input == 1 )    { $Col_value = 447 - $Col_value ;	} #print "Sctag0  \n" ;
		
		######################################################
			
			  #print "x\ty\td\tarray_value\n";
			  #print "$x_index\t$y\t$d\tRow\t$Col_init\n";
			  printf ( OUTFILE "$x_counter\t$y_counter\t$d_counter\t$Row_value\t$Col_value\n" );
			  dont_print:
			        } # X Counter loop
                        } # Data Counter loop
                 } # Y Counter loop
			  end_of_routine:
	     close(OUTFILE);
   	     print "\tDONE.....\n";
}
sub L2vuad {
######################################################################################################
###                                         L2vuad  Array		   		           ###
######################################################################################################
####################################################################################################


		#######################################
		#b0             b25##b25             b0 
		########################################
		##     ####### 32  ## 32  #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  0  ##  0  #           ##
		##   subarray0     ##	  subarray8   ##
		########################################
		##     ####### 0   ## 0   #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  32 ## 32  #           ##
		##   subarray1     ##	  subarray9   ##
		########################################
		##     ####### 32  ## 32  #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  0  ##  0  #           ##
		##   subarray2     ##	  subarray10  ##
		########################################
		##     ####### 0   ## 0   #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  32 ## 32  #           ##
		##   subarray3     ##	  subarray11  ##
		########################################
		##     ####### 32  ## 32  #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  0  ##  0  #           ##
		##   subarray4     ##	  subarray12  ##
		########################################
		##     ####### 0   ## 0   #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  32 ## 32  #           ##
		##   subarray5     ##	  subarray13  ##
		########################################
		##     ####### 32  ## 32  #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  0  ##  0  #           ##
		##   subarray6     ##	  subarray14  ##
		########################################
		##     ####### 0   ## 0   #######     ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##       #####     ##	  #####       ##
		##           #     ##     #           ##
		##           #     ##     #           ##
		##           #  32 ## 32  #           ##
		##   subarray7     ##	  subarray15  ##
		########################################

if ( ($Core_input == 1)   ) { open ( OUTFILE, "> ./L2VUAD_sc0.scram" ) || die "couldnt open L2Vuad_scdata0.scram scramble file" ; }
if ( ($Core_input == 2)   ) { open ( OUTFILE, "> ./L2VUAD_sc1.scram" ) || die "couldnt open L2Vuad_scdata1.scram scramble file" ; }
if ( ($Core_input == 3)   ) { open ( OUTFILE, "> ./L2VUAD_sc2.scram" ) || die "couldnt open L2Vuad_scdata2.scram scramble file" ; }
if ( ($Core_input == 4)   ) { open ( OUTFILE, "> ./L2VUAD_sc3.scram" ) || die "couldnt open L2Vuad_scdata3.scram scramble file" ; }

if (( $Array_input == 5) && ($Core_input == 1)) { print " Generating L2Vuad for Sctag0 Scramble...\n"; }
if (( $Array_input == 5) && ($Core_input == 2)) { print " Generating L2Vuad for Sctag1 Scramble...\n"; }
if (( $Array_input == 5) && ($Core_input == 3)) { print " Generating L2Vuad for Sctag2 Scramble...\n"; }
if (( $Array_input == 5) && ($Core_input == 4)) { print " Generating L2Vuad for Sctag3 Scramble...\n"; }

	##################################################################################################
	## 						Scramble Header 		        	##
	##################################################################################################
     printf ( OUTFILE "Xaddr\tYaddr\tDaddr\tRaddr\tCaddr\n" );
     printf ( OUTFILE "2048\t1\t26\t256\t208\n" );
    
	for ( $y_counter = 0 ; $y_counter < 1 ; $y_counter++)
		{
		$y = $y_counter	;			
		for ( $d_counter = 0 ; $d_counter < 26 ; $d_counter++)
			{
			$d = $d_counter;				
			    for ( $x_counter = 0 ; $x_counter < 2048 ; $x_counter++)
				{
				$x = $x_counter;
		##################################################
		## 		SubArray Calculation     		##
		##################################################
			  $subarray_init = $x_counter & 0x380 ;
			  $subarray = $subarray_init% 127 ;			  
			  #print "The subarray init   is $subarray_init .\n" ;
			  #print "The subarray  is $subarray .\n" ;
		##################################################
		##         VDSEL Calculation     	##
		##################################################
			  $vdsel_init = $x_counter & 0x400 ;
			  $vdsel = $vdsel_init % 1023 ;			  
			  #print "The vdsel_init init   is $vdsel_init .\n" ;
			  #print "The vdsel  is $vdsel .\n" ;
			  			  
		####################################################################################################
		## 					Row Calculation     		     		          ##
		####################################################################################################
		## 	                          Adjust Row Phyical Direction  		 	          ##
		## 	                                  per Sub Array     	    	                          ##
		####################################################################################################
			  
		$Row_init =  $x_counter & 0x1F ;
			
		if ( ( $subarray == 0 ) || ( $subarray == 8  ) ) { $Row_value = ( 31 - $Row_init ) ; }
		if ( ( $subarray == 1 ) || ( $subarray == 9  ) ) { $Row_value = 32 + $Row_init ; }
		if ( ( $subarray == 2 ) || ( $subarray == 10 ) ) { $Row_value = 64 + ( 31 - $Row_init ) ; }
		if ( ( $subarray == 3 ) || ( $subarray == 11 ) ) { $Row_value = 96 + $Row_init ; }
		if ( ( $subarray == 4 ) || ( $subarray == 12 ) ) { $Row_value = 128 + ( 31 - $Row_init ) ; }
		if ( ( $subarray == 5 ) || ( $subarray == 13 ) ) { $Row_value = 160 + $Row_init ; }
		if ( ( $subarray == 6 ) || ( $subarray == 14 ) ) { $Row_value = 192 + ( 31 - $Row_init ) ; }
		if ( ( $subarray == 7 ) || ( $subarray == 15 ) ) { $Row_value = 224 + $Row_init ; }
		
		######################################################
		##                  L2vuad Row Mirrors               ##
		######################################################
		
		if ( $Core_input == 4 )    { $Row_value = $Row_value ;  	        } #print "Sctag3 \n" ;
		if ( $Core_input == 3 )    { $Row_value = 255 - $Row_value ;       	} #print "Sctag2 \n" ;
		if ( $Core_input == 2 )    { $Row_value = $Row_value ; 	                } #print "Sctag1 \n" ;
		if ( $Core_input == 1 )    { $Row_value = 255 - $Row_value ;	 	} #print "Sctag0 \n" ;
	
		##########################################################################################
		## 					Col Calculation     				##
		##########################################################################################
		$d_init = $d_counter ;
		$Col_init = $x_counter & 0x60 ;
		$Col_init = $Col_init % 31 ;
		
		########################################################
		## Reverse slice/col direction for Base Orientation F ##
		########################################################
		## 	Adjust Col Phyical Direction  		##
		## 104 -------------------------------------> 0 ##
		##                  Base Orientation            ##
		##################################################
		$slice_init =  ( $d_counter * 4 )   ; 
		
		$slice_value = $slice_init ;
		$Col_value = ( $Col_init  + $slice_value ) ;
		
		if ( $vdsel == 1 ) { $Col_value = ( ( 103 - $Col_value ) + 104 ) ;  }
		
		######################################################
		##                  L2vuad Col mirrors               ##
		######################################################
		
		if ( $Core_input == 4 )    { $Col_value = $Col_value ;  	} #print "Sctag3  \n" ;
		if ( $Core_input == 3 )    { $Col_value = $Col_value ;  	} #print "Sctag2  \n" ;
		if ( $Core_input == 2 )    { $Col_value = 207 - $Col_value ; 	} #print "Sctag1  \n" ;
		if ( $Core_input == 1 )    { $Col_value = 207 - $Col_value ;	} #print "Sctag0  \n" ;
		
		######################################################
			
			  #print "x\ty\td\tarray_value\n";
			  #print "$x_index\t$y\t$d\tRow\t$Col_init\n";
			  printf ( OUTFILE "$x_counter\t$y_counter\t$d_counter\t$Row_value\t$Col_value\n" );
			  dont_print:
			        } # X Counter loop
                        } # Data Counter loop
                 } # Y Counter loop
			  end_of_routine:
	     close(OUTFILE);
   	     print "\tDONE.....\n";
}
