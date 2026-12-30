#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

namespace {

using u128 = unsigned __int128;

constexpr size_t num_locks = 64;
alignas(8) uint32_t atomic_locks[num_locks];

inline uint32_t *lock_for(const volatile void *ptr) {
	uintptr_t x = reinterpret_cast<uintptr_t>(ptr);
	x = (x >> 4) ^ (x >> 10) ^ (x >> 16);
	return &atomic_locks[x & (num_locks - 1)];
}

inline void raw_lock(uint32_t *lock) {
	uint32_t old;
	do {
		asm volatile("xchg4 %0 = [%1], %2\n\t;;"
				: "=r"(old)
				: "r"(lock), "r"(uint32_t(1))
				: "memory");
	} while (old != 0);
}

inline void raw_unlock(uint32_t *lock) {
	asm volatile("mf\n\t;;\n\tst4 [%0] = r0\n\t;;"
			:: "r"(lock)
			: "memory");
}

template<typename T>
inline T raw_load(const volatile void *ptr) {
	T value;
	auto *dst = reinterpret_cast<unsigned char *>(&value);
	auto *src = static_cast<const volatile unsigned char *>(ptr);
	for(size_t i = 0; i < sizeof(T); ++i)
		dst[i] = src[i];
	return value;
}

template<typename T>
inline void raw_store(volatile void *ptr, T value) {
	auto *dst = static_cast<volatile unsigned char *>(ptr);
	auto *src = reinterpret_cast<const unsigned char *>(&value);
	for(size_t i = 0; i < sizeof(T); ++i)
		dst[i] = src[i];
}

template<typename T>
inline T atomic_load(const volatile void *ptr) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	T value = raw_load<T>(ptr);
	raw_unlock(lock);
	return value;
}

template<typename T>
inline void atomic_store(volatile void *ptr, T value) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	raw_store<T>(ptr, value);
	raw_unlock(lock);
}

template<typename T>
inline T atomic_exchange(volatile void *ptr, T value) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	T old = raw_load<T>(ptr);
	raw_store<T>(ptr, value);
	raw_unlock(lock);
	return old;
}

template<typename T>
inline bool atomic_compare_exchange(volatile void *ptr, void *expected, T desired) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	T old = raw_load<T>(ptr);
	T exp = raw_load<T>(expected);
	bool result = old == exp;
	if(result) {
		raw_store<T>(ptr, desired);
	}else{
		raw_store<T>(expected, old);
	}
	raw_unlock(lock);
	return result;
}

template<typename T, typename Op>
inline T atomic_fetch(volatile void *ptr, T value, Op op) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	T old = raw_load<T>(ptr);
	T next = op(old, value);
	raw_store<T>(ptr, next);
	raw_unlock(lock);
	return old;
}

template<typename T, typename Op>
inline T atomic_fetch_apply(volatile void *ptr, T value, Op op) {
	auto *lock = lock_for(ptr);
	raw_lock(lock);
	T old = raw_load<T>(ptr);
	T next = op(old, value);
	raw_store<T>(ptr, next);
	raw_unlock(lock);
	return next;
}

template<typename T>
inline bool atomic_test_and_set(volatile void *ptr) {
	volatile uint8_t *byte = static_cast<volatile uint8_t *>(ptr);
	return atomic_exchange<uint8_t>(byte, 1) != 0;
}

struct Add { template<typename T> T operator()(T a, T b) const { return a + b; } };
struct Sub { template<typename T> T operator()(T a, T b) const { return a - b; } };
struct And { template<typename T> T operator()(T a, T b) const { return a & b; } };
struct Or  { template<typename T> T operator()(T a, T b) const { return a | b; } };
struct Xor { template<typename T> T operator()(T a, T b) const { return a ^ b; } };
struct Nand { template<typename T> T operator()(T a, T b) const { return ~(a & b); } };

} // namespace

