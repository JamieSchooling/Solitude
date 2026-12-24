#pragma once

#include "solitude.h"

class SLTD_API ModuleLoader
{
public:
	static void* load(const char* module_path);
	static void* get_symbol(void* lib, const char* symbol_name);
};