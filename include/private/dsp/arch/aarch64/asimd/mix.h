/*
 * Copyright (C) 2026 Linux Studio Plugins Project <https://lsp-plug.in/>
 *           (C) 2026 Vladimir Sadovnikov <sadko4u@gmail.com>
 *
 * This file is part of lsp-dsp-lib
 * Created on: 31 мар. 2020 г.
 *
 * lsp-dsp-lib is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * any later version.
 *
 * lsp-dsp-lib is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with lsp-dsp-lib. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef PRIVATE_DSP_ARCH_AARCH64_ASIMD_MIX_H_
#define PRIVATE_DSP_ARCH_AARCH64_ASIMD_MIX_H_

#ifndef PRIVATE_DSP_ARCH_AARCH64_ASIMD_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_AARCH64_ASIMD_IMPL */

namespace lsp
{
    namespace asimd
    {
        void mix2(float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[a], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("str         q16, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[a]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2)
                :
                : "cc", "memory",
                  "v2", "v3",
                  "v4", "v5", "v6", "v7",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29"
            );
        }

        void mix_copy2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2)
                :
                : "cc", "memory",
                  "v2", "v3",
                  "v4", "v5", "v6", "v7",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29"
            );
        }

        void mix_add2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmla        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q16, [%[dst], #0x00]")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v16.4s}, [%[dst]]")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2)
                :
                : "cc", "memory",
                  "v2", "v3",
                  "v4", "v5", "v6", "v7",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29"
            );
        }

        void mix3(float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[a], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("str         q16, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[a]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3)
                :
                : "cc", "memory",
                  "v3",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30"
            );
        }

        void mix_copy3(float *dst, const float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3)
                :
                : "cc", "memory",
                  "v3",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30"
            );
        }

        void mix_add3(float *dst, const float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmla        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q16, [%[dst], #0x00]")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v16.4s}, [%[dst]]")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3)
                :
                : "cc", "memory",
                  "v3",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30"
            );
        }

        void mix4(float *a, const float *b, const float *c, const float *d,
                float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);
            IF_ARCH_AARCH64(register float temp_k4 __asm__("s3") = k4);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("dup         v31.4s, %[k4].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("ldp         q14, q15, [%[d], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("fmla        v18.4s, v14.4s, v31.4s")
                __ASM_EMIT("fmla        v19.4s, v15.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[a], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("add         %[d], %[d], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                __ASM_EMIT("add         %[d], %[d], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("ldr         q12, [%[d], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("str         q16, [%[a], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                __ASM_EMIT("add         %[d], %[d], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("ld1r        {v12.4s}, [%[d]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[a]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("add         %[d], %[d], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3), [k4] "+w" (temp_k4)
                :
                : "cc", "memory",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v12", "v13", "v14", "v15",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30", "v31"
            );
        }

        void mix_copy4(float *dst, const float *a, const float *b, const float *c, const float *d,
                float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);
            IF_ARCH_AARCH64(register float temp_k4 __asm__("s3") = k4);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("dup         v31.4s, %[k4].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("ldp         q14, q15, [%[d], #0x20]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmul        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmul        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("fmla        v18.4s, v14.4s, v31.4s")
                __ASM_EMIT("fmla        v19.4s, v15.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("add         %[d], %[d], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmul        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                __ASM_EMIT("add         %[d], %[d], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("ldr         q12, [%[d], #0x00]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                __ASM_EMIT("add         %[d], %[d], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("ld1r        {v12.4s}, [%[d]]")
                __ASM_EMIT("fmul        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("add         %[d], %[d], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3), [k4] "+w" (temp_k4)
                :
                : "cc", "memory",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v12", "v13", "v14", "v15",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30", "v31"
            );
        }

        void mix_add4(float *dst, const float *a, const float *b, const float *c, const float *d,
                float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_AARCH64(register float temp_k1 __asm__("s0") = k1);
            IF_ARCH_AARCH64(register float temp_k2 __asm__("s1") = k2);
            IF_ARCH_AARCH64(register float temp_k3 __asm__("s2") = k3);
            IF_ARCH_AARCH64(register float temp_k4 __asm__("s3") = k4);

            ARCH_AARCH64_ASM(
                __ASM_EMIT("dup         v28.4s, %[k1].s[0]")
                __ASM_EMIT("dup         v29.4s, %[k2].s[0]")
                __ASM_EMIT("dup         v30.4s, %[k3].s[0]")
                __ASM_EMIT("dup         v31.4s, %[k4].s[0]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("b.lt        2f")
                // x16 block
                __ASM_EMIT("1:")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q2, q3, [%[a], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q6, q7, [%[b], #0x20]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q10, q11, [%[c], #0x20]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("ldp         q14, q15, [%[d], #0x20]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v18.4s, v2.4s, v28.4s")
                __ASM_EMIT("fmla        v19.4s, v3.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v18.4s, v6.4s, v29.4s")
                __ASM_EMIT("fmla        v19.4s, v7.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v18.4s, v10.4s, v30.4s")
                __ASM_EMIT("fmla        v19.4s, v11.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("fmla        v18.4s, v14.4s, v31.4s")
                __ASM_EMIT("fmla        v19.4s, v15.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("stp         q18, q19, [%[dst], #0x20]")
                __ASM_EMIT("subs        %[count], %[count], #16")
                __ASM_EMIT("add         %[a], %[a], #0x40")
                __ASM_EMIT("add         %[b], %[b], #0x40")
                __ASM_EMIT("add         %[c], %[c], #0x40")
                __ASM_EMIT("add         %[d], %[d], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")
                __ASM_EMIT("b.hs        1b")
                // x8 block
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], %[count], #8")
                __ASM_EMIT("b.lt        4f")
                __ASM_EMIT("ldp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("ldp         q0, q1, [%[a], #0x00]")
                __ASM_EMIT("ldp         q4, q5, [%[b], #0x00]")
                __ASM_EMIT("ldp         q8, q9, [%[c], #0x00]")
                __ASM_EMIT("ldp         q12, q13, [%[d], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v17.4s, v1.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v17.4s, v5.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v17.4s, v9.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("fmla        v17.4s, v13.4s, v31.4s")
                __ASM_EMIT("stp         q16, q17, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #8")
                __ASM_EMIT("add         %[a], %[a], #0x20")
                __ASM_EMIT("add         %[b], %[b], #0x20")
                __ASM_EMIT("add         %[c], %[c], #0x20")
                __ASM_EMIT("add         %[d], %[d], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")
                // x4 block
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], %[count], #4")
                __ASM_EMIT("b.lt        6f")
                __ASM_EMIT("ldr         q16, [%[dst], #0x00]")
                __ASM_EMIT("ldr         q0, [%[a], #0x00]")
                __ASM_EMIT("ldr         q4, [%[b], #0x00]")
                __ASM_EMIT("ldr         q8, [%[c], #0x00]")
                __ASM_EMIT("ldr         q12, [%[d], #0x00]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("str         q16, [%[dst], #0x00]")
                __ASM_EMIT("sub         %[count], %[count], #4")
                __ASM_EMIT("add         %[a], %[a], #0x10")
                __ASM_EMIT("add         %[b], %[b], #0x10")
                __ASM_EMIT("add         %[c], %[c], #0x10")
                __ASM_EMIT("add         %[d], %[d], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")
                // x1 blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], %[count], #3")
                __ASM_EMIT("b.lt        8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("ld1r        {v16.4s}, [%[dst]]")
                __ASM_EMIT("ld1r        {v0.4s}, [%[a]]")
                __ASM_EMIT("ld1r        {v4.4s}, [%[b]]")
                __ASM_EMIT("ld1r        {v8.4s}, [%[c]]")
                __ASM_EMIT("ld1r        {v12.4s}, [%[d]]")
                __ASM_EMIT("fmla        v16.4s, v0.4s, v28.4s")
                __ASM_EMIT("fmla        v16.4s, v4.4s, v29.4s")
                __ASM_EMIT("fmla        v16.4s, v8.4s, v30.4s")
                __ASM_EMIT("fmla        v16.4s, v12.4s, v31.4s")
                __ASM_EMIT("st1         {v16.s}[0], [%[dst]]")
                __ASM_EMIT("subs        %[count], %[count], #1")
                __ASM_EMIT("add         %[a], %[a], #0x04")
                __ASM_EMIT("add         %[b], %[b], #0x04")
                __ASM_EMIT("add         %[c], %[c], #0x04")
                __ASM_EMIT("add         %[d], %[d], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        7b")
                // End
                __ASM_EMIT("8:")

                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+w" (temp_k1), [k2] "+w" (temp_k2), [k3] "+w" (temp_k3), [k4] "+w" (temp_k4)
                :
                : "cc", "memory",
                  "v4", "v5", "v6", "v7",
                  "v8", "v9", "v10", "v11",
                  "v12", "v13", "v14", "v15",
                  "v16", "v17", "v18", "v19",
                  "v28", "v29", "v30", "v31"
            );
        }

        void mix_copyn(float *dst, const float * const * v, const float *k, size_t inputs, size_t samples)
        {
            // For inputs less than 5 it is better to call specific functions
            switch (inputs)
            {
                case 4:
                    dsp::mix_copy4(dst,
                        v[0], v[1], v[2], v[3],
                        k[0], k[1], k[2], k[3],
                        samples);
                    return;
                case 3:
                    dsp::mix_copy3(dst,
                        v[0], v[1], v[2],
                        k[0], k[1], k[2],
                        samples);
                    return;
                case 2:
                    dsp::mix_copy2(dst,
                        v[0], v[1],
                        k[0], k[1],
                        samples);
                    return;
                case 1:
                    dsp::mul_k3(dst, v[0], k[0], samples);
                    return;
                case 0:
                    dsp::fill(dst, 0.0f, samples);
                    return;
                default:
                    break;
            }

            IF_ARCH_AARCH64(
                size_t off;
                size_t i;
                size_t pv, pk, ppv;
            );

            ARCH_AARCH64_ASM(
                __ASM_EMIT("subs        %[samples], %[samples], #32")
                __ASM_EMIT("eor         %[off], %[off], %[off]")
                __ASM_EMIT("b.lo        200f")
                /* 32x blocks */
                __ASM_EMIT("100:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("ldp         q0, q1, [%[ppv], #0x00]")       // v0   = v0
                __ASM_EMIT("ldp         q2, q3, [%[ppv], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[ppv], #0x40]")
                __ASM_EMIT("ldp         q6, q7, [%[ppv], #0x60]")
                __ASM_EMIT("fmul        v0.4s, v0.4s, v31.4s")          // v0   = s = v0*k0
                __ASM_EMIT("fmul        v1.4s, v1.4s, v31.4s")
                __ASM_EMIT("fmul        v2.4s, v2.4s, v31.4s")
                __ASM_EMIT("fmul        v3.4s, v3.4s, v31.4s")
                __ASM_EMIT("fmul        v4.4s, v4.4s, v31.4s")
                __ASM_EMIT("fmul        v5.4s, v5.4s, v31.4s")
                __ASM_EMIT("fmul        v6.4s, v6.4s, v31.4s")
                __ASM_EMIT("fmul        v7.4s, v7.4s, v31.4s")
                __ASM_EMIT("101:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("ldp         q18, q19, [%[ppv], #0x20]")
                    __ASM_EMIT("ldp         q20, q21, [%[ppv], #0x40]")
                    __ASM_EMIT("ldp         q22, q23, [%[ppv], #0x60]")
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("fmla        v2.4s, v18.4s, v31.4s")
                    __ASM_EMIT("fmla        v3.4s, v19.4s, v31.4s")
                    __ASM_EMIT("fmla        v4.4s, v20.4s, v31.4s")
                    __ASM_EMIT("fmla        v5.4s, v21.4s, v31.4s")
                    __ASM_EMIT("fmla        v6.4s, v22.4s, v31.4s")
                    __ASM_EMIT("fmla        v7.4s, v23.4s, v31.4s")
                    __ASM_EMIT("b.hi        101b")
                __ASM_EMIT("subs        %[samples], %[samples], #32")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("stp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("stp         q4, q5, [%[dst], #0x40]")
                __ASM_EMIT("stp         q6, q7, [%[dst], #0x60]")
                __ASM_EMIT("add         %[off], %[off], #0x80")
                __ASM_EMIT("add         %[dst], %[dst], #0x80")
                __ASM_EMIT("b.hs        100b")

                /* 16x blocks */
                __ASM_EMIT("200:")
                __ASM_EMIT("adds        %[samples], %[samples], #16")
                __ASM_EMIT("b.lt        400f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("ldp         q0, q1, [%[ppv], #0x00]")       // v0   = v0
                __ASM_EMIT("ldp         q2, q3, [%[ppv], #0x20]")
                __ASM_EMIT("fmul        v0.4s, v0.4s, v31.4s")          // v0   = s = v0*k0
                __ASM_EMIT("fmul        v1.4s, v1.4s, v31.4s")
                __ASM_EMIT("fmul        v2.4s, v2.4s, v31.4s")
                __ASM_EMIT("fmul        v3.4s, v3.4s, v31.4s")
                __ASM_EMIT("201:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("ldp         q18, q19, [%[ppv], #0x20]")
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("fmla        v2.4s, v18.4s, v31.4s")
                    __ASM_EMIT("fmla        v3.4s, v19.4s, v31.4s")
                    __ASM_EMIT("b.hi        201b")
                __ASM_EMIT("sub         %[samples], %[samples], #16")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("stp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("add         %[off], %[off], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")

                /* 8x blocks */
                __ASM_EMIT("400:")
                __ASM_EMIT("adds        %[samples], %[samples], #8")
                __ASM_EMIT("b.lt        600f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("ldp         q0, q1, [%[ppv], #0x00]")       // v0   = v0
                __ASM_EMIT("fmul        v0.4s, v0.4s, v31.4s")          // v0   = s = v0*k0
                __ASM_EMIT("fmul        v1.4s, v1.4s, v31.4s")
                __ASM_EMIT("401:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("b.hi        401b")
                __ASM_EMIT("sub         %[samples], %[samples], #8")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("add         %[off], %[off], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")

                /* 4x blocks */
                __ASM_EMIT("600:")
                __ASM_EMIT("adds        %[samples], %[samples], #4")
                __ASM_EMIT("b.lt        800f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("ldr         q0, [%[ppv], #0x00]")           // v0   = v0
                __ASM_EMIT("fmul        v0.4s, v0.4s, v31.4s")          // v0   = s = v0*k0
                __ASM_EMIT("601:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldr         q16, [%[ppv], #0x00]")          // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("b.hi        601b")
                __ASM_EMIT("sub         %[samples], %[samples], #4")
                __ASM_EMIT("str         q0, [%[dst], #0x00]")
                __ASM_EMIT("add         %[off], %[off], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")

                /* 1x blocks */
                __ASM_EMIT("800:")
                __ASM_EMIT("adds        %[samples], %[samples], #3")
                __ASM_EMIT("b.lt        1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("ld1r        {v0.4s}, [%[ppv]]")             // v0   = v0
                __ASM_EMIT("fmul        v0.4s, v0.4s, v31.4s")          // v0   = s = v0*k0
                __ASM_EMIT("801:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ld1r        {v16.4s}, [%[ppv]]")            // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("b.hi        801b")
                __ASM_EMIT("subs        %[samples], %[samples], #1")
                __ASM_EMIT("st1         {v0.s}[0], [%[dst]]")
                __ASM_EMIT("add         %[off], %[off], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        900b")

                /* End */
                __ASM_EMIT("1000:")

                : [dst] "+r" (dst), [samples] "+r" (samples),
                  [off] "=&r" (off), [i] "=&r" (i),
                  [pv] "=&r" (pv), [pk] "=&r" (pk), [ppv] "=&r" (ppv)
                : [v] "r" (v), [k] "r" (k),
                  [inputs] "r" (inputs)
                : "cc", "memory",
                  "v0", "v1", "v2", "v3",
                  "v4", "v5", "v6", "v7",
                  "v16", "v17", "v18", "v19",
                  "v20", "v21", "v22", "v23",
                  "v31"
            );
        }

        void mix_addn(float *dst, const float * const * v, const float *k, size_t inputs, size_t samples)
        {
            // For inputs less than 5 it is better to call specific functions
            switch (inputs)
            {
                case 4:
                    dsp::mix_add4(dst,
                        v[0], v[1], v[2], v[3],
                        k[0], k[1], k[2], k[3],
                        samples);
                    return;
                case 3:
                    dsp::mix_add3(dst,
                        v[0], v[1], v[2],
                        k[0], k[1], k[2],
                        samples);
                    return;
                case 2:
                    dsp::mix_add2(dst,
                        v[0], v[1],
                        k[0], k[1],
                        samples);
                    return;
                case 1:
                    dsp::fmadd_k3(dst, v[0], k[0], samples);
                    return;
                case 0:
                    return;
                default:
                    break;
            }

            IF_ARCH_AARCH64(
                size_t off;
                size_t i;
                size_t pv, pk, ppv;
            );

            ARCH_AARCH64_ASM(
                __ASM_EMIT("subs        %[samples], %[samples], #32")
                __ASM_EMIT("eor         %[off], %[off], %[off]")
                __ASM_EMIT("b.lo        200f")
                /* 32x blocks */
                __ASM_EMIT("100:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("ldp         q0, q1, [%[dst], #0x00]")       // v0   = v0
                __ASM_EMIT("ldp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("ldp         q4, q5, [%[dst], #0x40]")
                __ASM_EMIT("ldp         q6, q7, [%[dst], #0x60]")
                __ASM_EMIT("101:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("ldp         q18, q19, [%[ppv], #0x20]")
                    __ASM_EMIT("ldp         q20, q21, [%[ppv], #0x40]")
                    __ASM_EMIT("ldp         q22, q23, [%[ppv], #0x60]")
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("fmla        v2.4s, v18.4s, v31.4s")
                    __ASM_EMIT("fmla        v3.4s, v19.4s, v31.4s")
                    __ASM_EMIT("fmla        v4.4s, v20.4s, v31.4s")
                    __ASM_EMIT("fmla        v5.4s, v21.4s, v31.4s")
                    __ASM_EMIT("fmla        v6.4s, v22.4s, v31.4s")
                    __ASM_EMIT("fmla        v7.4s, v23.4s, v31.4s")
                    __ASM_EMIT("b.hi        101b")
                __ASM_EMIT("subs        %[samples], %[samples], #32")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("stp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("stp         q4, q5, [%[dst], #0x40]")
                __ASM_EMIT("stp         q6, q7, [%[dst], #0x60]")
                __ASM_EMIT("add         %[off], %[off], #0x80")
                __ASM_EMIT("add         %[dst], %[dst], #0x80")
                __ASM_EMIT("b.hs        100b")

                /* 16x blocks */
                __ASM_EMIT("200:")
                __ASM_EMIT("adds        %[samples], %[samples], #16")
                __ASM_EMIT("b.lt        400f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("ldp         q0, q1, [%[dst], #0x00]")       // v0   = v0
                __ASM_EMIT("ldp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("201:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("ldp         q18, q19, [%[ppv], #0x20]")
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("fmla        v2.4s, v18.4s, v31.4s")
                    __ASM_EMIT("fmla        v3.4s, v19.4s, v31.4s")
                    __ASM_EMIT("b.hi        201b")
                __ASM_EMIT("sub         %[samples], %[samples], #16")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("stp         q2, q3, [%[dst], #0x20]")
                __ASM_EMIT("add         %[off], %[off], #0x40")
                __ASM_EMIT("add         %[dst], %[dst], #0x40")

                /* 8x blocks */
                __ASM_EMIT("400:")
                __ASM_EMIT("adds        %[samples], %[samples], #8")
                __ASM_EMIT("b.lt        600f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("ldp         q0, q1, [%[dst], #0x00]")       // v0   = v0
                __ASM_EMIT("401:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldp         q16, q17, [%[ppv], #0x00]")     // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("fmla        v1.4s, v17.4s, v31.4s")
                    __ASM_EMIT("b.hi        401b")
                __ASM_EMIT("sub         %[samples], %[samples], #8")
                __ASM_EMIT("stp         q0, q1, [%[dst], #0x00]")
                __ASM_EMIT("add         %[off], %[off], #0x20")
                __ASM_EMIT("add         %[dst], %[dst], #0x20")

                /* 4x blocks */
                __ASM_EMIT("600:")
                __ASM_EMIT("adds        %[samples], %[samples], #4")
                __ASM_EMIT("b.lt        800f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("ldr         q0, [%[dst], #0x00]")           // v0   = v0
                __ASM_EMIT("601:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ldr         q16, [%[ppv], #0x00]")          // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("b.hi        601b")
                __ASM_EMIT("sub         %[samples], %[samples], #4")
                __ASM_EMIT("str         q0, [%[dst], #0x00]")
                __ASM_EMIT("add         %[off], %[off], #0x10")
                __ASM_EMIT("add         %[dst], %[dst], #0x10")

                /* 1x blocks */
                __ASM_EMIT("800:")
                __ASM_EMIT("adds        %[samples], %[samples], #3")
                __ASM_EMIT("b.lt        1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("ld1r        {v0.4s}, [%[dst]]")             // v0   = v0
                __ASM_EMIT("801:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #8")
                    __ASM_EMIT("ld1r        {v31.4s}, [%[pk]], #4")         // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("ld1r        {v16.4s}, [%[ppv]]")            // v16  = vi
                    __ASM_EMIT("fmla        v0.4s, v16.4s, v31.4s")         // v0   = s' = s + vi*ki
                    __ASM_EMIT("b.hi        801b")
                __ASM_EMIT("subs        %[samples], %[samples], #1")
                __ASM_EMIT("st1         {v0.s}[0], [%[dst]]")
                __ASM_EMIT("add         %[off], %[off], #0x04")
                __ASM_EMIT("add         %[dst], %[dst], #0x04")
                __ASM_EMIT("b.ge        900b")

                /* End */
                __ASM_EMIT("1000:")

                : [dst] "+r" (dst), [samples] "+r" (samples),
                  [off] "=&r" (off), [i] "=&r" (i),
                  [pv] "=&r" (pv), [pk] "=&r" (pk), [ppv] "=&r" (ppv)
                : [v] "r" (v), [k] "r" (k),
                  [inputs] "r" (inputs)
                : "cc", "memory",
                  "v0", "v1", "v2", "v3",
                  "v4", "v5", "v6", "v7",
                  "v16", "v17", "v18", "v19",
                  "v20", "v21", "v22", "v23",
                  "v31"
            );
        }

    } /* namespace asimd */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_AARCH64_ASIMD_MIX_H_ */
