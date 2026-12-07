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

#ifndef PRIVATE_DSP_ARCH_X86_AVX_MIX_H_
#define PRIVATE_DSP_ARCH_X86_AVX_MIX_H_

#ifndef PRIVATE_DSP_ARCH_X86_AVX_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_X86_AVX_IMPL */

namespace lsp
{
    namespace avx
    {
        void mix2(float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix2_fma3(float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[a],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x10, %[off]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm6", "%xmm7"
            );
        }

        void mix_copy2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_copy2_fma3(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm6", "%xmm7"
            );
        }

        void mix_add2(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add2_fma3(float *dst, const float *a, const float *b, float k1, float k2, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst],%[off]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst],%[off]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b),
                  [k1] "m" (k1), [k2] "m" (k2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm6", "%xmm7"
            );
        }

        void mix3(
            float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix3_fma3(
            float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[a],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x10, %[off]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_copy3(
            float *dst, const float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_copy3_fma3(
            float *dst, const float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x10, %[off]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add3(
            float *dst, const float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add3_fma3(
            float *dst, const float *a, const float *b, const float *c,
            float k1, float k2, float k3, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst],%[off]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst],%[off]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x40, %[off]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x20, %[off]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x10, %[off]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix4(
            float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix4_fma3(
            float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm4, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm4, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[a],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[a],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[a],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

    #if defined(ARCH_I386)
        void mix_copy4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                // 16x blocks
                __ASM_EMIT("subl            $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b]), %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[d]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("add             $0x40, %[a]")
                __ASM_EMIT("add             $0x40, %[b]")
                __ASM_EMIT("add             $0x40, %[c]")
                __ASM_EMIT("add             $0x40, %[d]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("subl            $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("addl            $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x20, %[a]")
                __ASM_EMIT("add             $0x20, %[b]")
                __ASM_EMIT("add             $0x20, %[c]")
                __ASM_EMIT("add             $0x20, %[d]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("subl            $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("addl            $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[d]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x10, %[a]")
                __ASM_EMIT("add             $0x10, %[b]")
                __ASM_EMIT("add             $0x10, %[c]")
                __ASM_EMIT("add             $0x10, %[d]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("subl            $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("addl            $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[d]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x04, %[a]")
                __ASM_EMIT("add             $0x04, %[b]")
                __ASM_EMIT("add             $0x04, %[c]")
                __ASM_EMIT("add             $0x04, %[d]")
                __ASM_EMIT("add             $0x04, %[dst]")
                __ASM_EMIT("decl            %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count)
                : [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_copy4_fma3(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                // 32x blocks
                __ASM_EMIT("subl            $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a]), %%ymm4, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a]), %%ymm4, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[d]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("add             $0x80, %[a]")
                __ASM_EMIT("add             $0x80, %[b]")
                __ASM_EMIT("add             $0x80, %[c]")
                __ASM_EMIT("add             $0x80, %[d]")
                __ASM_EMIT("add             $0x80, %[dst]")
                __ASM_EMIT("subl            $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("addl            $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("add             $0x40, %[a]")
                __ASM_EMIT("add             $0x40, %[b]")
                __ASM_EMIT("add             $0x40, %[c]")
                __ASM_EMIT("add             $0x40, %[d]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("subl            $16, %[count]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("addl            $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x20, %[a]")
                __ASM_EMIT("add             $0x20, %[b]")
                __ASM_EMIT("add             $0x20, %[c]")
                __ASM_EMIT("add             $0x20, %[d]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("subl            $8, %[count]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("addl            $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x10, %[a]")
                __ASM_EMIT("add             $0x10, %[b]")
                __ASM_EMIT("add             $0x10, %[c]")
                __ASM_EMIT("add             $0x10, %[d]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("subl            $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("addl            $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[d]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x04, %[a]")
                __ASM_EMIT("add             $0x04, %[b]")
                __ASM_EMIT("add             $0x04, %[c]")
                __ASM_EMIT("add             $0x04, %[d]")
                __ASM_EMIT("add             $0x04, %[dst]")
                __ASM_EMIT("decl            %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count)
                : [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                // 16x blocks
                __ASM_EMIT("subl            $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b]), %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[d]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("add             $0x40, %[a]")
                __ASM_EMIT("add             $0x40, %[b]")
                __ASM_EMIT("add             $0x40, %[c]")
                __ASM_EMIT("add             $0x40, %[d]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("subl            $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("addl            $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x20, %[a]")
                __ASM_EMIT("add             $0x20, %[b]")
                __ASM_EMIT("add             $0x20, %[c]")
                __ASM_EMIT("add             $0x20, %[d]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("subl            $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("addl            $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[d]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x10, %[a]")
                __ASM_EMIT("add             $0x10, %[b]")
                __ASM_EMIT("add             $0x10, %[c]")
                __ASM_EMIT("add             $0x10, %[d]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("subl            $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("addl            $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[d]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x04, %[a]")
                __ASM_EMIT("add             $0x04, %[b]")
                __ASM_EMIT("add             $0x04, %[c]")
                __ASM_EMIT("add             $0x04, %[d]")
                __ASM_EMIT("add             $0x04, %[dst]")
                __ASM_EMIT("decl            %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count)
                : [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add4_fma3(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                // 32x blocks
                __ASM_EMIT("subl            $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a]), %%ymm4, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a]), %%ymm4, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[d]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[d]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("add             $0x80, %[a]")
                __ASM_EMIT("add             $0x80, %[b]")
                __ASM_EMIT("add             $0x80, %[c]")
                __ASM_EMIT("add             $0x80, %[d]")
                __ASM_EMIT("add             $0x80, %[dst]")
                __ASM_EMIT("subl            $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("addl            $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d]), %%ymm7, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("add             $0x40, %[a]")
                __ASM_EMIT("add             $0x40, %[b]")
                __ASM_EMIT("add             $0x40, %[c]")
                __ASM_EMIT("add             $0x40, %[d]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("subl            $16, %[count]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("addl            $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%ymm7, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x20, %[a]")
                __ASM_EMIT("add             $0x20, %[b]")
                __ASM_EMIT("add             $0x20, %[c]")
                __ASM_EMIT("add             $0x20, %[d]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("subl            $8, %[count]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("addl            $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x10, %[a]")
                __ASM_EMIT("add             $0x10, %[b]")
                __ASM_EMIT("add             $0x10, %[c]")
                __ASM_EMIT("add             $0x10, %[d]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("subl            $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("addl            $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[d]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add             $0x04, %[a]")
                __ASM_EMIT("add             $0x04, %[b]")
                __ASM_EMIT("add             $0x04, %[c]")
                __ASM_EMIT("add             $0x04, %[d]")
                __ASM_EMIT("add             $0x04, %[dst]")
                __ASM_EMIT("decl            %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [dst] "+r" (dst), [a] "+r" (a), [b] "+r" (b), [c] "+r" (c), [d] "+r" (d),
                  [count] "+r" (count)
                : [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }
    #else
        void mix_copy4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_copy4_fma3(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm4, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm4, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add4(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 16x blocks
                __ASM_EMITNP("sub           $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x20(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                // 8x block
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulps          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddps          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("7:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[b],%[off]), %%xmm5, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[c],%[off]), %%xmm6, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vmulss          0x00(%[d],%[off]), %%xmm7, %%xmm2")
                __ASM_EMIT("vaddss          %%xmm2, %%xmm0, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             7b")
                // End
                __ASM_EMIT("8:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void mix_add4_fma3(
            float *dst, const float *a, const float *b, const float *c, const float *d,
            float k1, float k2, float k3, float k4, size_t count)
        {
            IF_ARCH_X86(size_t off);
            ARCH_X86_ASM
            (
                __ASM_EMIT("vbroadcastss    %[k1], %%ymm4")
                __ASM_EMIT("vbroadcastss    %[k2], %%ymm5")
                __ASM_EMIT("vbroadcastss    %[k3], %%ymm6")
                __ASM_EMIT("vbroadcastss    %[k4], %%ymm7")
                __ASM_EMIT("xor             %[off], %[off]")
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[a],%[off]), %%ymm4, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[a],%[off]), %%ymm4, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[b],%[off]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[b],%[off]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[c],%[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[c],%[off]), %%ymm6, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[d],%[off]), %%ymm7, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[d],%[off]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst],%[off]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst],%[off]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst],%[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                // 16x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[a],%[off]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[b],%[off]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[c],%[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[d],%[off]), %%ymm7, %%ymm1")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst],%[off]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst],%[off])")
                __ASM_EMIT("add             $0x40, %[off]")
                __ASM_EMIT("sub             $16, %[count]")
                // 8x block
                __ASM_EMIT("4:")
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%ymm7, %%ymm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x20, %[off]")
                __ASM_EMIT("sub             $8, %[count]")
                // 4x block
                __ASM_EMIT("6:")
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmulps          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ps     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddps          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x10, %[off]")
                __ASM_EMIT("sub             $4, %[count]")
                // 1x blocks
                __ASM_EMIT("8:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("9:")
                __ASM_EMIT("vmulss          0x00(%[a],%[off]), %%xmm4, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[b],%[off]), %%xmm5, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[c],%[off]), %%xmm6, %%xmm0")
                __ASM_EMIT("vfmadd231ss     0x00(%[d],%[off]), %%xmm7, %%xmm0")
                __ASM_EMIT("vaddss          0x00(%[dst],%[off]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst],%[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             9b")
                // End
                __ASM_EMIT("10:")
                : [count] "+r" (count),
                  [off] "=&r" (off)
                : [dst] "r" (dst), [a] "r" (a), [b] "r" (b), [c] "r" (c), [d] "r" (d),
                  [k1] "m" (k1), [k2] "m" (k2), [k3] "m" (k3), [k4] "m" (k4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }
    #endif

        void mix_copyn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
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

            // More common case
            IF_ARCH_X86(
                size_t off;
                size_t i;
                size_t pv;
            );
            ARCH_X86_ASM
            (
                __ASM_EMIT("xor             %[off], %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jb              200f")
                // 32x blocks
                __ASM_EMIT("100:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[pv], %[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[pv], %[off]), %%ymm6, %%ymm3")
                    __ASM_EMIT("101:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*ki
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vmulps          0x40(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x60(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm2, %%ymm2")
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm3, %%ymm3")
                    __ASM_EMIT("jb              101b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst], %[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jae             100b")

                // 16x blocks
                __ASM_EMIT("200:")
                __ASM_EMIT("add             $16, %[samples]")
                __ASM_EMIT("jl              400f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("201:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*k
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1")
                    __ASM_EMIT("jb              201b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("sub             $16, %[samples]")
                __ASM_EMIT("add             $0x40, %[off]")

                // 8x block
                __ASM_EMIT("400:")
                __ASM_EMIT("add             $8, %[samples]")
                __ASM_EMIT("jl              600f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                    __ASM_EMIT("401:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*k
                    __ASM_EMIT("jb              401b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $8, %[samples]")
                __ASM_EMIT("add             $0x20, %[off]")

                // 4x block
                __ASM_EMIT("600:")
                __ASM_EMIT("add             $4, %[samples]")
                __ASM_EMIT("jl              800f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("601:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%xmm6, %%xmm4")   // xmm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%xmm4, %%xmm0, %%xmm0")                // xmm0 = s' = s + vi*k
                    __ASM_EMIT("jb              601b")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $4, %[samples]")
                __ASM_EMIT("add             $0x10, %[off]")

                // 1x blocks
                __ASM_EMIT("800:")
                __ASM_EMIT("add             $3, %[samples]")
                __ASM_EMIT("jl              1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vmovss        0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vmovss        0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulss          0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("801:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vmovss        0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vmovss        0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulss          0x00(%[pv], %[off]), %%xmm6, %%xmm4")   // xmm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddss          %%xmm4, %%xmm0, %%xmm0")                // xmm0 = s' = s + vi*k                    __ASM_EMIT("jb              801b")
                    __ASM_EMIT("jb              801b")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[samples]")
                __ASM_EMIT("jge             900b")

                // End
                __ASM_EMIT("1000:")
                : [samples] "+r" (samples),
                  [i] "=&r" (i), [off] "=&r" (off), [pv] "=&r" (pv)
                : [dst] "r" (dst),
                  __IF_32([v] "m" (v), [k] "m" (k), [inputs] "m" (inputs))
                  __IF_64([v] "r" (v), [k] "r" (k), [inputs] "r" (inputs))
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6"
            );
        }

        void mix_copyn_fma3(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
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

            // More common case
            IF_ARCH_X86(
                size_t off;
                size_t i;
                size_t pv;
            );
            ARCH_X86_ASM
            (
                __ASM_EMIT("xor             %[off], %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jb              200f")
                // 32x blocks
                __ASM_EMIT("100:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[pv], %[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[pv], %[off]), %%ymm6, %%ymm3")
                    __ASM_EMIT("101:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vfmadd231ps     0x40(%[pv], %[off]), %%ymm6, %%ymm2")
                    __ASM_EMIT("vfmadd231ps     0x60(%[pv], %[off]), %%ymm6, %%ymm3")
                    __ASM_EMIT("jb              101b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst], %[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jae             100b")

                // 16x blocks
                __ASM_EMIT("200:")
                __ASM_EMIT("add             $16, %[samples]")
                __ASM_EMIT("jl              400f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("201:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("jb              201b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("sub             $16, %[samples]")
                __ASM_EMIT("add             $0x40, %[off]")

                // 8x block
                __ASM_EMIT("400:")
                __ASM_EMIT("add             $8, %[samples]")
                __ASM_EMIT("jl              600f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                    __ASM_EMIT("401:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              401b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $8, %[samples]")
                __ASM_EMIT("add             $0x20, %[off]")

                // 4x block
                __ASM_EMIT("600:")
                __ASM_EMIT("add             $4, %[samples]")
                __ASM_EMIT("jl              800f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("601:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              601b")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $4, %[samples]")
                __ASM_EMIT("add             $0x10, %[off]")

                // 1x blocks
                __ASM_EMIT("800:")
                __ASM_EMIT("add             $3, %[samples]")
                __ASM_EMIT("jl              1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vmovss        0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vmovss        0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmulss          0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("801:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vmovss        0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vmovss        0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ss     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              801b")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[samples]")
                __ASM_EMIT("jge             900b")

                // End
                __ASM_EMIT("1000:")
                : [samples] "+r" (samples),
                  [i] "=&r" (i), [off] "=&r" (off), [pv] "=&r" (pv)
                : [dst] "r" (dst),
                  __IF_32([v] "m" (v), [k] "m" (k), [inputs] "m" (inputs))
                  __IF_64([v] "r" (v), [k] "r" (k), [inputs] "r" (inputs))
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6"
            );
        }

        void mix_addn(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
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

            // More common case
            IF_ARCH_X86(
                size_t off;
                size_t i;
                size_t pv;
            );
            ARCH_X86_ASM
            (
                __ASM_EMIT("xor             %[off], %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jb              200f")
                // 32x blocks
                __ASM_EMIT("100:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("xor             %[i], %[i]")                            // i    = 0
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmovups         0x20(%[dst], %[off]), %%ymm1")
                __ASM_EMIT("vmovups         0x40(%[dst], %[off]), %%ymm2")
                __ASM_EMIT("vmovups         0x60(%[dst], %[off]), %%ymm3")
                    __ASM_EMIT("101:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*ki
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vmulps          0x40(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x60(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm2, %%ymm2")
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm3, %%ymm3")
                    __ASM_EMIT("jb              101b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst], %[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jae             100b")

                // 16x blocks
                __ASM_EMIT("200:")
                __ASM_EMIT("add             $16, %[samples]")
                __ASM_EMIT("jl              400f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("xor             %[i], %[i]")                            // i    = 0
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vmovups         0x20(%[dst], %[off]), %%ymm1")
                    __ASM_EMIT("201:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("vmulps          0x20(%[pv], %[off]), %%ymm6, %%ymm5")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*k
                    __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1")
                    __ASM_EMIT("jb              201b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("sub             $16, %[samples]")
                __ASM_EMIT("add             $0x40, %[off]")

                // 8x block
                __ASM_EMIT("400:")
                __ASM_EMIT("add             $8, %[samples]")
                __ASM_EMIT("jl              600f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("xor             %[i], %[i]")                            // i    = 0
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = s = v0*k0 ...
                    __ASM_EMIT("401:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%ymm6, %%ymm4")   // ymm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                // ymm0 = s' = s + vi*k
                    __ASM_EMIT("jb              401b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $8, %[samples]")
                __ASM_EMIT("add             $0x20, %[off]")

                // 4x block
                __ASM_EMIT("600:")
                __ASM_EMIT("add             $4, %[samples]")
                __ASM_EMIT("jl              800f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("xor             %[i], %[i]")                            // i    = 0
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%xmm0")          // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("601:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulps          0x00(%[pv], %[off]), %%xmm6, %%xmm4")   // xmm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddps          %%xmm4, %%xmm0, %%xmm0")                // xmm0 = s' = s + vi*k
                    __ASM_EMIT("jb              601b")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $4, %[samples]")
                __ASM_EMIT("add             $0x10, %[off]")

                // 1x blocks
                __ASM_EMIT("800:")
                __ASM_EMIT("add             $3, %[samples]")
                __ASM_EMIT("jl              1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vmovss        0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vmovss        0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("xor             %[i], %[i]")                            // i    = 0
                __ASM_EMIT("vmovss          0x00(%[dst], %[off]), %%xmm0")          // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("801:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vmovss        0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vmovss        0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vmulss          0x00(%[pv], %[off]), %%xmm6, %%xmm4")   // xmm4 = vi*ki
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vaddss          %%xmm4, %%xmm0, %%xmm0")                // xmm0 = s' = s + vi*k                    __ASM_EMIT("jb              801b")
                    __ASM_EMIT("jb              801b")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[samples]")
                __ASM_EMIT("jge             900b")

                // End
                __ASM_EMIT("1000:")
                : [samples] "+r" (samples),
                  [i] "=&r" (i), [off] "=&r" (off), [pv] "=&r" (pv)
                : [dst] "r" (dst),
                  __IF_32([v] "m" (v), [k] "m" (k), [inputs] "m" (inputs))
                  __IF_64([v] "r" (v), [k] "r" (k), [inputs] "r" (inputs))
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6"
            );
        }

        void mix_addn_fma3(float *dst, const float * const *v, const float *k, size_t inputs, size_t samples)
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

            // More common case
            IF_ARCH_X86(
                size_t off;
                size_t i;
                size_t pv;
            );
            ARCH_X86_ASM
            (
                __ASM_EMIT("xor             %[off], %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jb              200f")
                // 32x blocks
                __ASM_EMIT("100:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = dst
                __ASM_EMIT("vmovups         0x20(%[dst], %[off]), %%ymm1")
                __ASM_EMIT("vmovups         0x40(%[dst], %[off]), %%ymm2")
                __ASM_EMIT("vmovups         0x60(%[dst], %[off]), %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[pv], %[off]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[pv], %[off]), %%ymm6, %%ymm3")
                    __ASM_EMIT("101:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vfmadd231ps     0x40(%[pv], %[off]), %%ymm6, %%ymm2")
                    __ASM_EMIT("vfmadd231ps     0x60(%[pv], %[off]), %%ymm6, %%ymm3")
                    __ASM_EMIT("jb              101b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst], %[off])")
                __ASM_EMIT("add             $0x80, %[off]")
                __ASM_EMIT("sub             $32, %[samples]")
                __ASM_EMIT("jae             100b")

                // 16x blocks
                __ASM_EMIT("200:")
                __ASM_EMIT("add             $16, %[samples]")
                __ASM_EMIT("jl              400f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = dst
                __ASM_EMIT("vmovups         0x20(%[dst], %[off]), %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("201:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("vfmadd231ps     0x20(%[pv], %[off]), %%ymm6, %%ymm1")
                    __ASM_EMIT("jb              201b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst], %[off])")
                __ASM_EMIT("sub             $16, %[samples]")
                __ASM_EMIT("add             $0x40, %[off]")

                // 8x block
                __ASM_EMIT("400:")
                __ASM_EMIT("add             $8, %[samples]")
                __ASM_EMIT("jl              600f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%ymm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%ymm6")                    // ymm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%ymm0")          // ymm0 = dst
                __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s = v0*k0 ...
                    __ASM_EMIT("401:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%ymm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%ymm6")           // ymm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%ymm6, %%ymm0")   // ymm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              401b")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $8, %[samples]")
                __ASM_EMIT("add             $0x20, %[off]")

                // 4x block
                __ASM_EMIT("600:")
                __ASM_EMIT("add             $4, %[samples]")
                __ASM_EMIT("jl              800f")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vbroadcastss  0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vbroadcastss  0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmovups         0x00(%[dst], %[off]), %%xmm0")          // xmm0 = dst
                __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("601:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vbroadcastss  0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vbroadcastss  0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki ? ? ?
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ps     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              601b")
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("sub             $4, %[samples]")
                __ASM_EMIT("add             $0x10, %[off]")

                // 1x blocks
                __ASM_EMIT("800:")
                __ASM_EMIT("add             $3, %[samples]")
                __ASM_EMIT("jl              1000f")
                __ASM_EMIT("900:")
                __ASM_EMIT32("mov           %[k], %[pv]")
                __ASM_EMIT32("vmovss        0x00(%[pv]), %%xmm6")
                __ASM_EMIT64("vmovss        0x00(%[k]), %%xmm6")                    // xmm6 = k0 ? ? ?
                __ASM_EMIT32("mov           %[v], %[pv]")
                __ASM_EMIT32("mov           0x00(%[pv]), %[pv]")
                __ASM_EMIT64("mov           0x00(%[v]), %[pv]")
                __ASM_EMIT("mov             $1, %[i]")                              // i    = 1
                __ASM_EMIT("vmovss          0x00(%[dst], %[off]), %%xmm0")          // xmm0 = dst
                __ASM_EMIT("vfmadd231ss     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s = v0*k0 ...
                    __ASM_EMIT("801:")
                    __ASM_EMIT32("mov           %[k], %[pv]")
                    __ASM_EMIT32("vmovss        0x00(%[pv], %[i], 4), %%xmm6")
                    __ASM_EMIT64("vmovss        0x00(%[k], %[i], 4), %%xmm6")           // xmm6 = ki
                    __ASM_EMIT32("mov           %[v], %[pv]")
                    __ASM_EMIT32("mov           0x00(%[pv], %[i], 4), %[pv]")
                    __ASM_EMIT64("mov           0x00(%[v], %[i], 8), %[pv]")
                    __ASM_EMIT("inc             %[i]")                                  // i   += 1
                    __ASM_EMIT("vfmadd231ss     0x00(%[pv], %[off]), %%xmm6, %%xmm0")   // xmm0 = s' = s + vi*k
                    __ASM_EMIT("cmp             %[inputs], %[i]")
                    __ASM_EMIT("jb              801b")
                __ASM_EMIT("vmovss          %%xmm0, 0x00(%[dst], %[off])")
                __ASM_EMIT("add             $0x04, %[off]")
                __ASM_EMIT("dec             %[samples]")
                __ASM_EMIT("jge             900b")

                // End
                __ASM_EMIT("1000:")
                : [samples] "+r" (samples),
                  [i] "=&r" (i), [off] "=&r" (off), [pv] "=&r" (pv)
                : [dst] "r" (dst),
                  __IF_32([v] "m" (v), [k] "m" (k), [inputs] "m" (inputs))
                  __IF_64([v] "r" (v), [k] "r" (k), [inputs] "r" (inputs))
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6"
            );
        }

    } /* namespace avx */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_X86_AVX_MIX_H_ */
