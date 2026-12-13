# Virtual Layer Time-State VM Generation Guide

A drop-in replacement for **Part 3: Virtual Machine Generation Specification**
of the *Master Specification: Code Generation & VM Generation Guide*.

It keeps the gVisor empirical boundary matrix intact and retains the
userspace-instruction-set-emulation framing (there is no `/dev/kvm`), but it
reconceives the generated VM as a **Virtual Layer Time-State Structure** rather
than a bare `switch(opcode)` loop. The pages after this one (Part 4
optimization-multiplier summary) still apply unchanged.

---

## 3.0  Reconception: a VM tick is already a Time-State generation

A userspace instruction-set emulator is, at every tick, a Time-State machine:

- **State `S`** — `(registers, instruction pointer, memory, flags)`, the *full*
  observable state at that tick.
- **Time `t`** — the emulator's cycle/step counter (or "instruction retired").
- **Law `L`** — the decode-and-execute transition `S(t+1) = L(S(t))`, i.e. the
  `vm_step` body.

Every tick is therefore a *generation*. Turning a VM into a **Virtual Layer
Time-State Structure** means making three properties explicit and, where the
math allows, cheap:

1. **Self-print / serializability.** Each tick can render `S` as source text,
   so the VM is a quine over its own state — replayable, auditable, and free of
   hidden state. (Already demonstrated in-repo: `R8 RISCVirtualMachineSpec`
   and `A6 VirtualMachineTSQSpec` run a VM as a self-printing chain.)
2. **Coordinate-ability (the Virtual Ground).** A coordinate `t` maps to state
   `S(t)`. The founding thesis applies verbatim:

   > **A Virtual Ground exists iff state-at-coordinate is computable faster
   > than iterating `t` steps.**

   Most VMs fail this for their *full* 64 KB state. They pass it for a small
   *observable* sub-state — and that is where the structure earns its keep.
