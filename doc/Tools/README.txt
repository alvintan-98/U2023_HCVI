Chapters in the Tools Book Use Conditional Text!

A subset of the chapter files used in the Tools directory are also used
in the CX_Tools book. In order to make this work, cross-references from
chapters used in the CX_Tools book to chapters not in the CX_Tools book
MUST BE MADE CONDITIONAL.

If you change any chapters in the Tools directory, particularly if you
add any cross-references, rebuild the CX_Tools book as well to make sure
you have not broken it.

The following chapters have conditional text:
Tools_Intro.fm  - text added for CX_Tools, page 1 first paragraph.
BinTool.fm      - hidden xref to CaptureTool, page 9
Breakpoint.fm   - text hidden and other text added for CX-Tools, page 4
TestTool.fm     - hidden xref page 22

The conditions "add_to_CX_Tools" and "hide_from_CX_Tools" are defined in
the Tools_cover.fm file, the CX_Tools_cover.fm file, and in the chapters
that use the tags. Other chapters do not define conditional tags.

NB: Import from the Tools_cover.fm file (as happens in every build) will
overwrite the conditional text settings, making them invisible or at
least hard to find. The build also inserts conditional text tags into
all of the chapters, most of which don't use the tags. For this reason,
do not copy files from the book_build directory back up to the Tools
directory, so that conditional text settings will be correctly
preserved.
