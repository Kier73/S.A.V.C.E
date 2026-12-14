# SAVCE x PIX Consolidation Gate 1 -- libsavce_core + dual_auditor_v5 Makefile
# 4-ISA Zero-Float C11 Build (x86_64 SHA-NI, x86_64 Portable, aarch64, riscv64, wasm32)

CC_X86     := gcc
CC_AARCH64 := aarch64-linux-gnu-gcc
CC_RISCV64 := riscv64-linux-gnu-gcc
CC_WASM    := clang --target=wasm32
AR_X86     := ar
AR_AARCH64 := aarch64-linux-gnu-ar
AR_RISCV64 := riscv64-linux-gnu-ar
WASM_LD    := wasm-ld

CFLAGS_COMMON   := -O2 -std=c11 -Wall -Wextra -Werror -Iinclude -fno-tree-vectorize -fno-tree-slp-vectorize
CFLAGS_X86_ZF   := $(CFLAGS_COMMON) -mno-sse -mno-sse2 -mno-mmx -mno-avx -msoft-float
CFLAGS_SHANI    := $(CFLAGS_COMMON) -msse4.1 -msha -mno-avx
CFLAGS_AARCH64  := $(CFLAGS_COMMON) -mgeneral-regs-only
CFLAGS_RISCV64  := $(CFLAGS_COMMON)
CFLAGS_WASM     := -O2 -std=c11 -Wall -Wextra -Werror -Iinclude -ffreestanding -fno-builtin -nostdlib

.PHONY: all clean

all: \
	lib/libsavce_core_x86_64_shani.a \
	lib/libsavce_core_x86_64_portable.a \
	lib/libsavce_core.a \
	lib/libsavce_core_aarch64.a \
	lib/libsavce_core_riscv64.a \
	build/savce_core_wasm32.o \
	bin/dual_auditor_v5 \
	build/gen_wal_fixtures \
	build/test_parity_x86_64_shani \
	build/test_parity_x86_64_portable \
	build/test_parity_aarch64 \
	build/test_parity_riscv64 \
	build/wasm_parity_test.wasm \
	build/test_v2_bridge

# --- x86_64 objects ---
build/savce_sha256_shani.o: src/savce_sha256_shani.c include/savce_sha256.h
	$(CC_X86) $(CFLAGS_SHANI) -c $< -o $@

build/savce_sha256_portable_x86.o: src/savce_sha256_portable.c include/savce_sha256.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/savce_ground_abi_x86.o: src/savce_ground_abi.c include/savce_ground_abi.h include/savce_sha256.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/savce_wal_v2_x86.o: src/savce_wal_v2.c include/savce_wal_v2.h include/savce_sha256.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

lib/libsavce_core_x86_64_shani.a: build/savce_sha256_shani.o build/savce_ground_abi_x86.o build/savce_wal_v2_x86.o
	rm -f $@ && $(AR_X86) rcs $@ $^

lib/libsavce_core_x86_64_portable.a: build/savce_sha256_portable_x86.o build/savce_ground_abi_x86.o build/savce_wal_v2_x86.o
	rm -f $@ && $(AR_X86) rcs $@ $^

lib/libsavce_core.a: lib/libsavce_core_x86_64_shani.a
	cp $< $@

# --- aarch64 objects ---
build/savce_sha256_portable_aarch64.o: src/savce_sha256_portable.c include/savce_sha256.h
	$(CC_AARCH64) $(CFLAGS_AARCH64) -c $< -o $@

build/savce_ground_abi_aarch64.o: src/savce_ground_abi.c include/savce_ground_abi.h include/savce_sha256.h
	$(CC_AARCH64) $(CFLAGS_AARCH64) -c $< -o $@

build/savce_wal_v2_aarch64.o: src/savce_wal_v2.c include/savce_wal_v2.h include/savce_sha256.h
	$(CC_AARCH64) $(CFLAGS_AARCH64) -c $< -o $@

lib/libsavce_core_aarch64.a: build/savce_sha256_portable_aarch64.o build/savce_ground_abi_aarch64.o build/savce_wal_v2_aarch64.o
	rm -f $@ && $(AR_AARCH64) rcs $@ $^

# --- riscv64 objects ---
build/savce_sha256_portable_riscv64.o: src/savce_sha256_portable.c include/savce_sha256.h
	$(CC_RISCV64) $(CFLAGS_RISCV64) -c $< -o $@

build/savce_ground_abi_riscv64.o: src/savce_ground_abi.c include/savce_ground_abi.h include/savce_sha256.h
	$(CC_RISCV64) $(CFLAGS_RISCV64) -c $< -o $@

