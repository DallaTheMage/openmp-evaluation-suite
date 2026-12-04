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
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/**
 * @file MetadataWriter.h
 * @brief Serialization of benchmark configuration and catalog metadata to CSV.
 */

#ifndef CSV_METADATA_H
#define CSV_METADATA_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "core/Configuration.h"
#include "kernels/common/KernelType.h"

/**
 * @brief Write a single RFC 4180-quoted CSV field to @p file.
 *
 * @param file Target output stream.
 * @param value Null-terminated string to serialize; NULL is treated as empty.
 *
 * @return 0 on success, -1 on I/O error.
 */
int write_metadata_field(FILE *file, const char *value);

/**
 * @brief Write a key-value CSV row with RFC 4180-quoted fields.
 *
 * @param file Target output stream.
 * @param key Metadata key name.
 * @param value Metadata string value.
 *
 * @return 0 on success, -1 on I/O error.
 */
int write_metadata_pair(FILE *file, const char *key, const char *value);

/**
 * @brief Write a key-value CSV row with an unsigned 64-bit integer value.
 *
 * @param file Target output stream.
 * @param key Metadata key name.
 * @param value Unsigned 64-bit integer value.
 *
 * @return 0 on success, -1 on formatting or I/O error.
 */
int write_metadata_u64(FILE *file, const char *key, uint64_t value);

/**
 * @brief Serialize benchmark build, schedule, and configuration parameters to CSV.
 *
 * @param file Target output stream.
 * @param config Benchmark configuration descriptor.
 *
 * @return 0 on success, -1 on formatting or I/O error.
 */
int write_metadata(FILE *file, const Configuration *config);

/**
 * @brief Serialize kernel family identifiers and names to CSV.
 *
 * @param file Target output stream.
 * @param families Array of kernel family identifiers.
 * @param family_count Number of elements in @p families.
 *
 * @return 0 on success, -1 on I/O error.
 */
int write_kernel_family_meta(FILE *file, const KernelFamily *families, size_t family_count);

/**
 * @brief Serialize view type identifiers and names to CSV.
 *
 * @param file Target output stream.
 * @param views Array of view type identifiers.
 * @param view_count Number of elements in @p views.
 *
 * @return 0 on success, -1 on I/O error.
 */
int write_view_meta(FILE *file, const ViewType *views, size_t view_count);

/**
 * @brief Serialize kernel type identifiers and names to CSV.
 *
 * @param file Target output stream.
 * @param kernels Array of kernel type identifiers.
 * @param kernel_count Number of elements in @p kernels.
 *
 * @return 0 on success, -1 on I/O error.
 */
int write_kernel_meta(FILE *file, const KernelType *kernels, size_t kernel_count);

#endif /* CSV_METADATA_H */
