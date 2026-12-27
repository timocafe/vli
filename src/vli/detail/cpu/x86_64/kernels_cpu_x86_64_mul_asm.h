#ifndef KERNELS_CPU_X86_64_MUL_ASM_H
#define KERNELS_CPU_X86_64_MUL_ASM_H

#include <cstddef>
#include <cstdint>

namespace vli {
namespace detail {

#if defined(__x86_64__) || defined(_M_X64)

inline void mul_x86_64_128(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "movq (%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "movq %%rax, %%r8\n\t"
      "movq %%rdx, %%r9\n\t"
      "xorq %%r10, %%r10\n\t"
      "xorq %%r11, %%r11\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "movq 8(%%rdi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 1f\n\t"
      "jmp 2f\n\t"
      "1:\n\t"
      "subq (%%rsi), %%r10\n\t"
      "sbbq 8(%%rsi), %%r11\n\t"
      "2:\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 3f\n\t"
      "jmp 4f\n\t"
      "3:\n\t"
      "subq (%%rdi), %%r10\n\t"
      "sbbq 8(%%rdi), %%r11\n\t"
      "4:\n\t"
      "movq %%r8, (%%rdi)\n\t"
      "movq %%r9, 8(%%rdi)\n\t"
      :
      : "D"(x), "S"(y)
      : "rax", "rdx", "r8", "r9", "r10", "r11", "memory", "cc");
}

inline void mul_x86_64_192(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "movq (%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "movq %%rax, %%r8\n\t"
      "movq %%rdx, %%r9\n\t"
      "xorq %%r10, %%r10\n\t"
      "xorq %%r11, %%r11\n\t"
      "xorq %%r12, %%r12\n\t"
      "xorq %%r13, %%r13\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r12\n\t"
      "adcq %%rdx, %%r13\n\t"
      "movq 16(%%rdi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 1f\n\t"
      "jmp 2f\n\t"
      "1:\n\t"
      "subq (%%rsi), %%r11\n\t"
      "sbbq 8(%%rsi), %%r12\n\t"
      "sbbq 16(%%rsi), %%r13\n\t"
      "2:\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 3f\n\t"
      "jmp 4f\n\t"
      "3:\n\t"
      "subq (%%rdi), %%r11\n\t"
      "sbbq 8(%%rdi), %%r12\n\t"
      "sbbq 16(%%rdi), %%r13\n\t"
      "4:\n\t"
      "movq %%r8, (%%rdi)\n\t"
      "movq %%r9, 8(%%rdi)\n\t"
      "movq %%r10, 16(%%rdi)\n\t"
      :
      : "D"(x), "S"(y)
      : "rax", "rdx", "r8", "r9", "r10", "r11", "r12", "r13", "memory", "cc");
}

inline void mul_x86_64_256(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "movq (%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "movq %%rax, %%r8\n\t"
      "movq %%rdx, %%r9\n\t"
      "xorq %%r10, %%r10\n\t"
      "xorq %%r11, %%r11\n\t"
      "xorq %%r12, %%r12\n\t"
      "xorq %%r13, %%r13\n\t"
      "xorq %%r14, %%r14\n\t"
      "xorq %%r15, %%r15\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 24(%%rsi), %%rax\n\t"
      "mulq (%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r9\n\t"
      "adcq %%rdx, %%r10\n\t"
      "adcq $0, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 24(%%rsi), %%rax\n\t"
      "mulq 8(%%rdi)\n\t"
      "addq %%rax, %%r12\n\t"
      "adcq %%rdx, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r10\n\t"
      "adcq %%rdx, %%r11\n\t"
      "adcq $0, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r12\n\t"
      "adcq %%rdx, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 24(%%rsi), %%rax\n\t"
      "mulq 16(%%rdi)\n\t"
      "addq %%rax, %%r13\n\t"
      "adcq %%rdx, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq (%%rsi), %%rax\n\t"
      "mulq 24(%%rdi)\n\t"
      "addq %%rax, %%r11\n\t"
      "adcq %%rdx, %%r12\n\t"
      "adcq $0, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 8(%%rsi), %%rax\n\t"
      "mulq 24(%%rdi)\n\t"
      "addq %%rax, %%r12\n\t"
      "adcq %%rdx, %%r13\n\t"
      "adcq $0, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 16(%%rsi), %%rax\n\t"
      "mulq 24(%%rdi)\n\t"
      "addq %%rax, %%r13\n\t"
      "adcq %%rdx, %%r14\n\t"
      "adcq $0, %%r15\n\t"
      "movq 24(%%rsi), %%rax\n\t"
      "mulq 24(%%rdi)\n\t"
      "addq %%rax, %%r14\n\t"
      "adcq %%rdx, %%r15\n\t"
      "movq 24(%%rdi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 1f\n\t"
      "jmp 2f\n\t"
      "1:\n\t"
      "subq (%%rsi), %%r12\n\t"
      "sbbq 8(%%rsi), %%r13\n\t"
      "sbbq 16(%%rsi), %%r14\n\t"
      "sbbq 24(%%rsi), %%r15\n\t"
      "2:\n\t"
      "movq 24(%%rsi), %%rax\n\t"
      "testq %%rax, %%rax\n\t"
      "js 3f\n\t"
      "jmp 4f\n\t"
      "3:\n\t"
      "subq (%%rdi), %%r12\n\t"
      "sbbq 8(%%rdi), %%r13\n\t"
      "sbbq 16(%%rdi), %%r14\n\t"
      "sbbq 24(%%rdi), %%r15\n\t"
      "4:\n\t"
      "movq %%r8, (%%rdi)\n\t"
      "movq %%r9, 8(%%rdi)\n\t"
      "movq %%r10, 16(%%rdi)\n\t"
      "movq %%r11, 24(%%rdi)\n\t"
      :
      : "D"(x), "S"(y)
      : "rax", "rdx", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "memory", "cc");
}

