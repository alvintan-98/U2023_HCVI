Unison:SyntaxRevision1909.3;
__Mask MaskEverythingIsSameInOther_AB {
    __Comment = "A Mask object comment in AB";
    param_01 = Min;
    param_02 = Typ;
    param_03 = Max;
    param_04 = Meas;
    param_07 = Min;
    param_06 = Typ;
    param_05 = Max;
}
__Mask UsingDefaultMask_AB {
    __MaskDefault = Min;
    __Spec = SpecEverythingIsSameInOther_AB;
    __Spec = SpecNonExistingInOther_B;
}
