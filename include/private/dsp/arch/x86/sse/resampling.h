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

#ifndef PRIVATE_DSP_ARCH_X86_SSE_RESAMPLING_H_
#define PRIVATE_DSP_ARCH_X86_SSE_RESAMPLING_H_

#ifndef PRIVATE_DSP_ARCH_X86_SSE_IMPL
    #error "This header should not be included directly"
#endif /* PRIVATE_DSP_ARCH_X86_SSE_IMPL */

namespace lsp
{
    namespace sse
    {
        IF_ARCH_X86(
            static const float lanczos_2x2[] __lsp_aligned16 =
            {
                +0.5731591682507563f,   // k0
                -0.0636843520278618f    // k1
            };
        )

        void lanczos_resample_2x2(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("movss       0x00(%[k]), %%xmm6")    // xmm6 = k0
                __ASM_EMIT("movss       0x04(%[k]), %%xmm7")    // xmm7 = k1
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm1")  // xmm1 = s1

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("mulss       %%xmm7, %%xmm2")        // xmm2 = k1*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm3")        // xmm3 = k1*s1
                __ASM_EMIT("movaps      %%xmm2, %%xmm4")        // xmm4 = k1*s0
                __ASM_EMIT("movaps      %%xmm3, %%xmm5")        // xmm5 = k1*s1
                __ASM_EMIT("addss       0x04(%[dst]), %%xmm4")  // xmm4 = k1*s0 + d1
                __ASM_EMIT("addss       0x24(%[dst]), %%xmm5")  // xmm5 = k1*s1 + d9
                __ASM_EMIT("movss       %%xmm4, 0x04(%[dst])")  // d1 += k1*s0
                __ASM_EMIT("movss       %%xmm5, 0x24(%[dst])")  // d9 += k1*s1

                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("mulss       %%xmm6, %%xmm4")        // xmm4 = k0*s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm5")        // xmm5 = k0*s1
                __ASM_EMIT("addss       %%xmm4, %%xmm3")        // xmm3 = k1*s1 + k0*s0
                __ASM_EMIT("addss       %%xmm5, %%xmm2")        // xmm2 = k1*s0 + k0*s1
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm3")  // xmm3 = k1*s1 + k0*s0 + d3
                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm2")  // xmm2 = k1*s0 + k0*s1 + d7
                __ASM_EMIT("movss       %%xmm3, 0x0c(%[dst])")  // d3 += k1*s1 + k0*s0
                __ASM_EMIT("movss       %%xmm2, 0x1c(%[dst])")  // d7 += k1*s0 + k0*s1

                __ASM_EMIT("addss       %%xmm5, %%xmm4")        // xmm4 = k0*s0 + k0*s1
                __ASM_EMIT("addss       0x10(%[dst]), %%xmm0")  // xmm0 = s0 + d4
                __ASM_EMIT("addss       0x18(%[dst]), %%xmm1")  // xmm1 = s1 + d6
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm4")  // xmm4 = k0*s0 + k0*s1 + d5
                __ASM_EMIT("movss       %%xmm0, 0x10(%[dst])")  // d4 += s0
                __ASM_EMIT("movss       %%xmm4, 0x14(%[dst])")  // d5 += k0*s0 + k0*s1
                __ASM_EMIT("movss       %%xmm1, 0x18(%[dst])")  // d6 += s1

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load sample
                __ASM_EMIT("movss       (%[src]), %%xmm0")      // xmm0 = s0

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm1")        // xmm1 = k0*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm2")        // xmm2 = k1*s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = k0*s0
                __ASM_EMIT("movaps      %%xmm2, %%xmm4")        // xmm4 = k1*s0

                __ASM_EMIT("addss       0x04(%[dst]), %%xmm2")  // xmm2 = k1*s0 + d1
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm1")  // xmm1 = k0*s0 + d3
                __ASM_EMIT("addss       0x10(%[dst]), %%xmm0")  // xmm0 = s0 + d4
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm3")  // xmm3 = k0*s0 + d5
                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm4")  // xmm4 = k1*s0 + d7

                __ASM_EMIT("movss       %%xmm2, 0x04(%[dst])")  // d1 += k1*s0
                __ASM_EMIT("movss       %%xmm1, 0x0c(%[dst])")  // d3 += k0*s0
                __ASM_EMIT("movss       %%xmm0, 0x10(%[dst])")  // d4 += s0
                __ASM_EMIT("movss       %%xmm3, 0x14(%[dst])")  // d5 += k0*s0
                __ASM_EMIT("movss       %%xmm4, 0x1c(%[dst])")  // d7 += k1*s0

                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 2x3: 3 SSE registers
            static const float lanczos_2x3[] __lsp_aligned16 =
            {
                +0.6079271018540265f,   // k0
                -0.1350949115231170f,   // k1
                +0.0243170840741611f    // k2
            };
        )

        void lanczos_resample_2x3(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("movss       0x00(%[k]), %%xmm6")    // xmm6 = k0
                __ASM_EMIT("movss       0x04(%[k]), %%xmm7")    // xmm7 = k1
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm1")  // xmm1 = s1

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("mulss       0x08(%[k]), %%xmm2")    // xmm2 = k2*s0
                __ASM_EMIT("mulss       0x08(%[k]), %%xmm3")    // xmm3 = k2*s1
                __ASM_EMIT("movaps      %%xmm2, %%xmm4")        // xmm4 = k2*s0
                __ASM_EMIT("movaps      %%xmm3, %%xmm5")        // xmm5 = k2*s1
                __ASM_EMIT("addss       0x04(%[dst]), %%xmm4")  // xmm4 = k2*s0 + d1
                __ASM_EMIT("addss       0x34(%[dst]), %%xmm5")  // xmm5 = k2*s1 + d13
                __ASM_EMIT("movss       %%xmm4, 0x04(%[dst])")  // d1  += k2*s0
                __ASM_EMIT("movss       %%xmm5, 0x34(%[dst])")  // d13 += k2*s1

                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("mulss       %%xmm7, %%xmm4")        // xmm4 = k1*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm5")        // xmm5 = k1*s1
                __ASM_EMIT("addss       %%xmm4, %%xmm3")        // xmm3 = k2*s1 + k1*s0
                __ASM_EMIT("addss       %%xmm5, %%xmm2")        // xmm2 = k2*s0 + k1*s1
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm3")  // xmm3 = k2*s1 + k1*s0 + d3
                __ASM_EMIT("addss       0x2c(%[dst]), %%xmm2")  // xmm2 = k2*s0 + k1*s1 + d11
                __ASM_EMIT("movss       %%xmm3, 0x0c(%[dst])")  // d3  += k2*s1 + k1*s0
                __ASM_EMIT("movss       %%xmm2, 0x2c(%[dst])")  // d11 += k2*s0 + k1*s1

                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("mulss       %%xmm6, %%xmm2")        // xmm2 = k0*s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm3")        // xmm3 = k0*s1
                __ASM_EMIT("addss       %%xmm2, %%xmm5")        // xmm5 = k1*s1 + k0*s0
                __ASM_EMIT("addss       %%xmm3, %%xmm4")        // xmm4 = k1*s0 + k0*s1
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm5")  // xmm5 = k1*s1 + k0*s0 + d5
                __ASM_EMIT("addss       0x24(%[dst]), %%xmm4")  // xmm4 = k1*s0 + k0*s1 + d9
                __ASM_EMIT("movss       %%xmm5, 0x14(%[dst])")  // d5  += k1*s1 + k0*s0
                __ASM_EMIT("movss       %%xmm4, 0x24(%[dst])")  // d9  += k1*s0 + k0*s1

                __ASM_EMIT("addss       %%xmm3, %%xmm2")        // xmm2 = k0*s0 + k0*s1
                __ASM_EMIT("addss       0x18(%[dst]), %%xmm0")  // xmm0 = s0 + d6
                __ASM_EMIT("addss       0x20(%[dst]), %%xmm1")  // xmm1 = s1 + d8
                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm2")  // xmm2 = k0*s0 + k0*s1 + d7
                __ASM_EMIT("movss       %%xmm0, 0x18(%[dst])")  // d6  += s0
                __ASM_EMIT("movss       %%xmm2, 0x1c(%[dst])")  // d7  += k0*s0 + k0*s1
                __ASM_EMIT("movss       %%xmm1, 0x20(%[dst])")  // d8  += s1

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load sample
                __ASM_EMIT("movss       (%[src]), %%xmm0")      // xmm0 = s0

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm1")        // xmm1 = k0*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm2")        // xmm2 = k1*s0
                __ASM_EMIT("mulss       0x08(%[k]), %%xmm3")    // xmm3 = k2*s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm4")        // xmm4 = k0*s0
                __ASM_EMIT("movaps      %%xmm2, %%xmm5")        // xmm5 = k1*s0
                __ASM_EMIT("movaps      %%xmm3, %%xmm6")        // xmm6 = k2*s0

                __ASM_EMIT("addss       0x04(%[dst]), %%xmm3")  // xmm3 = k2*s0 + d1
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm2")  // xmm2 = k1*s0 + d3
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm1")  // xmm1 = k0*s0 + d5
                __ASM_EMIT("addss       0x18(%[dst]), %%xmm0")  // xmm0 = s0 + d6
                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm4")  // xmm4 = k0*s0 + d7
                __ASM_EMIT("addss       0x24(%[dst]), %%xmm5")  // xmm5 = k1*s0 + d9
                __ASM_EMIT("addss       0x2c(%[dst]), %%xmm6")  // xmm6 = k2*s0 + d11

                __ASM_EMIT("movss       %%xmm3, 0x04(%[dst])")  // d1  += k2*s0
                __ASM_EMIT("movss       %%xmm2, 0x0c(%[dst])")  // d3  += k1*s0
                __ASM_EMIT("movss       %%xmm1, 0x14(%[dst])")  // d5  += k0*s0
                __ASM_EMIT("movss       %%xmm0, 0x18(%[dst])")  // d6  += s0
                __ASM_EMIT("movss       %%xmm4, 0x1c(%[dst])")  // d7  += k0*s0
                __ASM_EMIT("movss       %%xmm5, 0x24(%[dst])")  // d9  += k1*s0
                __ASM_EMIT("movss       %%xmm6, 0x2c(%[dst])")  // d11 += k2*s0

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
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm1")  // xmm1 = s1

                // Do convolution
                __ASM_EMIT("movss       0x08(%[k]), %%xmm6")    // xmm6 = k2
                __ASM_EMIT("movss       0x0c(%[k]), %%xmm7")    // xmm7 = k3
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("mulss       %%xmm7, %%xmm2")        // xmm2 = k3*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm3")        // xmm3 = k3*s1
                __ASM_EMIT("movaps      %%xmm2, %%xmm4")        // xmm4 = k3*s0
                __ASM_EMIT("movaps      %%xmm3, %%xmm5")        // xmm5 = k3*s1
                __ASM_EMIT("addss       0x04(%[dst]), %%xmm4")  // xmm4 = k3*s0 + d1
                __ASM_EMIT("addss       0x44(%[dst]), %%xmm5")  // xmm5 = k3*s1 + d17
                __ASM_EMIT("movss       %%xmm4, 0x04(%[dst])")  // d1  += k2*s0
                __ASM_EMIT("movss       %%xmm5, 0x44(%[dst])")  // d17 += k2*s1

                __ASM_EMIT("movss       0x04(%[k]), %%xmm7")    // xmm7 = k1
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("mulss       %%xmm6, %%xmm4")        // xmm4 = k2*s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm5")        // xmm5 = k2*s1
                __ASM_EMIT("addss       %%xmm4, %%xmm3")        // xmm3 = k3*s1 + k2*s0
                __ASM_EMIT("addss       %%xmm5, %%xmm2")        // xmm2 = k2*s1 + k3*s0
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm3")  // xmm3 = k3*s1 + k2*s0 + d3
                __ASM_EMIT("addss       0x3c(%[dst]), %%xmm2")  // xmm2 = k2*s1 + k3*s0 + d15
                __ASM_EMIT("movss       %%xmm3, 0x0c(%[dst])")  // d3  += k2*s1 + k1*s0
                __ASM_EMIT("movss       %%xmm2, 0x3c(%[dst])")  // d15 += k2*s0 + k1*s1

                __ASM_EMIT("movss       0x00(%[k]), %%xmm6")    // xmm6 = k0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("mulss       %%xmm7, %%xmm2")        // xmm2 = k1*s0
                __ASM_EMIT("mulss       %%xmm7, %%xmm3")        // xmm3 = k1*s1
                __ASM_EMIT("addss       %%xmm2, %%xmm5")        // xmm5 = k2*s1 + k1*s0
                __ASM_EMIT("addss       %%xmm3, %%xmm4")        // xmm4 = k2*s0 + k1*s1
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm5")  // xmm5 = k2*s1 + k1*s0 + d5
                __ASM_EMIT("addss       0x34(%[dst]), %%xmm4")  // xmm4 = k2*s0 + k1*s1 + d13
                __ASM_EMIT("movss       %%xmm5, 0x14(%[dst])")  // d5  += k1*s1 + k0*s0
                __ASM_EMIT("movss       %%xmm4, 0x34(%[dst])")  // d13 += k1*s0 + k0*s1

                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("mulss       %%xmm6, %%xmm4")        // xmm4 = k0*s0
                __ASM_EMIT("mulss       %%xmm6, %%xmm5")        // xmm5 = k0*s1
                __ASM_EMIT("addss       %%xmm4, %%xmm3")        // xmm3 = k1*s1 + k0*s0
                __ASM_EMIT("addss       %%xmm5, %%xmm2")        // xmm2 = k1*s0 + k0*s1
                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm3")  // xmm3 = k3*s1 + k2*s0 + d7
                __ASM_EMIT("addss       0x2c(%[dst]), %%xmm2")  // xmm2 = k2*s1 + k3*s0 + d11
                __ASM_EMIT("movss       %%xmm3, 0x1c(%[dst])")  // d7  += k2*s1 + k1*s0
                __ASM_EMIT("movss       %%xmm2, 0x2c(%[dst])")  // d11 += k2*s0 + k1*s1

                __ASM_EMIT("addss       %%xmm5, %%xmm4")        // xmm4 = k0*s0 + k0*s1
                __ASM_EMIT("addss       0x20(%[dst]), %%xmm0")  // xmm0 = s0 + d8
                __ASM_EMIT("addss       0x28(%[dst]), %%xmm1")  // xmm1 = s1 + d10
                __ASM_EMIT("addss       0x24(%[dst]), %%xmm4")  // xmm4 = k0*s0 + k0*s1 + d9
                __ASM_EMIT("movss       %%xmm0, 0x20(%[dst])")  // d8  += s0
                __ASM_EMIT("movss       %%xmm4, 0x24(%[dst])")  // d9  += k0*s0 + k0*s1
                __ASM_EMIT("movss       %%xmm1, 0x28(%[dst])")  // d10 += s1

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load sample
                __ASM_EMIT("movss       (%[src]), %%xmm0")      // xmm0 = s0

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("mulss       0x00(%[k]), %%xmm1")    // xmm1 = k0*s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm3 = s0
                __ASM_EMIT("mulss       0x04(%[k]), %%xmm2")    // xmm2 = k1*s0
                __ASM_EMIT("mulss       0x08(%[k]), %%xmm3")    // xmm3 = k2*s0
                __ASM_EMIT("movaps      %%xmm2, %%xmm5")        // xmm5 = k1*s0
                __ASM_EMIT("mulss       0x0c(%[k]), %%xmm4")    // xmm4 = k3*s0
                __ASM_EMIT("movaps      %%xmm3, %%xmm6")        // xmm6 = k2*s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm7")        // xmm7 = k3*s0

                __ASM_EMIT("addss       0x04(%[dst]), %%xmm4")  // xmm4 = k3*s0 + d1
                __ASM_EMIT("addss       0x0c(%[dst]), %%xmm3")  // xmm3 = k2*s0 + d3
                __ASM_EMIT("addss       0x14(%[dst]), %%xmm2")  // xmm2 = k1*s0 + d5
                __ASM_EMIT("movss       %%xmm4, 0x04(%[dst])")  // d1  += k3*s0
                __ASM_EMIT("movss       %%xmm3, 0x0c(%[dst])")  // d3  += k2*s0
                __ASM_EMIT("movss       %%xmm2, 0x14(%[dst])")  // d5  += k1*s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm4")        // xmm4 = k0*s0

                __ASM_EMIT("addss       0x1c(%[dst]), %%xmm1")  // xmm1 = k0*s0 + d7
                __ASM_EMIT("addss       0x20(%[dst]), %%xmm0")  // xmm0 = s0 + d8
                __ASM_EMIT("addss       0x24(%[dst]), %%xmm4")  // xmm4 = k0*s0 + d9
                __ASM_EMIT("addss       0x2c(%[dst]), %%xmm5")  // xmm5 = k1*s0 + d11
                __ASM_EMIT("addss       0x34(%[dst]), %%xmm6")  // xmm6 = k2*s0 + d13
                __ASM_EMIT("addss       0x3c(%[dst]), %%xmm7")  // xmm7 = k3*s0 + d15

