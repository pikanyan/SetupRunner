// src/fs.cpp
#include "fs.h"

#include <windows.h>



namespace setup_runner::fs
{
    /*
    指定したフォルダが "必ず存在する状態" にする関数
    */
    static bool ensure_dir(const std::wstring& dir)
    {
        // フォルダを作れたら true
        if (::CreateDirectoryW(dir.c_str(), nullptr))
            return true;



        /*
        フォルダを作れなかったとき

        既にフォルダがあるなら true
        それ以外なら           false
        */
        return (::GetLastError() == ERROR_ALREADY_EXISTS);
    }



    /*
    例:
    src_dir: C:\Users\Junji\Desktop\SetupRunner\assets\tablacus\config
    dst_dir: C:\Users\Junji\AppData\Local\SetupRunner\TablacusExplorer\config
    */
    bool copy_tree(const std::wstring& src_dir, const std::wstring& dst_dir)
    {
        if (!ensure_dir(dst_dir))
            return false;



        WIN32_FIND_DATAW f{};

        const std::wstring pattern = src_dir + L"\\*";

        /*
        パターンに一致する最初の 1 件に関して

        その 1 件の情報を f に入れる
        検索を続けるための検索ハンドルを h に入れる
        */
        HANDLE h = ::FindFirstFileW(pattern.c_str(), &f);

        if (h == INVALID_HANDLE_VALUE)
            return false;



        do
        {
            const std::wstring name = f.cFileName;



            /*
            自身のフォルダと
            親フォルダを処理すると無限ループになるのでスキップ
            */
            if (name == L"." || name == L"..")
                continue;



            const std::wstring src = src_dir + L"\\" + name;
            const std::wstring dst = dst_dir + L"\\" + name;



            // フォルダであるなら
            if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                // 再帰
                if (!copy_tree(src, dst))
                {
                    ::FindClose(h);

                    return false;
                }
            }
            else
            {
                // 上書きコピー
                if (!::CopyFileW(src.c_str(), dst.c_str(), FALSE))
                {
                    ::FindClose(h);

                    return false;
                }
            }

        } while (::FindNextFileW(h, &f));



        ::FindClose(h);


        return true;
    }

} // namespace setup_runner::fs
