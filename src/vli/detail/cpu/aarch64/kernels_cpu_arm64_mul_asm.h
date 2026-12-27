#ifndef KERNELS_CPU_ARM64_MUL_ASM_H
#define KERNELS_CPU_ARM64_MUL_ASM_H

#include <cstdint>

namespace vli {
namespace detail {

#if defined(__aarch64__) || defined(_M_ARM64)

#define VLI_ARM64_MUL_POS0(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x8, x8, x16\n\t" \
  "adcs x9, x9, x17\n\t" \
  "adcs x10, x10, xzr\n\t" \
  "adcs x11, x11, xzr\n\t" \
  "adcs x12, x12, xzr\n\t" \
  "adcs x13, x13, xzr\n\t" \
  "adcs x14, x14, xzr\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS1(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x9, x9, x16\n\t" \
  "adcs x10, x10, x17\n\t" \
  "adcs x11, x11, xzr\n\t" \
  "adcs x12, x12, xzr\n\t" \
  "adcs x13, x13, xzr\n\t" \
  "adcs x14, x14, xzr\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS2(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x10, x10, x16\n\t" \
  "adcs x11, x11, x17\n\t" \
  "adcs x12, x12, xzr\n\t" \
  "adcs x13, x13, xzr\n\t" \
  "adcs x14, x14, xzr\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS3(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x11, x11, x16\n\t" \
  "adcs x12, x12, x17\n\t" \
  "adcs x13, x13, xzr\n\t" \
  "adcs x14, x14, xzr\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS4(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x12, x12, x16\n\t" \
  "adcs x13, x13, x17\n\t" \
  "adcs x14, x14, xzr\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS5(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x13, x13, x16\n\t" \
  "adcs x14, x14, x17\n\t" \
  "adcs x15, x15, xzr\n\t"

#define VLI_ARM64_MUL_POS6(lhs, rhs) \
  "mul x16, " lhs ", " rhs "\n\t" \
  "umulh x17, " lhs ", " rhs "\n\t" \
  "adds x14, x14, x16\n\t" \
  "adcs x15, x15, x17\n\t"

inline void mul_arm64_128(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "ldr x24, [%0]\n\t" "ldr x25, [%0, #8]\n\t"
      "ldr x28, [%1]\n\t" "ldr x20, [%1, #8]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t" "mov x11, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28")
      VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS1("x25", "x28")
      VLI_ARM64_MUL_POS2("x25", "x20")
      "tbnz x25, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x10, x10, x28\n\t" "sbcs x11, x11, x20\n\t" "2:\n\t"
      "tbnz x20, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x10, x10, x24\n\t" "sbcs x11, x11, x25\n\t" "4:\n\t"
      "stp x8, x9, [%0]\n\t"
      : : "r"(x), "r"(y)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x16", "x17",
        "x20", "x24", "x25", "x28");
}

inline void mul_arm64_192(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "ldr x24, [%0]\n\t" "ldr x25, [%0, #8]\n\t" "ldr x26, [%0, #16]\n\t"
      "ldr x28, [%1]\n\t" "ldr x20, [%1, #8]\n\t" "ldr x21, [%1, #16]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t"
      "mov x11, xzr\n\t" "mov x12, xzr\n\t" "mov x13, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28") VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS2("x24", "x21") VLI_ARM64_MUL_POS1("x25", "x28")
      VLI_ARM64_MUL_POS2("x25", "x20") VLI_ARM64_MUL_POS3("x25", "x21")
      VLI_ARM64_MUL_POS2("x26", "x28") VLI_ARM64_MUL_POS3("x26", "x20")
      VLI_ARM64_MUL_POS4("x26", "x21")
      "tbnz x26, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x11, x11, x28\n\t" "sbcs x12, x12, x20\n\t" "sbcs x13, x13, x21\n\t" "2:\n\t"
      "tbnz x21, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x11, x11, x24\n\t" "sbcs x12, x12, x25\n\t" "sbcs x13, x13, x26\n\t" "4:\n\t"
      "stp x8, x9, [%0]\n\t" "str x10, [%0, #16]\n\t"
      : : "r"(x), "r"(y)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x12", "x13",
        "x16", "x17", "x20", "x21", "x24", "x25", "x26", "x28");
}

