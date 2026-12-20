#include "pch.h"


void DebugConsole::AllocateConsole()
{
    Log = (Proto_printf)(Memory::GetExport((DWORD64)Memory::ModuleBase(_("msvcrt.dll")), _("printf")));
    freopen1 = (Proto_freopen)(Memory::GetExport((DWORD64)Memory::ModuleBase(_("msvcrt.dll")), _("freopen")));
    iob_func = (Proto_iob_func)(Memory::GetExport((DWORD64)Memory::ModuleBase(_("msvcrt.dll")), _("__iob_func")));

    AllocConsole();

    FILEEE* _stdout = stdout1;
    freopen1(_("CONOUT$"), _("w"), _stdout);
}