/**
 * @file Mutex.h
 * @brief RAII wrapper for Windows mutex objects.
 * @author Timofei Romanchuck
 * @date 2026-01-04
 */

#ifndef MUTEX_H
#define MUTEX_H

#include <windows.h>
#include <string>
#include <core/General/Type.h>
#include <core/General/SyncObject.h>

namespace core::General 
{
    /**
     * @class Mutex
     * @brief Manages a Windows mutex kernel object for mutual exclusion.
     * 
     * Mutexes are used to ensure that only one thread or process can access 
     * a shared resource at a time. This class provides an RAII interface 
     * that ensures the handle is closed when the object is destroyed.
     */
    class Mutex : public SyncObject {
    public:
        /** @brief Inherit constructors from SyncObject. */
        using SyncObject::SyncObject;

        /**
         * @brief Creates a new named or unnamed mutex.
         * @param name The unique name of the mutex. Use L"" for an unnamed mutex.
         * @return A Mutex object. Check valid() to ensure creation succeeded.
         */
        static Mutex create(const std::wstring& name) {
            return Mutex(CreateMutexW(NULL, FALSE, name.c_str()));
        }

        /**
         * @brief Opens an existing named mutex.
         * @param name The unique name of the mutex to open.
         * @return A Mutex object. Check valid() to ensure the object was found.
         */
        static Mutex open(const std::wstring& name) {
            return Mutex(OpenMutexW(MUTEX_ALL_ACCESS, FALSE, name.c_str()));
        }

        /**
         * @brief Releases ownership of the mutex.
         * @return true if the mutex was successfully released.
         * @warning This must be called by the thread that currently owns the mutex 
         * after finishing work in the critical section.
         */
        bool release() noexcept {
            return ReleaseMutex(hHandle_) != 0;
        }
    };
} // namespace core::General

#endif // MUTEX_H