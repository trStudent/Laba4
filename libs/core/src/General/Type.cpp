 
#include <windows.h>
#include <string>
#include <core/General/Type.h>
 
namespace core::General
{
    std::wstring utf8_to_wstring(const std::string& str) noexcept
    {
        if (str.empty()) 
            return std::wstring();

        // 1. Determine required wide-character buffer size
        int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);
            
        if (0 >= size_needed) 
            return std::wstring();

        std::wstring result(size_needed, 0);

        // 2. Map UTF-8 to UTF-16
        MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &result[0], size_needed);
            
        // 3. Remove trailing null if MultiByteToWideChar included it
        if (L'\0' == result.back())
            result.pop_back();
            
        return result;
    }
}