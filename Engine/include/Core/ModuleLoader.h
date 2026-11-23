#pragma once

#include "Solitude.h"

class SLTD_API ModuleLoader
{
public:
	static void* Load(const char* modulePath);
	static void* GetSymbol(void* lib, const char* symbolName);
};