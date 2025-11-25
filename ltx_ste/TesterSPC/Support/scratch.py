import util
'''put together an adapterboard, adding sites, switching resources, etc. '''
r = util.FileUtils('/tmp/bob.csv')
r.read_from_file()
key_names = [ a_name.strip() for a_name in r.contents[0].split(',') ]
b = util.m_re(key_names)
b.sub('S(?P<id>\d+)','__TesterChannel[\g<id>]')
aRange = range(len(key_names))
b_dict = {}
for a_line in r.contents[1:]:
    b_list = [ a_string.strip() for a_string in a_line.split(',') ]
    b_dict[b_list[0]] = dict([(key_names[i],b_list[i]) for i in aRange])

pin_list = [ a_line.split(',')[0] for a_line in r.contents[1:] ]

# pull adapterboard object from una, get the pin characteristics: name, type, xcoord, etc...
AdapterBoard = "WIRE_DIAG_Chan2ChanD2P2"
f = util.FileUtils("/home/jkeezel/local_ltx/Projects/TesterSPC/DMDx/adapterboards.uno")
f.read_from_file()

a_list = [ a_line.strip() for a_line in f.contents ]
c = util.CaptureBlocks(a_list)
b_list = [ a_list[i] for i in c.start_pts ]
g = util.m_grep(b_list)
g.grep(AdapterBoard)
index = int(float(g.coordinates[0])-1)
c_list = [ a_line for a_line in a_list[c.start_pts[index]:c.end_pts[index] ] ]
d = util.CollapseBlocks(c_list,"__Pin {","}","{")
d.join_lines()

a_dict = {}
d_list = [ a_line for a_line in c_list if util.in_list(a_line,'__Pin') ]
keys = [ 1,3,5,9,12]
values = [ 2,4,6,10,13]
aRange = range(16)
subRange = range(len(values))
for a_line in d_list:
    e_list = [ a_string.strip() for a_string in util.my_split(a_line,'[=;{}]')]
    a_dict[e_list[2]] = dict([(e_list[keys[i]],e_list[values[i]]) for i in subRange ])
    
for a_pin in b_dict.keys():
    for a_site in key_names[1:]: 
        try:
            a_dict[a_pin][a_site] = b_dict[a_pin][a_site]
        except KeyError:
            print('KeyError: %s, do not have sub Key: %s'%(a_pin,a_site))

b_list = [ '\t__Pin { __Name = %s; __Ppid = %s; __XCoord = %s; __Shape = 16; __PinType = %s; __Connection[0] {%s;}}'%(a_dict[a_pin]['__Name'],\
a_dict[a_pin]['__Ppid'],a_dict[a_pin]['__XCoord'],a_dict[a_pin]['__PinType'],'; '.join([a_key+'= '+a_dict[a_pin][a_key] for a_key in key_names[1:]]))\
for a_pin in pin_list]
r = util.FileUtils("/tmp/bored")
r.write_to_file(b_list)

#make columns for pin table, L0000,R0000.... etc.
f = util.FileUtils('/tmp/bored')
f.read_from_file()
a_list = [ a_line.strip() for a_line in f.contents ]
b_list = [ a_line.split() for a_line in a_list ]
len(b_list[0])
range(0,12,2)
Evens = range(0,12,2)
Odds = range(1,13,2)
Odds
aRange = range(len(a_list))
left_list = [ ':'.join([ a_line[i] for i in Evens ]) for a_line in b_list ]
left_list[0]
right_list = [ ':'.join([a_line[i] for i in Odds ]) for a_line in b_list ]
right_list[0]
c_list = [ "L%04d:%s\nR%04d:%s"%(i,left_list[i],i,right_list[i]) for i in aRange ]
f.write_to_file(c_list)