#define MLIBC_ATOMIC_DEFS(N, T) \
	T mlibc_atomic_load_##N(const volatile void *ptr, int model) asm("__atomic_load_" #N); \
	void mlibc_atomic_store_##N(volatile void *ptr, T value, int model) asm("__atomic_store_" #N); \
	T mlibc_atomic_exchange_##N(volatile void *ptr, T value, int model) asm("__atomic_exchange_" #N); \
	bool mlibc_atomic_compare_exchange_##N(volatile void *ptr, void *expected, T desired, int success_model, int failure_model) asm("__atomic_compare_exchange_" #N); \
	bool mlibc_atomic_test_and_set_##N(volatile void *ptr, int model) asm("__atomic_test_and_set_" #N); \
	T mlibc_atomic_fetch_add_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_add_" #N); \
	T mlibc_atomic_fetch_sub_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_sub_" #N); \
	T mlibc_atomic_fetch_and_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_and_" #N); \
	T mlibc_atomic_fetch_xor_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_xor_" #N); \
	T mlibc_atomic_fetch_or_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_or_" #N); \
	T mlibc_atomic_fetch_nand_##N(volatile void *ptr, T value, int model) asm("__atomic_fetch_nand_" #N); \
	T mlibc_atomic_add_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_add_fetch_" #N); \
	T mlibc_atomic_sub_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_sub_fetch_" #N); \
	T mlibc_atomic_and_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_and_fetch_" #N); \
	T mlibc_atomic_xor_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_xor_fetch_" #N); \
	T mlibc_atomic_or_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_or_fetch_" #N); \
	T mlibc_atomic_nand_fetch_##N(volatile void *ptr, T value, int model) asm("__atomic_nand_fetch_" #N); \
	\
	T mlibc_atomic_load_##N(const volatile void *ptr, int model [[maybe_unused]]) { \
		return atomic_load<T>(ptr); \
	} \
	void mlibc_atomic_store_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		atomic_store<T>(ptr, value); \
	} \
	T mlibc_atomic_exchange_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_exchange<T>(ptr, value); \
	} \
	bool mlibc_atomic_compare_exchange_##N(volatile void *ptr, void *expected, T desired, \
			int success_model [[maybe_unused]], int failure_model [[maybe_unused]]) { \
		return atomic_compare_exchange<T>(ptr, expected, desired); \
	} \
	bool mlibc_atomic_test_and_set_##N(volatile void *ptr, int model [[maybe_unused]]) { \
		return atomic_test_and_set<T>(ptr); \
	} \
	T mlibc_atomic_fetch_add_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, Add{}); \
	} \
	T mlibc_atomic_fetch_sub_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, Sub{}); \
	} \
	T mlibc_atomic_fetch_and_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, And{}); \
	} \
	T mlibc_atomic_fetch_xor_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, Xor{}); \
	} \
	T mlibc_atomic_fetch_or_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, Or{}); \
	} \
	T mlibc_atomic_fetch_nand_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch<T>(ptr, value, Nand{}); \
	} \
	T mlibc_atomic_add_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, Add{}); \
	} \
	T mlibc_atomic_sub_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, Sub{}); \
	} \
	T mlibc_atomic_and_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, And{}); \
	} \
	T mlibc_atomic_xor_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, Xor{}); \
	} \
	T mlibc_atomic_or_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, Or{}); \
	} \
	T mlibc_atomic_nand_fetch_##N(volatile void *ptr, T value, int model [[maybe_unused]]) { \
		return atomic_fetch_apply<T>(ptr, value, Nand{}); \
	}

extern "C" {
MLIBC_ATOMIC_DEFS(1, uint8_t)
MLIBC_ATOMIC_DEFS(2, uint16_t)
MLIBC_ATOMIC_DEFS(4, uint32_t)
MLIBC_ATOMIC_DEFS(8, uint64_t)
MLIBC_ATOMIC_DEFS(16, u128)

void mlibc_atomic_thread_fence(int) asm("__atomic_thread_fence");
void mlibc_atomic_signal_fence(int) asm("__atomic_signal_fence");

void mlibc_atomic_thread_fence(int) {
	asm volatile("mf\n\t;;" ::: "memory");
}

void mlibc_atomic_signal_fence(int) {
	asm volatile("" ::: "memory");
}
}
