#include <unit_test/LtxUtso.h>

#include <TestProg.hxx>

TEST(ExecFlow)
{
  cout << "\nIn TEST ExecFlow" << endl;

  EVO_SubFlow *funcChecksVtt = (EVO_SubFlow*)TR_FindSymbol("FUNC_CHECKS_VTT__0", EV_SUBFLOW);
  CHECK(funcChecksVtt);

  if (funcChecksVtt) {
    cout << "executing subflow " << funcChecksVtt->GetName() << endl;

    funcChecksVtt ->Execute();

    cout << "...execution done." << endl;


    Expr *vref = new(BASE_SHMINFO) Expr;
    vref->Change("FuncLevels.Vref.FuncR324DigitalLevels");

    int numSites = 0;

    ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
      numSites++;

      Expr::SetDisplaySite(site);
      const char *val =  vref->DisplayCell(ev_ShowValue);

      cout << "FuncLevels.Vref.FuncR324DigitalLevels, site " << site << " = " << val << endl;
      CHECK_EQUAL(val,"1.5V");
    }

    // consider it a failure if there are not at least 2 sites, otherwise we are not
    // really testing the regression which had different values in some sites when
    // they were all suppose to be the same
    CHECK(numSites >= 2);

  }
}

