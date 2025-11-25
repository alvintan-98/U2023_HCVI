import sys, os

print 'sys.argv[0] =', sys.argv[0]
pathname = os.path.split(sys.argv[0])
print 'path =', pathname
print 'full path =', os.path.abspath(pathname)
