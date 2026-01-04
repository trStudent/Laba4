/**
 * @file SyncObject.h
 * @brief RAII wrapper for Windows synchronization objects.
 * @author Timofei Romanchuck
 * @date 2026-01-04
 */

#ifndef SYNC_OBJECT_H
#define SYNC_OBJECT_H

#include <windows.h>
#include <string>
#include "Type.h"

/**
 * @namespace core::General
 * @brief Core utilities for system object management.
 */
namespace core::General {

    /**
     * @class SyncObject
     * @brief Base class for Windows synchronization primitives.
     * 
     * This class implements the RAII (Resource Acquisition Is Initialization) 
     * pattern for Win32 kernel handles used in synchronization. It manages 
     * the ownership and automatic closure of handles.
     */
    class SyncObject {
    protected:
        HANDLE hHandle_; /**< Internal Win32 kernel object handle. */

    public:
        /** @name Lifecycle Management
         *  @{ */

        /** @brief Default constructor. Initializes an empty/invalid synchronization object. */
        SyncObject() noexcept : hHandle_(nullptr) {}

        /**
         * @brief Constructs a wrapper around an existing handle.
         * @param h A valid Win32 synchronization handle (Mutex, Semaphore, Event, etc.).
         */
        explicit SyncObject(HANDLE h) noexcept : hHandle_(h) {}
        
        /** @brief Destructor. Automatically closes the managed handle. */
        virtual ~SyncObject() {
            reset();
        }

        /** @brief Copying is prohibited to prevent double-closing of handles. */
        SyncObject(const SyncObject&) = delete;
        /** @brief Copying is prohibited to prevent double-closing of handles. */
        SyncObject& operator=(const SyncObject&) = delete;

        /** @brief Move constructor. Transfers handle ownership from @p other. */
        SyncObject(SyncObject&& other) noexcept : hHandle_(other.hHandle_) {
            other.hHandle_ = nullptr;
        }

        /** @brief Move assignment. Closes current handle and takes ownership from @p other. */
        SyncObject& operator=(SyncObject&& other) noexcept {
            if (this != &other) {
                reset();
                hHandle_ = other.hHandle_;
                other.hHandle_ = nullptr;
            }
            return *this;
        }
        /** @} */

        /** @name Status and Control
         *  @{ */

        /** 
         * @brief Checks if the managed handle is valid.
         * @return true if handle is not NULL and not INVALID_HANDLE_VALUE. 
         */
        bool valid() const noexcept {
            return hHandle_ != nullptr && hHandle_ != INVALID_HANDLE_VALUE;
        }

        /** @brief Manually closes the handle and nullifies internal state. */
        void reset() noexcept {
            if (valid()) {
                CloseHandle(hHandle_);
            }
            hHandle_ = nullptr;
        }

        /**
         * @brief Performs a wait operation on the synchronization object.
         * @param timeout Maximum duration to wait in milliseconds. Default is INFINITE.
         * @return signaled, timeout, or failed status based on the underlying Win32 call.
         */
        wait_status wait(DWORD timeout = INFINITE) const noexcept {
            if (!valid()) return wait_status::failed;
            return static_cast<wait_status>(WaitForSingleObject(hHandle_, timeout));
        }

        /** @return The underlying raw Win32 HANDLE. */
        HANDLE handle() const noexcept { return hHandle_; }
        /** @} */
    };
} // namespace core::General

#endif // SYNC_OBJECT_H