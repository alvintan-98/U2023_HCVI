

For verification of the program and confidence in using the TMU:

All vernier tap measurements are made relative to the T0 clock.
The Wavecrest DTS-2070C is used with 1 DPC in slot 12 on Katana backplane.
The load board is a 956-0206-00 generic analyzer board
Ch1 of the WaveCrest goes to DUT clock T0.
The T0 signal must be attenuated, a 450 ohm resistor was placed in series on this connection.
Ch2 of Wavecrest goes to Ch1 on slot 12 no attenuation is needed.

The Wavecrest has a resolution of 800 femtoseconds and around 30+- picosecond accuracy.

error should never be more then 1 LSB of the vernier 

When resolving this program to verify the linearity of the FEDEX verniers:

Only the system TMU will be utilized.

The AC cal load board will be needed for Katana Backplane's
and the POKE DPC/DSQ test paddle board needed for the Poke.
In this instance the card needs to be placed in the DSQ position.

The DUT T0 clock can be multiplexed via a CPLD on the AC-cal-load board/poke board
to the DSQ's DUT PROBE signal. This signal can then be sent via a multiplexer inside the DSQ
to the TMU stop input.

In this instance a Channel trasnition will start the TMU and the  T0 edge will stop the TMU.
ARMING will either occur via the pattern, or the prior edge to the START edge of the channel pulse.

It should be noted that the AC cal load board is not utilized in a DUT sense to achieve any measurements.
The measurements are made without closing the DUT relays.

The TMU has ~216 pSec resolution... accuracey? relative error should never be more then 2 lsb's of the vernier
wheras the TMU's resolution contributes to the other lsb (potentialey 3 lsb's total)

The T0 rate may have to be slowed to allow for the timing slop between the DSQ's T0 and the channel to channel
slot to slot timing difference. Again the measurements are relative not absolute so AC_Cal does not have to activated
But You do not want the T0 edge and the Channel edge to ever pass each other










