#include <Windows.h>
#include <cstdint>
#include "read_combos.h"
#include "resource.h"

const uint8_t* read_combos_file()
{
	HRSRC res = FindResource(nullptr, MAKEINTRESOURCE(COMBOCODES_BIN), RT_RCDATA);
	if (!res) return nullptr;
	HGLOBAL hData = LoadResource(nullptr, res);
	if (hData) return static_cast<const uint8_t*>(LockResource(hData));
	else return nullptr;
}