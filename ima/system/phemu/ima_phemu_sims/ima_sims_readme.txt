Phemu is run by following command lines

./phemu -lc -o CRLF,port:5 -w wafer_maps/tel_p8_dual.wmap -r ima_phemu_sims/tel_p8_gpib_curi.sim gpib0
./phemu -lc -o CRLF,port:5 -r ima_phemu_sims/tel_p8_gpib_wmap.sim -w wafer_maps/tel_p8_octal.wmap gpib0
./phemu -lc -o CRLF,port:10 -r ima_phemu_sims/rasco_gpib_dual_site_curi.sim gpib0
./phemu -lc -o CRLF,port:10 -r ima_phemu_sims/ns6000_gpib.sim gpib0
./phemu -lc -o CRLF,port:10 -r ima_phemu_sims/mct_handler.sim gpib0
./phemu -lc -o CRLF,port:10 -r sims_from_vobs/rasco_gpib_octal_site.sim gpib0

