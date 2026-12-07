/*
 * Copyright (c) ouncebrew
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <switch.h>

// One SD file replacement owned by the PC upload connection. The caller
// supplies an already-initialized FS root; the writer never reinitializes it.
class SdWriter {
  public:
    ~SdWriter();

    Result begin(Handle root, const char* path, u64 size);
    Result write(const void* bytes, size_t size);
    Result finish();
    void close();

  private:
    FsFileSystem filesystem_ = {};
    FsFile file_ = {};
    u64 offset_ = 0;
    u64 expected_size_ = 0;
    bool filesystem_open_ = false;
    bool file_open_ = false;
};

class SdReader {
  public:
    ~SdReader();

    Result begin(Handle root, const char* path, u64* size);
    Result read(void* bytes, size_t capacity, u64* count);
    void close();

  private:
    FsFileSystem filesystem_ = {};
    FsFile file_ = {};
    u64 offset_ = 0;
    bool filesystem_open_ = false;
    bool file_open_ = false;
};