build/savce_wal_v2_riscv64.o: src/savce_wal_v2.c include/savce_wal_v2.h include/savce_sha256.h
	$(CC_RISCV64) $(CFLAGS_RISCV64) -c $< -o $@

lib/libsavce_core_riscv64.a: build/savce_sha256_portable_riscv64.o build/savce_ground_abi_riscv64.o build/savce_wal_v2_riscv64.o
	rm -f $@ && $(AR_RISCV64) rcs $@ $^

# --- wasm32 objects (zero-import -nostdlib) ---
build/savce_sha256_portable_wasm32.o: src/savce_sha256_portable.c include/savce_sha256.h
	$(CC_WASM) $(CFLAGS_WASM) -c $< -o $@

build/savce_ground_abi_wasm32.o: src/savce_ground_abi.c include/savce_ground_abi.h include/savce_sha256.h
	$(CC_WASM) $(CFLAGS_WASM) -c $< -o $@

build/savce_wal_v2_wasm32.o: src/savce_wal_v2.c include/savce_wal_v2.h include/savce_sha256.h
	$(CC_WASM) $(CFLAGS_WASM) -c $< -o $@

build/savce_core_wasm32.o: build/savce_sha256_portable_wasm32.o build/savce_ground_abi_wasm32.o build/savce_wal_v2_wasm32.o
	$(WASM_LD) -r $^ -o $@

build/wasm_parity_entry.o: tests/wasm_parity_entry.c include/savce_ground_abi.h include/savce_sha256.h include/savce_wal_v2.h
	$(CC_WASM) $(CFLAGS_WASM) -c $< -o $@

build/wasm_parity_test.wasm: build/wasm_parity_entry.o build/savce_core_wasm32.o
	$(WASM_LD) --no-entry --export=savce_wasm_run_parity $^ -o $@

# --- dual_auditor_v5 ---
build/dual_auditor_v5.o: src/dual_auditor_v5.c include/savce_wal_v2.h include/savce_sha256.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

bin/dual_auditor_v5: build/dual_auditor_v5.o lib/libsavce_core.a
	$(CC_X86) -o $@ build/dual_auditor_v5.o lib/libsavce_core.a

# --- tests & fixture generator ---
build/gen_wal_fixtures: tests/gen_wal_fixtures.c lib/libsavce_core.a
	$(CC_X86) $(CFLAGS_X86_ZF) -o $@ tests/gen_wal_fixtures.c lib/libsavce_core.a

build/test_parity_x86_64_shani: tests/test_core_parity.c lib/libsavce_core_x86_64_shani.a
	$(CC_X86) $(CFLAGS_X86_ZF) -o $@ tests/test_core_parity.c lib/libsavce_core_x86_64_shani.a

build/test_parity_x86_64_portable: tests/test_core_parity.c lib/libsavce_core_x86_64_portable.a
	$(CC_X86) $(CFLAGS_X86_ZF) -o $@ tests/test_core_parity.c lib/libsavce_core_x86_64_portable.a

build/test_parity_aarch64: tests/test_core_parity.c lib/libsavce_core_aarch64.a
	$(CC_AARCH64) $(CFLAGS_AARCH64) -static -o $@ tests/test_core_parity.c lib/libsavce_core_aarch64.a

build/test_parity_riscv64: tests/test_core_parity.c lib/libsavce_core_riscv64.a
	$(CC_RISCV64) $(CFLAGS_RISCV64) -static -o $@ tests/test_core_parity.c lib/libsavce_core_riscv64.a

# --- SAVCE v2 unified 4-library + bridge target ---
build/eg2_runtime_x86.o: src/eg2_runtime.c include/eg2_runtime.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/vipc_transport_x86.o: src/vipc_transport.c include/vipc_transport.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/vlk_compactor_x86.o: src/vlk_compactor.c include/vlk_compactor.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/istar_holonomy_x86.o: src/istar_holonomy.c include/istar_holonomy.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/savce_v2_bridge_x86.o: src/savce_v2_bridge.c include/savce_v2_bridge.h
	$(CC_X86) $(CFLAGS_X86_ZF) -c $< -o $@

build/test_v2_bridge: tests/test_v2_bridge.c build/eg2_runtime_x86.o build/vipc_transport_x86.o build/vlk_compactor_x86.o build/istar_holonomy_x86.o build/savce_v2_bridge_x86.o lib/libsavce_core_x86_64_portable.a
	$(CC_X86) $(CFLAGS_X86_ZF) -o $@ $^

clean:
	rm -f build/*.o build/*.wasm build/test_parity_* build/gen_wal_fixtures build/test_v2_bridge lib/*.a bin/dual_auditor_v5
