IntM2D MyVar (4, 6); // 4X6 array per site
IntS row_count;
for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
    std::cout << "site #" << site.GetValue() << std::endl;
    row_count = 0;
    for (RWIntS2DIter i2 = MyVar[site.GetValue()].Begin(); !i2.End(); ++i2) {
        std::cout << "begin row #" << row_count << std::endl;
        for (RWIntS1DIter i1 = (*i2).Begin(); !i1.End(); ++i1) {
           *i1 = 5; // Set each array element to 5 
           std::cout << *i1 << std::endl;
        }
        ++row_count;
    }
}
