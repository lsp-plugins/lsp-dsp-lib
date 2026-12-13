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

#ifndef PRIVATE_DSP_ARCH_X86_AVX_RESAMPLING_H_
#define PRIVATE_DSP_ARCH_X86_AVX_RESAMPLING_H_

#ifndef PRIVATE_DSP_ARCH_X86_AVX_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_X86_AVX_IMPL */

namespace lsp
{
    namespace avx
    {
        // Lanczos kernel 2x2: 1 AVX register
        IF_ARCH_X86(
            static const float lanczos_2x2[] __lsp_aligned16 =
            {
                +0.5731591682507563f,   // k0
                -0.0636843520278618f    // k1
            };
        )

        void lanczos_resample_2x2(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM (
                __ASM_EMIT("vmovss          0x00(%[k]), %%xmm6")            // xmm6 = k0
                __ASM_EMIT("vmovss          0x04(%[k]), %%xmm7")            // xmm7 = k1
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("vmovss          0x04(%[src]), %%xmm1")          // xmm1 = s1
                __ASM_EMIT("vmulss          %%xmm7, %%xmm0, %%xmm2")        // xmm2 = k1*s0
                __ASM_EMIT("vmulss          %%xmm7, %%xmm1, %%xmm3")        // xmm3 = k1*s1
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm2, %%xmm4")  // xmm4 = k1*s0 + d1
                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm3, %%xmm5")  // xmm5 = k1*s1 + d9
                __ASM_EMIT("vmovss          %%xmm4, 0x04(%[dst])")          // d1  += k1*s0
                __ASM_EMIT("vmovss          %%xmm5, 0x24(%[dst])")          // d9  += k1*s1
                __ASM_EMIT("vmulss          %%xmm6, %%xmm0, %%xmm4")        // xmm4 = k0*s0
                __ASM_EMIT("vmulss          %%xmm6, %%xmm1, %%xmm5")        // xmm5 = k0*s1
                __ASM_EMIT("vaddss          %%xmm4, %%xmm3, %%xmm3")        // xmm3 = k1*s1 + k0*s0
                __ASM_EMIT("vaddss          %%xmm5, %%xmm2, %%xmm2")        // xmm2 = k1*s0 + k0*s1
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm3, %%xmm3")  // xmm3 = k1*s1 + k0*s0 + d3
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm2, %%xmm2")  // xmm2 = k1*s0 + k0*s1 + d7
                __ASM_EMIT("vmovss          %%xmm3, 0x0c(%[dst])")          // d3  += k1*s1 + k0*s0
                __ASM_EMIT("vmovss          %%xmm2, 0x1c(%[dst])")          // d7  += k1*s0 + k0*s1
                __ASM_EMIT("vaddss          %%xmm5, %%xmm4, %%xmm4")        // xmm4 = k0*s0 + k0*s1
                __ASM_EMIT("vaddss          0x10(%[dst]), %%xmm0, %%xmm0")  // xmm0 = s0 + d4
                __ASM_EMIT("vaddss          0x18(%[dst]), %%xmm1, %%xmm1")  // xmm1 = s1 + d6
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm4, %%xmm4")  // xmm4 = k0*s0 + k0*s1 + d5
                __ASM_EMIT("vmovss          %%xmm0, 0x10(%[dst])")          // d4  += s0
                __ASM_EMIT("vmovss          %%xmm4, 0x14(%[dst])")          // d5  += k0*s0 + k0*s1
                __ASM_EMIT("vmovss          %%xmm1, 0x18(%[dst])")          // d6  += s1
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm2")          // xmm2 = s0
                __ASM_EMIT("vmulss          %%xmm7, %%xmm2, %%xmm7")        // xmm7 = k1*s0
                __ASM_EMIT("vmulss          %%xmm6, %%xmm2, %%xmm6")        // xmm6 = k0*s0
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm7, %%xmm0")  // xmm0 = d1 + k1*s0
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm6, %%xmm1")  // xmm1 = d3 + k0*s0
                __ASM_EMIT("vaddss          0x10(%[dst]), %%xmm2, %%xmm2")  // xmm2 = d4 + s0
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm6, %%xmm3")  // xmm3 = d5 + k0*s0
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm7, %%xmm4")  // xmm4 = d7 + k1*s0
                __ASM_EMIT("vmovss          %%xmm0, 0x04(%[dst])")          // d1  += k1*s0
                __ASM_EMIT("vmovss          %%xmm1, 0x0c(%[dst])")          // d3  += k0*s0
                __ASM_EMIT("vmovss          %%xmm2, 0x10(%[dst])")          // d4  += s0
                __ASM_EMIT("vmovss          %%xmm3, 0x14(%[dst])")          // d5  += k0*s0
                __ASM_EMIT("vmovss          %%xmm4, 0x1c(%[dst])")          // d7  += k1*s0
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_2x3[] __lsp_aligned16 =
            {
                +0.0243170840741611f,   // k2
                +0.6079271018540265f,   // k0
                -0.1350949115231170f    // k1
            };
        )

        void lanczos_resample_2x3(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM (
                // 2x blocks
                __ASM_EMIT("vmovss          0x04(%[k]), %%xmm6")            // xmm6 = k0
                __ASM_EMIT("vmovss          0x08(%[k]), %%xmm7")            // xmm7 = k1
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("vmovss          0x04(%[src]), %%xmm1")          // xmm1 = s1

                __ASM_EMIT("vmulss          (%[k]), %%xmm0, %%xmm2")        // xmm2 = k2*s0
                __ASM_EMIT("vmulss          (%[k]), %%xmm1, %%xmm3")        // xmm3 = k2*s1
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm2, %%xmm4")  // xmm4 = k2*s0 + d1
                __ASM_EMIT("vaddss          0x34(%[dst]), %%xmm3, %%xmm5")  // xmm5 = k2*s1 + d13
                __ASM_EMIT("vmovss          %%xmm4, 0x04(%[dst])")          // d1  += k2*s0
                __ASM_EMIT("vmovss          %%xmm5, 0x34(%[dst])")          // d13 += k2*s1

                __ASM_EMIT("vmulss          %%xmm7, %%xmm0, %%xmm4")        // xmm4 = k1*s0
                __ASM_EMIT("vmulss          %%xmm7, %%xmm1, %%xmm5")        // xmm5 = k1*s1
                __ASM_EMIT("vaddss          %%xmm4, %%xmm3, %%xmm3")        // xmm3 = k2*s1 + k1*s0
                __ASM_EMIT("vaddss          %%xmm5, %%xmm2, %%xmm2")        // xmm2 = k2*s0 + k1*s1
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm3, %%xmm3")  // xmm3 = k2*s1 + k1*s0 + d3
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm2, %%xmm2")  // xmm2 = k2*s0 + k1*s1 + d11
                __ASM_EMIT("vmovss          %%xmm3, 0x0c(%[dst])")          // d3  += k2*s1 + k1*s0
                __ASM_EMIT("vmovss          %%xmm2, 0x2c(%[dst])")          // d11 += k2*s0 + k1*s1

                __ASM_EMIT("vmulss          %%xmm6, %%xmm0, %%xmm2")        // xmm2 = k0*s0
                __ASM_EMIT("vmulss          %%xmm6, %%xmm1, %%xmm3")        // xmm3 = k0*s1
                __ASM_EMIT("vaddss          %%xmm2, %%xmm5, %%xmm5")        // xmm5 = k1*s1 + k0*s0
                __ASM_EMIT("vaddss          %%xmm3, %%xmm4, %%xmm4")        // xmm4 = k1*s0 + k0*s1
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm5, %%xmm5")  // xmm5 = k1*s1 + k0*s0 + d5
                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm4, %%xmm4")  // xmm4 = k1*s0 + k0*s1 + d9
                __ASM_EMIT("vmovss          %%xmm5, 0x14(%[dst])")          // d5  += k1*s1 + k0*s0
                __ASM_EMIT("vmovss          %%xmm4, 0x24(%[dst])")          // d9  += k1*s0 + k0*s1

                __ASM_EMIT("vaddss          %%xmm3, %%xmm2, %%xmm2")        // xmm2 = k0*s0 + k0*s1
                __ASM_EMIT("vaddss          0x18(%[dst]), %%xmm0, %%xmm0")  // xmm0 = s0 + d6
                __ASM_EMIT("vaddss          0x20(%[dst]), %%xmm1, %%xmm1")  // xmm1 = s1 + d8
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm2, %%xmm2")  // xmm2 = k0*s0 + k0*s1 + d7
                __ASM_EMIT("vmovss          %%xmm0, 0x18(%[dst])")          // d6  += s0
                __ASM_EMIT("vmovss          %%xmm2, 0x1c(%[dst])")          // d7  += k0*s0 + k0*s1
                __ASM_EMIT("vmovss          %%xmm1, 0x20(%[dst])")          // d8  += s1
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm3")          // xmm2 = s0
                __ASM_EMIT("vmulss          0x00(%[k]), %%xmm3, %%xmm6")    // xmm6 = k2*s0
                __ASM_EMIT("vmulss          0x04(%[k]), %%xmm3, %%xmm4")    // xmm4 = k0*s0
                __ASM_EMIT("vmulss          0x08(%[k]), %%xmm3, %%xmm5")    // xmm5 = k1*s0
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm6, %%xmm0")  // xmm0 = d1 + k2*s0
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm5, %%xmm1")  // xmm1 = d3 + k1*s0
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm4, %%xmm2")  // xmm2 = d5 + k0*s0
                __ASM_EMIT("vaddss          0x18(%[dst]), %%xmm3, %%xmm3")  // xmm3 = d6 + s0
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm4, %%xmm4")  // xmm4 = d7 + k0*s0
                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm5, %%xmm5")  // xmm5 = d9 + k1*s0
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm6, %%xmm6")  // xmm6 = d11 + k2*s0
                __ASM_EMIT("vmovss          %%xmm0, 0x04(%[dst])")
                __ASM_EMIT("vmovss          %%xmm1, 0x0c(%[dst])")
                __ASM_EMIT("vmovss          %%xmm2, 0x14(%[dst])")
                __ASM_EMIT("vmovss          %%xmm3, 0x18(%[dst])")
                __ASM_EMIT("vmovss          %%xmm4, 0x1c(%[dst])")
                __ASM_EMIT("vmovss          %%xmm5, 0x24(%[dst])")
                __ASM_EMIT("vmovss          %%xmm6, 0x2c(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 2x4: 4 SSE registers
            static const float lanczos_2x4[] __lsp_aligned16 =
            {
                +0.6203830132406946f,   // k0
                -0.1664152316035080f,   // k1
                +0.0599094833772629f,   // k2
                -0.0126608778212387f    // k3
            };
        )

        void lanczos_resample_2x4(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM (
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("vmovss          0x04(%[src]), %%xmm1")          // xmm1 = s1

                // Part 1 (tails)
                __ASM_EMIT("vmulss          0x08(%[k]), %%xmm0, %%xmm2")    // xmm2 = k2*s0
                __ASM_EMIT("vmulss          0x08(%[k]), %%xmm1, %%xmm3")    // xmm3 = k2*s1
                __ASM_EMIT("vmulss          0x0c(%[k]), %%xmm0, %%xmm4")    // xmm4 = k3*s0
                __ASM_EMIT("vmulss          0x0c(%[k]), %%xmm1, %%xmm5")    // xmm5 = k3*s1
                __ASM_EMIT("vaddss          %%xmm4, %%xmm3, %%xmm7")        // xmm6 = k2*s1 + k3*s0
                __ASM_EMIT("vaddss          %%xmm5, %%xmm2, %%xmm6")        // xmm7 = k2*s0 + k3*s1
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm4, %%xmm4")  // xmm4 = d1 + k3*s0
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm6, %%xmm6")  // xmm6 = d3 + k2*s0 + k3*s1
                __ASM_EMIT("vaddss          0x3c(%[dst]), %%xmm7, %%xmm7")  // xmm7 = d15 + k2*s1 + k3*s0
                __ASM_EMIT("vaddss          0x44(%[dst]), %%xmm5, %%xmm5")  // xmm5 = d17 + k3*s1
                __ASM_EMIT("vmovss          %%xmm4, 0x04(%[dst])")          // d1  += k3*s0
                __ASM_EMIT("vmovss          %%xmm6, 0x0c(%[dst])")          // d3  += k2*s0 + k3*s1
                __ASM_EMIT("vmovss          %%xmm7, 0x3c(%[dst])")          // d15 += k2*s1 + k3*s0
                __ASM_EMIT("vmovss          %%xmm5, 0x44(%[dst])")          // d17 += k3*s1

                // Part 2 (main body)
                // xmm0 = s0, xmm1 = s1, xmm2 = k2*s0, xmm3 = k2*s1
                __ASM_EMIT("vmulss          0x00(%[k]), %%xmm0, %%xmm6")    // xmm6 = k0*s0
                __ASM_EMIT("vmulss          0x00(%[k]), %%xmm1, %%xmm7")    // xmm7 = k0*s1
                __ASM_EMIT("vmulss          0x04(%[k]), %%xmm0, %%xmm4")    // xmm4 = k1*s0
                __ASM_EMIT("vmulss          0x04(%[k]), %%xmm1, %%xmm5")    // xmm5 = k1*s1
                __ASM_EMIT("vaddss          0x20(%[dst]), %%xmm0, %%xmm0")  // xmm0 = d8 + s0
                __ASM_EMIT("vaddss          0x28(%[dst]), %%xmm1, %%xmm1")  // xmm1 = d10 + s1
                __ASM_EMIT("vaddss          %%xmm5, %%xmm2, %%xmm2")        // xmm2 = k2*s0 + k1*s1
                __ASM_EMIT("vaddss          %%xmm4, %%xmm3, %%xmm3")        // xmm3 = k2*s1 + k1*s0
                __ASM_EMIT("vmovss          %%xmm0, 0x20(%[dst])")          // d8  += s0
                __ASM_EMIT("vmovss          %%xmm1, 0x28(%[dst])")          // d10 += s1
                __ASM_EMIT("vaddss          %%xmm5, %%xmm6, %%xmm0")        // xmm0 = k0*s0 + k1*s1
                __ASM_EMIT("vaddss          %%xmm4, %%xmm7, %%xmm1")        // xmm1 = k1*s0 + k0*s1
                __ASM_EMIT("vaddss          %%xmm6, %%xmm7, %%xmm6")        // xmm6 = k0*s0 + k0*s1

                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm3, %%xmm3")  // xmm3 = d5 + k2*s1 + k1*s0
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm0, %%xmm0")  // xmm0 = d7 + k0*s0 + k1*s1
                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm6, %%xmm6")  // xmm6 = d9 + k0*s0 + k0*s1
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm1, %%xmm1")  // xmm1 = d11 + k1*s0 + k0*s1
                __ASM_EMIT("vaddss          0x34(%[dst]), %%xmm2, %%xmm2")  // xmm2 = d13 + k2*s0 + k1*s1

                __ASM_EMIT("vmovss          %%xmm3, 0x14(%[dst])")          // d5  += k2*s1 + k1*s0
                __ASM_EMIT("vmovss          %%xmm0, 0x1c(%[dst])")          // d7  += k0*s0 + k1*s1
                __ASM_EMIT("vmovss          %%xmm6, 0x24(%[dst])")          // d9  += k0*s0 + k0*s1
                __ASM_EMIT("vmovss          %%xmm1, 0x2c(%[dst])")          // d11 += k1*s0 + k0*s1
                __ASM_EMIT("vmovss          %%xmm2, 0x34(%[dst])")          // d13 += k2*s0 + k1*s1

                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")

                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm7")          // xmm7 = s0
                __ASM_EMIT("vmulss          0x0c(%[k]), %%xmm7, %%xmm0")    // xmm0 = k3*s0
                __ASM_EMIT("vmulss          0x08(%[k]), %%xmm7, %%xmm1")    // xmm1 = k2*s0
                __ASM_EMIT("vmulss          0x04(%[k]), %%xmm7, %%xmm2")    // xmm2 = k1*s0
                __ASM_EMIT("vmulss          0x00(%[k]), %%xmm7, %%xmm3")    // xmm3 = k0*s0

                __ASM_EMIT("vaddss          0x20(%[dst]), %%xmm7, %%xmm7")  // xmm7 = d8 + s0
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm0, %%xmm4")  // xmm0 = d1 + k3*s0
                __ASM_EMIT("vaddss          0x0c(%[dst]), %%xmm1, %%xmm5")  // xmm1 = d3 + k2*s0
                __ASM_EMIT("vmovss          %%xmm7, 0x20(%[dst])")          // d8  += s0
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm2, %%xmm6")  // xmm2 = d5 + k1*s0
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm3, %%xmm7")  // xmm3 = d7 + k0*s0
                __ASM_EMIT("vmovss          %%xmm4, 0x04(%[dst])")          // d1  += k3*s0
                __ASM_EMIT("vmovss          %%xmm5, 0x0c(%[dst])")          // d3  += k2*s0
                __ASM_EMIT("vmovss          %%xmm6, 0x14(%[dst])")          // d5  += k1*s0
                __ASM_EMIT("vmovss          %%xmm7, 0x1c(%[dst])")          // d7  += k0*s0

                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm3, %%xmm4")  // xmm4 = d9  + k0*s0
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm2, %%xmm5")  // xmm5 = d11 + k1*s0
                __ASM_EMIT("vaddss          0x34(%[dst]), %%xmm1, %%xmm6")  // xmm6 = d13 + k2*s0
                __ASM_EMIT("vaddss          0x3c(%[dst]), %%xmm0, %%xmm7")  // xmm7 = d15 + k3*s0
                __ASM_EMIT("vmovss          %%xmm4, 0x24(%[dst])")          // d9  += k0*s0
                __ASM_EMIT("vmovss          %%xmm5, 0x2c(%[dst])")          // d11 += k1*s0
                __ASM_EMIT("vmovss          %%xmm6, 0x34(%[dst])")          // d13 += k2*s0
                __ASM_EMIT("vmovss          %%xmm7, 0x3c(%[dst])")          // d15 += k3*s0

                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        // Lanczos kernel 2x16bit: 40 taps
        IF_ARCH_X86(
            static const float lanczos_2x16bit[] __lsp_aligned32 =
            {
                // -0x20
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // -0x10
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0x00
                -0.0000000000000000f,
                -0.0017562465551615f,
                +0.0000000000000000f,
                +0.0063666235011747f,

                // +0x10
                -0.0000000000000000f,
                -0.0127368704055724f,
                +0.0000000000000000f,
                +0.0213675350683576f,

                // +0x20
                -0.0000000000000000f,
                -0.0330822319797804f,
                +0.0000000000000000f,
                +0.0494191366611535f,

                // +0x30
                -0.0000000000000000f,
                -0.0736961923786210f,
                +0.0000000000000000f,
                +0.1146318336501513f,

                // +0x40
                -0.0000000000000000f,
                -0.2044393546488325f,
                +0.0000000000000000f,
                +0.6340050064132841f,

                // +0x50
                +1.0000000000000000f,
                +0.6340050064132841f,
                +0.0000000000000000f,
                -0.2044393546488325f,

                // +0x60
                -0.0000000000000000f,
                +0.1146318336501513f,
                +0.0000000000000000f,
                -0.0736961923786210f,

                // +0x70
                -0.0000000000000000f,
                +0.0494191366611535f,
                +0.0000000000000000f,
                -0.0330822319797804f,

                // +0x80
                -0.0000000000000000f,
                +0.0213675350683576f,
                +0.0000000000000000f,
                -0.0127368704055724f,

                // +0x90
                -0.0000000000000000f,
                +0.0063666235011747f,
                +0.0000000000000000f,
                -0.0017562465551615f,

                // +0xa0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0xb0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        );

        void lanczos_resample_2x16bit(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                    | k0 .. k7  | k8 .. k15 | k16 .. k23 | k24 .. k31 | k32 .. k39 |   0 .. 0   | * s0
                    | k-2 .. k5 | k6 .. k13 | k14 .. k21 | k22 .. k29 | k30 .. k37 | k38 .. k45 | * s1
                    | k-4 .. k3 | k4 .. k11 | k12 .. k19 | k20 .. k27 | k28 .. k35 | k36 .. k43 | * s2
                    | k-6 .. k1 | k2 .. k9  | k10 .. k17 | k18 .. k25 | k26 .. k33 | k34 .. k41 | * s3
                    |   0x00    |   0x20    |    0x40    |    0x60    |    0x80    |    0xa0    |
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                // Part 1
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm6")              // ymm6 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm7")              // ymm7 = s1
                __ASM_EMIT64("vbroadcastss  0x08(%[src]), %%ymm8")
                __ASM_EMIT64("vbroadcastss  0x0c(%[src]), %%ymm9")
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps         -0x08(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmulps          0x18(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT("vmulps          0x38(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT32("vbroadcastss  0x08(%[src]), %%ymm6")              // ymm6 = s2
                __ASM_EMIT32("vbroadcastss  0x0c(%[src]), %%ymm7")              // ymm7 = s3
                __ASM_EMIT32("vmulps       -0x10(%[k]), %%ymm6, %%ymm3")
                __ASM_EMIT32("vmulps        0x10(%[k]), %%ymm6, %%ymm4")
                __ASM_EMIT32("vmulps        0x30(%[k]), %%ymm6, %%ymm5")
                __ASM_EMIT64("vmulps       -0x10(%[k]), %%ymm8, %%ymm3")
                __ASM_EMIT64("vmulps        0x10(%[k]), %%ymm8, %%ymm4")
                __ASM_EMIT64("vmulps        0x30(%[k]), %%ymm8, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT32("vmulps       -0x18(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT32("vmulps        0x08(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT32("vmulps        0x28(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT64("vmulps       -0x18(%[k]), %%ymm9, %%ymm3")
                __ASM_EMIT64("vmulps        0x08(%[k]), %%ymm9, %%ymm4")
                __ASM_EMIT64("vmulps        0x28(%[k]), %%ymm9, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")

                // Part 2
                __ASM_EMIT32("vbroadcastss  0x00(%[src]), %%ymm6")              // ymm6 = s0
                __ASM_EMIT32("vbroadcastss  0x04(%[src]), %%ymm7")              // ymm7 = s1
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          0xa0(%[k]), %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          0x58(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmulps          0x78(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT("vmulps          0x98(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT32("vbroadcastss  0x08(%[src]), %%ymm6")              // ymm6 = s2
                __ASM_EMIT32("vbroadcastss  0x0c(%[src]), %%ymm7")              // ymm7 = s3
                __ASM_EMIT32("vmulps        0x50(%[k]), %%ymm6, %%ymm3")
                __ASM_EMIT32("vmulps        0x70(%[k]), %%ymm6, %%ymm4")
                __ASM_EMIT32("vmulps        0x90(%[k]), %%ymm6, %%ymm5")
                __ASM_EMIT64("vmulps        0x50(%[k]), %%ymm8, %%ymm3")
                __ASM_EMIT64("vmulps        0x70(%[k]), %%ymm8, %%ymm4")
                __ASM_EMIT64("vmulps        0x90(%[k]), %%ymm8, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT32("vmulps        0x48(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT32("vmulps        0x68(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT32("vmulps        0x88(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT64("vmulps        0x48(%[k]), %%ymm9, %%ymm3")
                __ASM_EMIT64("vmulps        0x68(%[k]), %%ymm9, %%ymm4")
                __ASM_EMIT64("vmulps        0x88(%[k]), %%ymm9, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0xa0(%[dst])")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm5")              // ymm5 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm5, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm5, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm5, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm5, %%ymm3")
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm5, %%ymm4")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_2x16bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
                  __IF_64(, "%xmm8", "%xmm9")
            );
        }

        void lanczos_resample_2x16bit_fma3(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                    | k0 .. k7  | k8 .. k15 | k16 .. k23 | k24 .. k31 | k32 .. k39 |   0 .. 0   | * s0
                    | k-2 .. k5 | k6 .. k13 | k14 .. k21 | k22 .. k29 | k30 .. k37 | k38 .. k45 | * s1
                    | k-4 .. k3 | k4 .. k11 | k12 .. k19 | k20 .. k27 | k28 .. k35 | k36 .. k43 | * s2
                    | k-6 .. k1 | k2 .. k9  | k10 .. k17 | k18 .. k25 | k26 .. k33 | k34 .. k41 | * s3
                    |   0x00    |   0x20    |    0x40    |    0x60    |    0x80    |    0xa0    |
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                // Part 1
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm4")              // ymm4 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm5")              // ymm5 = s1
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm6")              // ymm6 = s2
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm7")              // ymm7 = s3

                __ASM_EMIT("vmovups         0x00(%[dst]), %%ymm0")
                __ASM_EMIT("vmovups         0x20(%[dst]), %%ymm1")
                __ASM_EMIT("vmovups         0x40(%[dst]), %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x00(%[k]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[k]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[k]), %%ymm4, %%ymm2")
                __ASM_EMIT("vfmadd231ps    -0x08(%[k]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x18(%[k]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x38(%[k]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps    -0x10(%[k]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x10(%[k]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x30(%[k]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps    -0x18(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x08(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x28(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")

                __ASM_EMIT("vmovups         0x60(%[dst]), %%ymm0")
                __ASM_EMIT("vmovups         0x80(%[dst]), %%ymm1")
                __ASM_EMIT("vmovups         0xa0(%[dst]), %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[k]), %%ymm4, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x80(%[k]), %%ymm4, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0xa0(%[k]), %%ymm4, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x58(%[k]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x78(%[k]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x98(%[k]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x50(%[k]), %%ymm6, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x70(%[k]), %%ymm6, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x90(%[k]), %%ymm6, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x48(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x68(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x88(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0xa0(%[dst])")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm5")              // ymm5 = s0
                __ASM_EMIT("vmovups         0x00(%[dst]), %%ymm0")
                __ASM_EMIT("vmovups         0x20(%[dst]), %%ymm1")
                __ASM_EMIT("vmovups         0x40(%[dst]), %%ymm2")
                __ASM_EMIT("vmovups         0x60(%[dst]), %%ymm3")
                __ASM_EMIT("vmovups         0x80(%[dst]), %%ymm4")
                __ASM_EMIT("vfmadd231ps     0x00(%[k]), %%ymm5, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20(%[k]), %%ymm5, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40(%[k]), %%ymm5, %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x60(%[k]), %%ymm5, %%ymm3")
                __ASM_EMIT("vfmadd231ps     0x80(%[k]), %%ymm5, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_2x16bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        // Lanczos kernel 2x24bit: 248 taps
        IF_ARCH_X86(
            static const float lanczos_2x24bit[] __lsp_aligned32 =
            {
                // -0x20
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // -0x10
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0x00
                -0.0000000000000000f,
                -0.0000420749334770f,
                +0.0000000000000000f,
                +0.0001303204007046f,

                // +0x10
                -0.0000000000000000f,
                -0.0002241785497035f,
                +0.0000000000000000f,
                +0.0003238377357525f,

                // +0x20
                +0.0000000000000000f,
                -0.0004294939585451f,
                +0.0000000000000000f,
                +0.0005413516964839f,

                // +0x30
                -0.0000000000000000f,
                -0.0006596248424501f,
                -0.0000000000000000f,
                +0.0007845377537817f,

                // +0x40
                -0.0000000000000000f,
                -0.0009163264310727f,
                +0.0000000000000000f,
                +0.0010552398426108f,

                // +0x50
                +0.0000000000000000f,
                -0.0012015414138581f,
                +0.0000000000000000f,
                +0.0013555107044297f,

                // +0x60
                +0.0000000000000000f,
                -0.0015174452986323f,
                +0.0000000000000000f,
                +0.0016876629399007f,

                // +0x70
                -0.0000000000000000f,
                -0.0018665039445554f,
                -0.0000000000000000f,
                +0.0020543339363826f,

                // +0x80
                -0.0000000000000000f,
                -0.0022515469508069f,
                +0.0000000000000000f,
                +0.0024585689661799f,

                // +0x90
                -0.0000000000000001f,
                -0.0026758619302655f,
                +0.0000000000000000f,
                +0.0029039283627990f,

                // +0xa0
                +0.0000000000000000f,
                -0.0031433166305705f,
                +0.0000000000000001f,
                +0.0033946270105201f,

                // +0xb0
                -0.0000000000000000f,
                -0.0036585186797036f,
                +0.0000000000000000f,
                +0.0039357177998310f,

                // +0xc0
                -0.0000000000000000f,
                -0.0042270268998406f,
                +0.0000000000000000f,
                +0.0045333358045560f,

                // +0xd0
                -0.0000000000000000f,
                -0.0048556344133628f,
                +0.0000000000000000f,
                +0.0051950277033080f,

                // +0xe0
                +0.0000000000000000f,
                -0.0055527534204337f,
                +0.0000000000000000f,
                +0.0059302030373166f,

                // +0xf0
                -0.0000000000000000f,
                -0.0063289467015709f,
                +0.0000000000000000f,
                +0.0067507630901733f,

                // +0x100
                -0.0000000000000001f,
                -0.0071976753325661f,
                -0.0000000000000000f,
                +0.0076719944919443f,

                // +0x110
                -0.0000000000000000f,
                -0.0081763725274213f,
                +0.0000000000000001f,
                +0.0087138672402142f,

                // +0x120
                +0.0000000000000000f,
                -0.0092880224923026f,
                -0.0000000000000000f,
                +0.0099029680598097f,

                // +0x130
                -0.0000000000000000f,
                -0.0105635449684010f,
                +0.0000000000000001f,
                +0.0112754642370518f,

                // +0x140
                -0.0000000000000001f,
                -0.0120455099059071f,
                -0.0000000000000000f,
                +0.0128818014681738f,

                // +0x150
                -0.0000000000000000f,
                -0.0137941370290747f,
                +0.0000000000000001f,
                +0.0147944477357047f,

                // +0x160
                -0.0000000000000000f,
                -0.0158974079845805f,
                -0.0000000000000000f,
                +0.0171212674927752f,

                // +0x170
                -0.0000000000000000f,
                -0.0184890054274438f,
                +0.0000000000000001f,
                +0.0200299620685047f,

                // +0x180
                -0.0000000000000000f,
                -0.0217821956125176f,
                -0.0000000000000000f,
                +0.0237959701950330f,

                // +0x190
                -0.0000000000000000f,
                -0.0261390636973287f,
                +0.0000000000000001f,
                +0.0289051085252159f,

                // +0x1a0
                -0.0000000000000000f,
                -0.0322272001794569f,
                +0.0000000000000000f,
                +0.0363011117970633f,

                // +0x1b0
                -0.0000000000000000f,
                -0.0414270802341371f,
                +0.0000000000000000f,
                +0.0480901638096349f,

                // +0x1c0
                -0.0000000000000000f,
                -0.0571282629124219f,
                +0.0000000000000000f,
                +0.0701241679229563f,

                // +0x1d0
                -0.0000000000000000f,
                -0.0904696890758395f,
                +0.0000000000000000f,
                +0.1269836976940222f,

                // +0x1e0
                -0.0000000000000000f,
                -0.2120023318573107f,
                +0.0000000000000000f,
                +0.6365516685731774f,

                // +0x1f0
                +1.0000000000000000f,
                +0.6365516685731774f,
                +0.0000000000000000f,
                -0.2120023318573107f,

                // +0x200
                -0.0000000000000000f,
                +0.1269836976940222f,
                +0.0000000000000000f,
                -0.0904696890758395f,

                // +0x210
                -0.0000000000000000f,
                +0.0701241679229563f,
                +0.0000000000000000f,
                -0.0571282629124219f,

                // +0x220
                -0.0000000000000000f,
                +0.0480901638096349f,
                +0.0000000000000000f,
                -0.0414270802341371f,

                // +0x230
                -0.0000000000000000f,
                +0.0363011117970633f,
                +0.0000000000000000f,
                -0.0322272001794569f,

                // +0x240
                -0.0000000000000000f,
                +0.0289051085252159f,
                +0.0000000000000001f,
                -0.0261390636973287f,

                // +0x250
                -0.0000000000000000f,
                +0.0237959701950330f,
                -0.0000000000000000f,
                -0.0217821956125176f,

                // +0x260
                -0.0000000000000000f,
                +0.0200299620685047f,
                +0.0000000000000001f,
                -0.0184890054274438f,

                // +0x270
                -0.0000000000000000f,
                +0.0171212674927752f,
                -0.0000000000000000f,
                -0.0158974079845805f,

                // +0x280
                -0.0000000000000000f,
                +0.0147944477357047f,
                +0.0000000000000001f,
                -0.0137941370290747f,

                // +0x290
                -0.0000000000000000f,
                +0.0128818014681738f,
                -0.0000000000000000f,
                -0.0120455099059071f,

                // +0x2a0
                -0.0000000000000001f,
                +0.0112754642370518f,
                +0.0000000000000001f,
                -0.0105635449684010f,

                // +0x2b0
                -0.0000000000000000f,
                +0.0099029680598097f,
                -0.0000000000000000f,
                -0.0092880224923026f,

                // +0x2c0
                +0.0000000000000000f,
                +0.0087138672402142f,
                +0.0000000000000001f,
                -0.0081763725274213f,

                // +0x2d0
                -0.0000000000000000f,
                +0.0076719944919443f,
                -0.0000000000000000f,
                -0.0071976753325661f,

                // +0x2e0
                -0.0000000000000001f,
                +0.0067507630901733f,
                +0.0000000000000000f,
                -0.0063289467015709f,

                // +0x2f0
                -0.0000000000000000f,
                +0.0059302030373166f,
                +0.0000000000000000f,
                -0.0055527534204337f,

                // +0x300
                +0.0000000000000000f,
                +0.0051950277033080f,
                +0.0000000000000000f,
                -0.0048556344133628f,

                // +0x310
                -0.0000000000000000f,
                +0.0045333358045560f,
                +0.0000000000000000f,
                -0.0042270268998406f,

                // +0x320
                -0.0000000000000000f,
                +0.0039357177998310f,
                +0.0000000000000000f,
                -0.0036585186797036f,

                // +0x330
                -0.0000000000000000f,
                +0.0033946270105201f,
                +0.0000000000000001f,
                -0.0031433166305705f,

                // +0x340
                +0.0000000000000000f,
                +0.0029039283627990f,
                +0.0000000000000000f,
                -0.0026758619302655f,

                // +0x350
                -0.0000000000000001f,
                +0.0024585689661799f,
                +0.0000000000000000f,
                -0.0022515469508069f,

                // +0x360
                -0.0000000000000000f,
                +0.0020543339363826f,
                -0.0000000000000000f,
                -0.0018665039445554f,

                // +0x370
                -0.0000000000000000f,
                +0.0016876629399007f,
                +0.0000000000000000f,
                -0.0015174452986323f,

                // +0x380
                +0.0000000000000000f,
                +0.0013555107044297f,
                +0.0000000000000000f,
                -0.0012015414138581f,

                // +0x390
                +0.0000000000000000f,
                +0.0010552398426108f,
                +0.0000000000000000f,
                -0.0009163264310727f,

                // +0x3a0
                -0.0000000000000000f,
                +0.0007845377537817f,
                -0.0000000000000000f,
                -0.0006596248424501f,

                // +0x3b0
                -0.0000000000000000f,
                +0.0005413516964839f,
                +0.0000000000000000f,
                -0.0004294939585451f,

                // +0x3c0
                +0.0000000000000000f,
                +0.0003238377357525f,
                +0.0000000000000000f,
                -0.0002241785497035f,

                // +0x3d0
                -0.0000000000000000f,
                +0.0001303204007046f,
                +0.0000000000000000f,
                -0.0000420749334770f,

                // +0x3e0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0x3f0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        );

        void lanczos_resample_2x24bit(float *dst, const float *src, size_t count)
        {
            #define TAIL "0x380"
            #define MIDDLE_PART_X4(off) \
                /* row 0 */ \
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")                  /* ymm7 = [s0 s0 s0 s0] */ \
                __ASM_EMIT("vmulps          0x00+" off "(%[k]), %%ymm7, %%ymm4") \
                __ASM_EMIT("vmulps          0x20+" off "(%[k]), %%ymm7, %%ymm5") \
                __ASM_EMIT("vmulps          0x40+" off "(%[k]), %%ymm7, %%ymm6") \
                __ASM_EMIT("vmulps          0x60+" off "(%[k]), %%ymm7, %%ymm7") \
                __ASM_EMIT("vaddps          0x00+" off "(%[dst]), %%ymm4, %%ymm0") \
                __ASM_EMIT("vaddps          0x20+" off "(%[dst]), %%ymm5, %%ymm1") \
                __ASM_EMIT("vaddps          0x40+" off "(%[dst]), %%ymm6, %%ymm2") \
                __ASM_EMIT("vaddps          0x60+" off "(%[dst]), %%ymm7, %%ymm3") \
                /* row 1 */ \
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm7")                  /* ymm7 = [s1 s1 s1 s1] */ \
                __ASM_EMIT("vmulps         -0x08+" off "(%[k]), %%ymm7, %%ymm4") \
                __ASM_EMIT("vmulps          0x18+" off "(%[k]), %%ymm7, %%ymm5") \
                __ASM_EMIT("vmulps          0x38+" off "(%[k]), %%ymm7, %%ymm6") \
                __ASM_EMIT("vmulps          0x58+" off "(%[k]), %%ymm7, %%ymm7") \
                __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0") \
                __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1") \
                __ASM_EMIT("vaddps          %%ymm6, %%ymm2, %%ymm2") \
                __ASM_EMIT("vaddps          %%ymm7, %%ymm3, %%ymm3") \
                /* row 2 */ \
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm7")                  /* ymm7 = [s2 s2 s2 s2] */ \
                __ASM_EMIT("vmulps         -0x10+" off "(%[k]), %%ymm7, %%ymm4") \
                __ASM_EMIT("vmulps          0x10+" off "(%[k]), %%ymm7, %%ymm5") \
                __ASM_EMIT("vmulps          0x30+" off "(%[k]), %%ymm7, %%ymm6") \
                __ASM_EMIT("vmulps          0x50+" off "(%[k]), %%ymm7, %%ymm7") \
                __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0") \
                __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1") \
                __ASM_EMIT("vaddps          %%ymm6, %%ymm2, %%ymm2") \
                __ASM_EMIT("vaddps          %%ymm7, %%ymm3, %%ymm3") \
                /* row 3 */ \
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm7")                  /* ymm7 = [s3 s3 s3 s3] */ \
                __ASM_EMIT("vmulps         -0x18+" off "(%[k]), %%ymm7, %%ymm4") \
                __ASM_EMIT("vmulps          0x08+" off "(%[k]), %%ymm7, %%ymm5") \
                __ASM_EMIT("vmulps          0x28+" off "(%[k]), %%ymm7, %%ymm6") \
                __ASM_EMIT("vmulps          0x48+" off "(%[k]), %%ymm7, %%ymm7") \
                __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0") \
                __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1") \
                __ASM_EMIT("vaddps          %%ymm6, %%ymm2, %%ymm2") \
                __ASM_EMIT("vaddps          %%ymm7, %%ymm3, %%ymm3") \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm3, 0x60+" off "(%[dst])")

            #define MIDDLE_PART_X1(off) \
                __ASM_EMIT("vmulps          0x00+" off "(%[k]), %%ymm7, %%ymm0") \
                __ASM_EMIT("vmulps          0x20+" off "(%[k]), %%ymm7, %%ymm1") \
                __ASM_EMIT("vmulps          0x40+" off "(%[k]), %%ymm7, %%ymm2") \
                __ASM_EMIT("vmulps          0x60+" off "(%[k]), %%ymm7, %%ymm3") \
                __ASM_EMIT("vaddps          0x00+" off "(%[dst]), %%ymm0, %%ymm0") \
                __ASM_EMIT("vaddps          0x20+" off "(%[dst]), %%ymm1, %%ymm1") \
                __ASM_EMIT("vaddps          0x40+" off "(%[dst]), %%ymm2, %%ymm2") \
                __ASM_EMIT("vaddps          0x60+" off "(%[dst]), %%ymm3, %%ymm3") \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm3, 0x60+" off "(%[dst])")

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  Head:
                    | k0 k1 k2 k3 | k4 k5 k6 k7 | k8 k9 k10 k11 | k12 k13 k14 k15 | * s0
                    |    k0 k1 k2 | k3 k4 k5 k6 | k7 k8  k9 k10 | k11 k12 k13 k14 | * s1
                    |       k0 k1 | k2 k3 k4 k5 | k6 k7  k8  k9 | k10 k11 k12 k13 | * s2
                    |          k0 | k1 k2 k3 k4 | k5 k6  k7  k8 |  k9 k10 k11 k12 | * s3
                    | 0x00                                                        |

                  Middle part:
                    | k16 k17 k18 k19 | k20 k21 k22 k23 | k24 k25 k26 k27 | k28 k29 k30 k31 | * s0
                    | k15 k16 k17 k18 | k19 k20 k21 k22 | k23 k24 k25 k26 | k27 k28 k29 k30 | * s1
                    | k14 k15 k16 k17 | k18 k19 k20 k21 | k22 k23 k24 k25 | k26 k27 k28 k29 | * s2
                    | k13 k14 k15 k16 | k17 k18 k19 k20 | k21 k22 k23 k24 | k25 k26 k27 k28 | * s3
                    | 0x80 ...                                                              |

                  Tail:
                    | k112 k113 k113 k115 | k116 k117 k118 k119 | k120 k121 k122 k123 |                    |  * s0
                    | k111 k112 k113 k113 | k115 k116 k117 k118 | k119 k120 k121 k122 | k123               |  * s1
                    | k110 k111 k112 k113 | k113 k115 k116 k117 | k118 k119 k120 k121 | k122 k123          |  * s2
                    | k109 k110 k111 k112 | k113 k113 k115 k116 | k117 k118 k119 k120 | k121 k122 k123     |  * s3
                    | 0x380                                                                                |

                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                // Parts 0-7
                MIDDLE_PART_X4("0x00")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0x100")
                MIDDLE_PART_X4("0x180")
                MIDDLE_PART_X4("0x200")
                MIDDLE_PART_X4("0x280")
                MIDDLE_PART_X4("0x300")
                MIDDLE_PART_X4("0x380")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")              // ymm7 = s0

                MIDDLE_PART_X1("0x00")
                MIDDLE_PART_X1("0x80")
                MIDDLE_PART_X1("0x100")
                MIDDLE_PART_X1("0x180")
                MIDDLE_PART_X1("0x200")
                MIDDLE_PART_X1("0x280")
                MIDDLE_PART_X1("0x300")
                __ASM_EMIT("vmulps          0x00+" TAIL "(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmulps          0x20+" TAIL "(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmulps          0x40+" TAIL "(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          0x00+" TAIL "(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20+" TAIL "(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40+" TAIL "(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" TAIL "(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" TAIL "(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" TAIL "(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_2x24bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X4
            #undef MIDDLE_PART_X1
            #undef TAIL
        }

        void lanczos_resample_2x24bit_fma3(float *dst, const float *src, size_t count)
        {
            #define TAIL "0x380"
            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("vmovups         0x00+" off "(%[dst]), %%ymm0") \
                __ASM_EMIT("vmovups         0x20+" off "(%[dst]), %%ymm1") \
                __ASM_EMIT("vmovups         0x40+" off "(%[dst]), %%ymm2") \
                __ASM_EMIT("vmovups         0x60+" off "(%[dst]), %%ymm3") \
                /* row 0 */ \
                __ASM_EMIT("vfmadd231ps     0x00+" off "(%[k]), %%ymm4, %%ymm0") \
                __ASM_EMIT("vfmadd231ps     0x20+" off "(%[k]), %%ymm4, %%ymm1") \
                __ASM_EMIT("vfmadd231ps     0x40+" off "(%[k]), %%ymm4, %%ymm2") \
                __ASM_EMIT("vfmadd231ps     0x60+" off "(%[k]), %%ymm4, %%ymm3") \
                /* row 1 */ \
                __ASM_EMIT("vfmadd231ps    -0x08+" off "(%[k]), %%ymm5, %%ymm0") \
                __ASM_EMIT("vfmadd231ps     0x18+" off "(%[k]), %%ymm5, %%ymm1") \
                __ASM_EMIT("vfmadd231ps     0x38+" off "(%[k]), %%ymm5, %%ymm2") \
                __ASM_EMIT("vfmadd231ps     0x58+" off "(%[k]), %%ymm5, %%ymm3") \
                /* row 2 */ \
                __ASM_EMIT("vfmadd231ps    -0x10+" off "(%[k]), %%ymm6, %%ymm0") \
                __ASM_EMIT("vfmadd231ps     0x10+" off "(%[k]), %%ymm6, %%ymm1") \
                __ASM_EMIT("vfmadd231ps     0x30+" off "(%[k]), %%ymm6, %%ymm2") \
                __ASM_EMIT("vfmadd231ps     0x50+" off "(%[k]), %%ymm6, %%ymm3") \
                /* row 3 */ \
                __ASM_EMIT("vfmadd231ps    -0x18+" off "(%[k]), %%ymm7, %%ymm0") \
                __ASM_EMIT("vfmadd231ps     0x08+" off "(%[k]), %%ymm7, %%ymm1") \
                __ASM_EMIT("vfmadd231ps     0x28+" off "(%[k]), %%ymm7, %%ymm2") \
                __ASM_EMIT("vfmadd231ps     0x48+" off "(%[k]), %%ymm7, %%ymm3") \
                /* store */ \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm3, 0x60+" off "(%[dst])")

            #define MIDDLE_PART_X1(off) \
                __ASM_EMIT("vmovups         0x00+" off "(%[dst]), %%ymm0") \
                __ASM_EMIT("vmovups         0x20+" off "(%[dst]), %%ymm1") \
                __ASM_EMIT("vmovups         0x40+" off "(%[dst]), %%ymm2") \
                __ASM_EMIT("vmovups         0x60+" off "(%[dst]), %%ymm3") \
                __ASM_EMIT("vfmadd231ps     0x00+" off "(%[k]), %%ymm7, %%ymm0") \
                __ASM_EMIT("vfmadd231ps     0x20+" off "(%[k]), %%ymm7, %%ymm1") \
                __ASM_EMIT("vfmadd231ps     0x40+" off "(%[k]), %%ymm7, %%ymm2") \
                __ASM_EMIT("vfmadd231ps     0x60+" off "(%[k]), %%ymm7, %%ymm3") \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm3, 0x60+" off "(%[dst])")

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  Head:
                    | k0 k1 k2 k3 | k4 k5 k6 k7 | k8 k9 k10 k11 | k12 k13 k14 k15 | * s0
                    |    k0 k1 k2 | k3 k4 k5 k6 | k7 k8  k9 k10 | k11 k12 k13 k14 | * s1
                    |       k0 k1 | k2 k3 k4 k5 | k6 k7  k8  k9 | k10 k11 k12 k13 | * s2
                    |          k0 | k1 k2 k3 k4 | k5 k6  k7  k8 |  k9 k10 k11 k12 | * s3
                    | 0x00                                                        |

                  Middle part:
                    | k16 k17 k18 k19 | k20 k21 k22 k23 | k24 k25 k26 k27 | k28 k29 k30 k31 | * s0
                    | k15 k16 k17 k18 | k19 k20 k21 k22 | k23 k24 k25 k26 | k27 k28 k29 k30 | * s1
                    | k14 k15 k16 k17 | k18 k19 k20 k21 | k22 k23 k24 k25 | k26 k27 k28 k29 | * s2
                    | k13 k14 k15 k16 | k17 k18 k19 k20 | k21 k22 k23 k24 | k25 k26 k27 k28 | * s3
                    | 0x80 ...                                                              |

                  Tail:
                    | k112 k113 k113 k115 | k116 k117 k118 k119 | k120 k121 k122 k123 |                    |  * s0
                    | k111 k112 k113 k113 | k115 k116 k117 k118 | k119 k120 k121 k122 | k123               |  * s1
                    | k110 k111 k112 k113 | k113 k115 k116 k117 | k118 k119 k120 k121 | k122 k123          |  * s2
                    | k109 k110 k111 k112 | k113 k113 k115 k116 | k117 k118 k119 k120 | k121 k122 k123     |  * s3
                    | 0x380                                                                                |

                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm4")                  /* ymm4 = [s0 s0 s0 s0] */ \
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm5")                  /* ymm5 = [s1 s1 s1 s1] */ \
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm6")                  /* ymm6 = [s2 s2 s2 s2] */ \
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm7")                  /* ymm7 = [s3 s3 s3 s3] */ \

                // Parts 0-7
                MIDDLE_PART_X4("0x00")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0x100")
                MIDDLE_PART_X4("0x180")
                MIDDLE_PART_X4("0x200")
                MIDDLE_PART_X4("0x280")
                MIDDLE_PART_X4("0x300")
                MIDDLE_PART_X4("0x380")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")              // ymm7 = s0

                MIDDLE_PART_X1("0x00")
                MIDDLE_PART_X1("0x80")
                MIDDLE_PART_X1("0x100")
                MIDDLE_PART_X1("0x180")
                MIDDLE_PART_X1("0x200")
                MIDDLE_PART_X1("0x280")
                MIDDLE_PART_X1("0x300")
                __ASM_EMIT("vmovups         0x00+" TAIL "(%[dst]), %%ymm0")
                __ASM_EMIT("vmovups         0x20+" TAIL "(%[dst]), %%ymm1")
                __ASM_EMIT("vmovups         0x40+" TAIL "(%[dst]), %%ymm2")
                __ASM_EMIT("vfmadd231ps     0x00+" TAIL "(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vfmadd231ps     0x20+" TAIL "(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vfmadd231ps     0x40+" TAIL "(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" TAIL "(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" TAIL "(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40+" TAIL "(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_2x24bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X4
            #undef MIDDLE_PART_X1
            #undef TAIL
        }

        // Lanczos kernel 3x2: 2 SSE registers, 2 AVX registers
        IF_ARCH_I386(
            static const float lanczos_3x2[] __lsp_aligned16 =
            {
                +0.0000000000000000f,
                -0.0315888188312782f,
                -0.0854897486982225f,
                +0.0000000000000000f,

                +0.3419589947928900f,
                +0.7897204707819555f,
                +1.0000000000000000f,
                +0.7897204707819555f,

                +0.3419589947928900f,
                +0.0000000000000000f,
                -0.0854897486982225f,
                -0.0315888188312782f,

                // Shifted by 1 left
                -0.0315888188312782f,
                -0.0854897486982225f,
                +0.0000000000000000f,
                +0.3419589947928900f,

                +0.7897204707819555f,
                +1.0000000000000000f,
                +0.7897204707819555f,
                +0.3419589947928900f,

                +0.0000000000000000f,
                -0.0854897486982225f,
                -0.0315888188312782f,
                +0.0000000000000000f
            };
        )

        IF_ARCH_X86_64(
            static const float lanczos_3x2[] __lsp_aligned16 =
            {
                +0.7897204707819555f, // k0
                +0.3419589947928900f, // k1
                -0.0854897486982225f, // k2
                -0.0315888188312782f  // k3
            };
        )

        void lanczos_resample_3x2(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM (
                __ASM_EMIT("vmovaps         0x00(%[k]), %%xmm4")            // ymm4 = 0  k3 k2 0  0  0  0  0
                __ASM_EMIT("vmovups         0x10(%[k]), %%ymm5")            // ymm5 = k1 k0 1  k0 k1 0  k2 k3
                __ASM_EMIT("vmovups         0x30(%[k]), %%ymm6")            // ymm6 = k3 k2 0  k1 k0 1  k0 k1
                __ASM_EMIT("vmovaps         0x50(%[k]), %%xmm7")            // ymm7 = 0  k2 k3 0  0  0  0  0
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm3")          // ymm3 = s1
                __ASM_EMIT("vmulps          %%ymm5, %%ymm0, %%ymm1")        // ymm1 = k1*s0 k0*s0 1*s0  k0*s0 k1*s0 0*s0  k2*s0 k3*s0
                __ASM_EMIT("vmulps          %%ymm6, %%ymm3, %%ymm2")        // ymm2 = k3*s1 k2*s1 0*s1  k1*s1 k0*s1 1*s1  k0*s1 k1*s1
                __ASM_EMIT("vmulps          %%xmm4, %%xmm0, %%xmm0")        // xmm0 = 0*s0  k3*s0 k2*s0 0*s0
                __ASM_EMIT("vmulps          %%xmm7, %%xmm3, %%xmm3")        // xmm3 = 0*s1  k2*s1 k3*s1 0*s1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm0, %%xmm0")  // xmm0 = d0 d1+k3*s0 d2+k2*s0 d3
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm1, %%ymm1")  // ymm1 = d4+k1*s0 d5+k0*s0 d6+s0 d7+k0*s0 d8+k1*s0 d9 d10+k2*s0 d11+k3*s0
                __ASM_EMIT("vaddps          0x30(%[dst]), %%xmm3, %%xmm3")  // xmm3 = d12 d13+k2*s1 d14+k3*s1 d15
                __ASM_EMIT("vaddps          %%ymm2, %%ymm1, %%ymm1")        // ymm1 = d4+k1*s0+k3*s1 d5+k0*s0+k2*s1 d6+s0 d7+k0*s0+k1*s1 d8+k1*s0+k0*s1 d9+s1 d10+k2*s0+k0*s1 d11+k3*s0+k1*s1
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%xmm3, 0x30(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          %%ymm5, %%ymm0, %%ymm1")        // ymm1 = k1*s0 k0*s0 1*s0  k0*s0 k1*s0 0*s0  k2*s0 k3*s0
                __ASM_EMIT("vmulps          %%xmm4, %%xmm0, %%xmm0")        // xmm0 = 0*s0  k3*s0 k2*s0 0*s0
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm0, %%xmm0")  // xmm0 = d0 d1+k3*s0 d2+k2*s0 d3
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm1, %%ymm1")  // ymm1 = d4+k1*s0 d5+k0*s0 d6+s0 d7+k0*s0 d8+k1*s0 d9 d10+k2*s0 d11+k3*s0
                __ASM_EMIT("vmovups         %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x10(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_3x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM (
                __ASM_EMIT("vmovss          0x00(%[k]), %%xmm12")           // xmm12 = k0
                __ASM_EMIT("vmovss          0x04(%[k]), %%xmm13")           // xmm13 = k1
                __ASM_EMIT("vmovss          0x08(%[k]), %%xmm14")           // xmm14 = k2
                __ASM_EMIT("vmovss          0x0c(%[k]), %%xmm15")           // xmm15 = k3
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("vmovss          0x04(%[src]), %%xmm1")          // xmm1 = s1
                __ASM_EMIT("vmulss          %%xmm14, %%xmm0, %%xmm4")       // xmm4 = k2*s0
                __ASM_EMIT("vmulss          %%xmm12, %%xmm1, %%xmm6")       // xmm6 = k0*s1
                __ASM_EMIT("vmulss          %%xmm15, %%xmm0, %%xmm5")       // xmm5 = k3*s0
                __ASM_EMIT("vmulss          %%xmm13, %%xmm1, %%xmm7")       // xmm7 = k1*s1
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm5, %%xmm10") // xmm10= d1 + k3*s0
                __ASM_EMIT("vaddss          0x08(%[dst]), %%xmm4, %%xmm11") // xmm11= d2 + k2*s0
                __ASM_EMIT("vmulss          %%xmm12, %%xmm0, %%xmm2")       // xmm2 = k0*s0
                __ASM_EMIT("vmulss          %%xmm14, %%xmm1, %%xmm8")       // xmm8 = k2*s1
                __ASM_EMIT("vmovss          %%xmm10, 0x04(%[dst])")
                __ASM_EMIT("vmovss          %%xmm11, 0x08(%[dst])")
                __ASM_EMIT("vmulss          %%xmm13, %%xmm0, %%xmm3")       // xmm3 = k1*s0
                __ASM_EMIT("vmulss          %%xmm15, %%xmm1, %%xmm9")       // xmm9 = k3*s1
                __ASM_EMIT("vaddss          0x10(%[dst]), %%xmm3, %%xmm10") // xmm10= d4 + k1*s0
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm2, %%xmm11") // xmm11= d5 + k0*s0
                __ASM_EMIT("vaddss          0x18(%[dst]), %%xmm0, %%xmm0")  // xmm0 = d6 + s0
                __ASM_EMIT("vaddss          %%xmm9, %%xmm10, %%xmm10")      // xmm10= d4 + k1*s0 + k3*s1
                __ASM_EMIT("vaddss          %%xmm8, %%xmm11, %%xmm11")      // xmm11= d5 + k0*s0 + k2*s1
                __ASM_EMIT("vmovss          %%xmm10, 0x10(%[dst])")
                __ASM_EMIT("vmovss          %%xmm11, 0x14(%[dst])")
                __ASM_EMIT("vmovss          %%xmm0, 0x18(%[dst])")
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm2, %%xmm2")  // xmm2 = d7 + k0*s0
                __ASM_EMIT("vaddss          0x20(%[dst]), %%xmm3, %%xmm3")  // xmm3 = d8 + k1*s0
                __ASM_EMIT("vaddss          0x24(%[dst]), %%xmm1, %%xmm1")  // xmm1 = d9 + s1
                __ASM_EMIT("vaddss          %%xmm7, %%xmm2, %%xmm2")        // xmm2 = d7 + k0*s0 + k1*s1
                __ASM_EMIT("vaddss          %%xmm6, %%xmm3, %%xmm3")        // xmm3 = d8 + k1*s0 + k0*s1
                __ASM_EMIT("vaddss          0x28(%[dst]), %%xmm4, %%xmm4")  // xmm4 = d10+ k2*s0
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm5, %%xmm5")  // xmm5 = d11+ k3*s0
                __ASM_EMIT("vaddss          0x34(%[dst]), %%xmm8, %%xmm8")  // xmm8 = d13+ k2*s1
                __ASM_EMIT("vaddss          0x38(%[dst]), %%xmm9, %%xmm9")  // xmm9 = d14+ k3*s1
                __ASM_EMIT("vaddss          %%xmm6, %%xmm4, %%xmm4")        // xmm4 = d10+ k2*s0 + k0*s1
                __ASM_EMIT("vaddss          %%xmm7, %%xmm5, %%xmm5")        // xmm5 = d11+ k3*s0 + k1*s1
                __ASM_EMIT("vmovss          %%xmm2, 0x1c(%[dst])")
                __ASM_EMIT("vmovss          %%xmm3, 0x20(%[dst])")
                __ASM_EMIT("vmovss          %%xmm1, 0x24(%[dst])")
                __ASM_EMIT("vmovss          %%xmm4, 0x28(%[dst])")
                __ASM_EMIT("vmovss          %%xmm5, 0x2c(%[dst])")
                __ASM_EMIT("vmovss          %%xmm8, 0x34(%[dst])")
                __ASM_EMIT("vmovss          %%xmm9, 0x38(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vmovss          0x00(%[src]), %%xmm0")          // xmm0  = s0
                __ASM_EMIT("vmulss          %%xmm0, %%xmm15, %%xmm15")      // xmm15 = k0*s3
                __ASM_EMIT("vmulss          %%xmm0, %%xmm14, %%xmm14")      // xmm14 = k0*s2
                __ASM_EMIT("vaddss          0x04(%[dst]), %%xmm15, %%xmm1") // xmm1  = d1 + k0*s3
                __ASM_EMIT("vaddss          0x08(%[dst]), %%xmm14, %%xmm2") // xmm2  = d2 + k0*s2
                __ASM_EMIT("vmulss          %%xmm0, %%xmm13, %%xmm13")      // xmm13 = k0*s1
                __ASM_EMIT("vmulss          %%xmm0, %%xmm12, %%xmm12")      // xmm12 = k0*s0
                __ASM_EMIT("vmovss          %%xmm1, 0x04(%[dst])")
                __ASM_EMIT("vmovss          %%xmm2, 0x08(%[dst])")
                __ASM_EMIT("vaddss          0x10(%[dst]), %%xmm13, %%xmm3") // xmm3  = d4 + k0*s1
                __ASM_EMIT("vaddss          0x14(%[dst]), %%xmm12, %%xmm4") // xmm4  = d5 + k0*s0
                __ASM_EMIT("vaddss          0x18(%[dst]), %%xmm0, %%xmm0")  // xmm0  = d6 + s0
                __ASM_EMIT("vaddss          0x1c(%[dst]), %%xmm12, %%xmm5") // xmm5  = d7 + k0*s0
                __ASM_EMIT("vmovss          %%xmm3, 0x10(%[dst])")
                __ASM_EMIT("vmovss          %%xmm4, 0x14(%[dst])")
                __ASM_EMIT("vaddss          0x20(%[dst]), %%xmm13, %%xmm6") // xmm6  = d8 + k1*s0
                __ASM_EMIT("vaddss          0x28(%[dst]), %%xmm14, %%xmm7") // xmm7  = d10+ k2*s0
                __ASM_EMIT("vaddss          0x2c(%[dst]), %%xmm15, %%xmm8") // xmm8  = d11+ k3*s0
                __ASM_EMIT("vmovss          %%xmm0, 0x18(%[dst])")
                __ASM_EMIT("vmovss          %%xmm5, 0x1c(%[dst])")
                __ASM_EMIT("vmovss          %%xmm6, 0x20(%[dst])")
                __ASM_EMIT("vmovss          %%xmm7, 0x28(%[dst])")
                __ASM_EMIT("vmovss          %%xmm8, 0x2c(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_3x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12", "%xmm13", "%xmm14", "%xmm15"
            );
        }

        // Lanczos kernel 3x3: 9 SSE registers
        IF_ARCH_X86(
            static const float lanczos_3x3[] __lsp_aligned32 =
            {
                // Shifted by 0 left (head)
                +0.0000000000000000f,
                +0.0126609519658153f,
                +0.0310789306368038f,
                +0.0000000000000000f,

                // Shifted by 1 left (tail)
                +0.0126609519658153f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // Shifted by 0 left
                -0.0933267410806225f,
                -0.1458230329384726f,
                +0.0000000000000000f,
                +0.3807169003008463f,

                +0.8103009258121772f,
                +1.0000000000000000f,
                +0.8103009258121772f,
                +0.3807169003008463f,

                +0.0000000000000000f,
                -0.1458230329384726f,
                -0.0933267410806225f,
                +0.0000000000000000f,

                +0.0310789306368038f,
                +0.0126609519658153f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // Shifted by 1 left
                +0.0126609519658153f,
                +0.0310789306368038f,
                +0.0000000000000000f,
                -0.0933267410806225f,

                -0.1458230329384726f,
                +0.0000000000000000f,
                +0.3807169003008463f,
                +0.8103009258121772f,

                +1.0000000000000000f,
                +0.8103009258121772f,
                +0.3807169003008463f,
                +0.0000000000000000f,

                -0.1458230329384726f,
                -0.0933267410806225f,
                +0.0000000000000000f,
                +0.0310789306368038f
            };
        )

        void lanczos_resample_3x3(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM (
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm2")    // xmm2 = m0
                __ASM_EMIT("vmulss          0x10(%[k]), %%xmm1, %%xmm3")    // xmm3 = m5
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm4")    // ymm4 = m1
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm0, %%ymm5")    // ymm5 = m2
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm1, %%ymm6")    // ymm6 = m3
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm1, %%ymm7")    // ymm7 = m4
                __ASM_EMIT("vaddps          %%ymm6, %%ymm4, %%ymm4")        // ymm4 = m1+m3
                __ASM_EMIT("vaddps          %%ymm7, %%ymm5, %%ymm5")        // ymm5 = m2+m4
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vaddss          0x50(%[dst]), %%xmm3, %%xmm3")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("vmovss          %%xmm3, 0x50(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm2")   // xmm2 = m0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm4")   // ymm4 = m1
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm0, %%ymm5")   // ymm5 = m2
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_3x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM (
                // 2x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%xmm8")
                __ASM_EMIT("vmovss          0x10(%[k]), %%xmm9")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm11")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm12")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%ymm13")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          %%xmm8, %%xmm0, %%xmm2")        // xmm2 = m0
                __ASM_EMIT("vmulss          %%xmm9, %%xmm1, %%xmm3")        // xmm3 = m5
                __ASM_EMIT("vmulps          %%ymm10, %%ymm0, %%ymm4")       // ymm4 = m1
                __ASM_EMIT("vmulps          %%ymm11, %%ymm0, %%ymm5")       // ymm5 = m2
                __ASM_EMIT("vmulps          %%ymm12, %%ymm1, %%ymm6")       // ymm6 = m3
                __ASM_EMIT("vmulps          %%ymm13, %%ymm1, %%ymm7")       // ymm7 = m4
                __ASM_EMIT("vaddps          %%ymm6, %%ymm4, %%ymm4")        // ymm4 = m1+m3
                __ASM_EMIT("vaddps          %%ymm7, %%ymm5, %%ymm5")        // ymm5 = m2+m4
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vaddss          0x50(%[dst]), %%xmm3, %%xmm3")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("vmovss          %%xmm3, 0x50(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          %%xmm8, %%xmm0, %%xmm2")        // xmm2 = m0
                __ASM_EMIT("vmulps          %%ymm10, %%ymm0, %%ymm4")       // ymm4 = m1
                __ASM_EMIT("vmulps          %%ymm11, %%ymm0, %%ymm5")       // ymm5 = m2
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_3x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12", "%xmm13"
            );
        }

        // Lanczos kernel 3x3: 6 AVX registers
        IF_ARCH_X86(
            static const float lanczos_3x4[] __lsp_aligned32 =
            {
                // k0 k5
                +0.0000000000000000f,
                -0.0067568495254777f,
                -0.0157944094156391f,
                +0.0000000000000000f,

                +0.0427448743491113f,
                +0.0000000000000000f,
                -0.0157944094156391f,
                -0.0067568495254777f,

                // k1 k2
                +0.0427448743491113f,
                +0.0622703182267308f,
                +0.0000000000000000f,
                -0.1220498237243924f,
                -0.1709794973964449f,
                +0.0000000000000000f,
                +0.3948602353909778f,
                +0.8175787925827955f,

                // k3 k4
                +1.0000000000000000f,
                +0.8175787925827955f,
                +0.3948602353909778f,
                +0.0000000000000000f,
                -0.1709794973964449f,
                -0.1220498237243924f,
                +0.0000000000000000f,
                +0.0622703182267308f,

                // shifted k0 k1
                -0.0067568495254777f,
                -0.0157944094156391f,
                +0.0000000000000000f,
                +0.0427448743491113f,
                +0.0622703182267308f,
                +0.0000000000000000f,
                -0.1220498237243924f,
                -0.1709794973964449f,

                // shifted k2 k3
                +0.0000000000000000f,
                +0.3948602353909778f,
                +0.8175787925827955f,
                +1.0000000000000000f,
                +0.8175787925827955f,
                +0.3948602353909778f,
                +0.0000000000000000f,
                -0.1709794973964449f,

                // shifted k4 k5
                -0.1220498237243924f,
                +0.0000000000000000f,
                +0.0622703182267308f,
                +0.0427448743491113f,
                +0.0000000000000000f,
                -0.0157944094156391f,
                -0.0067568495254777f,
                +0.0000000000000000f

            };
        )

        void lanczos_resample_3x4(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM (
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1

                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm6")    // xmm6 = k0 * s0
                __ASM_EMIT("vmulps          0x10(%[k]), %%xmm0, %%xmm7")    // xmm7 = k5 * s0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm2")    // ymm2 = [k1 k2] * s0
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm0, %%ymm3")    // ymm3 = [k3 k4] * s0
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm1, %%ymm4")    // ymm4 = [k0 k1] * s1
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm1, %%ymm5")    // ymm5 = [k2 k3] * s1
                __ASM_EMIT("vaddps          %%ymm4, %%ymm2, %%ymm2")        // ymm2 = [k1 k2] * s0 + [k0 k1] * s1
                __ASM_EMIT("vaddps          %%ymm5, %%ymm3, %%ymm3")        // ymm3 = [k3 k4] * s0 + [k2 k3] * s1
                __ASM_EMIT("vmulps          0xa0(%[k]), %%xmm1, %%xmm4")    // xmm4 = k4 * s1
                __ASM_EMIT("vmulps          0xb0(%[k]), %%xmm1, %%xmm5")    // xmm5 = k5 * s1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm6, %%xmm6")  // xmm6 = d0 + k0 * s0
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm2, %%ymm2")  // ymm2 = [d1 d2] + [k1 k2] * s0 + [k0 k1] * s1
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm3, %%ymm3")  // ymm3 = [d3 d4] + [k3 k4] * s0 + [k2 k3] * s1
                __ASM_EMIT("vaddps          0x50(%[dst]), %%xmm7, %%xmm7")  // xmm7 = d5 + k5 * s0
                __ASM_EMIT("vaddps          0x60(%[dst]), %%xmm5, %%xmm5")  // xmm5 = d6 + k5 * s1
                __ASM_EMIT("vaddps          %%xmm4, %%xmm7, %%xmm7")        // xmm7 = d5 + k5 * s0 + k4 * s1

                __ASM_EMIT("vmovups         %%xmm6, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x30(%[dst])")
                __ASM_EMIT("vmovups         %%xmm7, 0x50(%[dst])")
                __ASM_EMIT("vmovups         %%xmm5, 0x60(%[dst])")

                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")         // ymm0 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm2")   // xmm2 = k0 * s0
                __ASM_EMIT("vmulps          0x10(%[k]), %%xmm0, %%xmm5")   // xmm5 = k5 * s0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm3")   // ymm3 = [k1 k2] * s0
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm0, %%ymm4")   // ymm4 = [k3 k4] * s0

                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0x50(%[dst]), %%xmm5, %%xmm5")

                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x30(%[dst])")
                __ASM_EMIT("vmovups         %%xmm5, 0x50(%[dst])")

                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_3x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        // Lanczos kernel 4x2: 4 SSE registers
        IF_ARCH_X86(
            static const float lanczos_4x2[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                -0.0179051851263444f,
                -0.0636843520278618f,
                -0.0847248039068907f,
                +0.0000000000000000f,
                +0.2353466775191407f,
                +0.5731591682507563f,
                +0.8773540711908775f,

                +1.0000000000000000f,
                +0.8773540711908775f,
                +0.5731591682507563f,
                +0.2353466775191407f,
                +0.0000000000000000f,
                -0.0847248039068907f,
                -0.0636843520278618f,
                -0.0179051851263444f
            };
        )

        void lanczos_resample_4x2(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm2")    // xmm2 = m0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm1, %%ymm5")    // ymm5 = m3
                __ASM_EMIT("vmulps          0x10(%[k]), %%ymm0, %%ymm3")    // ymm3 = m1
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm1, %%ymm6")    // ymm6 = m4
                __ASM_EMIT("vmulps          0x30(%[k]), %%xmm0, %%xmm4")    // xmm4 = m2
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm6, %%ymm6")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm5, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm6, %%ymm4")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x30(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm0, %%ymm1")    // xmm1 = m0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm2")    // ymm2 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_4x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM(
                // 2x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm8")
                __ASM_EMIT("vmovups         0x10(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x30(%[k]), %%xmm11")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          %%xmm8, %%xmm0, %%xmm2")        // xmm2 = m0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm1, %%ymm5")        // ymm5 = m3
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm0, %%ymm3")        // ymm3 = m1
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm1, %%ymm6")       // ymm6 = m4
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm5, %%ymm3")
                __ASM_EMIT("vmulps          %%xmm11, %%xmm0, %%xmm4")       // xmm4 = m2
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm6, %%ymm6")
                __ASM_EMIT("vaddps          %%ymm4, %%ymm6, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm3, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x30(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm0, %%ymm1")        // xmm1 = m0
                __ASM_EMIT("vmulps          %%ymm10, %%ymm0, %%ymm2")       // ymm2 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_4x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_4x3[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                +0.0073559260471942f,
                +0.0243170840741611f,
                +0.0300210914495816f,
                +0.0000000000000000f,
                -0.0677913359005429f,
                -0.1350949115231170f,
                -0.1328710183650640f,

                +0.0000000000000000f,
                +0.2701898230462341f,
                +0.6079271018540265f,
                +0.8900670517104946f,
                +1.0000000000000000f,
                +0.8900670517104946f,
                +0.6079271018540265f,
                +0.2701898230462341f,

                +0.0000000000000000f,
                -0.1328710183650640f,
                -0.1350949115231170f,
                -0.0677913359005429f,
                +0.0000000000000000f,
                +0.0300210914495816f,
                +0.0243170840741611f,
                +0.0073559260471942f
            };
        )

        void lanczos_resample_4x3(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          0x00(%[k]), %%xmm0, %%xmm2")    // xmm2 = m0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm1, %%ymm3")    // ymm3 = m4
                __ASM_EMIT("vmulps          0x10(%[k]), %%ymm0, %%ymm4")    // ymm4 = m1
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm1, %%ymm5")    // ymm5 = m5
                __ASM_EMIT("vmulps          0x30(%[k]), %%ymm0, %%ymm6")    // ymm6 = m2
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm1, %%ymm1")    // ymm1 = m6
                __ASM_EMIT("vmulps          0x50(%[k]), %%xmm0, %%xmm0")    // ymm0 = m3
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vaddps          0x50(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm4, %%ymm3")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm6, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm1, %%ymm0, %%ymm1")
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x10(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x50(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm0, %%ymm1")    // xmm1 = m0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm0, %%ymm2")    // ymm2 = m1
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm0, %%ymm3")    // ymm3 = m2
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x40(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_4x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM(
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm8")
                __ASM_EMIT("vmovups         0x10(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm10")
                __ASM_EMIT("vmovups         0x30(%[k]), %%ymm11")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm12")
                __ASM_EMIT("vmovaps         0x50(%[k]), %%xmm13")
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm1")          // ymm1 = s1
                __ASM_EMIT("vmulps          %%xmm8, %%xmm0, %%xmm2")        // xmm2 = m0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm1, %%ymm3")        // ymm3 = m4
                __ASM_EMIT("vaddps          0x00(%[dst]), %%xmm2, %%xmm2")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm0, %%ymm4")        // ymm4 = m1
                __ASM_EMIT("vmulps          %%ymm10, %%ymm1, %%ymm5")       // ymm5 = m5
                __ASM_EMIT("vaddps          0x10(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm0, %%ymm6")       // ymm6 = m2
                __ASM_EMIT("vmovups         %%xmm2, 0x00(%[dst])")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm4, %%ymm3")
                __ASM_EMIT("vmulps          %%ymm12, %%ymm1, %%ymm1")       // ymm1 = m6
                __ASM_EMIT("vaddps          0x30(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmulps          %%xmm13, %%xmm0, %%xmm0")       // ymm0 = m3
                __ASM_EMIT("vmovups         %%ymm3, 0x10(%[dst])")
                __ASM_EMIT("vaddps          0x50(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          %%ymm5, %%ymm6, %%ymm5")
                __ASM_EMIT("vaddps          %%ymm1, %%ymm0, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm5, 0x30(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x50(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              3f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm0, %%ymm1")        // xmm1 = m0
                __ASM_EMIT("vmulps          %%ymm10, %%ymm0, %%ymm2")       // ymm2 = m1
                __ASM_EMIT("vmulps          %%ymm12, %%ymm0, %%ymm3")       // ymm3 = m2
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x40(%[dst])")
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_4x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12", "%xmm13"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 4x4: 4 AVX registers
            static const float lanczos_4x4[] __lsp_aligned32 =
            {
                // +0x0000
                // k0 k1
                +0.0000000000000000f,
                -0.0039757442382413f,
                -0.0126608778212387f,
                -0.0150736176408234f,

                +0.0000000000000000f,
                +0.0315083921595442f,
                +0.0599094833772629f,
                +0.0555206000541729f,

                // k2 k3
                +0.0000000000000000f,
                -0.0917789511099593f,
                -0.1664152316035080f,
                -0.1525006180521938f,

                +0.0000000000000000f,
                +0.2830490423665725f,
                +0.6203830132406946f,
                +0.8945424536042901f,

                // k4 k5
                +1.0000000000000000f,
                +0.8945424536042901f,
                +0.6203830132406946f,
                +0.2830490423665725f,

                +0.0000000000000000f,
                -0.1525006180521938f,
                -0.1664152316035080f,
                -0.0917789511099593f,

                // k6 k7
                +0.0000000000000000f,
                +0.0555206000541729f,
                +0.0599094833772629f,
                +0.0315083921595442f,

                +0.0000000000000000f,
                -0.0150736176408234f,
                -0.0126608778212387f,
                -0.0039757442382413f,

                // +0x0080
                // 0 k0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                +0.0000000000000000f,
                -0.0039757442382413f,
                -0.0126608778212387f,
                -0.0150736176408234f,

                // k1 k2
                +0.0000000000000000f,
                +0.0315083921595442f,
                +0.0599094833772629f,
                +0.0555206000541729f,

                +0.0000000000000000f,
                -0.0917789511099593f,
                -0.1664152316035080f,
                -0.1525006180521938f,

                // k3 k4
                +0.0000000000000000f,
                +0.2830490423665725f,
                +0.6203830132406946f,
                +0.8945424536042901f,

                +1.0000000000000000f,
                +0.8945424536042901f,
                +0.6203830132406946f,
                +0.2830490423665725f,

                // k5 k6
                +0.0000000000000000f,
                -0.1525006180521938f,
                -0.1664152316035080f,
                -0.0917789511099593f,

                +0.0000000000000000f,
                +0.0555206000541729f,
                +0.0599094833772629f,
                +0.0315083921595442f,

                // k7 0
                +0.0000000000000000f,
                -0.0150736176408234f,
                -0.0126608778212387f,
                -0.0039757442382413f,

                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        )

        void lanczos_resample_4x4(float *dst, const float *src, size_t count)
        {
            /*
                k0 k1 | k2 k3 | k4 k5 | k6 k7               * s0
                   k0 | k1 k2 | k3 k4 | k5 k6 | k7          * s1
             */

            ARCH_X86_ASM(
                // 2x blocks
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")

                __ASM_EMIT("vbroadcastss    0x000(%[src]), %%ymm6")         // ymm6 = s0
                __ASM_EMIT("vbroadcastss    0x004(%[src]), %%ymm7")         // ymm7 = s1

                __ASM_EMIT("vmulps          0x000(%[k]), %%ymm6, %%ymm0")   // ymm0 = [k0 k1] * s0
                __ASM_EMIT("vmulps          0x020(%[k]), %%ymm6, %%ymm1")   // ymm1 = [k2 k3] * s0
                __ASM_EMIT("vmulps          0x040(%[k]), %%ymm6, %%ymm2")   // ymm2 = [k4 k5] * s0
                __ASM_EMIT("vmulps          0x060(%[k]), %%ymm6, %%ymm6")   // ymm6 = [k6 k7] * s0
                __ASM_EMIT("vmulps          0x080(%[k]), %%ymm7, %%ymm3")   // ymm3 = [ 0 k0] * s1
                __ASM_EMIT("vmulps          0x0a0(%[k]), %%ymm7, %%ymm4")   // ymm4 = [k1 k2] * s1
                __ASM_EMIT("vmulps          0x0c0(%[k]), %%ymm7, %%ymm5")   // ymm5 = [k3 k4] * s1
                __ASM_EMIT("vaddps          %%ymm3, %%ymm0, %%ymm0")        // ymm0 = [k0 k1] * s0 + [ 0 k0] * s1
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")        // ymm1 = [k2 k3] * s0 + [k1 k2] * s1
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")        // ymm2 = [k4 k5] * s0 + [k3 k4] * s1
                __ASM_EMIT("vmulps          0x0e0(%[k]), %%ymm7, %%ymm3")   // ymm3 = [k5 k6] * s1
                __ASM_EMIT("vmulps          0x100(%[k]), %%ymm7, %%ymm7")   // ymm7 = [k7  0] * s1
                __ASM_EMIT("vaddps          %%ymm3, %%ymm6, %%ymm6")        // ymm6 = [k6 k7] * s0 + [k5 k6] * s1

                __ASM_EMIT("vaddps          0x000(%[dst]), %%ymm0, %%ymm0") // ymm0 = dst + [k0 k1] * s0 + [ 0 k0] * s1
                __ASM_EMIT("vaddps          0x020(%[dst]), %%ymm1, %%ymm1") // ymm1 = dst + [k2 k3] * s0 + [k1 k2] * s1
                __ASM_EMIT("vaddps          0x040(%[dst]), %%ymm2, %%ymm2") // ymm2 = dst + [k4 k5] * s0 + [k3 k4] * s1
                __ASM_EMIT("vaddps          0x060(%[dst]), %%ymm6, %%ymm6") // ymm6 = dst + [k6 k7] * s0 + [k5 k6] * s1
                __ASM_EMIT("vaddps          0x080(%[dst]), %%ymm7, %%ymm7") // ymm7 = dst + [k7  0] * s1

                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm6, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm7, 0x80(%[dst])")

                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")

                // 1x blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("3:")

                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")          // ymm7 = s0

                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm7, %%ymm3")

                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")

                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_4x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_4x16bit[] __lsp_aligned32 =
            {
                // -0x20
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // -0x10
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0x00
                -0.0000000000000000f,
                -0.0005913155824994f,
                -0.0017562465551615f,
                -0.0019547311991183f,

                // +0x10
                +0.0000000000000000f,
                +0.0035810370252689f,
                +0.0063666235011747f,
                +0.0054999971123013f,

                // +0x20
                -0.0000000000000000f,
                -0.0077468699938191f,
                -0.0127368704055724f,
                -0.0103646528127521f,

                // +0x30
                +0.0000000000000000f,
                +0.0134073670073630f,
                +0.0213675350683576f,
                +0.0169449607813781f,

                // +0x40
                -0.0000000000000000f,
                -0.0210708028282491f,
                -0.0330822319797804f,
                -0.0259134834384236f,

                // +0x50
                +0.0000000000000000f,
                +0.0316560836463846f,
                +0.0494191366611535f,
                +0.0385690473915008f,

                // +0x60
                -0.0000000000000000f,
                -0.0470693355038282f,
                -0.0736961923786210f,
                -0.0578341452566130f,

                // +0x70
                +0.0000000000000000f,
                +0.0720386199630128f,
                +0.1146318336501513f,
                +0.0919103958525938f,

                // +0x80
                -0.0000000000000000f,
                -0.1222346296999213f,
                -0.2044393546488325f,
                -0.1754708142381755f,

                // +0x90
                +0.0000000000000000f,
                +0.2973363346214353f,
                +0.6340050064132841f,
                +0.8993910009815614f,

                // +0xa0
                +1.0000000000000000f,
                +0.8993910009815614f,
                +0.6340050064132841f,
                +0.2973363346214353f,

                // +0xb0
                +0.0000000000000000f,
                -0.1754708142381755f,
                -0.2044393546488325f,
                -0.1222346296999213f,

                // +0xc0
                -0.0000000000000000f,
                +0.0919103958525938f,
                +0.1146318336501513f,
                +0.0720386199630128f,

                // +0xd0
                +0.0000000000000000f,
                -0.0578341452566130f,
                -0.0736961923786210f,
                -0.0470693355038282f,

                // +0xe0
                -0.0000000000000000f,
                +0.0385690473915008f,
                +0.0494191366611535f,
                +0.0316560836463846f,

                // +0xf0
                +0.0000000000000000f,
                -0.0259134834384236f,
                -0.0330822319797804f,
                -0.0210708028282491f,

                // +0x100
                -0.0000000000000000f,
                +0.0169449607813781f,
                +0.0213675350683576f,
                +0.0134073670073630f,

                // +0x110
                +0.0000000000000000f,
                -0.0103646528127521f,
                -0.0127368704055724f,
                -0.0077468699938191f,

                // +0x120
                -0.0000000000000000f,
                +0.0054999971123013f,
                +0.0063666235011747f,
                +0.0035810370252689f,

                // +0x130
                +0.0000000000000000f,
                -0.0019547311991183f,
                -0.0017562465551615f,
                -0.0005913155824994f,

                // +0x140
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // +0x150
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        )

        void lanczos_resample_4x16bit(float *dst, const float *src, size_t count)
        {
            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")                  /* ymm0 = [s0 s0] */ \
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm2")                  /* ymm2 = [s1 s1] */ \
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm4")                  /* ymm4 = [s2 s2] */ \
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm6")                  /* ymm6 = [s3 s3] */ \
                /* rows 1 and 2 */ \
                __ASM_EMIT("vmulps          0x20+" off "(%[k]), %%ymm0, %%ymm1")    /* ymm1 = [k6*s0 k7*s0] */ \
                __ASM_EMIT("vmulps          0x10+" off "(%[k]), %%ymm2, %%ymm3")    /* ymm3 = [k5*s1 k6*s1] */ \
                __ASM_EMIT("vmulps          0x00+" off "(%[k]), %%ymm4, %%ymm5")    /* ymm5 = [k4*s2 k5*s2] */ \
                __ASM_EMIT("vmulps         -0x10+" off "(%[k]), %%ymm6, %%ymm7")    /* ymm7 = [k3*s3 k4*s3] */ \
                __ASM_EMIT("vmulps          0x00+" off "(%[k]), %%ymm0, %%ymm0")    /* ymm0 = [k4*s0 k5*s0] */ \
                __ASM_EMIT("vmulps         -0x10+" off "(%[k]), %%ymm2, %%ymm2")    /* ymm2 = [k3*s1 k4*s1] */ \
                __ASM_EMIT("vmulps         -0x20+" off "(%[k]), %%ymm4, %%ymm4")    /* ymm4 = [k2*s2 k3*s2] */ \
                __ASM_EMIT("vmulps         -0x30+" off "(%[k]), %%ymm6, %%ymm6")    /* ymm6 = [k1*s3 k2*s3] */ \
                __ASM_EMIT("vaddps          0x00+" off "(%[dst]), %%ymm0, %%ymm0")  /* ymm0 = [d4+k4*s0 d5+k5*s0] */ \
                __ASM_EMIT("vaddps          0x20+" off "(%[dst]), %%ymm1, %%ymm1")  /* ymm1 = [d6+k6*s0 d7+k7*s0] */ \
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")                /* ymm0 = [d4+k4*s0+k3*s1 d5+k5*s0+k4*s1] */ \
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")                /* ymm1 = [d6+k6*s0+k5*s1 d7+k7*s0+k6*s1] */ \
                __ASM_EMIT("vaddps          %%ymm4, %%ymm0, %%ymm0")                /* ymm0 = [d4+k4*s0+k3*s1+k2*s2 d5+k5*s0+k4*s1+k3*s2] */ \
                __ASM_EMIT("vaddps          %%ymm5, %%ymm1, %%ymm1")                /* ymm1 = [d6+k6*s0+k5*s1+k4*s2 d7+k7*s0+k6*s1+k5*s2] */ \
                __ASM_EMIT("vaddps          %%ymm6, %%ymm0, %%ymm0")                /* ymm0 = [d4+k4*s0+k3*s1+k2*s2+k1*s3 d5+k5*s0+k4*s1+k3*s2+k2*s3] */ \
                __ASM_EMIT("vaddps          %%ymm7, %%ymm1, %%ymm1")                /* ymm1 = [d6+k6*s0+k5*s1+k4*s2+k3*s3 d7+k7*s0+k6*s1+k5*s2+k4*s3] */ \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])")

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  k0 k1 k2 k3 | k4 k5 k6 k7 | k8  k9 k10 k11 | k12 k13 k14 k15 | k16 k17 k18 k19 |              * s0
                     k0 k1 k2 | k3 k4 k5 k6 | k7  k8  k9 k10 | k11 k12 k13 k14 | k15 k16 k17 k18 | k19          * s1
                        k0 k1 | k2 k3 k4 k5 | k6  k7  k8  k9 | k10 k11 k12 k13 | k14 k15 k16 k17 | k18 k19      * s2
                           k0 | k1 k2 k3 k4 | k5  k6  k7  k8 |  k9 k10 k11 k12 | k13 k14 k15 k16 | k17 k18 k19  * s3

                  0x00          0x40          0x80             0xc0              0x100             0x140
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                // Part 0
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm2")              // ymm2 = [s0 s0]
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm3")              // ymm3 = [s1 s1]
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm4")              // ymm4 = [s2 s2]
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm5")              // ymm5 = [s3 s3]
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm2, %%ymm6")        // ymm6 = [k2*s0 k3*s0]
                __ASM_EMIT("vmulps          0x10(%[k]), %%ymm3, %%ymm7")        // ymm7 = [k1*s1 k2*s1]
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm4, %%ymm4")        // ymm4 = [k0*s2 k1*s2]
                __ASM_EMIT("vmulps         -0x10(%[k]), %%ymm5, %%ymm5")        // ymm5 = [ 0*s3 k0*s3]
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm2, %%ymm2")        // ymm2 = [k0*s0 k1*s0]
                __ASM_EMIT("vmulps         -0x10(%[k]), %%ymm3, %%ymm3")        // ymm3 = [ 0*s1 k0*s1]
                __ASM_EMIT("vaddps          %%ymm7, %%ymm6, %%ymm6")            // ymm6 = [k2*s0+k1*s1 k3*s0+k2*s1]
                __ASM_EMIT("vaddps          %%ymm5, %%ymm4, %%ymm4")            // ymm4 = [k0*s2 k1*s2+k0*s3]
                __ASM_EMIT("vaddps          %%ymm3, %%ymm2, %%ymm2")            // ymm2 = [k0*s0 k1*s0+k0*s1]
                __ASM_EMIT("vaddps          %%ymm6, %%ymm4, %%ymm4")            // ymm4 = [k2*s0+k1*s1+k0*s2 k3*s0+k2*s1+k1*s2+k0*s3]
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm2, %%ymm0")      // ymm0 = [d0+k0*s0 d1+k1*s0+k0*s1]
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm4, %%ymm1")      // ymm1 = [d2+k2*s0+k1*s1+k0*s2 d3+k3*s0+k2*s1+k1*s2+k0*s3]
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")

                // Parts 1-4
                MIDDLE_PART_X4("0x40")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0xc0")
                MIDDLE_PART_X4("0x100")
//
                // Part 5
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm2")              // ymm2 = [s1 s1]
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm3")              // ymm3 = [s2 s2]
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm4")              // ymm4 = [s3 s3]
                __ASM_EMIT("vmulps          0x130(%[k]), %%ymm2, %%ymm2")       // ymm2 = [k19*s1 0*s1]
                __ASM_EMIT("vmulps          0x130(%[k]), %%ymm4, %%ymm5")       // ymm5 = [k19*s3 0*s3]
                __ASM_EMIT("vmulps          0x120(%[k]), %%ymm3, %%ymm3")       // ymm3 = [k18*s2 k19*s2]
                __ASM_EMIT("vmulps          0x110(%[k]), %%ymm4, %%ymm4")       // ymm4 = [k17*s3 k18*s3]
                __ASM_EMIT("vaddps          %%ymm3, %%ymm2, %%ymm2")            // ymm2 = [k19*s1+k18*s2 k19*s2]
                __ASM_EMIT("vaddps          0x140(%[dst]), %%ymm4, %%ymm0")     // ymm0 = [d0+k17*s3 d1+k18*s3]
                __ASM_EMIT("vaddps          0x160(%[dst]), %%ymm5, %%ymm1")     // ymm1 = [d2+k19*s3 d3]
                __ASM_EMIT("vaddps          %%ymm2, %%ymm0, %%ymm0")            // ymm0 = [d0+k19*s1+k18*s2+k17*s3 d1+k19*s2+k18*s3]
                __ASM_EMIT("vmovups         %%ymm0, 0x140(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x160(%[dst])")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")              // ymm7 = s0
                // Part 0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm7, %%ymm0")        // ymm0 = [k0*s0 k1*s0]
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm7, %%ymm1")        // ymm1 = [k2*s0 k3*s0]
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm7, %%ymm2")        // ymm2 = [k4*s0 k5*s0]
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm7, %%ymm3")        // ymm3 = [k6*s0 k7*s0]
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm7, %%ymm4")        // ymm4 = [k8*s0 k9*s0]
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")      // ymm0 = [d0+k0*s0 d1+k1*s0]
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")      // ymm1 = [d2+k2*s0 d3+k3*s0]
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")      // ymm2 = [d4+k4*s0 d5+k5*s0]
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")      // ymm3 = [d6+k6*s0 d7+k7*s0]
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")      // ymm4 = [d8+k8*s0 d9+k9*s0]
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                // Part 1
                __ASM_EMIT("vmulps          0xa0(%[k]), %%ymm7, %%ymm0")        // ymm0 = [k0*s0 k1*s0]
                __ASM_EMIT("vmulps          0xc0(%[k]), %%ymm7, %%ymm1")        // ymm1 = [k2*s0 k3*s0]
                __ASM_EMIT("vmulps          0xe0(%[k]), %%ymm7, %%ymm2")        // ymm2 = [k4*s0 k5*s0]
                __ASM_EMIT("vmulps          0x100(%[k]), %%ymm7, %%ymm3")       // ymm3 = [k6*s0 k7*s0]
                __ASM_EMIT("vmulps          0x120(%[k]), %%ymm7, %%ymm4")       // ymm4 = [k8*s0 k9*s0]
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm0, %%ymm0")      // ymm0 = [d0+k0*s0 d1+k1*s0]
                __ASM_EMIT("vaddps          0xc0(%[dst]), %%ymm1, %%ymm1")      // ymm1 = [d2+k2*s0 d3+k3*s0]
                __ASM_EMIT("vaddps          0xe0(%[dst]), %%ymm2, %%ymm2")      // ymm2 = [d4+k4*s0 d5+k5*s0]
                __ASM_EMIT("vaddps          0x100(%[dst]), %%ymm3, %%ymm3")     // ymm3 = [d6+k6*s0 d7+k7*s0]
                __ASM_EMIT("vaddps          0x120(%[dst]), %%ymm4, %%ymm4")     // ymm4 = [d8+k8*s0 d9+k9*s0]
                __ASM_EMIT("vmovups         %%ymm0, 0xa0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0xc0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0xe0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x100(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x120(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_4x16bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X4
        }

        void lanczos_resample_4x16bit_fma3(float *dst, const float *src, size_t count)
        {
            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("vmovups         0x00+" off "(%[dst]), %%ymm0")          /* ymm0 = [d0 d1] */ \
                __ASM_EMIT("vmovups         0x20+" off "(%[dst]), %%ymm1")          /* ymm1 = [d2 d3] */ \
                __ASM_EMIT("vfmadd231ps     0x00+" off "(%[k]), %%ymm2, %%ymm0")    /* ymm0 = [d0+k4*s0 d1+k5*s0] */ \
                __ASM_EMIT("vfmadd231ps     0x20+" off "(%[k]), %%ymm2, %%ymm1")    /* ymm1 = [d2+k6*s0 d2+k7*s0] */ \
                __ASM_EMIT("vfmadd231ps    -0x10+" off "(%[k]), %%ymm3, %%ymm0")    /* ymm0 = [d0+k4*s0+k3*s1 d1+k5*s0+k4*s1] */ \
                __ASM_EMIT("vfmadd231ps     0x10+" off "(%[k]), %%ymm3, %%ymm1")    /* ymm1 = [d2+k6*s0+k5*s1 d2+k7*s0+k6*s1] */ \
                __ASM_EMIT("vfmadd231ps    -0x20+" off "(%[k]), %%ymm4, %%ymm0")    /* ymm0 = [d0+k4*s0+k3*s1+k2*s2 d1+k5*s0+k4*s1+k3*s2] */ \
                __ASM_EMIT("vfmadd231ps     0x00+" off "(%[k]), %%ymm4, %%ymm1")    /* ymm1 = [d2+k6*s0+k5*s1+k4*s2 d2+k7*s0+k6*s1+k5*s2] */ \
                __ASM_EMIT("vfmadd231ps    -0x30+" off "(%[k]), %%ymm5, %%ymm0")    /* ymm0 = [d0+k4*s0+k3*s1+k2*s2+k1*s3 d1+k5*s0+k4*s1+k3*s2+k2*s3] */ \
                __ASM_EMIT("vfmadd231ps    -0x10+" off "(%[k]), %%ymm5, %%ymm1")    /* ymm1 = [d2+k6*s0+k5*s1+k4*s2+k3*s3 d2+k7*s0+k6*s1+k5*s2+k4*s3] */ \
                __ASM_EMIT("vmovups         %%ymm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("vmovups         %%ymm1, 0x20+" off "(%[dst])")

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  k0 k1 k2 k3 | k4 k5 k6 k7 | k8  k9 k10 k11 | k12 k13 k14 k15 | k16 k17 k18 k19 |              * s0
                     k0 k1 k2 | k3 k4 k5 k6 | k7  k8  k9 k10 | k11 k12 k13 k14 | k15 k16 k17 k18 | k19          * s1
                        k0 k1 | k2 k3 k4 k5 | k6  k7  k8  k9 | k10 k11 k12 k13 | k14 k15 k16 k17 | k18 k19      * s2
                           k0 | k1 k2 k3 k4 | k5  k6  k7  k8 |  k9 k10 k11 k12 | k13 k14 k15 k16 | k17 k18 k19  * s3

                  0x00          0x40          0x80             0xc0              0x100             0x140
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")

                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm2")              // ymm2 = [s0 s0]
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm3")              // ymm3 = [s1 s1]
                __ASM_EMIT("vbroadcastss    0x08(%[src]), %%ymm4")              // ymm4 = [s2 s2]
                __ASM_EMIT("vbroadcastss    0x0c(%[src]), %%ymm5")              // ymm5 = [s3 s3]

                // Part 0
                __ASM_EMIT("vmovups         0x00(%[dst]), %%ymm0")              // ymm0 = [d0 d1]
                __ASM_EMIT("vmovups         0x20(%[dst]), %%ymm1")              // ymm1 = [d2 d3]
                __ASM_EMIT("vfmadd231ps     0x00(%[k]), %%ymm2, %%ymm0")        // ymm0 = [d0+k0*s0 d1+k1*s0]
                __ASM_EMIT("vfmadd231ps     0x20(%[k]), %%ymm2, %%ymm1")        // ymm1 = [d2+k2*s0 d3+k3*s0]
                __ASM_EMIT("vfmadd231ps    -0x10(%[k]), %%ymm3, %%ymm0")        // ymm0 = [d0+k0*s0 d1+k1*s0+k0*s1]
                __ASM_EMIT("vfmadd231ps     0x10(%[k]), %%ymm3, %%ymm1")        // ymm1 = [d2+k2*s0+k1*s1 d3+k3*s0+k2*s1]
                __ASM_EMIT("vfmadd231ps     0x00(%[k]), %%ymm4, %%ymm1")        // ymm1 = [d2+k2*s0+k1*s1+k0*s2 d3+k3*s0+k2*s1+k1*s2]
                __ASM_EMIT("vfmadd231ps    -0x10(%[k]), %%ymm5, %%ymm1")        // ymm1 = [d2+k2*s0+k1*s1+k0*s2 d3+k3*s0+k2*s1+k1*s2+k0*s3]
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")

                // Parts 1-4
                MIDDLE_PART_X4("0x40")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0xc0")
                MIDDLE_PART_X4("0x100")
//
                // Part 5
                __ASM_EMIT("vmovups         0x140(%[dst]), %%ymm0")             // ymm0 = [d0 d1]
                __ASM_EMIT("vmovups         0x160(%[dst]), %%ymm1")             // ymm1 = [d2 d3]
                __ASM_EMIT("vfmadd231ps     0x130(%[k]), %%ymm3, %%ymm0")       // ymm0 = [d0+k19*s1 d1]
                __ASM_EMIT("vfmadd231ps     0x130(%[k]), %%ymm5, %%ymm1")       // ymm1 = [d2+k19*s3 d3]
                __ASM_EMIT("vfmadd231ps     0x120(%[k]), %%ymm4, %%ymm0")       // ymm0 = [d0+k19*s1+k18*s2 d1+k19*s2]
                __ASM_EMIT("vfmadd231ps     0x110(%[k]), %%ymm5, %%ymm0")       // ymm0 = [d0+k19*s1+k18*s2+k17*s3 d1+k19*s2+k18*s3]
                __ASM_EMIT("vmovups         %%ymm0, 0x140(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x160(%[dst])")

                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("jae             1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add             $3, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("3:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")              // ymm7 = s0
                // Part 0
                __ASM_EMIT("vmovups         0x00(%[dst]), %%ymm0")              // ymm0 = [d0 d1]
                __ASM_EMIT("vmovups         0x20(%[dst]), %%ymm1")              // ymm0 = [d2 d3]
                __ASM_EMIT("vmovups         0x40(%[dst]), %%ymm2")              // ymm0 = [d4 d5]
                __ASM_EMIT("vmovups         0x60(%[dst]), %%ymm3")              // ymm0 = [d6 d7]
                __ASM_EMIT("vmovups         0x80(%[dst]), %%ymm4")              // ymm0 = [d8 d9]
                __ASM_EMIT("vfmadd231ps     0x00(%[k]), %%ymm7, %%ymm0")        // ymm0 = [d0+k0*s0 d1+k1*s0]
                __ASM_EMIT("vfmadd231ps     0x20(%[k]), %%ymm7, %%ymm1")        // ymm1 = [d2+k2*s0 d3+k3*s0]
                __ASM_EMIT("vfmadd231ps     0x40(%[k]), %%ymm7, %%ymm2")        // ymm2 = [d4+k4*s0 d5+k5*s0]
                __ASM_EMIT("vfmadd231ps     0x60(%[k]), %%ymm7, %%ymm3")        // ymm3 = [d6+k6*s0 d7+k7*s0]
                __ASM_EMIT("vfmadd231ps     0x80(%[k]), %%ymm7, %%ymm4")        // ymm4 = [d8+k8*s0 d9+k9*s0]
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                // Part 1
                __ASM_EMIT("vmovups         0xa0(%[dst]), %%ymm0")              // ymm0 = [d0 d1]
                __ASM_EMIT("vmovups         0xc0(%[dst]), %%ymm1")              // ymm0 = [d2 d3]
                __ASM_EMIT("vmovups         0xe0(%[dst]), %%ymm2")              // ymm0 = [d4 d5]
                __ASM_EMIT("vmovups         0x100(%[dst]), %%ymm3")             // ymm0 = [d6 d7]
                __ASM_EMIT("vmovups         0x120(%[dst]), %%ymm4")             // ymm0 = [d8 d9]
                __ASM_EMIT("vfmadd231ps     0xa0(%[k]), %%ymm7, %%ymm0")        // ymm0 = [d0+k0*s0 d1+k1*s0]
                __ASM_EMIT("vfmadd231ps     0xc0(%[k]), %%ymm7, %%ymm1")        // ymm1 = [d2+k2*s0 d3+k3*s0]
                __ASM_EMIT("vfmadd231ps     0xe0(%[k]), %%ymm7, %%ymm2")        // ymm2 = [d4+k4*s0 d5+k5*s0]
                __ASM_EMIT("vfmadd231ps     0x100(%[k]), %%ymm7, %%ymm3")       // ymm3 = [d6+k6*s0 d7+k7*s0]
                __ASM_EMIT("vfmadd231ps     0x120(%[k]), %%ymm7, %%ymm4")       // ymm4 = [d8+k8*s0 d9+k9*s0]
                __ASM_EMIT("vmovups         %%ymm0, 0xa0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0xc0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0xe0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x100(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x120(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jge             3b")

                // End
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (&lanczos_4x16bit[8])
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X4
        }

        // Lanczos kernel 6x2: 3 AVX registers
        IF_ARCH_X86(
            static const float lanczos_6x2[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                -0.0078021377848166f,
                -0.0315888188312782f,
                -0.0636843520278618f,
                -0.0854897486982225f,
                -0.0719035699814534f,
                +0.0000000000000000f,
                +0.1409309971636486f,

                +0.3419589947928900f,
                +0.5731591682507563f,
                +0.7897204707819555f,
                +0.9440586719628122f,
                +1.0000000000000000f,
                +0.9440586719628122f,
                +0.7897204707819555f,
                +0.5731591682507563f,

                +0.3419589947928900f,
                +0.1409309971636486f,
                +0.0000000000000000f,
                -0.0719035699814534f,
                -0.0854897486982225f,
                -0.0636843520278618f,
                -0.0315888188312782f,
                -0.0078021377848166f
            };
        )

        void lanczos_resample_6x2(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm5")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm6")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm7")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")          // ymm0 = s0
                __ASM_EMIT("vmulps          %%ymm5, %%ymm0, %%ymm1")        // ymm1 = m0
                __ASM_EMIT("vmulps          %%ymm6, %%ymm0, %%ymm2")        // ymm2 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm7, %%ymm0, %%ymm3")        // ymm3 = m2
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x40(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_6x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        // Lanczos kernel 6x3: 4 AVX + 1 SSE registers
        IF_ARCH_X86(
            static const float lanczos_6x3[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                +0.0032875048460955f,
                +0.0126609519658153f,
                +0.0243170840741611f,

                +0.0310789306368038f,
                +0.0248005479513036f,
                +0.0000000000000000f,
                -0.0424907562338176f,

                -0.0933267410806225f,
                -0.1350949115231170f,
                -0.1458230329384726f,
                -0.1049261531488149f,

                +0.0000000000000000f,
                +0.1676517041508127f,
                +0.3807169003008463f,
                +0.6079271018540265f,

                +0.8103009258121772f,
                +0.9500889005216107f,
                +1.0000000000000000f,
                +0.9500889005216107f,

                +0.8103009258121772f,
                +0.6079271018540265f,
                +0.3807169003008463f,
                +0.1676517041508127f,

                +0.0000000000000000f,
                -0.1049261531488149f,
                -0.1458230329384726f,
                -0.1350949115231170f,

                -0.0933267410806225f,
                -0.0424907562338176f,
                +0.0000000000000000f,
                +0.0248005479513036f,

                +0.0310789306368038f,
                +0.0243170840741611f,
                +0.0126609519658153f,
                +0.0032875048460955f
            };
        )

        void lanczos_resample_6x3(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm3")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm4")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm5")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm6")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%xmm7")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm0")
                __ASM_EMIT("vmulps          %%ymm3, %%ymm0, %%ymm1")        // ymm1 = m0
                __ASM_EMIT("vmulps          %%ymm4, %%ymm0, %%ymm2")        // ymm2 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x20(%[dst])")
                __ASM_EMIT("vmulps          %%ymm5, %%ymm0, %%ymm1")        // ymm1 = m2
                __ASM_EMIT("vmulps          %%ymm6, %%ymm0, %%ymm2")        // ymm2 = m3
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%xmm7, %%xmm0, %%xmm0")        // xmm0 = m4
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%ymm1, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%xmm0, 0x80(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_6x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        // Lanczos kernel 6x4: 6 AVX registers
        IF_ARCH_X86(
            static const float lanczos_6x4[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                -0.0018000092949500f,
                -0.0067568495254777f,
                -0.0126608778212387f,
                -0.0157944094156391f,
                -0.0123019137260206f,
                +0.0000000000000000f,
                +0.0200263389720192f,

                +0.0427448743491113f,
                +0.0599094833772629f,
                +0.0622703182267308f,
                +0.0427971267140625f,
                +0.0000000000000000f,
                -0.0597744992948478f,
                -0.1220498237243924f,
                -0.1664152316035080f,

                -0.1709794973964449f,
                -0.1181145298553785f,
                +0.0000000000000000f,
                +0.1776396342037379f,
                +0.3948602353909778f,
                +0.6203830132406946f,
                +0.8175787925827955f,
                +0.9522049170285306f,

                +1.0000000000000000f,
                +0.9522049170285306f,
                +0.8175787925827955f,
                +0.6203830132406946f,
                +0.3948602353909778f,
                +0.1776396342037379f,
                +0.0000000000000000f,
                -0.1181145298553785f,

                -0.1709794973964449f,
                -0.1664152316035080f,
                -0.1220498237243924f,
                -0.0597744992948478f,
                +0.0000000000000000f,
                +0.0427971267140625f,
                +0.0622703182267308f,
                +0.0599094833772629f,

                +0.0427448743491113f,
                +0.0200263389720192f,
                +0.0000000000000000f,
                -0.0123019137260206f,
                -0.0157944094156391f,
                -0.0126608778212387f,
                -0.0067568495254777f,
                -0.0018000092949500f
            };
        )

        void lanczos_resample_6x4(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 1x blocks
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")

                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmulps          0xa0(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0xa0(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_6x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm7"
            );

            ARCH_X86_64_ASM(
                // 1x blocks
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")

                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm7")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm8")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%ymm11")
                __ASM_EMIT("vmovaps         0xa0(%[k]), %%ymm12")

                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm6")

                __ASM_EMIT("vmulps          %%ymm7, %%ymm6, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm8, %%ymm6, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm6, %%ymm2")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm6, %%ymm3")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm6, %%ymm4")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          %%ymm12, %%ymm6, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0xa0(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x18, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_6x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12"
            );
        }

        // Lanczos kernel 8x2: 4 AVX registers
        IF_ARCH_X86(
            static const float lanczos_8x2[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                -0.0043033145538298f,
                -0.0179051851263444f,
                -0.0393892611124141f,
                -0.0636843520278618f,
                -0.0823353965569232f,
                -0.0847248039068907f,
                -0.0600950644541902f,

                +0.0000000000000000f,
                +0.0993408208324369f,
                +0.2353466775191407f,
                +0.3985033193355084f,
                +0.5731591682507563f,
                +0.7396427919997760f,
                +0.8773540711908775f,
                +0.9682457746117045f,

                +1.0000000000000000f,
                +0.9682457746117045f,
                +0.8773540711908775f,
                +0.7396427919997760f,
                +0.5731591682507563f,
                +0.3985033193355084f,
                +0.2353466775191407f,
                +0.0993408208324369f,

                +0.0000000000000000f,
                -0.0600950644541902f,
                -0.0847248039068907f,
                -0.0823353965569232f,
                -0.0636843520278618f,
                -0.0393892611124141f,
                -0.0179051851263444f,
                -0.0043033145538298f
            };
        )

        void lanczos_resample_8x2(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm4")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm5")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm6")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm7")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm3")          // ymm4 = s0
                __ASM_EMIT("vmulps          %%ymm4, %%ymm3, %%ymm0")        // ymm0 = m0
                __ASM_EMIT("vmulps          %%ymm5, %%ymm3, %%ymm1")        // ymm1 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm6, %%ymm3, %%ymm2")        // ymm2 = m2
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm7, %%ymm3, %%ymm3")        // ymm3 = m3
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm8")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm11")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                // 2x blocks
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm3")          // ymm0 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm7")          // ymm7 = s1
                __ASM_EMIT("vmulps          %%ymm8, %%ymm3, %%ymm0")        // ymm0 = m0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm7, %%ymm4")        // ymm4 = m4
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm3, %%ymm1")        // ymm1 = m1
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm7, %%ymm5")        // ymm5 = m5
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm3, %%ymm2")       // ymm2 = m2
                __ASM_EMIT("vaddps          %%ymm4, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm7, %%ymm6")       // ymm6 = m6
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm3, %%ymm3")       // ymm3 = m3
                __ASM_EMIT("vaddps          %%ymm5, %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm7, %%ymm7")       // ymm7 = m7
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vaddps          %%ymm6, %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm7, %%ymm7")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm7, 0x80(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm3")
                __ASM_EMIT("vmulps          %%ymm8, %%ymm3, %%ymm0")        // ymm0 = m0
                __ASM_EMIT("vmulps          %%ymm9, %%ymm3, %%ymm1")        // ymm1 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm3, %%ymm2")       // ymm2 = m2
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm3, %%ymm3")       // ymm3 = m3
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_8x3[] __lsp_aligned32 =
            {
                +0.0000000000000000f,
                +0.0018368899607481f,
                +0.0073559260471942f,
                +0.0155961678435580f,
                +0.0243170840741611f,
                +0.0303079634725070f,
                +0.0300210914495816f,
                +0.0204366616947175f,

                +0.0000000000000000f,
                -0.0305684889733737f,
                -0.0677913359005429f,
                -0.1054383717904384f,
                -0.1350949115231170f,
                -0.1472651639056537f,
                -0.1328710183650640f,
                -0.0849124693704824f,

                +0.0000000000000000f,
                +0.1205345965259870f,
                +0.2701898230462341f,
                +0.4376469925430009f,
                +0.6079271018540265f,
                +0.7642122243343417f,
                +0.8900670517104946f,
                +0.9717147892357163f,

                +1.0000000000000000f,
                +0.9717147892357163f,
                +0.8900670517104946f,
                +0.7642122243343417f,
                +0.6079271018540265f,
                +0.4376469925430009f,
                +0.2701898230462341f,
                +0.1205345965259870f,

                +0.0000000000000000f,
                -0.0849124693704824f,
                -0.1328710183650640f,
                -0.1472651639056537f,
                -0.1350949115231170f,
                -0.1054383717904384f,
                -0.0677913359005429f,
                -0.0305684889733737f,

                +0.0000000000000000f,
                +0.0204366616947175f,
                +0.0300210914495816f,
                +0.0303079634725070f,
                +0.0243170840741611f,
                +0.0155961678435580f,
                +0.0073559260471942f,
                +0.0018368899607481f
            };
        )

        void lanczos_resample_8x3(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm4")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm5")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%ymm6")
                __ASM_EMIT("vmovaps         0xa0(%[k]), %%ymm7")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm3")          // ymm4 = s0
                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm3, %%ymm0")    // ymm0 = m0
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm3, %%ymm1")    // ymm1 = m1
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm4, %%ymm3, %%ymm2")        // ymm2 = m2
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmulps          %%ymm5, %%ymm3, %%ymm0")        // ymm0 = m3
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmulps          %%ymm6, %%ymm3, %%ymm1")        // ymm1 = m4
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm7, %%ymm3, %%ymm2")        // ymm2 = m5
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmovups         %%ymm0, 0x60(%[dst])")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0xa0(%[dst])")
                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM(
                // 1x blocks
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm8")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm11")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%ymm12")
                __ASM_EMIT("vmovaps         0xa0(%[k]), %%ymm13")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jb              2f")
                // 2x blocks
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm6")          // ymm6 = s0
                __ASM_EMIT("vbroadcastss    0x04(%[src]), %%ymm7")          // ymm7 = s1
                __ASM_EMIT("vmulps          %%ymm8, %%ymm6, %%ymm0")        // ymm0 = m0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm7, %%ymm3")        // ymm3 = m6
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm6, %%ymm1")        // ymm1 = m1
                __ASM_EMIT("vmulps          %%ymm9, %%ymm7, %%ymm4")        // ymm4 = m7
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm6, %%ymm2")       // ymm2 = m2
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm7, %%ymm5")       // ymm5 = m8
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm6, %%ymm0")       // ymm0 = m3
                __ASM_EMIT("vaddps          %%ymm4, %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm7, %%ymm3")       // ymm3 = m9
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmulps          %%ymm12, %%ymm6, %%ymm1")       // ymm1 = m4
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm12, %%ymm7, %%ymm4")       // ymm4 = m10
                __ASM_EMIT("vaddps          %%ymm5, %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm13, %%ymm6, %%ymm2")       // ymm2 = m5
                __ASM_EMIT("vmovups         %%ymm0, 0x60(%[dst])")
                __ASM_EMIT("vaddps          %%ymm3, %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%ymm1, 0x80(%[dst])")
                __ASM_EMIT("vmulps          %%ymm13, %%ymm7, %%ymm7")       // ymm7 = m11
                __ASM_EMIT("vaddps          %%ymm4, %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0xc0(%[dst]), %%ymm7, %%ymm7")
                __ASM_EMIT("vmovups         %%ymm2, 0xa0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm7, 0xc0(%[dst])")
                __ASM_EMIT("add             $0x08, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm5")          // ymm4 = s0
                __ASM_EMIT("vmulps          %%ymm8, %%ymm5, %%ymm0")        // ymm0 = m0
                __ASM_EMIT("vmulps          %%ymm9, %%ymm5, %%ymm1")        // ymm1 = m1
                __ASM_EMIT("vmulps          %%ymm10, %%ymm5, %%ymm2")       // ymm2 = m2
                __ASM_EMIT("vmulps          %%ymm11, %%ymm5, %%ymm3")       // ymm3 = m3
                __ASM_EMIT("vmulps          %%ymm12, %%ymm5, %%ymm4")       // ymm4 = m4
                __ASM_EMIT("vmulps          %%ymm13, %%ymm5, %%ymm5")       // ymm5 = m5
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0xa0(%[dst])")
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12", "%xmm13"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 8x4: 8 AVX registers
            static const float lanczos_8x4[] __lsp_aligned16 =
            {
                +0.0000000000000000f,
                -0.0010124148822791f,
                -0.0039757442382413f,
                -0.0082714887261119f,
                -0.0126608778212387f,
                -0.0154958216565010f,
                -0.0150736176408234f,
                -0.0100753105205530f,

                +0.0000000000000000f,
                +0.0145047275409824f,
                +0.0315083921595442f,
                +0.0479233082326825f,
                +0.0599094833772629f,
                +0.0635233253590927f,
                +0.0555206000541729f,
                +0.0341810767869351f,

                +0.0000000000000000f,
                -0.0439036941841078f,
                -0.0917789511099593f,
                -0.1356918370096595f,
                -0.1664152316035080f,
                -0.1746626357901899f,
                -0.1525006180521938f,
                -0.0947284057923417f,

                +0.0000000000000000f,
                +0.1285116137825641f,
                +0.2830490423665725f,
                +0.4518581595035692f,
                +0.6203830132406946f,
                +0.7729246687400148f,
                +0.8945424536042901f,
                +0.9729307018702211f,

                +1.0000000000000000f,
                +0.9729307018702211f,
                +0.8945424536042901f,
                +0.7729246687400148f,
                +0.6203830132406946f,
                +0.4518581595035692f,
                +0.2830490423665725f,
                +0.1285116137825641f,

                +0.0000000000000000f,
                -0.0947284057923417f,
                -0.1525006180521938f,
                -0.1746626357901899f,
                -0.1664152316035080f,
                -0.1356918370096595f,
                -0.0917789511099593f,
                -0.0439036941841078f,

                +0.0000000000000000f,
                +0.0341810767869351f,
                +0.0555206000541729f,
                +0.0635233253590927f,
                +0.0599094833772629f,
                +0.0479233082326825f,
                +0.0315083921595442f,
                +0.0145047275409824f,

                +0.0000000000000000f,
                -0.0100753105205530f,
                -0.0150736176408234f,
                -0.0154958216565010f,
                -0.0126608778212387f,
                -0.0082714887261119f,
                -0.0039757442382413f,
                -0.0010124148822791f
            };
        )

        void lanczos_resample_8x4(float *dst, const float *src, size_t count)
        {
            ARCH_I386_ASM(
                // 1x blocks
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")          // ymm7 = s0

                __ASM_EMIT("vmulps          0x00(%[k]), %%ymm7, %%ymm0")
                __ASM_EMIT("vmulps          0x20(%[k]), %%ymm7, %%ymm1")
                __ASM_EMIT("vmulps          0x40(%[k]), %%ymm7, %%ymm2")
                __ASM_EMIT("vmulps          0x60(%[k]), %%ymm7, %%ymm3")
                __ASM_EMIT("vmulps          0x80(%[k]), %%ymm7, %%ymm4")
                __ASM_EMIT("vmulps          0xa0(%[k]), %%ymm7, %%ymm5")
                __ASM_EMIT("vmulps          0xc0(%[k]), %%ymm7, %%ymm6")
                __ASM_EMIT("vmulps          0xe0(%[k]), %%ymm7, %%ymm7")

                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vaddps          0xc0(%[dst]), %%ymm6, %%ymm6")
                __ASM_EMIT("vaddps          0xe0(%[dst]), %%ymm7, %%ymm7")

                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                __ASM_EMIT("vmovups         %%ymm5, 0xa0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm6, 0xc0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm7, 0xe0(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            ARCH_X86_64_ASM(
                // 1x blocks
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("js              2f")
                __ASM_EMIT("vmovaps         0x00(%[k]), %%ymm8")
                __ASM_EMIT("vmovaps         0x20(%[k]), %%ymm9")
                __ASM_EMIT("vmovaps         0x40(%[k]), %%ymm10")
                __ASM_EMIT("vmovaps         0x60(%[k]), %%ymm11")
                __ASM_EMIT("vmovaps         0x80(%[k]), %%ymm12")
                __ASM_EMIT("vmovaps         0xa0(%[k]), %%ymm13")
                __ASM_EMIT("vmovaps         0xc0(%[k]), %%ymm14")
                __ASM_EMIT("vmovaps         0xe0(%[k]), %%ymm15")

                __ASM_EMIT(".align          16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vbroadcastss    0x00(%[src]), %%ymm7")          // ymm7 = s0

                __ASM_EMIT("vmulps          %%ymm8, %%ymm7, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm9, %%ymm7, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm10, %%ymm7, %%ymm2")
                __ASM_EMIT("vaddps          0x00(%[dst]), %%ymm0, %%ymm0")
                __ASM_EMIT("vmulps          %%ymm11, %%ymm7, %%ymm3")
                __ASM_EMIT("vaddps          0x20(%[dst]), %%ymm1, %%ymm1")
                __ASM_EMIT("vmulps          %%ymm12, %%ymm7, %%ymm4")
                __ASM_EMIT("vmovups         %%ymm0, 0x00(%[dst])")
                __ASM_EMIT("vaddps          0x40(%[dst]), %%ymm2, %%ymm2")
                __ASM_EMIT("vmulps          %%ymm13, %%ymm7, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm1, 0x20(%[dst])")
                __ASM_EMIT("vaddps          0x60(%[dst]), %%ymm3, %%ymm3")
                __ASM_EMIT("vmulps          %%ymm14, %%ymm7, %%ymm6")
                __ASM_EMIT("vmovups         %%ymm2, 0x40(%[dst])")
                __ASM_EMIT("vaddps          0x80(%[dst]), %%ymm4, %%ymm4")
                __ASM_EMIT("vmulps          %%ymm15, %%ymm7, %%ymm7")
                __ASM_EMIT("vmovups         %%ymm3, 0x60(%[dst])")
                __ASM_EMIT("vaddps          0xa0(%[dst]), %%ymm5, %%ymm5")
                __ASM_EMIT("vmovups         %%ymm4, 0x80(%[dst])")
                __ASM_EMIT("vaddps          0xc0(%[dst]), %%ymm6, %%ymm6")
                __ASM_EMIT("vmovups         %%ymm5, 0xa0(%[dst])")
                __ASM_EMIT("vaddps          0xe0(%[dst]), %%ymm7, %%ymm7")
                __ASM_EMIT("vmovups         %%ymm6, 0xc0(%[dst])")
                __ASM_EMIT("vmovups         %%ymm7, 0xe0(%[dst])")

                __ASM_EMIT("add             $0x04, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("dec             %[count]")
                __ASM_EMIT("jns             1b")
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_8x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7",
                  "%xmm8", "%xmm9", "%xmm10", "%xmm11",
                  "%xmm12", "%xmm13", "%xmm14", "%xmm15"
            );
        }

        void downsample_2x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? s1 ?
                __ASM_EMIT("vmovups         0x010(%[src]), %%xmm1")                 // xmm1 = s2 ? s3 ?
                __ASM_EMIT("vmovups         0x020(%[src]), %%xmm2")                 // xmm2 = s4 ? s5 ?
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm3")                 // xmm3 = s6 ? s7 ?
                __ASM_EMIT("vmovups         0x040(%[src]), %%xmm4")                 // xmm4 = s8 ? s9 ?
                __ASM_EMIT("vmovups         0x050(%[src]), %%xmm5")                 // xmm5 = s10 ? s11 ?
                __ASM_EMIT("vmovups         0x060(%[src]), %%xmm6")                 // xmm6 = s12 ? s13 ?
                __ASM_EMIT("vmovups         0x070(%[src]), %%xmm7")                 // xmm7 = s14 ? s15 ?
                __ASM_EMIT("vinsertf128     $1, 0x080(%[src]), %%ymm0, %%ymm0")     // ymm0 = s0 ? s1 ? s16 ? s17
                __ASM_EMIT("vinsertf128     $1, 0x090(%[src]), %%ymm1, %%ymm1")     // ymm1 = s2 ? s3 ? s18 ? s19
                __ASM_EMIT("vinsertf128     $1, 0x0a0(%[src]), %%ymm2, %%ymm2")     // ymm2 = s4 ? s5 ? s20 ? s21
                __ASM_EMIT("vinsertf128     $1, 0x0b0(%[src]), %%ymm3, %%ymm3")     // ymm3 = s6 ? s7 ? s22 ? s23
                __ASM_EMIT("vinsertf128     $1, 0x0c0(%[src]), %%ymm4, %%ymm4")     // ymm4 = s8 ? s9 ? s24 ? s25
                __ASM_EMIT("vinsertf128     $1, 0x0d0(%[src]), %%ymm5, %%ymm5")     // ymm5 = s10 ? s11 ? s26 ? s27
                __ASM_EMIT("vinsertf128     $1, 0x0e0(%[src]), %%ymm6, %%ymm6")     // ymm6 = s12 ? s13 ? s28 ? s29
                __ASM_EMIT("vinsertf128     $1, 0x0f0(%[src]), %%ymm7, %%ymm7")     // ymm7 = s14 ? s15 ? s30 ? s31
                __ASM_EMIT("vshufps         $0x88, %%ymm1, %%ymm0, %%ymm0")         // ymm0 = s0 s1 s2 s3 s17 s17 s18 s19
                __ASM_EMIT("vshufps         $0x88, %%ymm3, %%ymm2, %%ymm2")         // ymm2 = s4 s5 s6 s7 s20 s21 s22 s23
                __ASM_EMIT("vshufps         $0x88, %%ymm5, %%ymm4, %%ymm4")         // ymm4 = s8 s9 s10 s11 s24 s25 s26 s27
                __ASM_EMIT("vshufps         $0x88, %%ymm7, %%ymm6, %%ymm6")         // ymm6 = s12 s13 s14 s15 s28 s29 s30 s31
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vmovups         %%xmm4, 0x020(%[dst])")
                __ASM_EMIT("vmovups         %%xmm6, 0x030(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm0, 0x040(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm2, 0x050(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm4, 0x060(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm6, 0x070(%[dst])")
                __ASM_EMIT("add             $0x100, %[src]")
                __ASM_EMIT("add             $0x80, %[dst]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 16x block
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? s1 ?
                __ASM_EMIT("vmovups         0x010(%[src]), %%xmm1")                 // xmm1 = s2 ? s3 ?
                __ASM_EMIT("vmovups         0x020(%[src]), %%xmm2")                 // xmm2 = s4 ? s5 ?
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm3")                 // xmm3 = s6 ? s7 ?
                __ASM_EMIT("vinsertf128     $1, 0x040(%[src]), %%ymm0, %%ymm0")
                __ASM_EMIT("vinsertf128     $1, 0x050(%[src]), %%ymm1, %%ymm1")
                __ASM_EMIT("vinsertf128     $1, 0x060(%[src]), %%ymm2, %%ymm2")
                __ASM_EMIT("vinsertf128     $1, 0x070(%[src]), %%ymm3, %%ymm3")
                __ASM_EMIT("vshufps         $0x88, %%ymm1, %%ymm0, %%ymm0")
                __ASM_EMIT("vshufps         $0x88, %%ymm3, %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm0, 0x020(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm2, 0x030(%[dst])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0x80, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("4:")
                // 8x block
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? s1 ?
                __ASM_EMIT("vmovups         0x010(%[src]), %%xmm1")                 // xmm1 = s2 ? s3 ?
                __ASM_EMIT("vmovups         0x020(%[src]), %%xmm2")                 // xmm2 = s4 ? s5 ?
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm3")                 // xmm3 = s6 ? s7 ?
                __ASM_EMIT("vshufps         $0x88, %%xmm1, %%xmm0, %%xmm0")
                __ASM_EMIT("vshufps         $0x88, %%xmm3, %%xmm2, %%xmm2")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x40, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("6:")
                // 4x block
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? s1 ?
                __ASM_EMIT("vmovups         0x010(%[src]), %%xmm1")                 // xmm1 = s2 ? s3 ?
                __ASM_EMIT("vshufps         $0x88, %%xmm1, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x20, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("8:")
                // 2x block
                __ASM_EMIT("add             $2, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? s1 ?
                __ASM_EMIT("vshufps         $0x88, %%xmm0, %%xmm0, %%xmm0")         // xmm0 = s0 s1 s0 s1
                __ASM_EMIT("vmovlps         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("add             $0x10, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("10:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              12f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0
                __ASM_EMIT("vmovss          %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("12:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_3x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 32x blocks
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? s1
                __ASM_EMIT("vmovups         0x018(%[src]), %%xmm1")                 // xmm1 = s2 ? ? s3
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm2")                 // xmm2 = s4 ? ? s5
                __ASM_EMIT("vmovups         0x048(%[src]), %%xmm3")                 // xmm3 = s6 ? ? s7
                __ASM_EMIT("vmovups         0x060(%[src]), %%xmm4")                 // xmm4 = s8 ? ? s9
                __ASM_EMIT("vmovups         0x078(%[src]), %%xmm5")                 // xmm5 = s10 ? ? s11
                __ASM_EMIT("vmovups         0x090(%[src]), %%xmm6")                 // xmm6 = s12 ? ? s13
                __ASM_EMIT("vmovups         0x0a8(%[src]), %%xmm7")                 // xmm7 = s14 ? ? s15
                __ASM_EMIT("vinsertf128     $1, 0x0c0(%[src]), %%ymm0, %%ymm0")
                __ASM_EMIT("vinsertf128     $1, 0x0d8(%[src]), %%ymm1, %%ymm1")
                __ASM_EMIT("vinsertf128     $1, 0x0f0(%[src]), %%ymm2, %%ymm2")
                __ASM_EMIT("vinsertf128     $1, 0x108(%[src]), %%ymm3, %%ymm3")
                __ASM_EMIT("vinsertf128     $1, 0x120(%[src]), %%ymm4, %%ymm4")
                __ASM_EMIT("vinsertf128     $1, 0x138(%[src]), %%ymm5, %%ymm5")
                __ASM_EMIT("vinsertf128     $1, 0x150(%[src]), %%ymm6, %%ymm6")
                __ASM_EMIT("vinsertf128     $1, 0x168(%[src]), %%ymm7, %%ymm7")
                __ASM_EMIT("vshufps         $0xcc, %%ymm1, %%ymm0, %%ymm0")         // ymm0 = s0 s1 s2 s3 s17 s17 s18 s19
                __ASM_EMIT("vshufps         $0xcc, %%ymm3, %%ymm2, %%ymm2")         // ymm2 = s4 s5 s6 s7 s20 s21 s22 s23
                __ASM_EMIT("vshufps         $0xcc, %%ymm5, %%ymm4, %%ymm4")         // ymm4 = s8 s9 s10 s11 s24 s25 s26 s27
                __ASM_EMIT("vshufps         $0xcc, %%ymm7, %%ymm6, %%ymm6")         // ymm6 = s12 s13 s14 s15 s28 s29 s30 s31
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vmovups         %%xmm4, 0x020(%[dst])")
                __ASM_EMIT("vmovups         %%xmm6, 0x030(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm0, 0x040(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm2, 0x050(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm4, 0x060(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm6, 0x070(%[dst])")
                __ASM_EMIT("add             $0x180, %[src]")
                __ASM_EMIT("add             $0x80, %[dst]")
                __ASM_EMIT("sub             $32, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 16x block
                __ASM_EMIT("add             $16, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? s1
                __ASM_EMIT("vmovups         0x018(%[src]), %%xmm1")                 // xmm1 = s2 ? ? s3
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm2")                 // xmm2 = s4 ? ? s5
                __ASM_EMIT("vmovups         0x048(%[src]), %%xmm3")                 // xmm3 = s6 ? ? s7
                __ASM_EMIT("vinsertf128     $1, 0x060(%[src]), %%ymm0, %%ymm0")
                __ASM_EMIT("vinsertf128     $1, 0x078(%[src]), %%ymm1, %%ymm1")
                __ASM_EMIT("vinsertf128     $1, 0x090(%[src]), %%ymm2, %%ymm2")
                __ASM_EMIT("vinsertf128     $1, 0x0a8(%[src]), %%ymm3, %%ymm3")
                __ASM_EMIT("vshufps         $0xcc, %%ymm1, %%ymm0, %%ymm0")
                __ASM_EMIT("vshufps         $0xcc, %%ymm3, %%ymm2, %%ymm2")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm0, 0x020(%[dst])")
                __ASM_EMIT("vextractf128    $1, %%ymm2, 0x030(%[dst])")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("add             $0xc0, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("4:")
                // 8x block
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? s1
                __ASM_EMIT("vmovups         0x018(%[src]), %%xmm1")                 // xmm1 = s2 ? ? s3
                __ASM_EMIT("vmovups         0x030(%[src]), %%xmm2")                 // xmm2 = s4 ? ? s5
                __ASM_EMIT("vmovups         0x048(%[src]), %%xmm3")                 // xmm3 = s6 ? ? s7
                __ASM_EMIT("vshufps         $0xcc, %%xmm1, %%xmm0, %%xmm0")
                __ASM_EMIT("vshufps         $0xcc, %%xmm3, %%xmm2, %%xmm2")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x60, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("6:")
                // 4x block
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? s1
                __ASM_EMIT("vmovups         0x018(%[src]), %%xmm1")                 // xmm1 = s2 ? ? s3
                __ASM_EMIT("vshufps         $0xcc, %%xmm1, %%xmm0, %%xmm0")
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x30, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("8:")
                // 2x block
                __ASM_EMIT("add             $2, %[count]")
                __ASM_EMIT("jl              10f")
                __ASM_EMIT("vmovups         0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? s1
                __ASM_EMIT("vshufps         $0xcc, %%xmm0, %%xmm0, %%xmm0")         // xmm0 = s0 s1 s0 s1
                __ASM_EMIT("vmovlps         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("add             $0x18, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("10:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              12f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0
                __ASM_EMIT("vmovss          %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("12:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_4x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x010(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x020(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x030(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x040(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x050(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x070(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovss          0x080(%[src]), %%xmm4")                 // xmm4 = s8 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovss          0x090(%[src]), %%xmm5")                 // xmm5 = s9 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovss          0x0a0(%[src]), %%xmm6")                 // xmm6 = s10 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm1")                // xmm1 = s8 s9 ? ?
                __ASM_EMIT("vmovss          0x0b0(%[src]), %%xmm7")                 // xmm7 = s11 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s10 s11 ? ?
                __ASM_EMIT("vmovss          0x0c0(%[src]), %%xmm4")                 // xmm4 = s12 ? ? ?
                __ASM_EMIT("vmovss          0x0d0(%[src]), %%xmm5")                 // xmm5 = s13 ? ? ?
                __ASM_EMIT("vmovss          0x0e0(%[src]), %%xmm6")                 // xmm6 = s14 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm4")                // xmm4 = s12 s13 ? ?
                __ASM_EMIT("vmovss          0x0f0(%[src]), %%xmm7")                 // xmm7 = s15 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm6")                // xmm6 = s14 s15 ? ?
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm1, %%xmm1")                // xmm3 = s8 s9 s10 s11
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm6, %%xmm4, %%xmm4")                // xmm4 = s12 s13 s14 s15
                __ASM_EMIT("vmovups         %%xmm1, 0x020(%[dst])")
                __ASM_EMIT("vmovups         %%xmm4, 0x030(%[dst])")
                __ASM_EMIT("add             $0x100, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 8x block
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x010(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x020(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x030(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x040(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x050(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x070(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x80, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("4:")
                // 4x block
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x010(%[src]), %%xmm1")                 // xmm1 = s1 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x020(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s2 ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x030(%[src]), %%xmm1, %%xmm1")  // xmm1 = s1 s3 ? ?
                __ASM_EMIT("vunpcklps       %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x40, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("6:")
                // 2x block
                __ASM_EMIT("add             $2, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x010(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovlps         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("add             $0x20, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("8:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              12f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0
                __ASM_EMIT("vmovss          %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("12:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_6x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x018(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x030(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x048(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x078(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x090(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x0a8(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovss          0x0c0(%[src]), %%xmm4")                 // xmm4 = s8 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovss          0x0d8(%[src]), %%xmm5")                 // xmm5 = s9 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovss          0x0f0(%[src]), %%xmm6")                 // xmm6 = s10 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm1")                // xmm1 = s8 s9 ? ?
                __ASM_EMIT("vmovss          0x108(%[src]), %%xmm7")                 // xmm7 = s11 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s10 s11 ? ?
                __ASM_EMIT("vmovss          0x120(%[src]), %%xmm4")                 // xmm4 = s12 ? ? ?
                __ASM_EMIT("vmovss          0x138(%[src]), %%xmm5")                 // xmm5 = s13 ? ? ?
                __ASM_EMIT("vmovss          0x150(%[src]), %%xmm6")                 // xmm6 = s14 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm4")                // xmm4 = s12 s13 ? ?
                __ASM_EMIT("vmovss          0x168(%[src]), %%xmm7")                 // xmm7 = s15 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm6")                // xmm6 = s14 s15 ? ?
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm1, %%xmm1")                // xmm3 = s8 s9 s10 s11
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm6, %%xmm4, %%xmm4")                // xmm4 = s12 s13 s14 s15
                __ASM_EMIT("vmovups         %%xmm1, 0x020(%[dst])")
                __ASM_EMIT("vmovups         %%xmm4, 0x030(%[dst])")
                __ASM_EMIT("add             $0x180, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 8x block
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x018(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x030(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x048(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x078(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x090(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x0a8(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0xc0, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("4:")
                // 4x block
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x018(%[src]), %%xmm1")                 // xmm1 = s1 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x030(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s2 ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x048(%[src]), %%xmm1, %%xmm1")  // xmm1 = s1 s3 ? ?
                __ASM_EMIT("vunpcklps       %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x60, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("6:")
                // 2x block
                __ASM_EMIT("add             $2, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x018(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovlps         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("add             $0x30, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("8:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              12f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0
                __ASM_EMIT("vmovss          %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("12:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_8x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM(
                // 16x blocks
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jb              2f")
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x020(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x040(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x080(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x0a0(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x0c0(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x0e0(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovss          0x100(%[src]), %%xmm4")                 // xmm4 = s8 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovss          0x120(%[src]), %%xmm5")                 // xmm5 = s9 ? ? ?
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovss          0x140(%[src]), %%xmm6")                 // xmm6 = s10 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm1")                // xmm1 = s8 s9 ? ?
                __ASM_EMIT("vmovss          0x160(%[src]), %%xmm7")                 // xmm7 = s11 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s10 s11 ? ?
                __ASM_EMIT("vmovss          0x180(%[src]), %%xmm4")                 // xmm4 = s12 ? ? ?
                __ASM_EMIT("vmovss          0x1a0(%[src]), %%xmm5")                 // xmm5 = s13 ? ? ?
                __ASM_EMIT("vmovss          0x1c0(%[src]), %%xmm6")                 // xmm6 = s14 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm4")                // xmm4 = s12 s13 ? ?
                __ASM_EMIT("vmovss          0x1e0(%[src]), %%xmm7")                 // xmm7 = s15 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm6")                // xmm6 = s14 s15 ? ?
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm1, %%xmm1")                // xmm3 = s8 s9 s10 s11
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("vmovlhps        %%xmm6, %%xmm4, %%xmm4")                // xmm4 = s12 s13 s14 s15
                __ASM_EMIT("vmovups         %%xmm1, 0x020(%[dst])")
                __ASM_EMIT("vmovups         %%xmm4, 0x030(%[dst])")
                __ASM_EMIT("add             $0x200, %[src]")
                __ASM_EMIT("add             $0x40, %[dst]")
                __ASM_EMIT("sub             $16, %[count]")
                __ASM_EMIT("jae             1b")
                __ASM_EMIT("2:")
                // 8x block
                __ASM_EMIT("add             $8, %[count]")
                __ASM_EMIT("jl              4f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm4")                 // xmm4 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x020(%[src]), %%xmm5")                 // xmm5 = s1 ? ? ?
                __ASM_EMIT("vmovss          0x040(%[src]), %%xmm6")                 // xmm6 = s2 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm0")                // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovss          0x060(%[src]), %%xmm7")                 // xmm7 = s3 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm1")                // xmm1 = s2 s3 ? ?
                __ASM_EMIT("vmovss          0x080(%[src]), %%xmm4")                 // xmm4 = s4 ? ? ?
                __ASM_EMIT("vmovss          0x0a0(%[src]), %%xmm5")                 // xmm5 = s5 ? ? ?
                __ASM_EMIT("vmovss          0x0c0(%[src]), %%xmm6")                 // xmm6 = s6 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm5, %%xmm4, %%xmm2")                // xmm2 = s4 s5 ? ?
                __ASM_EMIT("vmovss          0x0e0(%[src]), %%xmm7")                 // xmm7 = s7 ? ? ?
                __ASM_EMIT("vunpcklps       %%xmm7, %%xmm6, %%xmm3")                // xmm3 = s6 s7 ? ?
                __ASM_EMIT("vmovlhps        %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovlhps        %%xmm3, %%xmm2, %%xmm2")                // xmm2 = s4 s5 s6 s7
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("vmovups         %%xmm2, 0x010(%[dst])")
                __ASM_EMIT("sub             $8, %[count]")
                __ASM_EMIT("add             $0x100, %[src]")
                __ASM_EMIT("add             $0x20, %[dst]")
                __ASM_EMIT("4:")
                // 4x block
                __ASM_EMIT("add             $4, %[count]")
                __ASM_EMIT("jl              6f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vmovss          0x020(%[src]), %%xmm1")                 // xmm1 = s1 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x040(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s2 ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x060(%[src]), %%xmm1, %%xmm1")  // xmm1 = s1 s3 ? ?
                __ASM_EMIT("vunpcklps       %%xmm1, %%xmm0, %%xmm0")                // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("vmovups         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $4, %[count]")
                __ASM_EMIT("add             $0x80, %[src]")
                __ASM_EMIT("add             $0x10, %[dst]")
                __ASM_EMIT("6:")
                // 2x block
                __ASM_EMIT("add             $2, %[count]")
                __ASM_EMIT("jl              8f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0 ? ? ?
                __ASM_EMIT("vinsertps       $0x10, 0x020(%[src]), %%xmm0, %%xmm0")  // xmm0 = s0 s1 ? ?
                __ASM_EMIT("vmovlps         %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("sub             $2, %[count]")
                __ASM_EMIT("add             $0x40, %[src]")
                __ASM_EMIT("add             $0x08, %[dst]")
                __ASM_EMIT("8:")
                // 1x block
                __ASM_EMIT("add             $1, %[count]")
                __ASM_EMIT("jl              12f")
                __ASM_EMIT("vmovss          0x000(%[src]), %%xmm0")                 // xmm0 = s0
                __ASM_EMIT("vmovss          %%xmm0, 0x000(%[dst])")
                __ASM_EMIT("12:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }
    } /* namespace avx */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_X86_AVX_RESAMPLING_H_ */
