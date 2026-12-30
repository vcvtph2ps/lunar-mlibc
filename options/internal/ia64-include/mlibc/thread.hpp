#pragma once

#include <stdint.h>

namespace mlibc {

inline void *get_tp() {
	void *ptr;
	asm volatile ("mov %0 = r13" : "=r"(ptr));
	return ptr;
}

inline uintptr_t get_sp() {
	uintptr_t sp;
	asm volatile ("mov %0 = r12" : "=r"(sp));
	return sp;
}

} // namespace mlibc
