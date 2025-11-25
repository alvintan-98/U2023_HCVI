#ifndef WFDATALOG_FILE_HXX
#define WFDATALOG_FILE_HXX

#include <stdio.h>
#include <WFDataLog.hxx>

class EVW_WFCStreamTbl;
class EVW_WFCStartCyclesTbl;
class EVW_WFCGlobalCycles;
class EVW_WFCRowMap;
class ShmptrNamePool;

class EVW_WFStreamFileData : public EVf_Section {
protected:
	EVW_WFCStreamTbl *stream_tbl;

public:
        EVW_WFStreamFileData(EVW_WFCStreamTbl* tbl);
        ~EVW_WFStreamFileData ();

        void ByteSwapEventData (EVW_WFCStreamType type, EVW_WFCEventData& evt_data);

        virtual int FlexRead();
        int FlexWrite();

        void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
        const char* Id() const;
};


class EVW_WFStartCycleFileData : public EVf_Section {
private:
	EVW_WFCStartCyclesTbl *start_cycle_tbl;

public:
        EVW_WFStartCycleFileData(EVW_WFCStartCyclesTbl* tbl);
        ~EVW_WFStartCycleFileData ();

        int FlexRead();
        int FlexWrite();

        void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
        const char* Id() const;
};


class EVW_WFDataLogFileData : public EVf_Section {
   private:
      EVW_WFCRowMap*  row_map;
      int*            num_rows;
      float*          display_pos;
      float*          display_res;
      boolean*        dirty;
      ShmptrNamePool* patternlv_names;
      ShmptrNamePool* profiler_namepool;

   public:
      EVW_WFDataLogFileData( EVW_WFCRowMap*  map,
			     int*            rows,
			     ShmptrNamePool* patternlvs,
			     float*          pos,
			     float*          res,
			     boolean*        dirt,
			     ShmptrNamePool* profiler );
        ~EVW_WFDataLogFileData ();

        int FlexRead();
        int FlexWrite();

        void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
        const char* Id() const;
};



#endif