// Unroll each product so all 2N accumulator limbs stay in registers; no
// temporary product array or stack spill is needed for the arithmetic.
#define VLI_X86_MADD0(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r8\n\t" "adcq %%rdx, %%r9\n\t" \
  "adcq $0, %%r10\n\t" "adcq $0, %%r11\n\t" \
  "adcq $0, %%r12\n\t" "adcq $0, %%r13\n\t" \
  "adcq $0, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD1(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r9\n\t" "adcq %%rdx, %%r10\n\t" \
  "adcq $0, %%r11\n\t" "adcq $0, %%r12\n\t" \
  "adcq $0, %%r13\n\t" "adcq $0, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD2(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r10\n\t" "adcq %%rdx, %%r11\n\t" \
  "adcq $0, %%r12\n\t" "adcq $0, %%r13\n\t" \
  "adcq $0, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD3(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r11\n\t" "adcq %%rdx, %%r12\n\t" \
  "adcq $0, %%r13\n\t" "adcq $0, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD4(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r12\n\t" "adcq %%rdx, %%r13\n\t" \
  "adcq $0, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD5(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r13\n\t" "adcq %%rdx, %%r14\n\t" "adcq $0, %%r15\n\t"
#define VLI_X86_MADD6(YOFF, ZOFF) \
  "movq " YOFF "(%%rsi), %%rax\n\t" \
  "mulq " ZOFF "(%%rbx)\n\t" \
  "addq %%rax, %%r14\n\t" "adcq %%rdx, %%r15\n\t"

#define VLI_X86_MADD_CLOBBERS \
  "rax", "rbx", "rdx", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15", "memory", "cc"

inline void muladd_x86_64_128(uint64_t* x, uint64_t const* y, uint64_t const* z) {
  __asm__ __volatile__(
      "movq %2, %%rbx\n\t"
      "xorq %%r8, %%r8\n\t" "xorq %%r9, %%r9\n\t"
      "xorq %%r10, %%r10\n\t" "xorq %%r11, %%r11\n\t"
      "xorq %%r12, %%r12\n\t" "xorq %%r13, %%r13\n\t"
      "xorq %%r14, %%r14\n\t" "xorq %%r15, %%r15\n\t"
      VLI_X86_MADD0("0", "0")
      VLI_X86_MADD1("0", "8") VLI_X86_MADD1("8", "0")
      VLI_X86_MADD2("8", "8")
      "btq $63, 8(%%rsi)\n\t" "jnc 1f\n\t"
      "subq (%%rbx), %%r10\n\t" "sbbq 8(%%rbx), %%r11\n\t" "1:\n\t"
      "btq $63, 8(%%rbx)\n\t" "jnc 2f\n\t"
      "subq (%%rsi), %%r10\n\t" "sbbq 8(%%rsi), %%r11\n\t" "2:\n\t"
      "addq (%%rdi), %%r8\n\t" "adcq 8(%%rdi), %%r9\n\t"
      "adcq 16(%%rdi), %%r10\n\t" "adcq 24(%%rdi), %%r11\n\t"
      "movq %%r8, (%%rdi)\n\t" "movq %%r9, 8(%%rdi)\n\t"
      "movq %%r10, 16(%%rdi)\n\t" "movq %%r11, 24(%%rdi)\n\t"
      : : "D"(x), "S"(y), "r"(z) : VLI_X86_MADD_CLOBBERS);
}

