/**
 * @file Semaphore.h
 * @brief RAII wrapper for Windows semaphore objects.
 * @author Timofei Romanchuck
 * @date 2026-01-04
 */

#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <windows.h>
#include <string>
#include <core/General/Type.h>
#include <core/General/SyncObject.h>

namespace core::General 
{
    /**
     * @class Semaphore
     * @brief Manages a Windows semaphore kernel object.
     * 
     * Semaphores are used to limit the number of threads/processes that can 
     * simultaneously access a resource. This class is move-only and 
     * ensures the semaphore handle is closed on destruction.
     */
    class Semaphore : public SyncObject 
    {
    public:
        /** @brief Inherit constructors from SyncObject. */
        using SyncObject::SyncObject;

        /**
         * @brief Creates a new named or unnamed semaphore.
         * @param initial_count The initial count for the semaphore (0 to max_count).
         * @param max_count The maximum count for the semaphore.
         * @param name The name of the semaphore. If provided, allows cross-process access.
         * @return A Semaphore object. Check valid() to ensure creation succeeded.
         */
        static Semaphore create(long initial_count, long max_count, const std::wstring& name) {
            return Semaphore(CreateSemaphoreW(NULL, initial_count, max_count, name.c_str()));
        }

        /**
         * @brief Opens an existing named semaphore.
         * @param name The unique name of the semaphore to open.
         * @return A Semaphore object. Check valid() to ensure the object was found.
         */
        static Semaphore open(const std::wstring& name) {
            return Semaphore(OpenSemaphoreW(SEMAPHORE_ALL_ACCESS, FALSE, name.c_str()));
        }

        /**
         * @brief Increments the semaphore's count.
         * @param release_count The amount by which to increase the current count.
         * @return true if the semaphore was successfully released.
         * @note Calling this wakes up threads currently blocked in a wait() operation.
         */
        bool release(long release_count = 1) noexcept {
            return ReleaseSemaphore(hHandle_, release_count, NULL) != 0;
        }
    };
} // namespace core::General

#endif // SEMAPHORE_H