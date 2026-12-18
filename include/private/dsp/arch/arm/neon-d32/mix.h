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

#ifndef PRIVATE_DSP_ARCH_ARM_NEON_D32_MIX_H_
#define PRIVATE_DSP_ARCH_ARM_NEON_D32_MIX_H_

#ifndef PRIVATE_DSP_ARCH_ARM_NEON_D32_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_ARM_NEON_D32_IMPL */

namespace lsp
{
    namespace neon_d32
    {
        void mix2(float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q15, %y[k2]")
                __ASM_EMIT("vmov        q14, q15")
                __ASM_EMIT("vmov        q12, q13")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a], {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmul.f32    q1, q13")
                __ASM_EMIT("vmul.f32    q2, q12")
                __ASM_EMIT("vmul.f32    q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("vmla.f32    q2, q6, q14")
                __ASM_EMIT("vmla.f32    q3, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[a]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a], {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmul.f32    q1, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[a]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a], {q0}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[a]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[a]]!")
                __ASM_EMIT("bge         7b")
                /* End */
                __ASM_EMIT("8:")
                : [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2)
                :
                : "cc", "memory",
                  "q2", "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_copy2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q15, %y[k2]")
                __ASM_EMIT("vmov        q14, q15")
                __ASM_EMIT("vmov        q12, q13")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a]!, {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmul.f32    q1, q13")
                __ASM_EMIT("vmul.f32    q2, q12")
                __ASM_EMIT("vmul.f32    q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("vmla.f32    q2, q6, q14")
                __ASM_EMIT("vmla.f32    q3, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a]!, {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmul.f32    q1, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a]!, {q0}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vmul.f32    q0, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2)
                :
                : "cc", "memory",
                  "q2", "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_add2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q15, %y[k2]")
                __ASM_EMIT("vmov        q14, q15")
                __ASM_EMIT("vmov        q12, q13")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[dst], {q8-q11}")
                __ASM_EMIT("vldm        %[a]!, {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vmla.f32    q8, q0, q12")
                __ASM_EMIT("vmla.f32    q9, q1, q13")
                __ASM_EMIT("vmla.f32    q10, q2, q12")
                __ASM_EMIT("vmla.f32    q11, q3, q13")
                __ASM_EMIT("vmla.f32    q8, q4, q14")
                __ASM_EMIT("vmla.f32    q9, q5, q15")
                __ASM_EMIT("vmla.f32    q10, q6, q14")
                __ASM_EMIT("vmla.f32    q11, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q8-q11}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[dst], {q8-q9}")
                __ASM_EMIT("vldm        %[a]!, {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vmla.f32    q8, q0, q12")
                __ASM_EMIT("vmla.f32    q9, q1, q13")
                __ASM_EMIT("vmla.f32    q8, q4, q14")
                __ASM_EMIT("vmla.f32    q9, q5, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q8-q9}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[dst], {q8}")
                __ASM_EMIT("vldm        %[a]!, {q0}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vmla.f32    q8, q0, q12")
                __ASM_EMIT("vmla.f32    q8, q4, q14")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q8}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[dst]]")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vmla.f32    q8, q0, q12")
                __ASM_EMIT("vmla.f32    q8, q4, q14")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d16[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2)
                :
                : "cc", "memory",
                  "q2", "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix3(float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q14, %y[k2]")
                __ASM_EMIT("vdup.32     q15, %y[k3]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a], {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vldm        %[c]!, {q8-q11}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmul.f32    q1, q1, q13")
                __ASM_EMIT("vmul.f32    q2, q2, q13")
                __ASM_EMIT("vmul.f32    q3, q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q2, q6, q14")
                __ASM_EMIT("vmla.f32    q3, q7, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("vmla.f32    q2, q10, q15")
                __ASM_EMIT("vmla.f32    q3, q11, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[a]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a], {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vldm        %[c]!, {q8-q9}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmul.f32    q1, q1, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[a]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a], {q0}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vldm        %[c]!, {q8}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[a]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[c]]!")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[a]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3)
                :
                : "cc", "memory",
                  "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_copy3(float *dst, const float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q14, %y[k2]")
                __ASM_EMIT("vdup.32     q15, %y[k3]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a]!, {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vldm        %[c]!, {q8-q11}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmul.f32    q1, q1, q13")
                __ASM_EMIT("vmul.f32    q2, q2, q13")
                __ASM_EMIT("vmul.f32    q3, q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q2, q6, q14")
                __ASM_EMIT("vmla.f32    q3, q7, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("vmla.f32    q2, q10, q15")
                __ASM_EMIT("vmla.f32    q3, q11, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a]!, {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vldm        %[c]!, {q8-q9}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmul.f32    q1, q1, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a]!, {q0}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vldm        %[c]!, {q8}")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[c]]!")
                __ASM_EMIT("vmul.f32    q0, q0, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3)
                :
                : "cc", "memory",
                  "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_add3(float *dst, const float *a, const float *b, const float *c, float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q13, %y[k1]")
                __ASM_EMIT("vdup.32     q14, %y[k2]")
                __ASM_EMIT("vdup.32     q15, %y[k3]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[dst], {q0-q3}")
                __ASM_EMIT("vldm        %[a]!, {q4-q7}")
                __ASM_EMIT("vldm        %[b]!, {q8-q11}")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q1, q5, q13")
                __ASM_EMIT("vmla.f32    q2, q6, q13")
                __ASM_EMIT("vmla.f32    q3, q7, q13")
                __ASM_EMIT("vmla.f32    q0, q8, q14")
                __ASM_EMIT("vmla.f32    q1, q9, q14")
                __ASM_EMIT("vldm        %[c]!, {q4-q7}")
                __ASM_EMIT("vmla.f32    q2, q10, q14")
                __ASM_EMIT("vmla.f32    q3, q11, q14")
                __ASM_EMIT("vmla.f32    q0, q4, q15")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("vmla.f32    q2, q6, q15")
                __ASM_EMIT("vmla.f32    q3, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[dst], {q0-q1}")
                __ASM_EMIT("vldm        %[a]!, {q2-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vldm        %[c]!, {q6-q7}")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q1, q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("vmla.f32    q1, q7, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[dst], {q0}")
                __ASM_EMIT("vldm        %[a]!, {q2}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vldm        %[c]!, {q6}")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[dst]]")
                __ASM_EMIT("vld1.32     {d2[], d3[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d4[], d5[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d6[], d7[]}, [%[c]]!")
                __ASM_EMIT("vmla.f32    q0, q1, q13")
                __ASM_EMIT("vmla.f32    q0, q2, q14")
                __ASM_EMIT("vmla.f32    q0, q3, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3)
                :
                : "cc", "memory",
                  "q3",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix4(float *a, const float *b, const float *c, const float *d, float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
                register float temp_k4 __asm__("s3") = k4;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q12, %y[k1]")
                __ASM_EMIT("vdup.32     q13, %y[k2]")
                __ASM_EMIT("vdup.32     q14, %y[k3]")
                __ASM_EMIT("vdup.32     q15, %y[k4]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a], {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vldm        %[c]!, {q8-q11}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmul.f32    q1, q1, q12")
                __ASM_EMIT("vmul.f32    q2, q2, q12")
                __ASM_EMIT("vmul.f32    q3, q3, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q1, q5, q13")
                __ASM_EMIT("vmla.f32    q2, q6, q13")
                __ASM_EMIT("vmla.f32    q3, q7, q13")
                __ASM_EMIT("vmla.f32    q0, q8, q14")
                __ASM_EMIT("vmla.f32    q1, q9, q14")
                __ASM_EMIT("vldm        %[d]!, {q4-q7}")
                __ASM_EMIT("vmla.f32    q2, q10, q14")
                __ASM_EMIT("vmla.f32    q3, q11, q14")
                __ASM_EMIT("vmla.f32    q0, q4, q15")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("vmla.f32    q2, q6, q15")
                __ASM_EMIT("vmla.f32    q3, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[a]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a], {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q2-q3}")
                __ASM_EMIT("vldm        %[c]!, {q4-q5}")
                __ASM_EMIT("vldm        %[d]!, {q6-q7}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmul.f32    q1, q1, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q1, q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("vmla.f32    q1, q7, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[a]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a], {q0}")
                __ASM_EMIT("vldm        %[b]!, {q2}")
                __ASM_EMIT("vldm        %[c]!, {q4}")
                __ASM_EMIT("vldm        %[d]!, {q6}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[a]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]")
                __ASM_EMIT("vld1.32     {d4[], d5[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[c]]!")
                __ASM_EMIT("vld1.32     {d12[], d13[]}, [%[d]]!")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[a]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3), [k4] "+t" (temp_k4)
                :
                : "cc", "memory",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_copy4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
                register float temp_k4 __asm__("s3") = k4;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q12, %y[k1]")
                __ASM_EMIT("vdup.32     q13, %y[k2]")
                __ASM_EMIT("vdup.32     q14, %y[k3]")
                __ASM_EMIT("vdup.32     q15, %y[k4]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[a]!, {q0-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q7}")
                __ASM_EMIT("vldm        %[c]!, {q8-q11}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmul.f32    q1, q1, q12")
                __ASM_EMIT("vmul.f32    q2, q2, q12")
                __ASM_EMIT("vmul.f32    q3, q3, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q1, q5, q13")
                __ASM_EMIT("vmla.f32    q2, q6, q13")
                __ASM_EMIT("vmla.f32    q3, q7, q13")
                __ASM_EMIT("vmla.f32    q0, q8, q14")
                __ASM_EMIT("vmla.f32    q1, q9, q14")
                __ASM_EMIT("vldm        %[d]!, {q4-q7}")
                __ASM_EMIT("vmla.f32    q2, q10, q14")
                __ASM_EMIT("vmla.f32    q3, q11, q14")
                __ASM_EMIT("vmla.f32    q0, q4, q15")
                __ASM_EMIT("vmla.f32    q1, q5, q15")
                __ASM_EMIT("vmla.f32    q2, q6, q15")
                __ASM_EMIT("vmla.f32    q3, q7, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[a]!, {q0-q1}")
                __ASM_EMIT("vldm        %[b]!, {q2-q3}")
                __ASM_EMIT("vldm        %[c]!, {q4-q5}")
                __ASM_EMIT("vldm        %[d]!, {q6-q7}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmul.f32    q1, q1, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q1, q3, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("vmla.f32    q1, q7, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[a]!, {q0}")
                __ASM_EMIT("vldm        %[b]!, {q2}")
                __ASM_EMIT("vldm        %[c]!, {q4}")
                __ASM_EMIT("vldm        %[d]!, {q6}")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d4[], d5[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[c]]!")
                __ASM_EMIT("vld1.32     {d12[], d13[]}, [%[d]]!")
                __ASM_EMIT("vmul.f32    q0, q0, q12")
                __ASM_EMIT("vmla.f32    q0, q2, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q0, q6, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3), [k4] "+t" (temp_k4)
                :
                : "cc", "memory",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
            );
        }

        void mix_add4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_ARM(
                register float temp_k1 __asm__("s0") = k1;
                register float temp_k2 __asm__("s1") = k2;
                register float temp_k3 __asm__("s2") = k3;
                register float temp_k4 __asm__("s3") = k4;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("vdup.32     q12, %y[k1]")
                __ASM_EMIT("vdup.32     q13, %y[k2]")
                __ASM_EMIT("vdup.32     q14, %y[k3]")
                __ASM_EMIT("vdup.32     q15, %y[k4]")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("blo         2f")
                /* 16x blocks */
                __ASM_EMIT("1:")
                __ASM_EMIT("vldm        %[dst], {q0-q3}")
                __ASM_EMIT("vldm        %[a]!, {q4-q7}")
                __ASM_EMIT("vldm        %[b]!, {q8-q11}")
                __ASM_EMIT("vmla.f32    q0, q4, q12")
                __ASM_EMIT("vmla.f32    q1, q5, q12")
                __ASM_EMIT("vmla.f32    q2, q6, q12")
                __ASM_EMIT("vmla.f32    q3, q7, q12")
                __ASM_EMIT("vmla.f32    q0, q8, q13")
                __ASM_EMIT("vmla.f32    q1, q9, q13")
                __ASM_EMIT("vldm        %[c]!, {q4-q7}")
                __ASM_EMIT("vmla.f32    q2, q10, q13")
                __ASM_EMIT("vmla.f32    q3, q11, q13")
                __ASM_EMIT("vmla.f32    q0, q4, q14")
                __ASM_EMIT("vmla.f32    q1, q5, q14")
                __ASM_EMIT("vldm        %[d]!, {q8-q11}")
                __ASM_EMIT("vmla.f32    q2, q6, q14")
                __ASM_EMIT("vmla.f32    q3, q7, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("vmla.f32    q2, q10, q15")
                __ASM_EMIT("vmla.f32    q3, q11, q15")
                __ASM_EMIT("subs        %[count], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         1b")
                /* 8x block */
                __ASM_EMIT("2:")
                __ASM_EMIT("adds        %[count], #8")
                __ASM_EMIT("blt         4f")
                __ASM_EMIT("vldm        %[dst], {q0-q1}")
                __ASM_EMIT("vldm        %[a]!, {q2-q3}")
                __ASM_EMIT("vldm        %[b]!, {q4-q5}")
                __ASM_EMIT("vldm        %[c]!, {q6-q7}")
                __ASM_EMIT("vldm        %[d]!, {q8-q9}")
                __ASM_EMIT("vmla.f32    q0, q2, q12")
                __ASM_EMIT("vmla.f32    q1, q3, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q1, q5, q13")
                __ASM_EMIT("vmla.f32    q0, q6, q14")
                __ASM_EMIT("vmla.f32    q1, q7, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("vmla.f32    q1, q9, q15")
                __ASM_EMIT("sub         %[count], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")
                /* 4x block */
                __ASM_EMIT("4:")
                __ASM_EMIT("adds        %[count], #4")
                __ASM_EMIT("blt         6f")
                __ASM_EMIT("vldm        %[dst], {q0}")
                __ASM_EMIT("vldm        %[a]!, {q2}")
                __ASM_EMIT("vldm        %[b]!, {q4}")
                __ASM_EMIT("vldm        %[c]!, {q6}")
                __ASM_EMIT("vldm        %[d]!, {q8}")
                __ASM_EMIT("vmla.f32    q0, q2, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q0, q6, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("sub         %[count], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")
                /* 1x blocks */
                __ASM_EMIT("6:")
                __ASM_EMIT("adds        %[count], #3")
                __ASM_EMIT("blt         8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[dst]]")
                __ASM_EMIT("vld1.32     {d4[], d5[]}, [%[a]]!")
                __ASM_EMIT("vld1.32     {d8[], d9[]}, [%[b]]!")
                __ASM_EMIT("vld1.32     {d12[], d13[]}, [%[c]]!")
                __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[d]]!")
                __ASM_EMIT("vmla.f32    q0, q2, q12")
                __ASM_EMIT("vmla.f32    q0, q4, q13")
                __ASM_EMIT("vmla.f32    q0, q6, q14")
                __ASM_EMIT("vmla.f32    q0, q8, q15")
                __ASM_EMIT("subs        %[count], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         7b")
                /* end */
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count),
                  [k1] "+t" (temp_k1), [k2] "+t" (temp_k2), [k3] "+t" (temp_k3), [k4] "+t" (temp_k4)
                :
                : "cc", "memory",
                  "q4", "q5", "q6", "q7",
                  "q8", "q9", "q10", "q11",
                  "q12", "q13", "q14", "q15"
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

            IF_ARCH_ARM(
                size_t off;
                size_t i;
                size_t pv, pk, ppv;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("subs        %[samples], %[samples], #16")
                __ASM_EMIT("eor         %[off], %[off], %[off]")
                __ASM_EMIT("blo         200f")
                /* 16x blocks */
                __ASM_EMIT("100:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("vldm        %[ppv], {q0-q3}")               // q0   = v0
                __ASM_EMIT("vmul.f32    q0, q0, q15")                   // q0   = s = v0*k0
                __ASM_EMIT("vmul.f32    q1, q1, q15")
                __ASM_EMIT("vmul.f32    q2, q2, q15")
                __ASM_EMIT("vmul.f32    q3, q3, q15")
                __ASM_EMIT("101:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8-q11}")              // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("vmla.f32    q1, q9, q15")
                    __ASM_EMIT("vmla.f32    q2, q10, q15")
                    __ASM_EMIT("vmla.f32    q3, q11, q15")
                    __ASM_EMIT("bhi         101b")
                __ASM_EMIT("add         %[off], %[off], #0x40")
                __ASM_EMIT("subs        %[samples], %[samples], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         100b")

                /* 8x blocks */
                __ASM_EMIT("200:")
                __ASM_EMIT("adds        %[samples], %[samples], #8")
                __ASM_EMIT("blt         400f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("vldm        %[ppv], {q0-q1}")               // q0   = v0
                __ASM_EMIT("vmul.f32    q0, q0, q15")                   // q0   = s = v0*k0
                __ASM_EMIT("vmul.f32    q1, q1, q15")
                __ASM_EMIT("201:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8-q9}")               // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("vmla.f32    q1, q9, q15")
                    __ASM_EMIT("bhi         201b")
                __ASM_EMIT("add         %[off], %[off], #0x20")
                __ASM_EMIT("sub         %[samples], %[samples], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")

                /* 4x blocks */
                __ASM_EMIT("400:")
                __ASM_EMIT("adds        %[samples], %[samples], #4")
                __ASM_EMIT("blt         600f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("vldm        %[ppv], {q0}")                  // q0   = v0
                __ASM_EMIT("vmul.f32    q0, q0, q15")                   // q0   = s = v0*k0
                __ASM_EMIT("401:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8}")                  // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("bhi         401b")
                __ASM_EMIT("add         %[off], %[off], #0x10")
                __ASM_EMIT("sub         %[samples], %[samples], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")

                /* 1x blocks */
                __ASM_EMIT("600:")
                __ASM_EMIT("adds        %[samples], %[samples], #3")
                __ASM_EMIT("blt         800f")
                __ASM_EMIT("700:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = k0
                __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                __ASM_EMIT("sub         %[i], %[inputs], #1")           // i    = inputs-1
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[ppv]]!")       // q0   = v0
                __ASM_EMIT("vmul.f32    q0, q0, q15")                   // q0   = s = v0*k0
                __ASM_EMIT("701:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[ppv]]")      // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("bhi         701b")
                __ASM_EMIT("add         %[off], %[off], #0x04")
                __ASM_EMIT("subs        %[samples], %[samples], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         700b")

                /* End */
                __ASM_EMIT("800:")

                : [dst] "+r" (dst), [samples] "+r" (samples),
                  [off] "=&r" (off), [i] "=&r" (i),
                  [pv] "=&r" (pv), [pk] "=&r" (pk), [ppv] "=&r" (ppv)
                : [v] "r" (v), [k] "r" (k),
                  [inputs] "r" (inputs)
                : "cc", "memory",
                  "q0", "q1", "q2", "q3",
                  "q8", "q9", "q10", "q11",
                  "q15"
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

            IF_ARCH_ARM(
                size_t off;
                size_t i;
                size_t pv, pk, ppv;
            );

            ARCH_ARM_ASM(
                __ASM_EMIT("subs        %[samples], %[samples], #16")
                __ASM_EMIT("eor         %[off], %[off], %[off]")
                __ASM_EMIT("blo         200f")
                /* 16x blocks */
                __ASM_EMIT("100:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("vldm        %[dst], {q0-q3}")               // q0   = dst
                __ASM_EMIT("101:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8-q11}")              // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("vmla.f32    q1, q9, q15")
                    __ASM_EMIT("vmla.f32    q2, q10, q15")
                    __ASM_EMIT("vmla.f32    q3, q11, q15")
                    __ASM_EMIT("bhi         101b")
                __ASM_EMIT("add         %[off], %[off], #0x40")
                __ASM_EMIT("subs        %[samples], %[samples], #16")
                __ASM_EMIT("vstm        %[dst]!, {q0-q3}")
                __ASM_EMIT("bhs         100b")

                /* 8x blocks */
                __ASM_EMIT("200:")
                __ASM_EMIT("adds        %[samples], %[samples], #8")
                __ASM_EMIT("blt         400f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("vldm        %[dst], {q0-q1}")               // q0   = dst
                __ASM_EMIT("201:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8-q9}")               // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("vmla.f32    q1, q9, q15")
                    __ASM_EMIT("bhi         201b")
                __ASM_EMIT("add         %[off], %[off], #0x20")
                __ASM_EMIT("sub         %[samples], %[samples], #8")
                __ASM_EMIT("vstm        %[dst]!, {q0-q1}")

                /* 4x blocks */
                __ASM_EMIT("400:")
                __ASM_EMIT("adds        %[samples], %[samples], #4")
                __ASM_EMIT("blt         600f")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("vldm        %[dst], {q0}")                  // q0   = dst
                __ASM_EMIT("401:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vldm        %[ppv], {q8}")                  // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("bhi         401b")
                __ASM_EMIT("add         %[off], %[off], #0x10")
                __ASM_EMIT("sub         %[samples], %[samples], #4")
                __ASM_EMIT("vstm        %[dst]!, {q0}")

                /* 1x blocks */
                __ASM_EMIT("600:")
                __ASM_EMIT("adds        %[samples], %[samples], #3")
                __ASM_EMIT("blt         800f")
                __ASM_EMIT("700:")
                __ASM_EMIT("mov         %[pv], %[v]")
                __ASM_EMIT("mov         %[pk], %[k]")
                __ASM_EMIT("mov         %[i], %[inputs]")               // i    = inputs
                __ASM_EMIT("vld1.32     {d0[], d1[]}, [%[dst]]")        // q0   = dst
                __ASM_EMIT("701:")
                    __ASM_EMIT("ldr         %[ppv], [%[pv]], #4")
                    __ASM_EMIT("vld1.32     {d30[], d31[]}, [%[pk]]!")      // q15  = ki
                    __ASM_EMIT("add         %[ppv], %[ppv], %[off]")
                    __ASM_EMIT("subs        %[i], %[i], #1")
                    __ASM_EMIT("vld1.32     {d16[], d17[]}, [%[ppv]]")      // q8   = vi
                    __ASM_EMIT("vmla.f32    q0, q8, q15")                   // q0   = s' = s + vi*k
                    __ASM_EMIT("bhi         701b")
                __ASM_EMIT("add         %[off], %[off], #0x04")
                __ASM_EMIT("subs        %[samples], %[samples], #1")
                __ASM_EMIT("vst1.32     {d0[0]}, [%[dst]]!")
                __ASM_EMIT("bge         700b")

                /* End */
                __ASM_EMIT("800:")

                : [dst] "+r" (dst), [samples] "+r" (samples),
                  [off] "=&r" (off), [i] "=&r" (i),
                  [pv] "=&r" (pv), [pk] "=&r" (pk), [ppv] "=&r" (ppv)
                : [v] "r" (v), [k] "r" (k),
                  [inputs] "r" (inputs)
                : "cc", "memory",
                  "q0", "q1", "q2", "q3",
                  "q8", "q9", "q10", "q11",
                  "q15"
            );
        }

    } /* namespace neon_d32 */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_ARM_NEON_D32_MIX_H_ */
