CCC = /opt/SUNWspro/bin/CC

OBJECTS = EVATrans.o EvaObject.o AdapterBoard.o GenerateFlows.o Globals.o SigHeader.o Patterns.o Error.o

EVATrans.dcv:	$(OBJECTS)
	$(CXX_EXPERT) $(LINKTOOL) $(CCC) $(DEBUG_FLAGS) $(OBJECTS) -lrwtool -o EVATrans.dcv 

EVATrans.o:	EVATrans.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) EVATrans.cxx -c -o EVATrans.o

EvaObject.o:	EvaObject.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) EvaObject.cxx -c -o EvaObject.o

AdapterBoard.o:	AdapterBoard.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) AdapterBoard.cxx -c -o AdapterBoard.o

GenerateFlows.o:	GenerateFlows.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) GenerateFlows.cxx -c -o GenerateFlows.o

Globals.o:	Globals.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) Globals.cxx -c -o Globals.o

SigHeader.o:	SigHeader.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) SigHeader.cxx -c -o SigHeader.o

Patterns.o:	Patterns.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) Patterns.cxx -c -o Patterns.o

Error.o:	Error.cxx
	$(CXX_EXPERT) $(CCC) $(DEBUG_FLAGS) Error.cxx -c -o Error.o











