#include "core/module_loader.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include <string>

void* ModuleLoader::load(const char* module_path)
{
	std::string filename(module_path);

#ifdef _WIN32
	filename += ".dll";
	HMODULE module = LoadLibraryA(filename.c_str());
	return reinterpret_cast<void*>(module);
#else
#if defined(__APPLE__)
	filename += ".dylib";
#else
	filename += ".so";
#endif
	void* handle = dlopen(filename.c_str(), RTLD_LAZY);
	return handle;
#endif
}

void* ModuleLoader::get_symbol(void* lib, const char* symbol_name)
{
	if (!lib) return nullptr;

#ifdef _WIN32
	HMODULE module = reinterpret_cast<HMODULE>(lib);
	return reinterpret_cast<void*>(GetProcAddress(module, symbol_name));
#else
	return dlsym(lib, symbol_name);
#endif
}