inline void muladd_x86_64_192(uint64_t* x, uint64_t const* y, uint64_t const* z) {
  __asm__ __volatile__(
      "movq %2, %%rbx\n\t"
      "xorq %%r8, %%r8\n\t" "xorq %%r9, %%r9\n\t"
      "xorq %%r10, %%r10\n\t" "xorq %%r11, %%r11\n\t"
      "xorq %%r12, %%r12\n\t" "xorq %%r13, %%r13\n\t"
      "xorq %%r14, %%r14\n\t" "xorq %%r15, %%r15\n\t"
      VLI_X86_MADD0("0", "0")
      VLI_X86_MADD1("0", "8") VLI_X86_MADD2("0", "16")
      VLI_X86_MADD1("8", "0") VLI_X86_MADD2("8", "8")
      VLI_X86_MADD3("8", "16")
      VLI_X86_MADD2("16", "0") VLI_X86_MADD3("16", "8")
      VLI_X86_MADD4("16", "16")
      "btq $63, 16(%%rsi)\n\t" "jnc 1f\n\t"
      "subq (%%rbx), %%r11\n\t" "sbbq 8(%%rbx), %%r12\n\t"
      "sbbq 16(%%rbx), %%r13\n\t" "1:\n\t"
      "btq $63, 16(%%rbx)\n\t" "jnc 2f\n\t"
      "subq (%%rsi), %%r11\n\t" "sbbq 8(%%rsi), %%r12\n\t"
      "sbbq 16(%%rsi), %%r13\n\t" "2:\n\t"
      "addq (%%rdi), %%r8\n\t" "adcq 8(%%rdi), %%r9\n\t"
      "adcq 16(%%rdi), %%r10\n\t" "adcq 24(%%rdi), %%r11\n\t"
      "adcq 32(%%rdi), %%r12\n\t" "adcq 40(%%rdi), %%r13\n\t"
      "movq %%r8, (%%rdi)\n\t" "movq %%r9, 8(%%rdi)\n\t"
      "movq %%r10, 16(%%rdi)\n\t" "movq %%r11, 24(%%rdi)\n\t"
      "movq %%r12, 32(%%rdi)\n\t" "movq %%r13, 40(%%rdi)\n\t"
      : : "D"(x), "S"(y), "r"(z) : VLI_X86_MADD_CLOBBERS);
}

    inline void muladd_x86_64_256(uint64_t* x, uint64_t const* y, uint64_t const* z) {
      __asm__ __volatile__(
      "movq %2, %%rbx\n\t"
      "xorq %%r8, %%r8\n\t" "xorq %%r9, %%r9\n\t"
      "xorq %%r10, %%r10\n\t" "xorq %%r11, %%r11\n\t"
      "xorq %%r12, %%r12\n\t" "xorq %%r13, %%r13\n\t"
      "xorq %%r14, %%r14\n\t" "xorq %%r15, %%r15\n\t"
      VLI_X86_MADD0("0", "0")
      VLI_X86_MADD1("0", "8") VLI_X86_MADD2("0", "16") VLI_X86_MADD3("0", "24")
      VLI_X86_MADD1("8", "0") VLI_X86_MADD2("8", "8")
      VLI_X86_MADD3("8", "16") VLI_X86_MADD4("8", "24")
      VLI_X86_MADD2("16", "0") VLI_X86_MADD3("16", "8")
      VLI_X86_MADD4("16", "16") VLI_X86_MADD5("16", "24")
      VLI_X86_MADD3("24", "0") VLI_X86_MADD4("24", "8")
      VLI_X86_MADD5("24", "16") VLI_X86_MADD6("24", "24")
      "btq $63, 24(%%rsi)\n\t" "jnc 1f\n\t"
      "subq (%%rbx), %%r12\n\t" "sbbq 8(%%rbx), %%r13\n\t"
      "sbbq 16(%%rbx), %%r14\n\t" "sbbq 24(%%rbx), %%r15\n\t" "1:\n\t"
      "btq $63, 24(%%rbx)\n\t" "jnc 2f\n\t"
      "subq (%%rsi), %%r12\n\t" "sbbq 8(%%rsi), %%r13\n\t"
      "sbbq 16(%%rsi), %%r14\n\t" "sbbq 24(%%rsi), %%r15\n\t" "2:\n\t"
      "addq (%%rdi), %%r8\n\t" "adcq 8(%%rdi), %%r9\n\t"
      "adcq 16(%%rdi), %%r10\n\t" "adcq 24(%%rdi), %%r11\n\t"
      "adcq 32(%%rdi), %%r12\n\t" "adcq 40(%%rdi), %%r13\n\t"
      "adcq 48(%%rdi), %%r14\n\t" "adcq 56(%%rdi), %%r15\n\t"
      "movq %%r8, (%%rdi)\n\t" "movq %%r9, 8(%%rdi)\n\t"
      "movq %%r10, 16(%%rdi)\n\t" "movq %%r11, 24(%%rdi)\n\t"
      "movq %%r12, 32(%%rdi)\n\t" "movq %%r13, 40(%%rdi)\n\t"
      "movq %%r14, 48(%%rdi)\n\t" "movq %%r15, 56(%%rdi)\n\t"
      : : "D"(x), "S"(y), "r"(z) : VLI_X86_MADD_CLOBBERS);
    }

    #undef VLI_X86_MADD_CLOBBERS
    #undef VLI_X86_MADD0
    #undef VLI_X86_MADD1
    #undef VLI_X86_MADD2
    #undef VLI_X86_MADD3
    #undef VLI_X86_MADD4
    #undef VLI_X86_MADD5
    #undef VLI_X86_MADD6

#endif

}  // namespace detail
}  // namespace vli

#endif
