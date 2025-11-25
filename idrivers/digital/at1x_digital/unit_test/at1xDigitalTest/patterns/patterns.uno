Unison:U1.0:S4.1;
Pattern LINPattern {

Type Logic;
PinList = "DXX_DUT+DXX_DIGITAL"; 
PinUsage "DXX_DUT+DXX_DIGITAL" = D96;
PinUsage "DXX_DUT+DXX_DIGITAL" = GX;
AliasMap LTXC_DigMap; 
Default WaveformTable W0;

$Start1
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
            
* XXXX H1XX *; 
* XXXX L0XX *;
* XXXX H1XX *;
* XXXX XXXX *; 
            
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
            
* XXXX 1HXX *; 
* XXXX 0LXX *;
* XXXX 0LXX *;
* XXXX XXXX *; 
            
* XXXX XXXX *;
* XXXX XXXX *;  <STOP_IDLE>
* XXXX XXXX *;
* XXXX XXXX *;

$Start2
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
            
* 1XXX HXXX *; 
* 0XXX LXXX *;
* 1XXX HXXX *;
* XXXX XXXX *; 
            
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
* XXXX XXXX *;
            
* HXXX 1XXX *; 
* LXXX 0XXX *;
* LXXX 0XXX *;
* XXXX XXXX *; 

* XXXX XXXX *;
* XXXX XXXX *; <STOP_IDLE>
* XXXX XXXX *;
* XXXX XXXX *;
}
