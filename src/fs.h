// src/fs.h
#pragma once

#include <string>



namespace setup_runner::fs
{
    bool copy_tree(const std::wstring& src_dir, const std::wstring& dst_dir);
}