3. **Layering.** Complex emulations stack Virtual Grounds (emulation ⊃ guest
   program ⊃ guest's own sub-emulations). Navigation composes **across** layers:
   jump each ground in closed form, trace only the tape portions.

---

## 3.1  Time-State serialization (self-printing snapshot)

Add a snapshot hook to the VM so every tick can produce the next generation's
source. Do the heavy rendering in the kernel (Rule II — single FFI boundary), not
in a Python loop.

```c
// Kernel: render current VM state into a caller-provided buffer as source text
size_t vm_render(const MicroVM* vm, char* out, size_t cap) {
    // out = "STATE = {'regs': [..], 'ip': .., 'mem': <hash-or-chunk>}\nBODY = ...\n"
    size_t n = 0;
    n += snprintf(out + n, cap - n,
        "STATE = {'ip':%u,'regs':[%u,%u,%u,%u]," \
        "'mem':%s}\nBODY = %s\n",
        vm->eip, vm->eax, vm->ebx, vm->ecx, vm->edx,
        _render_mem(vm), _render_body());
    return n;
}
```

Rules I, IV keep the snapshot zero-copy: `mmap` the disk/pipe buffer, cast
`ctypes` pointers over it (heap floor stays < 9 KB regardless of RAM size), and
hand the kernel a `memoryview`/C pointer rather than slicing byte objects. The
Python driver is unchanged in shape from the guide's `MicroVMStruct` example,
plus one call to `vm_render` per tick before `vm_run` advances the clock.

---

## 3.2  Coordinate & layer structure

Do **not** use the raw 64 KB snapshot as the navigation coordinate — it is a
tape. Instead classify the *observable* sub-state:

- **Observable coordinate** `o(t)`: the minimal projection of `S(t)` that a
  consumer actually reads (e.g. accumulator `R0`, a checksum, an index). This is
  the candidate ground.
- **Layer index**: the coordinate of a guest machine is the *frame count of the
  enclosing emulation*. A nested VM is a layer inside a layer.

---

## 3.3  Law recovery: turn the raw trace into a ground or a tape

For a *fixed* guest kernel, sample a short window of the observable coordinate
and attempt to recover a low-order law (mirrors the in-repo discretizer /
`berlekamp_massey`). The synthesized law, not the instruction text, is what
survives as the Virtual Ground.

```c
/* Recover affine law x_{t+1} = (a x_t + c) mod M over an observed window.
   n = window + held-out tail. Returns 1 (ground) iff residual density == 0. */
int synth_affine_ground(const uint64_t* s, size_t n, uint64_t M,
                        uint64_t* a_out, uint64_t* c_out) {
    uint64_t dx1 = (s[1] - s[0]) % M, dx2 = (s[2] - s[1]) % M;
    if (!dx1 || gcd(dx1, M) != 1) return 0;         // constant / non-invertible
    uint64_t a = modmul(dx2, inv(dx1, M), M);        // a = dx2 * dx1^-1
    uint64_t c = submod(s[1], modmul(a, s[0], M), M);
    uint64_t x = s[0], err = 0;
    for (size_t i = 0; i < n; i++) {
        if (x != s[i]) err++;
        x = modmul(a, x, M) + c; x %= M;
    }
    if (err) { *a_out = 0; *c_out = 0; return 0; }   // density>0 -> TAPE
    *a_out = a; *c_out = c; return 1;                // GROUND
}
```

Classification rule (hard boundary, not a heuristic):

| observable recurrence over the window | verdict | cost |
| :--- | :--- | :--- |
| linear/affine over a machine word | **GROUND** | `O(log t)` navigate, `O(√M)` inverse |
| GF(2) shift/LFSR micro-op | **GROUND** | `O(w^3 log k)` register jump |
| residual density `> 0` after recovery | **TAPE** | trace only — the honest answer |

A non-zero residual is not a failure to try harder: it *is* the finding that the
VM kernel is not a Virtual Ground at this layer. Refuse navigation (return
"tape"), exactly as the local emitter emits a terminal report rather than a
crashing or fake quine.

---

## 3.4  Navigation and the wall

Given a recovered ground `(a, c, M, S0)`:

```c
uint64_t geom_sum(uint64_t a, uint64_t t, uint64_t M){  /* O(log t), any gcd */ }
uint64_t navigate(uint64_t a, uint64_t c, uint64_t M, uint64_t S0, uint64_t t){
    return (modpow(a, t, M) * S0 + modmul(c, geom_sum(a, t, M), M)) % M;
}
```

- **`navigate(t)`** — closed-form, `O(log t)`, no instruction replay. This is the
  Virtual Layer Time-State payoff for the kernel.
- **`find_coordinate(target)`** — **baby-step giant-step `O(√M)`**; the inverse
  is a search corridor, the forward is closed-form. The same forward/backward
  asymmetry that defines the wall on the host, now reproduced *inside* the VM.

Do not ship a `find_*` that claims `O(1)`: it does not exist for the general
case, and asserting it is the exact failure mode the boundary matrix exists to
prevent.

---

## 3.5  Composition: more complex Emulations

A complex program is a **tree of layers**; each node is either:

- **GROUND** — compressed to `(law, S0)` (in-repo: `geom_sum_mod`,
  `lcg_navigate`, `lfsr_jump`, `find_coordinate_lcg/int`). State becomes `O(1)`,
  time becomes `O(log t)`.
- **TAPE** — kept as the raw traced stream (branchy, memory-coupled, or
  data-dependent kernels).

To move through the emulation, **jump the grounds, trace only the tapes**, and
let each layer's coordinate be the enclosing layer's frame index. This is what
turns "a VM" into a *Virtual Layer Time-State structure of more complex
emulations*: the machine navigates its own sub-machines. Every layer that cannot
be grounded stays an honest, explicit tape — nothing is hidden.

---

## 3.6  Boundary matrix for VM kernels

| guest-kernel class | recoverable law | navigate | find | verdict |
| :--- | :--- | :--- | :--- | :--- |
| affine accumulator / counter | `(a, c, M)` | `O(log t)` | BSGS `O(√M)` | **GROUND** |
| LFSR / shift-register micro-op | GF(2) transition | `O(w^3 log k)` | BSGS/discrete-log `O(√n)` | **GROUND** |
| general linear recurrence over bits | `berlekamp_massey` | cell `O(log t)` | — | **GROUND** |
| branchy / control-flow / memory-coupled kernel | none (residual `>0`) | none | none | **TAPE** |

---

## Anchors already verifiable in-repo

- `test_rigorous_unbound.py` `R8 RISCVirtualMachineSpec` — register VM executing
  `6!` as a self-printing chain; exercises the "VM as TSQ" serialization half.
- `test_advanced_theory.py` `A6 VirtualMachineTSQSpec` — step-by-step bytecode VM
  as a chain; the generic interpreter form of 3.1.
- `Logic Compiler/vl_common.py` — `geom_sum_mod`, `lcg_navigate`, `lfsr_jump`,
  `find_coordinate_lcg/int`, `berlekamp_massey`; the recovered-law primitives of
  3.3–3.5.
- `Logic Compiler/vl_sc-tape.py` `navigate_step` / `find_coordinate` — the
  ground-vs-tape refuser and the wall (3.4).