inline void mul_arm64_256(uint64_t* x, uint64_t const* y) {
  __asm__ __volatile__(
      "ldp x24, x25, [%0]\n\t" "ldp x26, x27, [%0, #16]\n\t"
      "ldr x28, [%1]\n\t" "ldr x20, [%1, #8]\n\t"
      "ldr x21, [%1, #16]\n\t" "ldr x23, [%1, #24]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t" "mov x11, xzr\n\t"
      "mov x12, xzr\n\t" "mov x13, xzr\n\t" "mov x14, xzr\n\t" "mov x15, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28") VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS2("x24", "x21") VLI_ARM64_MUL_POS3("x24", "x23")
      VLI_ARM64_MUL_POS1("x25", "x28") VLI_ARM64_MUL_POS2("x25", "x20")
      VLI_ARM64_MUL_POS3("x25", "x21") VLI_ARM64_MUL_POS4("x25", "x23")
      VLI_ARM64_MUL_POS2("x26", "x28") VLI_ARM64_MUL_POS3("x26", "x20")
      VLI_ARM64_MUL_POS4("x26", "x21") VLI_ARM64_MUL_POS5("x26", "x23")
      VLI_ARM64_MUL_POS3("x27", "x28") VLI_ARM64_MUL_POS4("x27", "x20")
      VLI_ARM64_MUL_POS5("x27", "x21") VLI_ARM64_MUL_POS6("x27", "x23")
      "tbnz x27, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x12, x12, x28\n\t" "sbcs x13, x13, x20\n\t"
      "sbcs x14, x14, x21\n\t" "sbcs x15, x15, x23\n\t" "2:\n\t"
      "tbnz x23, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x12, x12, x24\n\t" "sbcs x13, x13, x25\n\t"
      "sbcs x14, x14, x26\n\t" "sbcs x15, x15, x27\n\t" "4:\n\t"
      "stp x8, x9, [%0]\n\t" "stp x10, x11, [%0, #16]\n\t"
      : : "r"(x), "r"(y)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x12", "x13", "x14",
        "x15", "x16", "x17", "x20", "x21", "x23", "x24", "x25", "x26", "x27", "x28");
}

inline void muladd_arm64_128(uint64_t* x, uint64_t const* y, uint64_t const* z) {
  __asm__ __volatile__(
      "ldr x24, [%1]\n\t" "ldr x25, [%1, #8]\n\t"
      "ldr x28, [%2]\n\t" "ldr x20, [%2, #8]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t" "mov x11, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28") VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS1("x25", "x28") VLI_ARM64_MUL_POS2("x25", "x20")
      "tbnz x25, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x10, x10, x28\n\t" "sbcs x11, x11, x20\n\t" "2:\n\t"
      "tbnz x20, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x10, x10, x24\n\t" "sbcs x11, x11, x25\n\t" "4:\n\t"
      "ldr x16, [%0]\n\t" "adds x8, x8, x16\n\t"
      "ldr x16, [%0, #8]\n\t" "adcs x9, x9, x16\n\t"
      "ldr x16, [%0, #16]\n\t" "adcs x10, x10, x16\n\t"
      "ldr x16, [%0, #24]\n\t" "adcs x11, x11, x16\n\t"
      "stp x8, x9, [%0]\n\t" "stp x10, x11, [%0, #16]\n\t"
      : : "r"(x), "r"(y), "r"(z)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x16", "x17",
        "x20", "x24", "x25", "x28");
}

inline void muladd_arm64_192(uint64_t* x, uint64_t const* y, uint64_t const* z) {
  __asm__ __volatile__(
      "ldr x24, [%1]\n\t" "ldr x25, [%1, #8]\n\t" "ldr x26, [%1, #16]\n\t"
      "ldr x28, [%2]\n\t" "ldr x20, [%2, #8]\n\t" "ldr x21, [%2, #16]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t"
      "mov x11, xzr\n\t" "mov x12, xzr\n\t" "mov x13, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28") VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS2("x24", "x21") VLI_ARM64_MUL_POS1("x25", "x28")
      VLI_ARM64_MUL_POS2("x25", "x20") VLI_ARM64_MUL_POS3("x25", "x21")
      VLI_ARM64_MUL_POS2("x26", "x28") VLI_ARM64_MUL_POS3("x26", "x20")
      VLI_ARM64_MUL_POS4("x26", "x21")
      "tbnz x26, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x11, x11, x28\n\t" "sbcs x12, x12, x20\n\t" "sbcs x13, x13, x21\n\t" "2:\n\t"
      "tbnz x21, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x11, x11, x24\n\t" "sbcs x12, x12, x25\n\t" "sbcs x13, x13, x26\n\t" "4:\n\t"
      "ldr x16, [%0]\n\t" "adds x8, x8, x16\n\t"
      "ldr x16, [%0, #8]\n\t" "adcs x9, x9, x16\n\t"
      "ldr x16, [%0, #16]\n\t" "adcs x10, x10, x16\n\t"
      "ldr x16, [%0, #24]\n\t" "adcs x11, x11, x16\n\t"
      "ldr x16, [%0, #32]\n\t" "adcs x12, x12, x16\n\t"
      "ldr x16, [%0, #40]\n\t" "adcs x13, x13, x16\n\t"
      "stp x8, x9, [%0]\n\t" "stp x10, x11, [%0, #16]\n\t" "stp x12, x13, [%0, #32]\n\t"
      : : "r"(x), "r"(y), "r"(z)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x12", "x13",
        "x16", "x17", "x20", "x21", "x24", "x25", "x26", "x28");
}

