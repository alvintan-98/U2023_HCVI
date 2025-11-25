//-----------------------------------------------------------------------------
//
// Class to receive and handle state notification callbacks from utlrt.
//
//-----------------------------------------------------------------------------

#include "evxa/StateNotification.hxx"


class Callback : public StateNotification
{
public:
  static void *Listen(void *);

private:
  Callback(const TestheadConnection &testheadConnection);
  virtual ~Callback();

  virtual void loadedSitesChange(int overallMaxSite, std::vector<int> moduleLoadedSitesList);

  virtual void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id);

  virtual void programChange(const EVX_PROGRAM_STATE state,
                             const char *message);


  virtual void programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
                              int hw_bin[], int pass[], unsigned int dsp_status = 0);

  virtual void selectedSitesChange(int overallMaxSite, std::vector<int> moduleSelectedSitesList);

  virtual void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id);

};


