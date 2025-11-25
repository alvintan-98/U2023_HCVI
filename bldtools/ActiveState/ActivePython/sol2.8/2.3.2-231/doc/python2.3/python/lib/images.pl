# LaTeX2HTML 2002 (1.62)
# Associate images original text with physical files.


$key = q/pi;MSF=1.6;AAT/;
$cached_env_img{$key} = q|<IMG
 WIDTH="14" HEIGHT="15" ALIGN="BOTTOM" BORDER="0"
 SRC="|."$dir".q|img3.gif"
 ALT="$\pi$">|; 

$key = q/backslash;MSF=1.6;AAT/;
$cached_env_img{$key} = q|<IMG
 WIDTH="12" HEIGHT="31" ALIGN="MIDDLE" BORDER="0"
 SRC="|."$dir".q|img1.gif"
 ALT="$\backslash$">|; 

$key = q/{displaymath}catcode`_=8sqrt{frac{sum{{S_{i}}^{2}}}{n}}{displaymath};MSF=1.6;AAT/;
$cached_env_img{$key} = q|<IMG
 WIDTH="60" HEIGHT="55" BORDER="0"
 SRC="|."$dir".q|img2.gif"
 ALT="\begin{displaymath}
\catcode\lq _=8
\sqrt{\frac{\sum{{S_{i}}^{2}}}{n}}
\end{displaymath}">|; 

1;