inline void muladd_arm64_256(uint64_t* x, uint64_t const* y, uint64_t const* z) {
  __asm__ __volatile__(
      "ldp x24, x25, [%1]\n\t" "ldp x26, x27, [%1, #16]\n\t"
      "ldr x28, [%2]\n\t" "ldr x20, [%2, #8]\n\t"
      "ldr x21, [%2, #16]\n\t" "ldr x23, [%2, #24]\n\t"
      "mov x8, xzr\n\t" "mov x9, xzr\n\t" "mov x10, xzr\n\t" "mov x11, xzr\n\t"
      "mov x12, xzr\n\t" "mov x13, xzr\n\t" "mov x14, xzr\n\t" "mov x15, xzr\n\t"
      VLI_ARM64_MUL_POS0("x24", "x28") VLI_ARM64_MUL_POS1("x24", "x20")
      VLI_ARM64_MUL_POS2("x24", "x21") VLI_ARM64_MUL_POS3("x24", "x23")
      VLI_ARM64_MUL_POS1("x25", "x28") VLI_ARM64_MUL_POS2("x25", "x20")
      VLI_ARM64_MUL_POS3("x25", "x21") VLI_ARM64_MUL_POS4("x25", "x23")
      VLI_ARM64_MUL_POS2("x26", "x28") VLI_ARM64_MUL_POS3("x26", "x20")
      VLI_ARM64_MUL_POS4("x26", "x21") VLI_ARM64_MUL_POS5("x26", "x23")
      VLI_ARM64_MUL_POS3("x27", "x28") VLI_ARM64_MUL_POS4("x27", "x20")
      VLI_ARM64_MUL_POS5("x27", "x21") VLI_ARM64_MUL_POS6("x27", "x23")
      "tbnz x27, #63, 1f\n\t" "b 2f\n\t" "1:\n\t"
      "subs x12, x12, x28\n\t" "sbcs x13, x13, x20\n\t"
      "sbcs x14, x14, x21\n\t" "sbcs x15, x15, x23\n\t" "2:\n\t"
      "tbnz x23, #63, 3f\n\t" "b 4f\n\t" "3:\n\t"
      "subs x12, x12, x24\n\t" "sbcs x13, x13, x25\n\t"
      "sbcs x14, x14, x26\n\t" "sbcs x15, x15, x27\n\t" "4:\n\t"
      "ldr x16, [%0]\n\t" "adds x8, x8, x16\n\t"
      "ldr x16, [%0, #8]\n\t" "adcs x9, x9, x16\n\t"
      "ldr x16, [%0, #16]\n\t" "adcs x10, x10, x16\n\t"
      "ldr x16, [%0, #24]\n\t" "adcs x11, x11, x16\n\t"
      "ldr x16, [%0, #32]\n\t" "adcs x12, x12, x16\n\t"
      "ldr x16, [%0, #40]\n\t" "adcs x13, x13, x16\n\t"
      "ldr x16, [%0, #48]\n\t" "adcs x14, x14, x16\n\t"
      "ldr x16, [%0, #56]\n\t" "adcs x15, x15, x16\n\t"
      "stp x8, x9, [%0]\n\t" "stp x10, x11, [%0, #16]\n\t"
      "stp x12, x13, [%0, #32]\n\t" "stp x14, x15, [%0, #48]\n\t"
      : : "r"(x), "r"(y), "r"(z)
      : "memory", "cc", "x8", "x9", "x10", "x11", "x12", "x13", "x14",
        "x15", "x16", "x17", "x20", "x21", "x23", "x24", "x25", "x26", "x27", "x28");
}

#undef VLI_ARM64_MUL_POS0
#undef VLI_ARM64_MUL_POS1
#undef VLI_ARM64_MUL_POS2
#undef VLI_ARM64_MUL_POS3
#undef VLI_ARM64_MUL_POS4
#undef VLI_ARM64_MUL_POS5
#undef VLI_ARM64_MUL_POS6

#endif

}  // namespace detail
}  // namespace vli

#endif