                __ASM_EMIT("movss       %%xmm1, 0x1c(%[dst])")  // d7  += k0*s0
                __ASM_EMIT("movss       %%xmm0, 0x20(%[dst])")  // d8  += s0
                __ASM_EMIT("movss       %%xmm4, 0x24(%[dst])")  // d9  += k0*s0
                __ASM_EMIT("movss       %%xmm5, 0x2c(%[dst])")  // d11 += k1*s0
                __ASM_EMIT("movss       %%xmm6, 0x34(%[dst])")  // d13 += k2*s0
                __ASM_EMIT("movss       %%xmm7, 0x3c(%[dst])")  // d15 += k3*s0

                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_2x16bit[] __lsp_aligned16 =
            {
                // 0-padded
                // +0x000
                -0.0000000000000000f,
                -0.0017562465551615f,
                +0.0000000000000000f,
                +0.0063666235011747f,
                // +0x010
                -0.0000000000000000f,
                -0.0127368704055724f,
                +0.0000000000000000f,
                +0.0213675350683576f,
                // +0x020
                -0.0000000000000000f,
                -0.0330822319797804f,
                +0.0000000000000000f,
                +0.0494191366611535f,
                // +0x030
                -0.0000000000000000f,
                -0.0736961923786210f,
                +0.0000000000000000f,
                +0.1146318336501513f,
                // +0x040
                -0.0000000000000000f,
                -0.2044393546488325f,
                +0.0000000000000000f,
                +0.6340050064132841f,
                // +0x050
                +1.0000000000000000f,
                +0.6340050064132841f,
                +0.0000000000000000f,
                -0.2044393546488325f,
                // +0x060
                -0.0000000000000000f,
                +0.1146318336501513f,
                +0.0000000000000000f,
                -0.0736961923786210f,
                // +0x070
                -0.0000000000000000f,
                +0.0494191366611535f,
                +0.0000000000000000f,
                -0.0330822319797804f,
                // +0x080
                -0.0000000000000000f,
                +0.0213675350683576f,
                +0.0000000000000000f,
                -0.0127368704055724f,
                // +0x090
                -0.0000000000000000f,
                +0.0063666235011747f,
                +0.0000000000000000f,
                -0.0017562465551615f,
                // +0x0a0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                // +0x0b0
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f,

                // 2-padded
                // +0x0c0
                +0.0000000000000000f,
                +0.0000000000000000f,
                -0.0000000000000000f,
                -0.0017562465551615f,
                // +0x0d0
                +0.0000000000000000f,
                +0.0063666235011747f,
                -0.0000000000000000f,
                -0.0127368704055724f,
                // +0x0e0
                +0.0000000000000000f,
                +0.0213675350683576f,
                -0.0000000000000000f,
                -0.0330822319797804f,
                // +0x0f0
                +0.0000000000000000f,
                +0.0494191366611535f,
                -0.0000000000000000f,
                -0.0736961923786210f,
                // +0x100
                +0.0000000000000000f,
                +0.1146318336501513f,
                -0.0000000000000000f,
                -0.2044393546488325f,
                // +0x110
                +0.0000000000000000f,
                +0.6340050064132841f,
                +1.0000000000000000f,
                +0.6340050064132841f,
                // +0x120
                +0.0000000000000000f,
                -0.2044393546488325f,
                -0.0000000000000000f,
                +0.1146318336501513f,
                // +0x130
                +0.0000000000000000f,
                -0.0736961923786210f,
                -0.0000000000000000f,
                +0.0494191366611535f,
                // +0x140
                +0.0000000000000000f,
                -0.0330822319797804f,
                -0.0000000000000000f,
                +0.0213675350683576f,
                // +0x150
                +0.0000000000000000f,
                -0.0127368704055724f,
                -0.0000000000000000f,
                +0.0063666235011747f,
                // +0x160
                +0.0000000000000000f,
                -0.0017562465551615f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        );

