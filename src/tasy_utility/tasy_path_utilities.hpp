#pragma once
#include <string>
#include <windows.h>
#include <iostream>

namespace tasy{
    inline std::string get_current_path(){
        TCHAR buffer[MAX_PATH] = { 0 };
        GetModuleFileName( NULL, buffer, MAX_PATH );
        std::string::size_type pos = std::string(buffer).find_last_of("\\/");
        return std::string(buffer).substr(0, pos);
    }

    inline std::string extract_folder_path_from_file_path(const std::string& file_path)
    {
        //Searches for '/' or '\\' in file path, and returns the substring until the last one found, if any. 
        //If none is found, returns an empty string.
        size_t pos = file_path.find_last_of("/\\");
        return (std::string::npos == pos) ? "" : file_path.substr(0, pos);
    }
    inline std::string extract_file_name_from_file_path(const std::string& file_path)
    {
        //Searches for '/' or '\\' in file path, and returns the substring until the last one found, if any. 
        //If none is found, returns an empty string.
        size_t pos = file_path.find_last_of("/\\");
        return (std::string::npos == pos) ? file_path : file_path.substr(pos+1);
    }
}