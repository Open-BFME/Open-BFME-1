// Retail 0x00890EE0 (35 bytes): the console control handler that the
// DebugIOCon constructor passes to SetConsoleCtrlHandler.
#pragma optimize("y", off)

// ?bfmeIsBasic@@YGHH@Z
int __stdcall bfmeIsBasic(int kind)
{
	if (kind == 0 || kind == 1 || kind == 2)
		return 1;

	return 0;
}
