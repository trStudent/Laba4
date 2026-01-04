#ifndef TYPE_H
#define TYPE_H

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif


#include <chrono>
#include <Windows.h>
#include <string>

namespace core::General
{
    typedef std::chrono::milliseconds milliseconds;

    enum class wait_status : DWORD {
        signaled    = WAIT_OBJECT_0,
        timeout     = WAIT_TIMEOUT,
        failed      = WAIT_FAILED,
        abandoned   = WAIT_ABANDONED
    };

    extern std::wstring utf8_to_wstring(const std::string& str) noexcept;
} // namespace core::General

#endif // TYPE_H