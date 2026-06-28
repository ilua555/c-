module;
#include "include/MinHook.h"
export module hooks;
import open_gl;

export class c_hooks {
	c_hooks() = default;
	c_hooks(const c_hooks&) = delete;
	c_hooks& operator=(const c_hooks&) = delete;

public:
	static auto init() -> c_hooks* {
		static c_hooks initialization;
		return &initialization;
	}

	auto opengl_hook(HMODULE openg_gl_dll) -> bool {
		uintptr_t target_address = (uintptr_t)openg_gl_dll + 0x40630;
		if (MH_CreateHook((LPVOID)target_address, (LPVOID)&hook, (LPVOID*)&original_opengl) == MH_OK) {
			MH_EnableHook((LPVOID)target_address);
			return true;
		}
		return false;
	}
};