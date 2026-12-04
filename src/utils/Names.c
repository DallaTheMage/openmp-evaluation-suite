/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Copyright (C) 2026 Lorenzo Dall'Ara
 *
 * This file is part of the OpenMP compiler-agnostic benchmark suite,
 * developed as part of a Bachelor's thesis at the
 * Alma Mater Studiorum - University of Bologna.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/**
 * @file Names.c
 * @brief Enum value to string conversion for views type and kernels type.
 */

#include "utils/Names.h"

const char *utils_view_type_name(ViewType type) {
    switch (type) {
        case VIEW_1D:
            return "1D";
        case VIEW_2D:
            return "2D";
        case VIEW_3D:
            return "3D";
        case VIEW_AOS:
            return "AoS";
        case VIEW_SOA:
            return "SoA";
        case VIEW_AOSOA:
            return "AoSoA";
        default:
            return "Unknown";
    }
}

const char *utils_kernel_type_name(KernelType type) {
    switch (type) {
        case KERNEL_LOOP:
            return "Loop";
        case KERNEL_COLLAPSE:
            return "Collapse";
        case KERNEL_SECTIONS:
            return "Sections";
        case KERNEL_SIMD_MEMORY:
            return "SIMD Memory";
        case KERNEL_SIMD_COMPUTE:
            return "SIMD Compute";
        case KERNEL_MASTER:
            return "Master";
        case KERNEL_MASKED:
            return "Masked";
        case KERNEL_ATOMIC:
            return "Atomic";
        case KERNEL_CRITICAL:
            return "Critical";
        case KERNEL_ORDERED:
            return "Ordered";
        case KERNEL_SYNC:
            return "Sync";
        case KERNEL_REDUCTION:
            return "Reduction";
        case KERNEL_TASK:
            return "Task";
        case KERNEL_TASKLOOP:
            return "Taskloop";
        case KERNEL_NATIVE_SCAN:
            return "Native Scan";
        case KERNEL_GEMM:
            return "GEMM";
        case KERNEL_CG:
            return "Conjugate Gradient";
        case KERNEL_JACOBI:
            return "Jacobi";
        case KERNEL_TWO_PASS_SCAN:
            return "Two-Pass Scan";
        default:
            return "Unknown";
    }
}

const char *utils_kernel_family_name(KernelFamily family) {
    switch (family)
    {
        case SCAN:
            return "Scan";
        case VECTORIZATION:
            return "Vectorization";
        case ALGORITHMS:
            return "Scientific Algorithm";
        case TASKING:
            return "Tasking";
        case WORKSHARING:
            return "Worksharing";
        case REDUCTION:
            return "Reduction";
        case SYNCHRONIZATION:
            return "Synchronization";
        default:
            return "Unknown";
    }
}