        void lanczos_resample_2x16bit(float *dst, const float *src, size_t count)
        {
            #define PAD0    "0x00"
            #define PAD2    "0xc0"
            #define TAIL    "0x80"

            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("movups      0x00+" off "(%[dst]), %%xmm0")          /* xmm0 = [  d8  d9 ] */ \
                __ASM_EMIT("movups      0x10+" off "(%[dst]), %%xmm1")          /* xmm1 = [ d10 d11 ] */ \
                __ASM_EMIT("movups      0x20+" off "(%[dst]), %%xmm2")          /* xmm2 = [ d12 d13 ] */ \
                __ASM_EMIT("movups      0x30+" off "(%[dst]), %%xmm3")          /* xmm3 = [ d14 d15 ] */ \
                /* row 0 */ \
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")                   /* xmm4 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s0 s0 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm4")   /* xmm4 = [ k16*s0 k17*s0 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm5")   /* xmm5 = [ k20*s0 k21*s0 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm6")   /* xmm6 = [ k24*s0 k25*s0 ] */ \
                __ASM_EMIT("mulps       0x30+" off "+" PAD0 "(%[k]), %%xmm7")   /* xmm7 = [ k28*s0 k29*s0 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k16*s0 d9+k17*s0 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k20*s0 d11+k21*s0 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k24*s0 d13+k25*s0 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k28*s0 d15+k29*s0 ] */ \
                /* row 2 */ \
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")                   /* xmm4 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s2 s2 ] */ \
                __ASM_EMIT("mulps      -0x10+" off "+" PAD0 "(%[k]), %%xmm4")   /* xmm4 = [ k12*s2 k13*s2 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm5")   /* xmm5 = [ k16*s2 k17*s2 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm6")   /* xmm6 = [ k20*s2 k21*s2 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm7")   /* xmm7 = [ k24*s2 k25*s2 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k16*s0+k12*s2 d9+k17*s0+k13*s2 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k20*s0+k16*s2 d11+k21*s0+k17*s2 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k24*s0+k20*s2 d13+k25*s0+k21*s2 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k28*s0+k24*s2 d15+k29*s0+k25*s2 ] */ \
                /* row 1 */ \
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm4")                   /* xmm4 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s1 s1 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD2 "(%[k]), %%xmm4")   /* xmm4 = [ k14*s1 k15*s1 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD2 "(%[k]), %%xmm5")   /* xmm5 = [ k18*s1 k19*s1 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD2 "(%[k]), %%xmm6")   /* xmm6 = [ k22*s1 k23*s1 ] */ \
                __ASM_EMIT("mulps       0x30+" off "+" PAD2 "(%[k]), %%xmm7")   /* xmm7 = [ k26*s1 k27*s1 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k16*s0+k14*s1+k12*s2 d9+k17*s0+k15*s1+k13*s2 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k20*s0+k18*s1+k16*s2 d11+k21*s0+k19*s1+k17*s2 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k24*s0+k22*s1+k20*s2 d13+k25*s0+k23*s1+k21*s2 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k28*s0+k26*s1+k24*s2 d15+k29*s0+k27*s1+k25*s2 ] */ \
                /* row 3 */ \
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm4")                   /* xmm4 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s3 s3 ] */ \
                __ASM_EMIT("mulps      -0x10+" off "+" PAD2 "(%[k]), %%xmm4")   /* xmm4 = [ k10*s3 k11*s3 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD2 "(%[k]), %%xmm5")   /* xmm5 = [ k14*s3 k15*s3 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD2 "(%[k]), %%xmm6")   /* xmm6 = [ k18*s3 k19*s3 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD2 "(%[k]), %%xmm7")   /* xmm7 = [ k22*s3 k23*s3 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k16*s0+k14*s1+k12*s2+k10*s3 d9+k17*s0+k15*s1+k13*s2+k11*s3 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k20*s0+k18*s1+k16*s2+k14*s3 d11+k21*s0+k19*s1+k17*s2+k15*s3 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k24*s0+k22*s1+k20*s2+k18*s3 d13+k25*s0+k23*s1+k21*s2+k19*s3 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k28*s0+k26*s1+k24*s2+k22*s3 d15+k29*s0+k27*s1+k25*s2+k23*s3 ] */ \
                /* store */ \
                __ASM_EMIT("movups      %%xmm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm1, 0x10+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm2, 0x20+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm3, 0x30+" off "(%[dst])")

            #define MIDDLE_PART_X1(off) \
                __ASM_EMIT("movups      0x00+" off "(%[dst]), %%xmm0") \
                __ASM_EMIT("movups      0x10+" off "(%[dst]), %%xmm1") \
                __ASM_EMIT("movups      0x20+" off "(%[dst]), %%xmm2") \
                __ASM_EMIT("movups      0x30+" off "(%[dst]), %%xmm3") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm4") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm5") \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm4") \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm5") \
                __ASM_EMIT("addps       %%xmm4, %%xmm0") \
                __ASM_EMIT("addps       %%xmm5, %%xmm1") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm4") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm5") \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm4") \
                __ASM_EMIT("mulps       0x30+" off "+" PAD0 "(%[k]), %%xmm5") \
                __ASM_EMIT("addps       %%xmm4, %%xmm2") \
                __ASM_EMIT("addps       %%xmm5, %%xmm3") \
                __ASM_EMIT("movups      %%xmm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm1, 0x10+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm2, 0x20+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm3, 0x30+" off "(%[dst])")

            IF_ARCH_X86(
                float   s[20] __lsp_aligned16;
            );

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  k0 k1 k2 k3 k4 k5 k6 k7 | k8  k9 k10 k11 k12 k13 k14 k15 | k16 k17 k18 k19                 * s0
                     k0 k1 k2 k3 k4 k5 k6 | k7  k8  k9 k10 k11 k12 k13 k14 | k15 k16 k17 k18 k19             * s1
                        k0 k1 k2 k3 k4 k5 | k6  k7  k8  k9 k10 k11 k12 k13 | k14 k15 k16 k17 k18 k19         * s2
                           k0 k1 k2 k3 k4 | k5  k6  k7  k8  k9 k10 k11 k12 | k13 k14 k15 k16 k17 k18 k19     * s3

                  0x00                      0x40                             0x80                       0xc0
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")
                // Part 1
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("movss       0x08(%[src]), %%xmm4")          // xmm4 = s2
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0")         // xmm0 = [ s0 s0 ]
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")                // xmm1 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")                // xmm2 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")                // xmm3 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, 0x00 + %[s]")
                __ASM_EMIT("movaps      %%xmm4, 0x20 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD0 "(%[k]), %%xmm0")   // xmm0 = [ k0*s0 k1*s0 ]
                __ASM_EMIT("mulps       0x10+" PAD0 "(%[k]), %%xmm1")   // xmm1 = [ k4*s0 k5*s0 ]
                __ASM_EMIT("mulps       0x20+" PAD0 "(%[k]), %%xmm2")   // xmm2 = [ k8*s0 k9*s0 ]
                __ASM_EMIT("mulps       0x30+" PAD0 "(%[k]), %%xmm3")   // xmm3 = [ k12*s0 k13*s0 ]
                __ASM_EMIT("mulps       0x00+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k0*s2 k1*s2 ]
                __ASM_EMIT("mulps       0x10+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k4*s2 k5*s2 ]
                __ASM_EMIT("mulps       0x20+" PAD0 "(%[k]), %%xmm6")   // xmm6 = [ k8*s2 k9*s2 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm1")                // xmm1 = [ k4*s0+k0*s2 k5*s0+k1*s2 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm2")                // xmm2 = [ k8*s0+k4*s2 k9*s0+k5*s2 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm3")                // xmm3 = [ k12*s0+k8*s2 k13*s0+k9*s2 ]
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")          // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                // xmm7 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, 0x10 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [  0*s1 k0*s1 ]
                __ASM_EMIT("mulps       0x10+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k2*s1 k3*s1 ]
                __ASM_EMIT("mulps       0x20+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k6*s1 k7*s1 ]
                __ASM_EMIT("mulps       0x30+" PAD2 "(%[k]), %%xmm7")   // xmm7 = [ k10*s1 k11*s1 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k2*s0+k0*s1 k3*s0+k1*s1 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k4*s0+k2*s1+k0*s2 k5*s0+k3*s1+k1*s2 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k8*s0+k6*s1+k4*s2 k9*s0+k7*s1+k5*s2 ]
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                // xmm3 = [ k12*s0+k10*s1+k8*s2 k13*s0+k11*s1+k9*s2 ]
                __ASM_EMIT("movss       0x0c(%[src]), %%xmm4")          // xmm4 = s3
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, 0x30 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [  0*s3 k0*s3 ]
                __ASM_EMIT("mulps       0x10+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k2*s3 k3*s3 ]
                __ASM_EMIT("mulps       0x20+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k6*s3 k7*s3 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm1")                // xmm1 = [ k6*s0+k4*s1+k2*s2+k0*s3 k7*s0+k5*s1+k3*s2+k1*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm2")                // xmm2 = [ k8*s0+k6*s1+k4*s2+k2*s3 k9*s0+k7*s1+k5*s2+k3*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm3")                // xmm3 = [ k12*s0+k10*s1+k8*s2+k6*s3 k13*s0+k11*s1+k9*s2+k7*s3 ]
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")          // xmm4 = [ d0 d1 ]
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")          // xmm5 = [ d2 d3 ]
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")          // xmm6 = [ d4 d5 ]
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")          // xmm7 = [ d6 d7 ]
                __ASM_EMIT("addps       %%xmm0, %%xmm4")
                __ASM_EMIT("addps       %%xmm1, %%xmm5")
                __ASM_EMIT("addps       %%xmm2, %%xmm6")
                __ASM_EMIT("addps       %%xmm3, %%xmm7")
                __ASM_EMIT("movups      %%xmm4, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm6, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm7, 0x30(%[dst])")
                // Part 2
                MIDDLE_PART_X4("0x40")
                // Part 3
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm0")           // xmm0 = s3
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm4")           // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")                // xmm1 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")                // xmm2 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")                // xmm3 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s1 s1 ]
                __ASM_EMIT("mulps      -0x10+" TAIL "+" PAD2 "(%[k]), %%xmm0")   // xmm0 = [ k26*s3 k27*s3 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD2 "(%[k]), %%xmm1")   // xmm1 = [ k30*s3 k31*s3 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD2 "(%[k]), %%xmm2")   // xmm2 = [ k34*s3 k35*s3 ]
                __ASM_EMIT("mulps       0x20+" TAIL "+" PAD2 "(%[k]), %%xmm3")   // xmm3 = [ k38*s3 k39*s3 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [ k30*s1 k31*s1 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k34*s1 k35*s1 ]
                __ASM_EMIT("mulps       0x20+" TAIL "+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k38*s1 k39*s1 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k30*s1+k26*s3 k31*s1+k27*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k34*s1+k30*s3 k35*s1+k31*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k38*s1+k34*s3 k39*s1+k35*s3 ]
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")           // xmm4 = s2
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s2 s2 ]
                __ASM_EMIT("mulps      -0x10+" TAIL "+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k28*s2 k29*s2 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k32*s2 k33*s2 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD0 "(%[k]), %%xmm6")   // xmm6 = [ k36*s2 k37*s2 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k30*s1+k28*s2+k26*s3 k31*s1+k29*s2+k27*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k34*s1+k32*s2+k30*s3 k35*s1+k33*s2+k31*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k38*s1+k36*s2+k34*s3 k39*s1+k37*s2+k35*s3 ]
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")           // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s0 s0 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k32*s0 k33*s0 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k36*s0 k37*s0 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k32*s0+k30*s1+k28*s2+k26*s3 k33*s0+k31*s1+k29*s2+k27*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k36*s0+k34*s1+k32*s2+k30*s3 k37*s0+k35*s1+k33*s2+k31*s3 ]
                __ASM_EMIT("movups      0x80(%[dst]), %%xmm4")          // xmm4 = [ d0 d1 ]
                __ASM_EMIT("movups      0x90(%[dst]), %%xmm5")          // xmm5 = [ d2 d3 ]
                __ASM_EMIT("movups      0xa0(%[dst]), %%xmm6")          // xmm6 = [ d4 d5 ]
                __ASM_EMIT("movups      0xb0(%[dst]), %%xmm7")          // xmm7 = [ d6 d7 ]
                __ASM_EMIT("addps       %%xmm0, %%xmm4")
                __ASM_EMIT("addps       %%xmm1, %%xmm5")
                __ASM_EMIT("addps       %%xmm2, %%xmm6")
                __ASM_EMIT("addps       %%xmm3, %%xmm7")
                __ASM_EMIT("movups      %%xmm4, 0x80(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x90(%[dst])")
                __ASM_EMIT("movups      %%xmm6, 0xa0(%[dst])")
                __ASM_EMIT("movups      %%xmm7, 0xb0(%[dst])")

                // Update pointers
                __ASM_EMIT("add         $0x10, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $3, %[count]")
                __ASM_EMIT("jl          4f")

                // Load sample
                __ASM_EMIT("3:")
                __ASM_EMIT("movss       (%[src]), %%xmm7")              // xmm7 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm7, %%xmm7")         // xmm7 = [ s0 s0 ]
                // Parts 1-3
                MIDDLE_PART_X1("0x00")
                MIDDLE_PART_X1("0x40")
                MIDDLE_PART_X1("0x80")
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x08, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jge         3b")

                // end
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x16bit),
                  [s] "o" (s[4]),
                  [S] "m" (s)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X1
            #undef MIDDLE_PART_X4
            #undef PAD0
            #undef PAD2
            #undef TAIL
        }

        IF_ARCH_X86(
            static const float lanczos_2x24bit[] __lsp_aligned16 =
            {
                // 0-padded
                // +0x000
                -0.0000000000000000f,
                -0.0000420749334770f,
                +0.0000000000000000f,
                +0.0001303204007046f,
                // +0x010
                -0.0000000000000000f,
                -0.0002241785497035f,
                +0.0000000000000000f,
                +0.0003238377357525f,
                // +0x020
                +0.0000000000000000f,
                -0.0004294939585451f,
                +0.0000000000000000f,
                +0.0005413516964839f,
                // +0x030
                -0.0000000000000000f,
                -0.0006596248424501f,
                -0.0000000000000000f,
                +0.0007845377537817f,
                // +0x040
                -0.0000000000000000f,
                -0.0009163264310727f,
                +0.0000000000000000f,
                +0.0010552398426108f,
                // +0x050
                +0.0000000000000000f,
                -0.0012015414138581f,
                +0.0000000000000000f,
                +0.0013555107044297f,
                // +0x060
                +0.0000000000000000f,
                -0.0015174452986323f,
                +0.0000000000000000f,
                +0.0016876629399007f,
                // +0x070
                -0.0000000000000000f,
                -0.0018665039445554f,
                -0.0000000000000000f,
                +0.0020543339363826f,
                // +0x080
                -0.0000000000000000f,
                -0.0022515469508069f,
                +0.0000000000000000f,
                +0.0024585689661799f,
                // +0x090
                -0.0000000000000001f,
                -0.0026758619302655f,
                +0.0000000000000000f,
                +0.0029039283627990f,
                // +0x0a0
                +0.0000000000000000f,
                -0.0031433166305705f,
                +0.0000000000000001f,
                +0.0033946270105201f,
                // +0x0b0
                -0.0000000000000000f,
                -0.0036585186797036f,
                +0.0000000000000000f,
                +0.0039357177998310f,
                // +0x0c0
                -0.0000000000000000f,
                -0.0042270268998406f,
                +0.0000000000000000f,
                +0.0045333358045560f,
                // +0x0d0
                -0.0000000000000000f,
                -0.0048556344133628f,
                +0.0000000000000000f,
                +0.0051950277033080f,
                // +0x0e0
                +0.0000000000000000f,
                -0.0055527534204337f,
                +0.0000000000000000f,
                +0.0059302030373166f,
                // +0x0f0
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

                // 2-padded
                // +0x400
                +0.0000000000000000f,
                +0.0000000000000000f,
                -0.0000000000000000f,
                -0.0000420749334770f,
                // +0x410
                +0.0000000000000000f,
                +0.0001303204007046f,
                -0.0000000000000000f,
                -0.0002241785497035f,
                // +0x420
                +0.0000000000000000f,
                +0.0003238377357525f,
                +0.0000000000000000f,
                -0.0004294939585451f,
                // +0x430
                +0.0000000000000000f,
                +0.0005413516964839f,
                -0.0000000000000000f,
                -0.0006596248424501f,
                // +0x440
                -0.0000000000000000f,
                +0.0007845377537817f,
                -0.0000000000000000f,
                -0.0009163264310727f,
                // +0x450
                +0.0000000000000000f,
                +0.0010552398426108f,
                +0.0000000000000000f,
                -0.0012015414138581f,
                // +0x460
                +0.0000000000000000f,
                +0.0013555107044297f,
                +0.0000000000000000f,
                -0.0015174452986323f,
                // +0x470
                +0.0000000000000000f,
                +0.0016876629399007f,
                -0.0000000000000000f,
                -0.0018665039445554f,
                // +0x480
                -0.0000000000000000f,
                +0.0020543339363826f,
                -0.0000000000000000f,
                -0.0022515469508069f,
                // +0x490
                +0.0000000000000000f,
                +0.0024585689661799f,
                -0.0000000000000001f,
                -0.0026758619302655f,
                // +0x4a0
                +0.0000000000000000f,
                +0.0029039283627990f,
                +0.0000000000000000f,
                -0.0031433166305705f,
                // +0x4b0
                +0.0000000000000001f,
                +0.0033946270105201f,
                -0.0000000000000000f,
                -0.0036585186797036f,
                // +0x4c0
                +0.0000000000000000f,
                +0.0039357177998310f,
                -0.0000000000000000f,
                -0.0042270268998406f,
                // +0x4d0
                +0.0000000000000000f,
                +0.0045333358045560f,
                -0.0000000000000000f,
                -0.0048556344133628f,
                // +0x4e0
                +0.0000000000000000f,
                +0.0051950277033080f,
                +0.0000000000000000f,
                -0.0055527534204337f,
                // +0x4f0
                +0.0000000000000000f,
                +0.0059302030373166f,
                -0.0000000000000000f,
                -0.0063289467015709f,
                // +0x500
                +0.0000000000000000f,
                +0.0067507630901733f,
                -0.0000000000000001f,
                -0.0071976753325661f,
                // +0x510
                -0.0000000000000000f,
                +0.0076719944919443f,
                -0.0000000000000000f,
                -0.0081763725274213f,
                // +0x520
                +0.0000000000000001f,
                +0.0087138672402142f,
                +0.0000000000000000f,
                -0.0092880224923026f,
                // +0x530
                -0.0000000000000000f,
                +0.0099029680598097f,
                -0.0000000000000000f,
                -0.0105635449684010f,
                // +0x540
                +0.0000000000000001f,
                +0.0112754642370518f,
                -0.0000000000000001f,
                -0.0120455099059071f,
                // +0x550
                -0.0000000000000000f,
                +0.0128818014681738f,
                -0.0000000000000000f,
                -0.0137941370290747f,
                // +0x560
                +0.0000000000000001f,
                +0.0147944477357047f,
                -0.0000000000000000f,
                -0.0158974079845805f,
                // +0x570
                -0.0000000000000000f,
                +0.0171212674927752f,
                -0.0000000000000000f,
                -0.0184890054274438f,
                // +0x580
                +0.0000000000000001f,
                +0.0200299620685047f,
                -0.0000000000000000f,
                -0.0217821956125176f,
                // +0x590
                -0.0000000000000000f,
                +0.0237959701950330f,
                -0.0000000000000000f,
                -0.0261390636973287f,
                // +0x5a0
                +0.0000000000000001f,
                +0.0289051085252159f,
                -0.0000000000000000f,
                -0.0322272001794569f,
                // +0x5b0
                +0.0000000000000000f,
                +0.0363011117970633f,
                -0.0000000000000000f,
                -0.0414270802341371f,
                // +0x5c0
                +0.0000000000000000f,
                +0.0480901638096349f,
                -0.0000000000000000f,
                -0.0571282629124219f,
                // +0x5d0
                +0.0000000000000000f,
                +0.0701241679229563f,
                -0.0000000000000000f,
                -0.0904696890758395f,
                // +0x5e0
                +0.0000000000000000f,
                +0.1269836976940222f,
                -0.0000000000000000f,
                -0.2120023318573107f,
                // +0x5f0
                +0.0000000000000000f,
                +0.6365516685731774f,
                +1.0000000000000000f,
                +0.6365516685731774f,
                // +0x600
                +0.0000000000000000f,
                -0.2120023318573107f,
                -0.0000000000000000f,
                +0.1269836976940222f,
                // +0x610
                +0.0000000000000000f,
                -0.0904696890758395f,
                -0.0000000000000000f,
                +0.0701241679229563f,
                // +0x620
                +0.0000000000000000f,
                -0.0571282629124219f,
                -0.0000000000000000f,
                +0.0480901638096349f,
                // +0x630
                +0.0000000000000000f,
                -0.0414270802341371f,
                -0.0000000000000000f,
                +0.0363011117970633f,
                // +0x640
                +0.0000000000000000f,
                -0.0322272001794569f,
                -0.0000000000000000f,
                +0.0289051085252159f,
                // +0x650
                +0.0000000000000001f,
                -0.0261390636973287f,
                -0.0000000000000000f,
                +0.0237959701950330f,
                // +0x660
                -0.0000000000000000f,
                -0.0217821956125176f,
                -0.0000000000000000f,
                +0.0200299620685047f,
                // +0x670
                +0.0000000000000001f,
                -0.0184890054274438f,
                -0.0000000000000000f,
                +0.0171212674927752f,
                // +0x680
                -0.0000000000000000f,
                -0.0158974079845805f,
                -0.0000000000000000f,
                +0.0147944477357047f,
                // +0x690
                +0.0000000000000001f,
                -0.0137941370290747f,
                -0.0000000000000000f,
                +0.0128818014681738f,
                // +0x6a0
                -0.0000000000000000f,
                -0.0120455099059071f,
                -0.0000000000000001f,
                +0.0112754642370518f,
                // +0x6b0
                +0.0000000000000001f,
                -0.0105635449684010f,
                -0.0000000000000000f,
                +0.0099029680598097f,
                // +0x6c0
                -0.0000000000000000f,
                -0.0092880224923026f,
                +0.0000000000000000f,
                +0.0087138672402142f,
                // +0x6d0
                +0.0000000000000001f,
                -0.0081763725274213f,
                -0.0000000000000000f,
                +0.0076719944919443f,
                // +0x6e0
                -0.0000000000000000f,
                -0.0071976753325661f,
                -0.0000000000000001f,
                +0.0067507630901733f,
                // +0x6f0
                +0.0000000000000000f,
                -0.0063289467015709f,
                -0.0000000000000000f,
                +0.0059302030373166f,
                // +0x700
                +0.0000000000000000f,
                -0.0055527534204337f,
                +0.0000000000000000f,
                +0.0051950277033080f,
                // +0x710
                +0.0000000000000000f,
                -0.0048556344133628f,
                -0.0000000000000000f,
                +0.0045333358045560f,
                // +0x720
                +0.0000000000000000f,
                -0.0042270268998406f,
                -0.0000000000000000f,
                +0.0039357177998310f,
                // +0x730
                +0.0000000000000000f,
                -0.0036585186797036f,
                -0.0000000000000000f,
                +0.0033946270105201f,
                // +0x740
                +0.0000000000000001f,
                -0.0031433166305705f,
                +0.0000000000000000f,
                +0.0029039283627990f,
                // +0x750
                +0.0000000000000000f,
                -0.0026758619302655f,
                -0.0000000000000001f,
                +0.0024585689661799f,
                // +0x760
                +0.0000000000000000f,
                -0.0022515469508069f,
                -0.0000000000000000f,
                +0.0020543339363826f,
                // +0x770
                -0.0000000000000000f,
                -0.0018665039445554f,
                -0.0000000000000000f,
                +0.0016876629399007f,
                // +0x780
                +0.0000000000000000f,
                -0.0015174452986323f,
                +0.0000000000000000f,
                +0.0013555107044297f,
                // +0x790
                +0.0000000000000000f,
                -0.0012015414138581f,
                +0.0000000000000000f,
                +0.0010552398426108f,
                // +0x7a0
                +0.0000000000000000f,
                -0.0009163264310727f,
                -0.0000000000000000f,
                +0.0007845377537817f,
                // +0x7b0
                -0.0000000000000000f,
                -0.0006596248424501f,
                -0.0000000000000000f,
                +0.0005413516964839f,
                // +0x7c0
                +0.0000000000000000f,
                -0.0004294939585451f,
                +0.0000000000000000f,
                +0.0003238377357525f,
                // +0x7d0
                +0.0000000000000000f,
                -0.0002241785497035f,
                -0.0000000000000000f,
                +0.0001303204007046f,
                // +0x7e0
                +0.0000000000000000f,
                -0.0000420749334770f,
                +0.0000000000000000f,
                +0.0000000000000000f,
            };
        );

        void lanczos_resample_2x24bit(float *dst, const float *src, size_t count)
        {
            #define PAD0    "0x00"
            #define PAD2    "0x400"
            #define TAIL    "0x3c0"

            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("movups      0x00+" off "(%[dst]), %%xmm0")          /* xmm0 = [  d8  d9 ] */ \
                __ASM_EMIT("movups      0x10+" off "(%[dst]), %%xmm1")          /* xmm1 = [ d10 d11 ] */ \
                __ASM_EMIT("movups      0x20+" off "(%[dst]), %%xmm2")          /* xmm2 = [ d10 d11 ] */ \
                __ASM_EMIT("movups      0x30+" off "(%[dst]), %%xmm3")          /* xmm3 = [ d10 d11 ] */ \
                /* row 0 */ \
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")                   /* xmm4 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s0 s0 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s0 s0 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm4")   /* xmm4 = [  k8*s0  k9*s0 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm5")   /* xmm5 = [ k10*s0 k11*s0 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm6")   /* xmm6 = [ k12*s0 k13*s0 ] */ \
                __ASM_EMIT("mulps       0x30+" off "+" PAD0 "(%[k]), %%xmm7")   /* xmm7 = [ k14*s0 k15*s0 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k8*s0 d9+k9*s0 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k10*s0 d11+k11*s0 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k12*s0 d13+k13*s0 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k14*s0 d15+k15*s0 ] */ \
                /* row 2 */ \
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")                   /* xmm4 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s2 s2 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s2 s2 ] */ \
                __ASM_EMIT("mulps      -0x10+" off "+" PAD0 "(%[k]), %%xmm4")   /* xmm4 = [  k6*s2  k7*s2 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm5")   /* xmm5 = [  k8*s2  k9*s2 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm6")   /* xmm6 = [ k10*s2 k11*s2 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm7")   /* xmm7 = [ k12*s2 k13*s2 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k8*s0+k6*s2 d9+k9*s0+k7*s2 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k10*s0+k8*s2 d11+k11*s0+k9*s2 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k12*s0+k10*s2 d13+k13*s0+k11*s2 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k14*s0+k12*s2 d15+k15*s0+k13*s2 ] */ \
                /* row 1 */ \
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm4")                   /* xmm4 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s1 s1 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s1 s1 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD2 "(%[k]), %%xmm4")   /* xmm4 = [  k7*s1  k8*s1 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD2 "(%[k]), %%xmm5")   /* xmm5 = [  k9*s1 k10*s1 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD2 "(%[k]), %%xmm6")   /* xmm6 = [ k11*s1 k12*s1 ] */ \
                __ASM_EMIT("mulps       0x30+" off "+" PAD2 "(%[k]), %%xmm7")   /* xmm7 = [ k13*s1 k14*s1 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k8*s0+k7*s1+k6*s2 d9+k9*s0+k8*s1+k7*s2 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k10*s0+k9*s1+k8*s2 d11+k11*s0+k10*s1+k9*s2 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k12*s0+k11*s1+k10*s2 d13+k13*s0+k12*s1+k11*s2 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k14*s0+k13*s1+k12*s2 d15+k15*s0+k14*s1+k13*s2 ] */ \
                /* row 3 */ \
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm4")                   /* xmm4 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                        /* xmm5 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                        /* xmm6 = [ s3 s3 ] */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm7")                        /* xmm7 = [ s3 s3 ] */ \
                __ASM_EMIT("mulps      -0x10+" off "+" PAD2 "(%[k]), %%xmm4")   /* xmm4 = [  k5*s3  k6*s3 ] */ \
                __ASM_EMIT("mulps       0x00+" off "+" PAD2 "(%[k]), %%xmm5")   /* xmm5 = [  k7*s3  k8*s3 ] */ \
                __ASM_EMIT("mulps       0x10+" off "+" PAD2 "(%[k]), %%xmm6")   /* xmm6 = [  k9*s3 k10*s3 ] */ \
                __ASM_EMIT("mulps       0x20+" off "+" PAD2 "(%[k]), %%xmm7")   /* xmm7 = [ k11*s3 k12*s3 ] */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                        /* xmm0 = [ d8+k8*s0+k7*s1+k6*s2+k5*s3 d9+k9*s0+k8*s1+k7*s2+k6*s3 ] */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                        /* xmm1 = [ d10+k10*s0+k9*s1+k8*s2+k7*s3 d11+k11*s0+k10*s1+k9*s2+k8*s3 ] */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                        /* xmm2 = [ d12+k12*s0+k11*s1+k10*s2+k9*s3 d13+k13*s0+k12*s1+k11*s2+k10*s3 ] */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                        /* xmm3 = [ d14+k14*s0+k13*s1+k12*s2+k11*s3 d15+k15*s0+k14*s1+k13*s2+k12*s3 ] */ \
                /* store */ \
                __ASM_EMIT("movups      %%xmm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm1, 0x10+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm2, 0x20+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm3, 0x30+" off "(%[dst])")

            #define MIDDLE_PART_X1(off) \
                __ASM_EMIT("movups      0x00+" off "(%[dst]), %%xmm0") \
                __ASM_EMIT("movups      0x10+" off "(%[dst]), %%xmm1") \
                __ASM_EMIT("movups      0x20+" off "(%[dst]), %%xmm2") \
                __ASM_EMIT("movups      0x30+" off "(%[dst]), %%xmm3") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm4") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm5") \
                __ASM_EMIT("mulps       0x00+" off "+" PAD0 "(%[k]), %%xmm4") \
                __ASM_EMIT("mulps       0x10+" off "+" PAD0 "(%[k]), %%xmm5") \
                __ASM_EMIT("addps       %%xmm4, %%xmm0") \
                __ASM_EMIT("addps       %%xmm5, %%xmm1") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm4") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm5") \
                __ASM_EMIT("mulps       0x20+" off "+" PAD0 "(%[k]), %%xmm4") \
                __ASM_EMIT("mulps       0x30+" off "+" PAD0 "(%[k]), %%xmm5") \
                __ASM_EMIT("addps       %%xmm4, %%xmm2") \
                __ASM_EMIT("addps       %%xmm5, %%xmm3") \
                __ASM_EMIT("movups      %%xmm0, 0x00+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm1, 0x10+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm2, 0x20+" off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm3, 0x30+" off "(%[dst])")

            IF_ARCH_X86(
                float   s[20] __lsp_aligned16;
            );

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  k0 k1 k2 k3 k4 k5 k6 k7 | k8  k9 k10 k11 k12 k13 k14 k15 | ... | k120 k121 k122 k123                 * s0
                     k0 k1 k2 k3 k4 k5 k6 | k7  k8  k9 k10 k11 k12 k13 k14 | ... | k119 k120 k121 k122 k123            * s1
                        k0 k1 k2 k3 k4 k5 | k6  k7  k8  k9 k10 k11 k12 k13 | ... | k118 k119 k120 k121 k122 k123       * s2
                           k0 k1 k2 k3 k4 | k5  k6  k7  k8  k9 k10 k11 k12 | ... | k117 k118 k119 k120 k121 k122 k123  * s3

                  0x00                      0x40                             0x80  0x3c0           0x400
                 */
                __ASM_EMIT(".p2align 4")
                __ASM_EMIT("1:")
                // Part 1
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")          // xmm0 = s0
                __ASM_EMIT("movss       0x08(%[src]), %%xmm4")          // xmm4 = s2
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0")         // xmm0 = [ s0 s0 ]
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")                // xmm1 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")                // xmm2 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")                // xmm3 = [ s0 s0 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm0, 0x00 + %[s]")
                __ASM_EMIT("movaps      %%xmm4, 0x20 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD0 "(%[k]), %%xmm0")   // xmm0 = [ k0*s0 k1*s0 ]
                __ASM_EMIT("mulps       0x10+" PAD0 "(%[k]), %%xmm1")   // xmm1 = [ k2*s0 k3*s0 ]
                __ASM_EMIT("mulps       0x20+" PAD0 "(%[k]), %%xmm2")   // xmm2 = [ k4*s0 k5*s0 ]
                __ASM_EMIT("mulps       0x30+" PAD0 "(%[k]), %%xmm3")   // xmm3 = [ k6*s0 k7*s0 ]
                __ASM_EMIT("mulps       0x00+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k0*s2 k1*s2 ]
                __ASM_EMIT("mulps       0x10+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k2*s2 k3*s2 ]
                __ASM_EMIT("mulps       0x20+" PAD0 "(%[k]), %%xmm6")   // xmm6 = [ k4*s2 k5*s2 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm1")                // xmm1 = [ k2*s0+k0*s2 k3*s0+k1*s2 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm2")                // xmm2 = [ k4*s0+k2*s2 k5*s0+k3*s2 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm3")                // xmm3 = [ k6*s0+k4*s2 k7*s0+k5*s2 ]
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")          // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                // xmm7 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm4, 0x10 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [  0*s1 k0*s1 ]
                __ASM_EMIT("mulps       0x10+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k1*s1 k2*s1 ]
                __ASM_EMIT("mulps       0x20+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k3*s1 k4*s1 ]
                __ASM_EMIT("mulps       0x30+" PAD2 "(%[k]), %%xmm7")   // xmm6 = [ k5*s1 k6*s1 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k0*s0 k1*s0+k0*s1 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k2*s0+k1*s1+k0*s2 k3*s0+k2*s1+k1*s2 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k4*s0+k3*s1+k2*s2 k5*s0+k4*s1+k3*s2 ]
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                // xmm3 = [ k6*s0+k5*s1+k4*s2 k7*s0+k6*s1+k5*s2 ]
                __ASM_EMIT("movss       0x0c(%[src]), %%xmm4")          // xmm4 = s3
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")         // xmm4 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, 0x30 + %[s]")
                __ASM_EMIT("mulps       0x00+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [  0*s3 k0*s3 ]
                __ASM_EMIT("mulps       0x10+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k1*s3 k2*s3 ]
                __ASM_EMIT("mulps       0x20+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k3*s3 k4*s3 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm1")                // xmm1 = [ k2*s0+k1*s1+k0*s2 k3*s0+k2*s1+k1*s2+k0*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm2")                // xmm2 = [ k4*s0+k3*s1+k2*s2+k1*s3 k5*s0+k4*s1+k3*s2+k2*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm3")                // xmm3 = [ k6*s0+k5*s1+k4*s2+k3*s3 k7*s0+k6*s1+k5*s2+k4*s3 ]
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")          // xmm4 = [ d0 d1 ]
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")          // xmm5 = [ d2 d3 ]
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")          // xmm6 = [ d0 d1 ]
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")          // xmm7 = [ d2 d3 ]
                __ASM_EMIT("addps       %%xmm0, %%xmm4")
                __ASM_EMIT("addps       %%xmm1, %%xmm5")
                __ASM_EMIT("addps       %%xmm2, %%xmm6")
                __ASM_EMIT("addps       %%xmm3, %%xmm7")
                __ASM_EMIT("movups      %%xmm4, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm6, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm7, 0x30(%[dst])")
                // Parts 2-15
                MIDDLE_PART_X4("0x40")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0xc0")
                MIDDLE_PART_X4("0x100")
                MIDDLE_PART_X4("0x140")
                MIDDLE_PART_X4("0x180")
                MIDDLE_PART_X4("0x1c0")
                MIDDLE_PART_X4("0x200")
                MIDDLE_PART_X4("0x240")
                MIDDLE_PART_X4("0x280")
                MIDDLE_PART_X4("0x2c0")
                MIDDLE_PART_X4("0x300")
                MIDDLE_PART_X4("0x340")
                MIDDLE_PART_X4("0x380")
                // Part 16
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm0")           // xmm0 = s3
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm4")           // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")                // xmm1 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s1 s1 ]
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")                // xmm2 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")                // xmm3 = [ s3 s3 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s1 s1 ]
                __ASM_EMIT("mulps      -0x10+" TAIL "+" PAD2 "(%[k]), %%xmm0")   // xmm0 = [ k234*s3 k235*s3 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD2 "(%[k]), %%xmm1")   // xmm1 = [ k238*s3 k239*s3 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD2 "(%[k]), %%xmm2")   // xmm2 = [ k242*s3 k243*s3 ]
                __ASM_EMIT("mulps       0x20+" TAIL "+" PAD2 "(%[k]), %%xmm3")   // xmm3 = [ k246*s3 k247*s3 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD2 "(%[k]), %%xmm4")   // xmm4 = [ k238*s1 k239*s1 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD2 "(%[k]), %%xmm5")   // xmm5 = [ k242*s1 k243*s1 ]
                __ASM_EMIT("mulps       0x20+" TAIL "+" PAD2 "(%[k]), %%xmm6")   // xmm6 = [ k246*s1 k247*s1 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k238*s1+k234*s3 k239*s1+k235*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k242*s1+k238*s3 k243*s1+k239*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k246*s1+k242*s3 k247*s1+k243*s3 ]
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")           // xmm4 = s2
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s2 s2 ]
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                // xmm6 = [ s2 s2 ]
                __ASM_EMIT("mulps      -0x10+" TAIL "+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k236*s2 k237*s2 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k240*s2 k241*s2 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD0 "(%[k]), %%xmm6")   // xmm6 = [ k244*s2 k245*s2 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k238*s1+k236*s2+k234*s3 k239*s1+k237*s2+k235*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k242*s1+k240*s2+k238*s3 k243*s1+k241*s2+k239*s3 ]
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                // xmm2 = [ k246*s1+k244*s2+k242*s3 k247*s1+k245*s2+k243*s3 ]
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")           // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                // xmm5 = [ s0 s0 ]
                __ASM_EMIT("mulps       0x00+" TAIL "+" PAD0 "(%[k]), %%xmm4")   // xmm4 = [ k240*s0 k241*s0 ]
                __ASM_EMIT("mulps       0x10+" TAIL "+" PAD0 "(%[k]), %%xmm5")   // xmm5 = [ k244*s0 k245*s0 ]
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                // xmm0 = [ k240*s0+k238*s1+k236*s2+k234*s3 k241*s0+k239*s1+k237*s2+k235*s3 ]
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                // xmm1 = [ k244*s0+k242*s1+k240*s2+k238*s3 k245*s0+k243*s1+k241*s2+k239*s3 ]
                __ASM_EMIT("movups      0x3c0(%[dst]), %%xmm4")         // xmm4 = [ d0 d1 ]
                __ASM_EMIT("movups      0x3d0(%[dst]), %%xmm5")         // xmm5 = [ d2 d3 ]
                __ASM_EMIT("movups      0x3e0(%[dst]), %%xmm6")         // xmm6 = [ d4 d5 ]
                __ASM_EMIT("movups      0x3f0(%[dst]), %%xmm7")         // xmm7 = [ d6 d7 ]
                __ASM_EMIT("addps       %%xmm0, %%xmm4")
                __ASM_EMIT("addps       %%xmm1, %%xmm5")
                __ASM_EMIT("addps       %%xmm2, %%xmm6")
                __ASM_EMIT("addps       %%xmm3, %%xmm7")
                __ASM_EMIT("movups      %%xmm4, 0x3c0(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x3d0(%[dst])")
                __ASM_EMIT("movups      %%xmm6, 0x3e0(%[dst])")
                __ASM_EMIT("movups      %%xmm7, 0x3f0(%[dst])")

                // Update pointers
                __ASM_EMIT("add         $0x10, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         1b")

                // x1 blocks
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $3, %[count]")
                __ASM_EMIT("jl          4f")

                // Load sample
                __ASM_EMIT("3:")
                __ASM_EMIT("movss       (%[src]), %%xmm7")      // xmm7 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm7, %%xmm7") // xmm7 = [ s0 s0 ]
                // Parts 1-
                MIDDLE_PART_X1("0x00")
                MIDDLE_PART_X1("0x40")
                MIDDLE_PART_X1("0x80")
                MIDDLE_PART_X1("0xc0")
                MIDDLE_PART_X1("0x100")
                MIDDLE_PART_X1("0x140")
                MIDDLE_PART_X1("0x180")
                MIDDLE_PART_X1("0x1c0")
                MIDDLE_PART_X1("0x200")
                MIDDLE_PART_X1("0x240")
                MIDDLE_PART_X1("0x280")
                MIDDLE_PART_X1("0x2c0")
                MIDDLE_PART_X1("0x300")
                MIDDLE_PART_X1("0x340")
                MIDDLE_PART_X1("0x380")
                MIDDLE_PART_X1("0x3c0")
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x08, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jge         3b")

                // end
                __ASM_EMIT("4:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_2x24bit),
                  [s] "o" (s[4]),
                  [S] "m" (s)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X1
            #undef MIDDLE_PART_X4
            #undef PAD0
            #undef PAD2
            #undef TAIL
        }

        IF_ARCH_X86(
            // Lanczos kernel 3x2: 6 SSE registers
            static const float lanczos_kernel_3x2[] __lsp_aligned16 =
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

        void lanczos_resample_3x2(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")  // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4") // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*m1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*m2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm4")    // xmm4 = s1*m3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm5")    // xmm5 = s1*m4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm6")    // xmm6 = s1*m5
                __ASM_EMIT("addps       %%xmm4, %%xmm1")        // xmm1 = s0*m1 + s1*m3
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = s0*m2 + s1*m4
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm3")  // xmm3 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm4")  // xmm4 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm5")  // xmm5 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")  // xmm7 = d3
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d1 + s0*m1 + s1*m3
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d2 + s0*m2 + s1*m4
                __ASM_EMIT("addps       %%xmm6, %%xmm7")        // xmm6 = d3 + s1*m5
                __ASM_EMIT("movups      %%xmm3, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm4, 0x10(%[dst])")  // d1  += s0*m1 + s1*m3
                __ASM_EMIT("movups      %%xmm5, 0x20(%[dst])")  // d2  += s0*m2 + s1*m4
                __ASM_EMIT("movups      %%xmm7, 0x30(%[dst])")  // d3  += s1*m5

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load sample
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*m1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*m2

                __ASM_EMIT("movups      0x00(%[dst]), %%xmm3")  // xmm3 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm4")  // xmm4 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm5")  // xmm5 = d2
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d1 + s0*m1
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d2 + s0*m2
                __ASM_EMIT("movups      %%xmm3, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm4, 0x10(%[dst])")  // d1  += s0*m1
                __ASM_EMIT("movups      %%xmm5, 0x20(%[dst])")  // d2  += s0*m2

                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_3x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 3x3: 9 SSE registers
            static const float lanczos_kernel_3x3[] __lsp_aligned16 =
            {
                +0.0000000000000000f,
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
                +0.0310789306368038f,

                +0.0126609519658153f,
                +0.0000000000000000f,
                +0.0000000000000000f,
                +0.0000000000000000f
            };
        )

        void lanczos_resample_3x3(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")  // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4") // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm1")    // xmm1 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm2")    // xmm2 = s0*m1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm3")    // xmm3 = s0*m2
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm5")    // xmm5 = s1*m5
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm6")    // xmm6 = s1*m6
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = s0*m1 + s1*m5
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = s0*m2 + s1*m6
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d1 + s0*m1 + s1*m5
                __ASM_EMIT("addps       %%xmm3, %%xmm7")        // xmm7 = d2 + s0*m2 + s1*m6
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*m1 + s1*m5
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*m2 + s1*m6

                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm0")    // xmm0 = s0*m3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm1")    // xmm1 = s0*m4
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm4")    // xmm4 = s1*m7
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm5")    // xmm5 = s1*m8
                __ASM_EMIT("mulss       0x90(%[k]), %%xmm6")    // xmm6 = s1*m9
                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = s0*m3 + s1*m7
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = s0*m4 + s1*m8
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm2")  // xmm2 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm3")  // xmm3 = d4
                __ASM_EMIT("addss       0x50(%[dst]), %%xmm6")  // xmm6 = d5 + s1*m9
                __ASM_EMIT("addps       %%xmm2, %%xmm0")        // xmm0 = d3 + s0*m3 + s1*m7
                __ASM_EMIT("addps       %%xmm3, %%xmm1")        // xmm1 = d1 + s0*m4 + s1*m8
                __ASM_EMIT("movups      %%xmm0, 0x30(%[dst])")  // d3  += s0*m3 + s1*m7
                __ASM_EMIT("movups      %%xmm1, 0x40(%[dst])")  // d4  += s0*m4 + s1*m8
                __ASM_EMIT("movss       %%xmm6, 0x50(%[dst])")  // d5  += s1*m9

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load samples
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*m1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*m2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*m3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm4")    // xmm4 = s0*m4

                __ASM_EMIT("addps       %%xmm5, %%xmm0")        // xmm0 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm6, %%xmm1")        // xmm1 = d1 + s0*m1
                __ASM_EMIT("addps       %%xmm7, %%xmm2")        // xmm2 = d2 + s0*m2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm5")  // xmm5 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("addps       %%xmm5, %%xmm3")        // xmm1 = d1 + s0*m1
                __ASM_EMIT("addps       %%xmm6, %%xmm4")        // xmm2 = d2 + s0*m2
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")  // d1  += s0*m1
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")  // d2  += s0*m2
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*m3
                __ASM_EMIT("movups      %%xmm4, 0x40(%[dst])")  // d4  += s0*m4

                // End of loop
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_3x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 3x4: 12 SSE registers
            static const float lanczos_kernel_3x4[] __lsp_aligned16 =
            {
                +0.0000000000000000f,
                -0.0067568495254777f,
                -0.0157944094156391f,
                +0.0000000000000000f,

                +0.0427448743491113f,
                +0.0622703182267308f,
                +0.0000000000000000f,
                -0.1220498237243924f,

                -0.1709794973964449f,
                +0.0000000000000000f,
                +0.3948602353909778f,
                +0.8175787925827955f,

                +1.0000000000000000f,
                +0.8175787925827955f,
                +0.3948602353909778f,
                +0.0000000000000000f,

                -0.1709794973964449f,
                -0.1220498237243924f,
                +0.0000000000000000f,
                +0.0622703182267308f,

                +0.0427448743491113f,
                +0.0000000000000000f,
                -0.0157944094156391f,
                -0.0067568495254777f,

                // Shifted by 1 left
                -0.0067568495254777f,
                -0.0157944094156391f,
                +0.0000000000000000f,
                +0.0427448743491113f,

                +0.0622703182267308f,
                +0.0000000000000000f,
                -0.1220498237243924f,
                -0.1709794973964449f,

                +0.0000000000000000f,
                +0.3948602353909778f,
                +0.8175787925827955f,
                +1.0000000000000000f,

                +0.8175787925827955f,
                +0.3948602353909778f,
                +0.0000000000000000f,
                -0.1709794973964449f,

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
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")  // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4") // xmm4 = s1

                // Do convolution
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0

                __ASM_EMIT("mulps       0x00(%[k]), %%xmm1")    // xmm1 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm2")    // xmm2 = s0*m1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm3")    // xmm3 = s0*m2
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm5")    // xmm5 = s1*m6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm6")    // xmm6 = s1*m7
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = s0*m1 + s1*m6
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = s0*m2 + s1*m7
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d1 + s0*m1 + s1*m6
                __ASM_EMIT("addps       %%xmm3, %%xmm7")        // xmm7 = d2 + s0*m2 + s1*m7
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*m1 + s1*m6
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*m2 + s1*m7

                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm7")        // xmm7 = s1
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm0")    // xmm0 = s0*m3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm1")    // xmm1 = s0*m4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm2")    // xmm2 = s0*m5
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm4")    // xmm4 = s1*m8
                __ASM_EMIT("mulps       0x90(%[k]), %%xmm5")    // xmm5 = s1*m9
                __ASM_EMIT("mulps       0xa0(%[k]), %%xmm6")    // xmm6 = s1*m10
                __ASM_EMIT("mulps       0xb0(%[k]), %%xmm7")    // xmm7 = s1*m11
                __ASM_EMIT("addps       %%xmm0, %%xmm4")        // xmm4 = s0*m3 + s1*m8
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = s0*m4 + s1*m9
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = s0*m5 + s1*m10

                __ASM_EMIT("movups      0x30(%[dst]), %%xmm0")  // xmm0 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm1")  // xmm1 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm2")  // xmm2 = d5
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm3")  // xmm3 = d6

                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = d3 + s0*m3 + s1*m8
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = d4 + s0*m4 + s1*m9
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d5 + s0*m5 + s1*m10
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d6 + s1*m11

                __ASM_EMIT("movups      %%xmm0, 0x30(%[dst])")  // d3  += s0*m3 + s1*m8
                __ASM_EMIT("movups      %%xmm1, 0x40(%[dst])")  // d4  += s0*m4 + s1*m9
                __ASM_EMIT("movups      %%xmm2, 0x50(%[dst])")  // d5  += s0*m3 + s1*m10
                __ASM_EMIT("movups      %%xmm3, 0x60(%[dst])")  // d6  += s1*m11

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                // Load samples
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm5")        // xmm5 = s0

                // Do convolution
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm6")  // xmm6 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm7")  // xmm7 = d1
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*m0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*m1
                __ASM_EMIT("addps       %%xmm6, %%xmm0")        // xmm0 = d0 + s0*m0
                __ASM_EMIT("addps       %%xmm7, %%xmm1")        // xmm1 = d1 + s0*m1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")  // xmm6 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")  // xmm7 = d3
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*m2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*m3
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d2 + s0*m2
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d3 + s0*m3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm7")  // xmm7 = d5
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm4")    // xmm4 = s0*m4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm5")    // xmm5 = s0*m5
                __ASM_EMIT("addps       %%xmm6, %%xmm4")        // xmm4 = d4 + s0*m4
                __ASM_EMIT("addps       %%xmm7, %%xmm5")        // xmm5 = d5 + s0*m5

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")  // d0  += s0*m0
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")  // d1  += s0*m1
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")  // d2  += s0*m2
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*m3
                __ASM_EMIT("movups      %%xmm4, 0x40(%[dst])")  // d4  += s0*m4
                __ASM_EMIT("movups      %%xmm5, 0x50(%[dst])")  // d5  += s0*m5

                // End of loop
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_3x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 4x2: 4 SSE registers
            static const float lanczos_kernel_4x2[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")  // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4") // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm7")        // xmm7 = s1

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*k0
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm4")    // xmm4 = s1*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*k1
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm5")    // xmm5 = s1*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*k2
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm6")    // xmm6 = s1*k2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*k3
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm7")    // xmm7 = s1*k3
                __ASM_EMIT("addps       %%xmm4, %%xmm1")        // xmm1 = s0*k1 + s1*k0
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = s0*k2 + s1*k1
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = s0*k3 + s1*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")  // xmm4 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")  // xmm5 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")  // xmm6 = d2
                __ASM_EMIT("addps       %%xmm0, %%xmm4")        // xmm4 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d1 + s0*k1 + s1*k0
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d2 + s0*k2 + s1*k1
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm0")  // xmm0 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm1")  // xmm1 = d4
                __ASM_EMIT("addps       %%xmm3, %%xmm0")        // xmm3 = d3 + s0*k3 + s1*k2
                __ASM_EMIT("addps       %%xmm7, %%xmm1")        // xmm7 = d4 + s1*k3
                __ASM_EMIT("movups      %%xmm4, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm5, 0x10(%[dst])")  // d1  += s0*k1 + s1*k0
                __ASM_EMIT("movups      %%xmm6, 0x20(%[dst])")  // d2  += s0*k2 + s1*k1
                __ASM_EMIT("movups      %%xmm0, 0x30(%[dst])")  // d3  += s0*k3 + s1*k2
                __ASM_EMIT("movups      %%xmm1, 0x40(%[dst])")  // d4  += s1*k3

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*k2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*k3
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")  // xmm4 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")  // xmm5 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")  // xmm6 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")  // xmm7 = d3
                __ASM_EMIT("addps       %%xmm0, %%xmm4")        // xmm4 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d2 + s0*k2
                __ASM_EMIT("addps       %%xmm3, %%xmm7")        // xmm7 = d3 + s0*k3
                __ASM_EMIT("movups      %%xmm4, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm5, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm6, 0x20(%[dst])")  // d2  += s0*k2
                __ASM_EMIT("movups      %%xmm7, 0x30(%[dst])")  // d2  += s0*k2

                // End of loop
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_4x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 4x3: 6 SSE registers
            static const float lanczos_kernel_4x3[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jb          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm4")  // xmm4 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4") // xmm4 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")        // xmm6 = s1
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm7")        // xmm7 = s1

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm1")    // xmm1 = s0*k0
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm5")    // xmm5 = s1*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm2")    // xmm2 = s0*k1
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm6")    // xmm6 = s1*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm3")    // xmm3 = s0*k2
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm7")    // xmm7 = s1*k2
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = s0*k1 + s1*k0
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = s0*k2 + s1*k1
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d1 + s0*k1 + s1*k0
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*k1 + s1*k0
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm5")  // xmm5 = d2
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("addps       %%xmm3, %%xmm5")        // xmm5 = d2 + s0*k2 + s1*k1
                __ASM_EMIT("movaps      %%xmm4, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("movups      %%xmm5, 0x20(%[dst])")  // d2  += s0*k2 + s1*k1
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")        // xmm5 = s1
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm0")    // xmm0 = s0*k3
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s1*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm1")    // xmm1 = s0*k4
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm4")    // xmm4 = s1*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm2")    // xmm2 = s0*k5
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm5")    // xmm5 = s1*k5
                __ASM_EMIT("addps       %%xmm7, %%xmm0")        // xmm0 = s0*k3 + s1*k2
                __ASM_EMIT("addps       %%xmm3, %%xmm1")        // xmm1 = s0*k4 + s1*k3
                __ASM_EMIT("addps       %%xmm4, %%xmm2")        // xmm2 = s0*k5 + s1*k4

                __ASM_EMIT("movups      0x30(%[dst]), %%xmm3")  // xmm3 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm4")  // xmm4 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm6")  // xmm6 = d5
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm7")  // xmm7 = d6
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d3 + s0*k3 + s1*k2
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d4 + s0*k4 + s1*k3
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d5 + s0*k5 + s1*k4
                __ASM_EMIT("addps       %%xmm5, %%xmm7")        // xmm7 = d6 + s1*k5
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*k3 + s1*k2
                __ASM_EMIT("movups      %%xmm4, 0x40(%[dst])")  // d4  += s0*k4 + s1*k3
                __ASM_EMIT("movups      %%xmm6, 0x50(%[dst])")  // d5  += s0*k5 + s1*k4
                __ASM_EMIT("movups      %%xmm7, 0x60(%[dst])")  // d6  += s1*k5

                // Update pointers
                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")
                __ASM_EMIT("jae         1b")

                // Complete loop
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          3f")

                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("movaps      %%xmm2, %%xmm5")        // xmm5 = s0

                // Do convolution
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*k2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm4")    // xmm2 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm5")    // xmm3 = s0*k5
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm6")  // xmm6 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm7")  // xmm7 = d1
                __ASM_EMIT("addps       %%xmm0, %%xmm6")        // xmm4 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm1, %%xmm7")        // xmm5 = d1 + s0*k1
                __ASM_EMIT("movups      %%xmm6, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm7, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm0")  // xmm0 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm1")  // xmm1 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm7")  // xmm7 = d5
                __ASM_EMIT("addps       %%xmm2, %%xmm0")        // xmm0 = d2 + s0*k2
                __ASM_EMIT("addps       %%xmm3, %%xmm1")        // xmm1 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm4, %%xmm6")        // xmm6 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm5, %%xmm7")        // xmm7 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm0, 0x20(%[dst])")  // d2  += s0*k2
                __ASM_EMIT("movups      %%xmm1, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm6, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm7, 0x50(%[dst])")  // d5  += s0*k5

                // End of loop
                __ASM_EMIT("3:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_4x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 4x4: 8 SSE registers
            static const float lanczos_kernel_4x4[] __lsp_aligned16 =
            {
                +0.0000000000000000f,
                -0.0039757442382413f,
                -0.0126608778212387f,
                -0.0150736176408234f,

                +0.0000000000000000f,
                +0.0315083921595442f,
                +0.0599094833772629f,
                +0.0555206000541729f,

                +0.0000000000000000f,
                -0.0917789511099593f,
                -0.1664152316035080f,
                -0.1525006180521938f,

                +0.0000000000000000f,
                +0.2830490423665725f,
                +0.6203830132406946f,
                +0.8945424536042901f,

                +1.0000000000000000f,
                +0.8945424536042901f,
                +0.6203830132406946f,
                +0.2830490423665725f,

                +0.0000000000000000f,
                -0.1525006180521938f,
                -0.1664152316035080f,
                -0.0917789511099593f,

                +0.0000000000000000f,
                +0.0555206000541729f,
                +0.0599094833772629f,
                +0.0315083921595442f,

                +0.0000000000000000f,
                -0.0150736176408234f,
                -0.0126608778212387f,
                -0.0039757442382413f
            };
        )

        void lanczos_resample_4x4(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")

                // Do convolution (part 1)
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0

                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*k2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*k3
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")  // xmm4 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")  // xmm5 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")  // xmm6 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")  // xmm7 = d3
                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d2 + s0*k2
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d3 + s0*k3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")  // d2  += s0*k2
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*k3

                // Do convolution (part 2)
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0

                __ASM_EMIT("mulps       0x40(%[k]), %%xmm0")    // xmm0 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm1")    // xmm1 = s0*k5
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm2")    // xmm2 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm3")    // xmm3 = s0*k7
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm4")  // xmm4 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm5")  // xmm5 = d5
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm6")  // xmm6 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm7")  // xmm7 = d7
                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = d5 + s0*k5
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d7 + s0*k7
                __ASM_EMIT("movups      %%xmm0, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm1, 0x50(%[dst])")  // d5  += s0*k5
                __ASM_EMIT("movups      %%xmm2, 0x60(%[dst])")  // d6  += s0*k6
                __ASM_EMIT("movups      %%xmm3, 0x70(%[dst])")  // d7  += s0*k7

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_4x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            static const float lanczos_4x16bit[] __lsp_aligned16 =
            {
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
                -0.0005913155824994f
            };
        )

        void lanczos_resample_4x16bit(float *dst, const float *src, size_t count)
        {
            #define MIDDLE_PART_X4(off) \
                __ASM_EMIT("movups      0x00+" off "(%[dst]), %%xmm0")  /* xmm0 = d0 */ \
                __ASM_EMIT("movups      0x10+" off "(%[dst]), %%xmm1")  /* xmm1 = d1 */ \
                __ASM_EMIT("movups      0x20+" off "(%[dst]), %%xmm2")  /* xmm2 = d2 */ \
                __ASM_EMIT("movups      0x30+" off "(%[dst]), %%xmm3")  /* xmm3 = d3 */ \
                /* row 1 */ \
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")           /* xmm4 = s0 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                /* xmm5 = s0 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                /* xmm6 = s0 */ \
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                /* xmm7 = s0 */ \
                __ASM_EMIT("mulps       0x00+" off "(%[k]), %%xmm4")    /* xmm4 = k4*s0 */ \
                __ASM_EMIT("mulps       0x10+" off "(%[k]), %%xmm5")    /* xmm5 = k5*s0 */ \
                __ASM_EMIT("mulps       0x20+" off "(%[k]), %%xmm6")    /* xmm6 = k6*s0 */ \
                __ASM_EMIT("mulps       0x30+" off "(%[k]), %%xmm7")    /* xmm7 = k7*s0 */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                /* xmm4 = d0 + k4*s0 */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                /* xmm5 = d1 + k5*s0 */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                /* xmm6 = d2 + k6*s0 */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                /* xmm7 = d3 + k7*s0 */ \
                /* row 2 */ \
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm4")           /* xmm4 = s1 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                /* xmm5 = s1 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                /* xmm6 = s1 */ \
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                /* xmm7 = s1 */ \
                __ASM_EMIT("mulps      -0x10+" off "(%[k]), %%xmm4")    /* xmm4 = k3*s1 */ \
                __ASM_EMIT("mulps       0x00+" off "(%[k]), %%xmm5")    /* xmm5 = k4*s1 */ \
                __ASM_EMIT("mulps       0x10+" off "(%[k]), %%xmm6")    /* xmm6 = k5*s1 */ \
                __ASM_EMIT("mulps       0x20+" off "(%[k]), %%xmm7")    /* xmm7 = k6*s1 */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                /* xmm4 = d0 + k4*s0 + k3*s1 */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                /* xmm5 = d1 + k5*s0 + k4*s1 */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                /* xmm6 = d2 + k6*s0 + k5*s1 */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                /* xmm7 = d3 + k7*s0 + k6*s1 */ \
                /* row 3 */ \
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")           /* xmm4 = s2 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                /* xmm5 = s2 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                /* xmm6 = s2 */ \
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                /* xmm7 = s2 */ \
                __ASM_EMIT("mulps      -0x20+" off "(%[k]), %%xmm4")    /* xmm4 = k2*s2 */ \
                __ASM_EMIT("mulps      -0x10+" off "(%[k]), %%xmm5")    /* xmm5 = k3*s2 */ \
                __ASM_EMIT("mulps       0x00+" off "(%[k]), %%xmm6")    /* xmm6 = k4*s2 */ \
                __ASM_EMIT("mulps       0x10+" off "(%[k]), %%xmm7")    /* xmm7 = k5*s2 */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                /* xmm4 = d0 + k4*s0 + k3*s1 + k2*s2 */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                /* xmm5 = d1 + k5*s0 + k4*s1 + k3*s2 */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                /* xmm6 = d2 + k6*s0 + k5*s1 + k4*s2 */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                /* xmm7 = d3 + k7*s0 + k6*s1 + k5*s2 */ \
                /* row 4 */ \
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm4")           /* xmm4 = s3 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm5")                /* xmm5 = s3 */ \
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")                /* xmm6 = s3 */ \
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")                /* xmm7 = s3 */ \
                __ASM_EMIT("mulps      -0x30+" off "(%[k]), %%xmm4")    /* xmm4 = k1*s3 */ \
                __ASM_EMIT("mulps      -0x20+" off "(%[k]), %%xmm5")    /* xmm5 = k2*s3 */ \
                __ASM_EMIT("mulps      -0x10+" off "(%[k]), %%xmm6")    /* xmm6 = k3*s3 */ \
                __ASM_EMIT("mulps       0x00+" off "(%[k]), %%xmm7")    /* xmm7 = k4*s3 */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm0")                /* xmm4 = c0 = d0 + k4*s0 + k3*s1 + k2*s2 + k1*s3 */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm1")                /* xmm5 = c1 = d1 + k5*s0 + k4*s1 + k3*s2 + k2*s3 */ \
                __ASM_EMIT("addps       %%xmm6, %%xmm2")                /* xmm6 = c2 = d2 + k6*s0 + k5*s1 + k4*s2 + k3*s3 */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm3")                /* xmm7 = c3 = d3 + k7*s0 + k6*s1 + k5*s2 + k4*s3 */ \
                /* store */ \
                __ASM_EMIT("movups      %%xmm0, 0x00+" off "(%[dst])")  /* d0'  = c0 */ \
                __ASM_EMIT("movups      %%xmm1, 0x10+" off "(%[dst])")  /* d1'  = c1 */ \
                __ASM_EMIT("movups      %%xmm2, 0x20+" off "(%[dst])")  /* d2'  = c2 */ \
                __ASM_EMIT("movups      %%xmm3, 0x30+" off "(%[dst])")  /* d3'  = c3 */

            #define MIDDLE_PART_X2(off) \
                __ASM_EMIT("movaps      %%xmm6, %%xmm0")                    /* xmm0 = s0 */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm1")                    /* xmm1 = s0 */ \
                __ASM_EMIT("movaps      %%xmm6, %%xmm2")                    /* xmm2 = s0 */ \
                __ASM_EMIT("movaps      %%xmm7, %%xmm3")                    /* xmm3 = s1 */ \
                __ASM_EMIT("movaps      %%xmm7, %%xmm4")                    /* xmm4 = s1 */ \
                __ASM_EMIT("movaps      %%xmm7, %%xmm5")                    /* xmm5 = s1 */ \
                __ASM_EMIT("mulps       0x00 + " off "(%[k]), %%xmm0")      /* xmm0 = k3*s0 */ \
                __ASM_EMIT("mulps       0x10 + " off "(%[k]), %%xmm1")      /* xmm1 = k4*s0 */ \
                __ASM_EMIT("mulps       0x20 + " off "(%[k]), %%xmm2")      /* xmm2 = k5*s0 */ \
                __ASM_EMIT("mulps       -0x10 + " off "(%[k]), %%xmm3")     /* xmm3 = k2*s1 */ \
                __ASM_EMIT("mulps       0x00 + " off "(%[k]), %%xmm4")      /* xmm4 = k3*s1 */ \
                __ASM_EMIT("mulps       0x10 + " off "(%[k]), %%xmm5")      /* xmm5 = k4*s1 */ \
                __ASM_EMIT("addps       %%xmm3, %%xmm0")                    /* xmm0 = k3*s0 + k2*s1 */ \
                __ASM_EMIT("addps       %%xmm4, %%xmm1")                    /* xmm1 = k4*s0 + k3*s1 */ \
                __ASM_EMIT("addps       %%xmm5, %%xmm2")                    /* xmm2 = k5*s0 + k4*s1 */ \
                __ASM_EMIT("movups      0x00 + " off "(%[dst]), %%xmm3")    /* xmm3 = d0 */ \
                __ASM_EMIT("movups      0x10 + " off "(%[dst]), %%xmm4")    /* xmm4 = d1 */ \
                __ASM_EMIT("movups      0x20 + " off "(%[dst]), %%xmm5")    /* xmm5 = d2 */ \
                __ASM_EMIT("addps       %%xmm0, %%xmm3")                    /* xmm3 = d0 + k0*s0 */ \
                __ASM_EMIT("addps       %%xmm1, %%xmm4")                    /* xmm4 = d1 + k1*s0 + k0*s1 */ \
                __ASM_EMIT("addps       %%xmm2, %%xmm5")                    /* xmm5 = d2 + k2*s0 + k0*s1 */ \
                __ASM_EMIT("movups      %%xmm3, 0x00 + " off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm4, 0x10 + " off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm5, 0x20 + " off "(%[dst])")

            #define MIDDLE_PART_X1(off) \
                __ASM_EMIT("movaps      %%xmm7, %%xmm0") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm1") \
                __ASM_EMIT("movaps      %%xmm7, %%xmm2") \
                __ASM_EMIT("mulps       0x00 + " off "(%[k]), %%xmm0") \
                __ASM_EMIT("mulps       0x10 + " off "(%[k]), %%xmm1") \
                __ASM_EMIT("mulps       0x20 + " off "(%[k]), %%xmm2") \
                __ASM_EMIT("movups      0x00 + " off "(%[dst]), %%xmm3")    /* xmm3 = d0 */ \
                __ASM_EMIT("movups      0x10 + " off "(%[dst]), %%xmm4")    /* xmm4 = d1 */ \
                __ASM_EMIT("movups      0x20 + " off "(%[dst]), %%xmm5")    /* xmm5 = d2 */ \
                __ASM_EMIT("addps       %%xmm0, %%xmm3")                    /* xmm3 = d0 + k0*s0 */ \
                __ASM_EMIT("addps       %%xmm1, %%xmm4")                    /* xmm4 = d1 + k1*s0 + k0*s1 */ \
                __ASM_EMIT("addps       %%xmm2, %%xmm5")                    /* xmm5 = d2 + k2*s0 + k0*s1 */ \
                __ASM_EMIT("movups      %%xmm3, 0x00 + " off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm4, 0x10 + " off "(%[dst])") \
                __ASM_EMIT("movups      %%xmm5, 0x20 + " off "(%[dst])")

            IF_ARCH_X86(
                float   memory[20] __lsp_aligned16;
            );

            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jb          2f")

                // x4 blocks
                /*
                  k0 k1 k2 k3 | k4 k5 k6 k7 | k8  k9 k10 k11 | k12 k13 k14 k15 | k16 k17 k18 k19                * s0
                     k0 k1 k2 | k3 k4 k5 k6 | k7  k8  k9 k10 | k11 k12 k13 k14 | k15 k16 k17 k18 | k19          * s1
                        k0 k1 | k2 k3 k4 k5 | k6  k7  k8  k9 | k10 k11 k12 k13 | k14 k15 k16 k17 | k18 k19      * s2
                           k0 | k1 k2 k3 k4 | k5  k6  k7  k8 |  k9 k10 k11 k12 | k13 k14 k15 k16 | k17 k18 k19  * s3

                  0x00          0x40          0x80             0xc0              0x100             0x140
                 */
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")

                __ASM_EMIT("movss       0x00(%[src]), %%xmm4")      // xmm4 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm5")      // xmm5 = s1
                __ASM_EMIT("movss       0x08(%[src]), %%xmm6")      // xmm6 = s2
                __ASM_EMIT("movss       0x0c(%[src]), %%xmm7")      // xmm7 = s3
                __ASM_EMIT("shufps      $0x00, %%xmm4, %%xmm4")     // xmm4 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm5, %%xmm5")     // xmm5 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm6, %%xmm6")     // xmm6 = s2
                __ASM_EMIT("shufps      $0x00, %%xmm7, %%xmm7")     // xmm7 = s3
                __ASM_EMIT("movaps      %%xmm4, 0x00 + %[s]")
                __ASM_EMIT("movaps      %%xmm5, 0x10 + %[s]")
                __ASM_EMIT("movaps      %%xmm6, 0x20 + %[s]")
                __ASM_EMIT("movaps      %%xmm7, 0x30 + %[s]")

                // Part 0
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm0")      // xmm0 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm1")      // xmm1 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm2")      // xmm2 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm3")      // xmm3 = d3
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm4")        // xmm4 = k0*s0
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm5")        // xmm5 = k0*s1
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm6")        // xmm6 = k0*s2
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm7")        // xmm7 = k0*s3
                __ASM_EMIT("addps       %%xmm4, %%xmm0")            // xmm0 = c0 = d0 + k0*s0
                __ASM_EMIT("addps       %%xmm5, %%xmm1")            // xmm1 = d1 + k0*s1
                __ASM_EMIT("addps       %%xmm6, %%xmm2")            // xmm2 = d2 + k0*s2
                __ASM_EMIT("addps       %%xmm7, %%xmm3")            // xmm3 = d3 + k0*s3
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")       // xmm4 = s0
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm5")       // xmm5 = s1
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm6")       // xmm6 = s2
                __ASM_EMIT("movaps      %%xmm4, %%xmm7")            // xmm7 = s0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm4")        // xmm4 = k1*s0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm5")        // xmm5 = k1*s1
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm6")        // xmm6 = k1*s2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm7")        // xmm7 = k3*s0
                __ASM_EMIT("addps       %%xmm4, %%xmm1")            // xmm1 = c1 = d1 + k1*s0 + k0*s1
                __ASM_EMIT("addps       %%xmm6, %%xmm3")            // xmm3 = d3 + k1*s2 + k0*s3
                __ASM_EMIT("addps       %%xmm5, %%xmm2")            // xmm2 = d2 + k1*s1 + k0*s2
                __ASM_EMIT("addps       %%xmm7, %%xmm3")            // xmm3 = d3 + k3*s0 + k1*s2 + k0*s3
                __ASM_EMIT("movaps      0x00 + %[s], %%xmm4")       // xmm4 = s0
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm5")       // xmm5 = s1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")        // xmm4 = k2*s0
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm5")        // xmm5 = k2*s1
                __ASM_EMIT("addps       %%xmm4, %%xmm2")            // xmm2 = c2 = d2 + k2*s0 + k1*s1 + k0*s2
                __ASM_EMIT("addps       %%xmm5, %%xmm3")            // xmm3 = c3 = d3 + k3*s0 + k2*s1 + k1*s2 + k0*s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")      // d0'  = c0
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")      // d1'  = c1
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")      // d2'  = c2
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")      // d3'  = c3

                // Parts 1-4
                MIDDLE_PART_X4("0x40")
                MIDDLE_PART_X4("0x80")
                MIDDLE_PART_X4("0xc0")
                MIDDLE_PART_X4("0x100")

                // Part 5
                __ASM_EMIT("movups      0x140(%[dst]), %%xmm0")     // xmm0 = d0
                __ASM_EMIT("movups      0x150(%[dst]), %%xmm1")     // xmm1 = d1
                __ASM_EMIT("movups      0x160(%[dst]), %%xmm2")     // xmm2 = d2
                __ASM_EMIT("movaps      0x10 + %[s], %%xmm3")       // xmm3 = s1
                __ASM_EMIT("movaps      0x20 + %[s], %%xmm4")       // xmm4 = s2
                __ASM_EMIT("movaps      0x30 + %[s], %%xmm5")       // xmm5 = s3
                __ASM_EMIT("movaps      %%xmm4, %%xmm6")            // xmm6 = s2
                __ASM_EMIT("movaps      %%xmm5, %%xmm7")            // xmm7 = s3
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm3")       // xmm3 = k19*s1
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm4")       // xmm4 = k19*s2
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm5")       // xmm5 = k19*s3
                __ASM_EMIT("addps       %%xmm3, %%xmm0")            // xmm0 = d0 + k19*s1
                __ASM_EMIT("addps       %%xmm4, %%xmm1")            // xmm1 = d1 + k19*s2
                __ASM_EMIT("addps       %%xmm5, %%xmm2")            // xmm2 = c2 = d2 + k19*s3
                __ASM_EMIT("movaps      %%xmm7, %%xmm3")            // xmm3 = s3
                __ASM_EMIT("mulps       0x120(%[k]), %%xmm6")       // xmm6 = k18*s2
                __ASM_EMIT("mulps       0x120(%[k]), %%xmm7")       // xmm7 = k18*s3
                __ASM_EMIT("mulps       0x110(%[k]), %%xmm3")       // xmm3 = k17*s2
                __ASM_EMIT("addps       %%xmm6, %%xmm0")            // xmm0 = d0 + k18*s2 + k19*s1
                __ASM_EMIT("addps       %%xmm7, %%xmm1")            // xmm1 = c1 = d1 + k18*s3 + k19*s2
                __ASM_EMIT("addps       %%xmm3, %%xmm0")            // xmm0 = c0 = d0 + k17*s2 + k18*s2 + k19*s1
                __ASM_EMIT("movups      %%xmm0, 0x140(%[dst])")     // d0'  = c0
                __ASM_EMIT("movups      %%xmm1, 0x150(%[dst])")     // d1'  = c1
                __ASM_EMIT("movups      %%xmm2, 0x160(%[dst])")     // d2'  = c2

                __ASM_EMIT("add         $0x10, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         1b")

                // x2 block
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $2, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("movss       0x00(%[src]), %%xmm6")  // xmm6 = s0
                __ASM_EMIT("movss       0x04(%[src]), %%xmm7")  // xmm7 = s1
                __ASM_EMIT("shufps      $0x00, %%xmm6, %%xmm6") // xmm6 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm7, %%xmm7") // xmm7 = s1

                // Part 0
                __ASM_EMIT("movaps      %%xmm6, %%xmm0")        // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm6, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm6, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm7, %%xmm3")        // xmm3 = s1
                __ASM_EMIT("movaps      %%xmm7, %%xmm4")        // xmm4 = s1
                __ASM_EMIT("mulps       0x000(%[k]), %%xmm0")   // xmm0 = k0*s0
                __ASM_EMIT("mulps       0x010(%[k]), %%xmm1")   // xmm1 = k1*s0
                __ASM_EMIT("mulps       0x020(%[k]), %%xmm2")   // xmm2 = k2*s0
                __ASM_EMIT("mulps       0x000(%[k]), %%xmm3")   // xmm3 = k0*s1
                __ASM_EMIT("mulps       0x010(%[k]), %%xmm4")   // xmm4 = k1*s1
                __ASM_EMIT("addps       %%xmm3, %%xmm1")        // xmm1 = k1*s0 + k0*s1
                __ASM_EMIT("addps       %%xmm4, %%xmm2")        // xmm2 = k2*s0 + k0*s1
                __ASM_EMIT("movups      0x000(%[dst]), %%xmm3") // xmm3 = d0
                __ASM_EMIT("movups      0x010(%[dst]), %%xmm4") // xmm4 = d1
                __ASM_EMIT("movups      0x020(%[dst]), %%xmm5") // xmm5 = d2
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d0 + k0*s0
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d1 + k1*s0 + k0*s1
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d2 + k2*s0 + k0*s1
                __ASM_EMIT("movups      %%xmm3, 0x000(%[dst])")
                __ASM_EMIT("movups      %%xmm4, 0x010(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x020(%[dst])")

                MIDDLE_PART_X2("0x30")
                MIDDLE_PART_X2("0x60")
                MIDDLE_PART_X2("0x90")
                MIDDLE_PART_X2("0xc0")
                MIDDLE_PART_X2("0xf0")

                // Part 6
                __ASM_EMIT("movaps      %%xmm6, %%xmm0")        // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm7, %%xmm1")        // xmm1 = s1
                __ASM_EMIT("movaps      %%xmm7, %%xmm2")        // xmm2 = s1
                __ASM_EMIT("mulps       0x120(%[k]), %%xmm0")   // xmm0 = k18*s0
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm6")   // xmm6 = k19*s0
                __ASM_EMIT("mulps       0x110(%[k]), %%xmm1")   // xmm1 = k17*s1
                __ASM_EMIT("mulps       0x120(%[k]), %%xmm2")   // xmm2 = k18*s1
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm7")   // xmm7 = k19*s1
                __ASM_EMIT("addps       %%xmm1, %%xmm0")        // xmm0 = k18*s0 + k17*s1
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = k19*s0 + k18*s1
                __ASM_EMIT("movups      0x120(%[dst]), %%xmm3") // xmm3 = d18
                __ASM_EMIT("movups      0x130(%[dst]), %%xmm4") // xmm4 = d19
                __ASM_EMIT("movups      0x140(%[dst]), %%xmm5") // xmm5 = d20
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d18 + k18*s0 + k17*s1
                __ASM_EMIT("addps       %%xmm6, %%xmm4")        // xmm4 = d19 + k19*s0 + k18*s1
                __ASM_EMIT("addps       %%xmm7, %%xmm5")        // xmm5 = d20 + k19*s1
                __ASM_EMIT("movups      %%xmm3, 0x120(%[dst])")
                __ASM_EMIT("movups      %%xmm4, 0x130(%[dst])")
                __ASM_EMIT("movups      %%xmm5, 0x140(%[dst])")

                __ASM_EMIT("add         $0x08, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("sub         $2, %[count]")

                // x1 block
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $1, %[count]")
                __ASM_EMIT("jl          6f")

                __ASM_EMIT("movss       0x00(%[src]), %%xmm7")  // xmm7 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm7, %%xmm7") // xmm7 = s0
                MIDDLE_PART_X1("0x00")
                MIDDLE_PART_X1("0x30")
                MIDDLE_PART_X1("0x60")
                MIDDLE_PART_X1("0x90")
                MIDDLE_PART_X1("0xc0")
                MIDDLE_PART_X1("0xf0")

                // Last part
                __ASM_EMIT("movaps      %%xmm7, %%xmm0") \
                __ASM_EMIT("mulps       0x120(%[k]), %%xmm0") \
                __ASM_EMIT("mulps       0x130(%[k]), %%xmm7") \
                __ASM_EMIT("movups      0x120(%[dst]), %%xmm3")             /* xmm3 = d0 */ \
                __ASM_EMIT("movups      0x130(%[dst]), %%xmm4")             /* xmm4 = d1 */ \
                __ASM_EMIT("addps       %%xmm0, %%xmm3")                    /* xmm3 = d0 + k0*s0 */ \
                __ASM_EMIT("addps       %%xmm7, %%xmm4")                    /* xmm4 = d1 + k1*s0 + k0*s1 */ \
                __ASM_EMIT("movups      %%xmm3, 0x120(%[dst])") \
                __ASM_EMIT("movups      %%xmm4, 0x130(%[dst])")

                // End
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count),
                  [s] "+o" (memory[4]),
                  [MEM] "+m" (memory)
                : [k] "r" (lanczos_4x16bit)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );

            #undef MIDDLE_PART_X4
            #undef MIDDLE_PART_X2
            #undef MIDDLE_PART_X1
        }

        IF_ARCH_X86(
            // Lanczos kernel 6x2: 6 SSE registers
            static const float lanczos_kernel_6x2[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0

                // Do convolution (part 1)
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm2")    // xmm2 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm3")    // xmm3 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")    // xmm4 = s0*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d2 + s0*k2
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*k2

                // Do convolution (part 2)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm0")    // xmm0 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm1")    // xmm1 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm2")    // xmm2 = s0*k5
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm3")  // xmm3 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm4")  // xmm4 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm5")  // xmm5 = d5
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm4, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm5, 0x50(%[dst])")  // d5  += s0*k5

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_6x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 6x3: 9 SSE registers
            static const float lanczos_kernel_6x3[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0

                // Do convolution (part 1)
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm2")    // xmm2 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm3")    // xmm3 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")    // xmm4 = s0*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d2 + s0*k2
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*k2

                // Do convolution (part 2)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm6")        // xmm6 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm7")        // xmm7 = s0
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm0")    // xmm0 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm1")    // xmm1 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm2")    // xmm2 = s0*k5
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm3")  // xmm3 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm4")  // xmm4 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm5")  // xmm5 = d5
                __ASM_EMIT("addps       %%xmm0, %%xmm3")        // xmm3 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm1, %%xmm4")        // xmm4 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm4, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm5, 0x50(%[dst])")  // d5  += s0*k5

                // Do convolution (part 3)
                __ASM_EMIT("movaps      %%xmm7, %%xmm5")        // xmm5 = s0
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm6")    // xmm6 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm7")    // xmm7 = s0*k7
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm5")    // xmm5 = s0*k8
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm0")  // xmm0 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm1")  // xmm1 = d7
                __ASM_EMIT("movups      0x80(%[dst]), %%xmm2")  // xmm2 = d8
                __ASM_EMIT("addps       %%xmm6, %%xmm0")        // xmm0 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm7, %%xmm1")        // xmm1 = d7 + s0*k7
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = d8 + s0*k8
                __ASM_EMIT("movups      %%xmm0, 0x60(%[dst])")  // d6  += s0*k3
                __ASM_EMIT("movups      %%xmm1, 0x70(%[dst])")  // d7  += s0*k4
                __ASM_EMIT("movups      %%xmm2, 0x80(%[dst])")  // d8  += s0*k5

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_6x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 6x4: 12 SSE registers
            static const float lanczos_kernel_6x4[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0

                // Do convolution (part 1)
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm2")    // xmm2 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm3")    // xmm3 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")    // xmm4 = s0*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d2 + s0*k2
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*k2

                // Do convolution (part 2)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm2")    // xmm2 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm3")    // xmm3 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm4")    // xmm4 = s0*k5
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm5")  // xmm5 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm7")  // xmm7 = d5
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm5, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm6, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm7, 0x50(%[dst])")  // d5  += s0*k5

                // Do convolution (part 3)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm2")    // xmm2 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm3")    // xmm3 = s0*k7
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm4")    // xmm4 = s0*k8
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm5")  // xmm5 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm6")  // xmm6 = d7
                __ASM_EMIT("movups      0x80(%[dst]), %%xmm7")  // xmm7 = d8
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d7 + s0*k7
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d8 + s0*k8
                __ASM_EMIT("movups      %%xmm5, 0x60(%[dst])")  // d6  += s0*k6
                __ASM_EMIT("movups      %%xmm6, 0x70(%[dst])")  // d7  += s0*k7
                __ASM_EMIT("movups      %%xmm7, 0x80(%[dst])")  // d8  += s0*k8

                // Do convolution (part 4)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("mulps       0x90(%[k]), %%xmm0")    // xmm0 = s0*k9
                __ASM_EMIT("mulps       0xa0(%[k]), %%xmm1")    // xmm1 = s0*k10
                __ASM_EMIT("mulps       0xb0(%[k]), %%xmm2")    // xmm2 = s0*k11
                __ASM_EMIT("movups      0x90(%[dst]), %%xmm5")  // xmm5 = d9
                __ASM_EMIT("movups      0xa0(%[dst]), %%xmm6")  // xmm6 = d10
                __ASM_EMIT("movups      0xb0(%[dst]), %%xmm7")  // xmm7 = d11
                __ASM_EMIT("addps       %%xmm0, %%xmm5")        // xmm5 = d9 + s0*k9
                __ASM_EMIT("addps       %%xmm1, %%xmm6")        // xmm6 = d10 + s0*k10
                __ASM_EMIT("addps       %%xmm2, %%xmm7")        // xmm7 = d11 + s0*k11
                __ASM_EMIT("movups      %%xmm5, 0x90(%[dst])")  // d9  += s0*k6
                __ASM_EMIT("movups      %%xmm6, 0xa0(%[dst])")  // d10 += s0*k7
                __ASM_EMIT("movups      %%xmm7, 0xb0(%[dst])")  // d11 += s0*k8

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x18, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_6x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 8x2: 8 SSE registers
            static const float lanczos_kernel_8x2[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")

                // Do convolution (part 1)
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0

                __ASM_EMIT("mulps       0x00(%[k]), %%xmm0")    // xmm0 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm1")    // xmm1 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm2")    // xmm2 = s0*k2
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm3")    // xmm3 = s0*k3
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm4")  // xmm4 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm5")  // xmm5 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm6")  // xmm6 = d2
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm7")  // xmm7 = d3
                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d2 + s0*k2
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d3 + s0*k3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")  // d2  += s0*k2
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")  // d3  += s0*k3

                // Do convolution (part 2)
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0

                __ASM_EMIT("mulps       0x40(%[k]), %%xmm0")    // xmm0 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm1")    // xmm1 = s0*k5
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm2")    // xmm2 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm3")    // xmm3 = s0*k7
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm4")  // xmm4 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm5")  // xmm5 = d5
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm6")  // xmm6 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm7")  // xmm7 = d7
                __ASM_EMIT("addps       %%xmm4, %%xmm0")        // xmm0 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm5, %%xmm1")        // xmm1 = d5 + s0*k5
                __ASM_EMIT("addps       %%xmm6, %%xmm2")        // xmm2 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm7, %%xmm3")        // xmm3 = d7 + s0*k7
                __ASM_EMIT("movups      %%xmm0, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm1, 0x50(%[dst])")  // d5  += s0*k5
                __ASM_EMIT("movups      %%xmm2, 0x60(%[dst])")  // d6  += s0*k6
                __ASM_EMIT("movups      %%xmm3, 0x70(%[dst])")  // d7  += s0*k7

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_8x2)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 8x3: 12 SSE registers
            static const float lanczos_kernel_8x3[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0

                // Do convolution (part 1)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm2")    // xmm2 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm3")    // xmm3 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")    // xmm4 = s0*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm7, %%xmm4")        // xmm4 = d2 + s0*k2
                __ASM_EMIT("movups      %%xmm2, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm3, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm4, 0x20(%[dst])")  // d2  += s0*k2

                // Do convolution (part 2)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm2")    // xmm2 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm3")    // xmm3 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm4")    // xmm4 = s0*k5
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm5")  // xmm5 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm7")  // xmm7 = d5
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm7, %%xmm4")        // xmm4 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm2, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm3, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm4, 0x50(%[dst])")  // d5  += s0*k5

                // Do convolution (part 3)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm2, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm2")    // xmm2 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm3")    // xmm3 = s0*k7
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm4")    // xmm4 = s0*k8
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm5")  // xmm5 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm6")  // xmm6 = d7
                __ASM_EMIT("movups      0x80(%[dst]), %%xmm7")  // xmm7 = d8
                __ASM_EMIT("addps       %%xmm5, %%xmm2")        // xmm2 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm6, %%xmm3")        // xmm3 = d7 + s0*k7
                __ASM_EMIT("addps       %%xmm7, %%xmm4")        // xmm4 = d8 + s0*k8
                __ASM_EMIT("movups      %%xmm2, 0x60(%[dst])")  // d6  += s0*k6
                __ASM_EMIT("movups      %%xmm3, 0x70(%[dst])")  // d7  += s0*k7
                __ASM_EMIT("movups      %%xmm4, 0x80(%[dst])")  // d8  += s0*k8

                // Do convolution (part 4)
                __ASM_EMIT("movaps      %%xmm1, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("mulps       0x90(%[k]), %%xmm0")    // xmm0 = s0*k9
                __ASM_EMIT("mulps       0xa0(%[k]), %%xmm1")    // xmm1 = s0*k10
                __ASM_EMIT("mulps       0xb0(%[k]), %%xmm2")    // xmm2 = s0*k11
                __ASM_EMIT("movups      0x90(%[dst]), %%xmm5")  // xmm5 = d9
                __ASM_EMIT("movups      0xa0(%[dst]), %%xmm6")  // xmm6 = d10
                __ASM_EMIT("movups      0xb0(%[dst]), %%xmm7")  // xmm7 = d11
                __ASM_EMIT("addps       %%xmm5, %%xmm0")        // xmm0 = d9  + s0*k9
                __ASM_EMIT("addps       %%xmm6, %%xmm1")        // xmm1 = d10 + s0*k10
                __ASM_EMIT("addps       %%xmm7, %%xmm2")        // xmm2 = d11 + s0*k11
                __ASM_EMIT("movups      %%xmm0, 0x90(%[dst])")  // d9  += s0*k9
                __ASM_EMIT("movups      %%xmm1, 0xa0(%[dst])")  // d10 += s0*k10
                __ASM_EMIT("movups      %%xmm2, 0xb0(%[dst])")  // d11 += s0*k11

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_8x3)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        IF_ARCH_X86(
            // Lanczos kernel 8x4: 16 SSE registers
            static const float lanczos_kernel_8x4[] __lsp_aligned16 =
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
            ARCH_X86_ASM
            (
                __ASM_EMIT("test        %[count], %[count]")
                __ASM_EMIT("jz          2f")

                // Load samples
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("shufps      $0x00, %%xmm0, %%xmm0") // xmm0 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm1")        // xmm1 = s0

                // Do convolution (part 1)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x00(%[k]), %%xmm2")    // xmm2 = s0*k0
                __ASM_EMIT("mulps       0x10(%[k]), %%xmm3")    // xmm3 = s0*k1
                __ASM_EMIT("mulps       0x20(%[k]), %%xmm4")    // xmm4 = s0*k2
                __ASM_EMIT("movups      0x00(%[dst]), %%xmm5")  // xmm5 = d0
                __ASM_EMIT("movups      0x10(%[dst]), %%xmm6")  // xmm6 = d1
                __ASM_EMIT("movups      0x20(%[dst]), %%xmm7")  // xmm7 = d2
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d0 + s0*k0
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d1 + s0*k1
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d2 + s0*k2
                __ASM_EMIT("movups      %%xmm5, 0x00(%[dst])")  // d0  += s0*k0
                __ASM_EMIT("movups      %%xmm6, 0x10(%[dst])")  // d1  += s0*k1
                __ASM_EMIT("movups      %%xmm7, 0x20(%[dst])")  // d2  += s0*k2

                // Do convolution (part 2)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x30(%[k]), %%xmm2")    // xmm2 = s0*k3
                __ASM_EMIT("mulps       0x40(%[k]), %%xmm3")    // xmm3 = s0*k4
                __ASM_EMIT("mulps       0x50(%[k]), %%xmm4")    // xmm4 = s0*k5
                __ASM_EMIT("movups      0x30(%[dst]), %%xmm5")  // xmm5 = d3
                __ASM_EMIT("movups      0x40(%[dst]), %%xmm6")  // xmm6 = d4
                __ASM_EMIT("movups      0x50(%[dst]), %%xmm7")  // xmm7 = d5
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d3 + s0*k3
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d4 + s0*k4
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d5 + s0*k5
                __ASM_EMIT("movups      %%xmm5, 0x30(%[dst])")  // d3  += s0*k3
                __ASM_EMIT("movups      %%xmm6, 0x40(%[dst])")  // d4  += s0*k4
                __ASM_EMIT("movups      %%xmm7, 0x50(%[dst])")  // d5  += s0*k5

                // Do convolution (part 3)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x60(%[k]), %%xmm2")    // xmm2 = s0*k6
                __ASM_EMIT("mulps       0x70(%[k]), %%xmm3")    // xmm3 = s0*k7
                __ASM_EMIT("mulps       0x80(%[k]), %%xmm4")    // xmm4 = s0*k8
                __ASM_EMIT("movups      0x60(%[dst]), %%xmm5")  // xmm5 = d6
                __ASM_EMIT("movups      0x70(%[dst]), %%xmm6")  // xmm6 = d7
                __ASM_EMIT("movups      0x80(%[dst]), %%xmm7")  // xmm7 = d8
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d6 + s0*k6
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d7 + s0*k7
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d8 + s0*k8
                __ASM_EMIT("movups      %%xmm5, 0x60(%[dst])")  // d6  += s0*k6
                __ASM_EMIT("movups      %%xmm6, 0x70(%[dst])")  // d7  += s0*k7
                __ASM_EMIT("movups      %%xmm7, 0x80(%[dst])")  // d8  += s0*k8

                // Do convolution (part 4)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("movaps      %%xmm0, %%xmm4")        // xmm4 = s0
                __ASM_EMIT("mulps       0x90(%[k]), %%xmm2")    // xmm2 = s0*k9
                __ASM_EMIT("mulps       0xa0(%[k]), %%xmm3")    // xmm3 = s0*k10
                __ASM_EMIT("mulps       0xb0(%[k]), %%xmm4")    // xmm4 = s0*k11
                __ASM_EMIT("movups      0x90(%[dst]), %%xmm5")  // xmm5 = d9
                __ASM_EMIT("movups      0xa0(%[dst]), %%xmm6")  // xmm6 = d10
                __ASM_EMIT("movups      0xb0(%[dst]), %%xmm7")  // xmm7 = d11
                __ASM_EMIT("addps       %%xmm2, %%xmm5")        // xmm5 = d9 + s0*k9
                __ASM_EMIT("addps       %%xmm3, %%xmm6")        // xmm6 = d10 + s0*k10
                __ASM_EMIT("addps       %%xmm4, %%xmm7")        // xmm7 = d11 + s0*k11
                __ASM_EMIT("movups      %%xmm5, 0x90(%[dst])")  // d9  += s0*k9
                __ASM_EMIT("movups      %%xmm6, 0xa0(%[dst])")  // d10 += s0*k10
                __ASM_EMIT("movups      %%xmm7, 0xb0(%[dst])")  // d11 += s0*k11

                // Do convolution (part 5)
                __ASM_EMIT("movaps      %%xmm0, %%xmm2")        // xmm2 = s0
                __ASM_EMIT("movaps      %%xmm1, %%xmm3")        // xmm3 = s0
                __ASM_EMIT("mulps       0xc0(%[k]), %%xmm0")    // xmm0 = s0*k12
                __ASM_EMIT("mulps       0xd0(%[k]), %%xmm1")    // xmm1 = s0*k13
                __ASM_EMIT("mulps       0xe0(%[k]), %%xmm2")    // xmm2 = s0*k14
                __ASM_EMIT("mulps       0xf0(%[k]), %%xmm3")    // xmm3 = s0*k15
                __ASM_EMIT("movups      0xc0(%[dst]), %%xmm4")  // xmm4 = d12
                __ASM_EMIT("movups      0xd0(%[dst]), %%xmm5")  // xmm5 = d13
                __ASM_EMIT("movups      0xe0(%[dst]), %%xmm6")  // xmm6 = d14
                __ASM_EMIT("movups      0xf0(%[dst]), %%xmm7")  // xmm7 = d15
                __ASM_EMIT("addps       %%xmm0, %%xmm4")        // xmm4 = d12 + s0*k12
                __ASM_EMIT("addps       %%xmm1, %%xmm5")        // xmm5 = d13 + s0*k13
                __ASM_EMIT("addps       %%xmm2, %%xmm6")        // xmm6 = d14 + s0*k14
                __ASM_EMIT("addps       %%xmm3, %%xmm7")        // xmm7 = d15 + s0*k15
                __ASM_EMIT("movups      %%xmm4, 0xc0(%[dst])")  // d12 += s0*k12
                __ASM_EMIT("movups      %%xmm5, 0xd0(%[dst])")  // d13 += s0*k13
                __ASM_EMIT("movups      %%xmm6, 0xe0(%[dst])")  // d14 += s0*k14
                __ASM_EMIT("movups      %%xmm7, 0xf0(%[dst])")  // d15 += s0*k15

                // Update pointers
                __ASM_EMIT("add         $0x04, %[src]")
                __ASM_EMIT("add         $0x20, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         1b")

                // Complete loop
                __ASM_EMIT("2:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                : [k] "r" (lanczos_kernel_8x4)
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_2x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jb          2f")

                // 16 x sample loop
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movups      0x00(%[src]), %%xmm0")  // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movups      0x10(%[src]), %%xmm4")  // xmm4 = s2 ? s3 ?
                __ASM_EMIT("movups      0x20(%[src]), %%xmm1")  // xmm1 = s4 x s5 ?
                __ASM_EMIT("movups      0x30(%[src]), %%xmm5")  // xmm5 = s6 ? s7 ?
                __ASM_EMIT("movups      0x40(%[src]), %%xmm2")  // xmm2 = s8 ? s9 ?
                __ASM_EMIT("movups      0x50(%[src]), %%xmm6")  // xmm6 = s10 ? s11 ?
                __ASM_EMIT("movups      0x60(%[src]), %%xmm3")  // xmm3 = s12 ? s13 ?
                __ASM_EMIT("movups      0x70(%[src]), %%xmm7")  // xmm7 = s14 ? s15 ?

                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("shufps      $0x88, %%xmm5, %%xmm1") // xmm1 = s4 s5 s6 s7
                __ASM_EMIT("shufps      $0x88, %%xmm6, %%xmm2") // xmm2 = s8 s9 s10 s11
                __ASM_EMIT("shufps      $0x88, %%xmm7, %%xmm3") // xmm3 = s12 s13 s14 s15

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")

                // Repeat loop
                __ASM_EMIT("add         $0x80, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jae         1b")

                // 4x iterations
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $12, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("3:")
                __ASM_EMIT("movups      0x00(%[src]), %%xmm0")  // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movups      0x10(%[src]), %%xmm4")  // xmm4 = s2 ? s3 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")

                __ASM_EMIT("add         $0x20, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         3b")

                // 1x iterations
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $4, %[count]")
                __ASM_EMIT("jle         6f")

                __ASM_EMIT("5:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add         $0x8, %[src]")
                __ASM_EMIT("add         $0x4, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         5b")

                // End of routine
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_3x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jb          2f")

                // 16 x sample loop
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movups      0x00(%[src]), %%xmm0")  // xmm0 = s0 ? ? s1
                __ASM_EMIT("movss       0x18(%[src]), %%xmm1")  // xmm1 = s2 ? ? ?
                __ASM_EMIT("movss       0x24(%[src]), %%xmm6")  // xmm6 = s3 ? ? ?
                __ASM_EMIT("movups      0x30(%[src]), %%xmm2")  // xmm2 = s4 ? ? s5
                __ASM_EMIT("movss       0x48(%[src]), %%xmm3")  // xmm3 = s6 ? ? ?
                __ASM_EMIT("movss       0x54(%[src]), %%xmm7")  // xmm7 = s7 ? ? ?
                __ASM_EMIT("movlhps     %%xmm6, %%xmm1")        // xmm1 = s2 ? s3 ?
                __ASM_EMIT("movlhps     %%xmm7, %%xmm3")        // xmm3 = s6 ? s7 ?
                __ASM_EMIT("shufps      $0x8c, %%xmm1, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("shufps      $0x8c, %%xmm3, %%xmm2") // xmm2 = s4 s5 s6 s7

                __ASM_EMIT("movups      0x60(%[src]), %%xmm4")  // xmm4 = s8 ? ? s9
                __ASM_EMIT("movss       0x78(%[src]), %%xmm5")  // xmm5 = s10 ? ? ?
                __ASM_EMIT("movss       0x84(%[src]), %%xmm1")  // xmm1 = s11 ? ? ?
                __ASM_EMIT("movups      0x90(%[src]), %%xmm6")  // xmm6 = s12 ? ? s13
                __ASM_EMIT("movss       0xa8(%[src]), %%xmm7")  // xmm7 = s14 ? ? ?
                __ASM_EMIT("movss       0xb4(%[src]), %%xmm3")  // xmm3 = s15 ? ? ?
                __ASM_EMIT("movlhps     %%xmm1, %%xmm5")        // xmm5 = s10 ? s11 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm7")        // xmm7 = s14 ? s15 ?
                __ASM_EMIT("shufps      $0x8c, %%xmm5, %%xmm4") // xmm4 = s8 s9 s10 s11
                __ASM_EMIT("shufps      $0x8c, %%xmm7, %%xmm6") // xmm6 = s12 s13 s14 s15

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm2, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm4, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm6, 0x30(%[dst])")

                // Repeat loop
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("add         $0xc0, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("cmp         $16, %[count]")
                __ASM_EMIT("jae         1b")

                // 4x iterations
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $12, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("3:")
                __ASM_EMIT("movups      0x00(%[src]), %%xmm0")  // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movups      0x18(%[src]), %%xmm1")  // xmm1 = s2 ? ? ?
                __ASM_EMIT("movups      0x24(%[src]), %%xmm2")  // xmm2 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm1")        // xmm1 = s2 ? s3 ?
                __ASM_EMIT("shufps      $0x8c, %%xmm1, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")

                __ASM_EMIT("add         $0x30, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         3b")

                // 1x iterations
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $4, %[count]")
                __ASM_EMIT("jle         6f")

                __ASM_EMIT("5:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add         $0xc, %[src]")
                __ASM_EMIT("add         $0x4, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         5b")

                // End of routine
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_4x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jb          2f")

                // 16 x sample loop
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x10(%[src]), %%xmm2")  // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x20(%[src]), %%xmm4")  // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x30(%[src]), %%xmm3")  // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?

                __ASM_EMIT("movss       0x40(%[src]), %%xmm1")  // xmm1 = s4 ? ? ?
                __ASM_EMIT("movss       0x50(%[src]), %%xmm2")  // xmm2 = s5 ? ? ?
                __ASM_EMIT("movss       0x60(%[src]), %%xmm5")  // xmm3 = s6 ? ? ?
                __ASM_EMIT("movss       0x70(%[src]), %%xmm3")  // xmm5 = s7 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm1")        // xmm1 = s4 ? s5 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm5")        // xmm4 = s6 ? s7 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3

                __ASM_EMIT("movss       0x80(%[src]), %%xmm2")  // xmm2 = s8 ? ? ?
                __ASM_EMIT("movss       0x90(%[src]), %%xmm3")  // xmm3 = s9 ? ? ?
                __ASM_EMIT("movss       0xa0(%[src]), %%xmm6")  // xmm6 = s10 ? ? ?
                __ASM_EMIT("movss       0xb0(%[src]), %%xmm7")  // xmm7 = s11 ? ? ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm2")        // xmm2 = s8 ? s9 ?
                __ASM_EMIT("movlhps     %%xmm7, %%xmm6")        // xmm6 = s10 ? s11 ?
                __ASM_EMIT("shufps      $0x88, %%xmm5, %%xmm1") // xmm1 = s4 s5 s6 s7

                __ASM_EMIT("movss       0xc0(%[src]), %%xmm3")  // xmm3 = s12 ? ? ?
                __ASM_EMIT("movss       0xd0(%[src]), %%xmm4")  // xmm4 = s13 ? ? ?
                __ASM_EMIT("movss       0xe0(%[src]), %%xmm7")  // xmm7 = s14 ? ? ?
                __ASM_EMIT("movss       0xf0(%[src]), %%xmm5")  // xmm5 = s15 ? ? ?
                __ASM_EMIT("movlhps     %%xmm4, %%xmm3")        // xmm3 = s12 ? s13 ?
                __ASM_EMIT("movlhps     %%xmm5, %%xmm7")        // xmm7 = s14 ? s15 ?
                __ASM_EMIT("shufps      $0x88, %%xmm6, %%xmm2") // xmm2 = s8 s9 s10 s11
                __ASM_EMIT("shufps      $0x88, %%xmm7, %%xmm3") // xmm3 = s12 s13 s14 s15

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")

                // Repeat loop
                __ASM_EMIT("add         $0x100, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jae         1b")

                // 4x iterations
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $12, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("3:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x10(%[src]), %%xmm2")  // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x20(%[src]), %%xmm4")  // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x30(%[src]), %%xmm3")  // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")

                __ASM_EMIT("add         $0x40, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         3b")

                // 1x iterations
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $4, %[count]")
                __ASM_EMIT("jle         6f")

                __ASM_EMIT("5:")
                __ASM_EMIT("movss       0x00(%[src]), %%xmm0")  // xmm0 = s0
                __ASM_EMIT("movss       %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add         $0x10, %[src]")
                __ASM_EMIT("add         $0x4, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         5b")

                // End of routine
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_6x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jb          2f")

                // 16 x sample loop
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x018(%[src]), %%xmm2") // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x030(%[src]), %%xmm4") // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x048(%[src]), %%xmm3") // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?

                __ASM_EMIT("movss       0x060(%[src]), %%xmm1") // xmm1 = s4 ? ? ?
                __ASM_EMIT("movss       0x078(%[src]), %%xmm2") // xmm2 = s5 ? ? ?
                __ASM_EMIT("movss       0x090(%[src]), %%xmm5") // xmm3 = s6 ? ? ?
                __ASM_EMIT("movss       0x0a8(%[src]), %%xmm3") // xmm5 = s7 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm1")        // xmm1 = s4 ? s5 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm5")        // xmm4 = s6 ? s7 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3

                __ASM_EMIT("movss       0x0c0(%[src]), %%xmm2") // xmm2 = s8 ? ? ?
                __ASM_EMIT("movss       0x0d8(%[src]), %%xmm3") // xmm3 = s9 ? ? ?
                __ASM_EMIT("movss       0x0f0(%[src]), %%xmm6") // xmm6 = s10 ? ? ?
                __ASM_EMIT("movss       0x108(%[src]), %%xmm7") // xmm7 = s11 ? ? ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm2")        // xmm2 = s8 ? s9 ?
                __ASM_EMIT("movlhps     %%xmm7, %%xmm6")        // xmm6 = s10 ? s11 ?
                __ASM_EMIT("shufps      $0x88, %%xmm5, %%xmm1") // xmm1 = s4 s5 s6 s7

                __ASM_EMIT("movss       0x120(%[src]), %%xmm3") // xmm3 = s12 ? ? ?
                __ASM_EMIT("movss       0x138(%[src]), %%xmm4") // xmm4 = s13 ? ? ?
                __ASM_EMIT("movss       0x150(%[src]), %%xmm7") // xmm7 = s14 ? ? ?
                __ASM_EMIT("movss       0x168(%[src]), %%xmm5") // xmm5 = s15 ? ? ?
                __ASM_EMIT("movlhps     %%xmm4, %%xmm3")        // xmm3 = s12 ? s13 ?
                __ASM_EMIT("movlhps     %%xmm5, %%xmm7")        // xmm7 = s14 ? s15 ?
                __ASM_EMIT("shufps      $0x88, %%xmm6, %%xmm2") // xmm2 = s8 s9 s10 s11
                __ASM_EMIT("shufps      $0x88, %%xmm7, %%xmm3") // xmm3 = s12 s13 s14 s15

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")

                // Repeat loop
                __ASM_EMIT("add         $0x180, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jae         1b")

                // 4x iterations
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $12, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("3:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x018(%[src]), %%xmm2") // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x030(%[src]), %%xmm4") // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x048(%[src]), %%xmm3") // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")

                __ASM_EMIT("add         $0x60, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         3b")

                // 1x iterations
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $4, %[count]")
                __ASM_EMIT("jle         6f")

                __ASM_EMIT("5:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0
                __ASM_EMIT("movss       %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add         $0x18, %[src]")
                __ASM_EMIT("add         $0x4, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         5b")

                // End of routine
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }

        void downsample_8x(float *dst, const float *src, size_t count)
        {
            ARCH_X86_ASM
            (
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jb          2f")

                // 16 x sample loop
                __ASM_EMIT(".align 16")
                __ASM_EMIT("1:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x020(%[src]), %%xmm2") // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x040(%[src]), %%xmm4") // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x060(%[src]), %%xmm3") // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?

                __ASM_EMIT("movss       0x080(%[src]), %%xmm1") // xmm1 = s4 ? ? ?
                __ASM_EMIT("movss       0x0a0(%[src]), %%xmm2") // xmm2 = s5 ? ? ?
                __ASM_EMIT("movss       0x0c0(%[src]), %%xmm5") // xmm3 = s6 ? ? ?
                __ASM_EMIT("movss       0x0e0(%[src]), %%xmm3") // xmm5 = s7 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm1")        // xmm1 = s4 ? s5 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm5")        // xmm4 = s6 ? s7 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3

                __ASM_EMIT("movss       0x100(%[src]), %%xmm2") // xmm2 = s8 ? ? ?
                __ASM_EMIT("movss       0x120(%[src]), %%xmm3") // xmm3 = s9 ? ? ?
                __ASM_EMIT("movss       0x140(%[src]), %%xmm6") // xmm6 = s10 ? ? ?
                __ASM_EMIT("movss       0x160(%[src]), %%xmm7") // xmm7 = s11 ? ? ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm2")        // xmm2 = s8 ? s9 ?
                __ASM_EMIT("movlhps     %%xmm7, %%xmm6")        // xmm6 = s10 ? s11 ?
                __ASM_EMIT("shufps      $0x88, %%xmm5, %%xmm1") // xmm1 = s4 s5 s6 s7

                __ASM_EMIT("movss       0x180(%[src]), %%xmm3") // xmm3 = s12 ? ? ?
                __ASM_EMIT("movss       0x1a0(%[src]), %%xmm4") // xmm4 = s13 ? ? ?
                __ASM_EMIT("movss       0x1c0(%[src]), %%xmm7") // xmm7 = s14 ? ? ?
                __ASM_EMIT("movss       0x1e0(%[src]), %%xmm5") // xmm5 = s15 ? ? ?
                __ASM_EMIT("movlhps     %%xmm4, %%xmm3")        // xmm3 = s12 ? s13 ?
                __ASM_EMIT("movlhps     %%xmm5, %%xmm7")        // xmm7 = s14 ? s15 ?
                __ASM_EMIT("shufps      $0x88, %%xmm6, %%xmm2") // xmm2 = s8 s9 s10 s11
                __ASM_EMIT("shufps      $0x88, %%xmm7, %%xmm3") // xmm3 = s12 s13 s14 s15

                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("movups      %%xmm1, 0x10(%[dst])")
                __ASM_EMIT("movups      %%xmm2, 0x20(%[dst])")
                __ASM_EMIT("movups      %%xmm3, 0x30(%[dst])")

                // Repeat loop
                __ASM_EMIT("add         $0x200, %[src]")
                __ASM_EMIT("add         $0x40, %[dst]")
                __ASM_EMIT("sub         $16, %[count]")
                __ASM_EMIT("jae         1b")

                // 4x iterations
                __ASM_EMIT("2:")
                __ASM_EMIT("add         $12, %[count]")
                __ASM_EMIT("jl          4f")

                __ASM_EMIT("3:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0 ? ? ?
                __ASM_EMIT("movss       0x020(%[src]), %%xmm2") // xmm2 = s1 ? ? ?
                __ASM_EMIT("movss       0x040(%[src]), %%xmm4") // xmm4 = s2 ? ? ?
                __ASM_EMIT("movss       0x060(%[src]), %%xmm3") // xmm3 = s3 ? ? ?
                __ASM_EMIT("movlhps     %%xmm2, %%xmm0")        // xmm0 = s0 ? s1 ?
                __ASM_EMIT("movlhps     %%xmm3, %%xmm4")        // xmm4 = s2 ? s3 ?
                __ASM_EMIT("shufps      $0x88, %%xmm4, %%xmm0") // xmm0 = s0 s1 s2 s3
                __ASM_EMIT("movups      %%xmm0, 0x00(%[dst])")

                __ASM_EMIT("add         $0x80, %[src]")
                __ASM_EMIT("add         $0x10, %[dst]")
                __ASM_EMIT("sub         $4, %[count]")
                __ASM_EMIT("jae         3b")

                // 1x iterations
                __ASM_EMIT("4:")
                __ASM_EMIT("add         $4, %[count]")
                __ASM_EMIT("jle         6f")

                __ASM_EMIT("5:")
                __ASM_EMIT("movss       0x000(%[src]), %%xmm0") // xmm0 = s0
                __ASM_EMIT("movss       %%xmm0, 0x00(%[dst])")
                __ASM_EMIT("add         $0x20, %[src]")
                __ASM_EMIT("add         $0x4, %[dst]")
                __ASM_EMIT("dec         %[count]")
                __ASM_EMIT("jnz         5b")

                // End of routine
                __ASM_EMIT("6:")

                : [dst] "+r" (dst), [src] "+r" (src), [count] "+r" (count)
                :
                : "cc", "memory",
                  "%xmm0", "%xmm1", "%xmm2", "%xmm3",
                  "%xmm4", "%xmm5", "%xmm6", "%xmm7"
            );
        }
    } /* namespace sse */
} /* namespace lsp */

#endif /* PRIVATE_DSP_ARCH_X86_SSE_RESAMPLING_H_ */
