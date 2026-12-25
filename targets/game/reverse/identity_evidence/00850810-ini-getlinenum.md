# 0x00850810 is INI::getLineNum

Established from BFME 1: the 16-byte body reads the index at receiver+0x0C and
returns Gen_009CBC90::bfmeAt (0x009CBC90) of the member at receiver+0x834. INI
keeps its line table at +0x834 (INIDestructorThunk.cpp, INIPrepFile.cpp). The
matched CommandSet::parseCommandButton (0x0049C7C0) calls it on its INI
argument to fill the line number of a parse error beside INI::getFilename, and
symbols.csv already pinned ?getLineNum@INI@@QBEHXZ here from that call.

Carried from Zero Hour: the accessor's name (INI::getLineNum, const, Int).
The previous row name BfmeThingBCF::bfmeGoBCF was a conversion placeholder.
