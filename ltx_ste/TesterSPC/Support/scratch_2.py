pp = util.PrettyPrint
c_list = []
aRange = range(len(a_list))
for i in aRange:
    #pp(a_list[i],0)
    #pp(a_list[i+1],0)
    if a_list[i].find('4.999860000000001e-06') != -1:
        #pp('bad calfactor')
        current_DP_num = '<'.join(a_list[i].split('<')[1:]).split()[0]
        next_DP_num = '<'.join(a_list[i+1].split('<')[1:]).split()[0]
        b = util.m_re(a_list[i+1])
        b.sub(next_DP_num,current_DP_num)
        #pp('print substitute line')
        #pp(b.allLines[0],0)
        c_list.append(b.allLines[0])
    else: c_list.append(a_list[i])
    #pp('print out current c_list row')
    #pp(c_list[-1])

