#!/usr/bin/env python

import sys
import util
REV="0.5"
ORIG_DATE="201209281715"
def main(argv):
    print "Using rev: %s, origination date: %s"%(REV,ORIG_DATE)
    print "Data File and Site sequence: ",argv
    if len(argv)!=2:
        print 'usage: ./CreateParsedDumpData.py <data_dump_file_name> <site_list_sequence>'
        print ''' Example of site list sequence, "[1,2,5,7,9,12]", would be sites 1,2,5,7,9, and 12.
The output filename is "parsed_"+<data_dump_file_name>, i.e. if the input file is data_dump.txt, 
the output file is parsed_data_dump.txt'''
        sys.exit(2) 
    site_list = [ int(a_num)-1 for a_num in argv[1].replace('[','').replace(']','').split(',') ] #[ 0,1,2,3,4,5,6,7,9,10 ]
    data_file = argv[0]
    f = util.FileUtils(data_file)
    f.read_from_file()
    print "read from file: %s"%data_file
    r = util.FileUtils("parsed_%s"%data_file.split('/')[-1])
    a_list = [ a_line.strip() for a_line in f.contents ]
    pin_list = util.sort_unique([ a_line.split(':')[1].strip() for a_line in a_list ])
    comment_list = util.sort_unique([a_line.strip().split(':')[0].strip() for a_line in a_list])
    b = util.m_re(a_list)
    b_list = []
    for a_pin in pin_list:
        print "working on pin %s...."%(a_pin)
        b.clear_cache()
        b.grep(a_pin)
        if b.pattern_count>0:
            g = util.m_re(b.lines)
            for a_comment in comment_list:
                #print "Putting together for %s..."%(a_comment)
                g.clear_cache()
                g.grep(a_comment)
                if g.pattern_count>0:
                    d = util.m_re(g.lines)
                    #print "Putting together the numbers..."
                    #d.grep(a_pin+".*:\s*(-?\d+\.?\d*e-\d+)")
                    d.grep(a_pin+':(.*)')
                    actual_sites = [i for i in xrange(len(d.m_groups[0].split(':'))) ]
                    num_active_sites, num_actual_sites = len(d.m_groups),len(actual_sites)
                    if len(site_list) > num_active_sites:
                        data_list = [d.m_groups[i].strip().split(':') for i in site_list]
                    else:
                        data_list = [d.m_groups[i].strip().split(':') for i,j in enumerate(site_list)]
                    s = util.Scramble(data_list,site_list)
                    try:
                        b_list.append(a_comment+": "+a_pin+": "+":".join([s.scrambled[i][i] for i in xrange(len(site_list))]) )
                    except IndexError:
                        print "IndexError:  i: %d, index for actual_sites\nFor d.m_groups[i]:%s\nFor comment: %s and pin: %s\nnum_active_sites: %d, num_actual_sites: %d"\
                        %(i,d.m_groups[i],a_comment,a_pin,num_active_sites,num_actual_sites)
                        print "SiteMask: ",site_mask
                        sys.exit(2)
    r.write_to_file(b_list)
if __name__ == "__main__":
    main(sys.argv[1:])

