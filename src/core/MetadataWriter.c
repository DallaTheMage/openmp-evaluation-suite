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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See
 * the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https\://www.gnu.org/licenses/>.
 */

/**
 * @file MetadataWriter.c
 * @brief CSV serialization of benchmarks metadata.
 */

#include <stdio.h>
#include "config/params.h"
#include "core/Configuration.h"
#include "kernels/common/KernelType.h"
#include "utils/Names.h"

static int write_metadata_field(FILE *file, const char *value) {
    const unsigned char *cursor = (const unsigned char *)(value != NULL ? value : "");
    if (fputc('"', file) == EOF) return -1;
    while (*cursor != '\0') {
        if (*cursor == '"' && fputc('"', file) == EOF) return -1;
        if (fputc((int)*cursor, file) == EOF) return -1;
        ++cursor;
    }
    return fputc('"', file) == EOF ? -1 : 0;
}

static int write_metadata_pair(FILE *file, const char *key, const char *value) {
    if (write_metadata_field(file, key) != 0 ||
        fputc(',', file) == EOF ||
        write_metadata_field(file, value) != 0 ||
        fputc('\n', file) == EOF) return -1;
    return 0;
}

static int write_metadata_u64(FILE *file, const char *key, uint64_t value) {
    char buffer[32];
    if (snprintf(buffer, sizeof(buffer), "%llu", (unsigned long long)value) < 0) return -1;
    return write_metadata_pair(file, key, buffer);
}

int write_metadata(FILE *file, const Configuration *config) {
    if (fprintf(file, "key,value\n") < 0 ||
        write_metadata_pair(file, "compiler", config->build.compiler_name) != 0 ||
        write_metadata_pair(file, "compiler_family", config->build.compiler_family) != 0 ||
        write_metadata_pair(file, "compiler_version", config->build.compiler_version) != 0 ||
        write_metadata_pair(file, "compiler_flags", config->build.compiler_flags) != 0 ||
        write_metadata_pair(file, "openmp_version", config->build.openmp_version) != 0 ||
        write_metadata_pair(file, "schedule", CHOSEN_SCHEDULE_NAME) != 0 ||
        write_metadata_pair(file, "hw_counters_enabled", ENABLE_HW_COUNTERS ? "true" : "false") != 0 ||
        write_metadata_u64(file, "warmup_reps", config->benchmark.warmup_reps) != 0 ||
        write_metadata_u64(file, "work_reps", config->benchmark.work_reps) != 0 ||
        write_metadata_u64(file, "generation_seed", config->benchmark.generation_seed) != 0 ||
        write_metadata_u64(file, "slowdown_factor", config->benchmark.slowdown_factor) != 0 ||
        write_metadata_u64(file, "problem_size_elements", config->derived.problem_size_elements) != 0 ||
        write_metadata_u64(file, "size_per_thread", config->derived.size_per_thread) != 0 ||
        write_metadata_u64(file, "view_2d_cols", config->shapes[VIEW_2D].v2d.cols) != 0) return -1;
    return ferror(file) ? -1 : 0;
}

int write_kernel_family_meta(FILE *file, const KernelFamily *families, const size_t family_count) {
    size_t i;
    if (fprintf(file, "uid, family_name\n") < 0) {
        return -1;
    }
    for(i = 0; i < family_count; i++) {
        if (fprintf(file, "%d,%s\n", families[i], utils_kernel_family_name(families[i])) < 0) {
            return -1;
        }
    }
    return ferror(file) ? -1 : 0;
}

int write_view_meta(FILE *file, const ViewType *views, const size_t view_count) {
    size_t i;
    if (fprintf(file, "uid, view_name\n") < 0) {
        return -1;
    }
    for(i = 0; i < view_count; i++) {
        if (fprintf(file, "%d,%s\n", views[i], utils_view_type_name(views[i])) < 0) {
            return -1;
        }
    }
    return ferror(file) ? -1 : 0;
}

int write_kernel_meta(FILE *file, const KernelType *kernels, const size_t kernel_count) {
    size_t i;
    if (fprintf(file, "uid,kernel_name,kernel_family\n") < 0) {
        return -1;
    }
    for(i = 0; i < kernel_count; i++) {
        if (fprintf(file, "%d,%s,%d\n", kernels[i], utils_kernel_type_name(kernels[i]), KERNEL_TO_FAMILY[i]) < 0) {
            return -1;
        }
    }
    return ferror(file) ? -1 : 0;
}
