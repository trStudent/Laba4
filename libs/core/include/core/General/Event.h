/**
 * @file Event.h
 * @brief RAII wrapper for Windows event objects.
 * @author Timofei Romanchuck
 * @date 2026-01-04
 */

#ifndef EVENT_H
#define EVENT_H

#include <windows.h>
#include <string>
#include <core/General/Type.h>
#include <core/General/SyncObject.h>

namespace core::General 
{
    /**
     * @class Event
     * @brief Manages a Windows event kernel object.
     * 
     * Events are used to notify one or more waiting threads that an occurrence 
     * has taken place. This class provides an RAII interface to ensure the 
     * handle is automatically closed on destruction.
     */
    class Event : public SyncObject {
    public:
        /** @brief Inherit constructors from SyncObject. */
        using SyncObject::SyncObject; 

        /**
         * @brief Creates a new named or unnamed event object.
         * @param manual_reset If true, requires manual call to reset_event(). If false, auto-resets after a single waiter is released.
         * @param initial_state If true, the event is created in the signaled state.
         * @param name Unique name for the event. If provided, allows cross-process synchronization.
         * @return An Event object. Check valid() to ensure creation succeeded.
         */
        static Event create(bool manual_reset, bool initial_state, const std::wstring& name) {
            return Event(CreateEventW(NULL, manual_reset, initial_state, name.c_str()));
        }

        /**
         * @brief Opens an existing named event.
         * @param name The unique name of the event to open.
         * @return An Event object. Check valid() to ensure the object was found.
         */
        static Event open(const std::wstring& name) {
            return Event(OpenEventW(EVENT_ALL_ACCESS, FALSE, name.c_str()));
        }

        /**
         * @brief Sets the event to the signaled state.
         * @return true if the operation succeeded.
         * @note This releases threads that are currently waiting on this object.
         */
        bool set() noexcept { return SetEvent(hHandle_) != 0; }

        /**
         * @brief Sets the event to the non-signaled state.
         * @return true if the operation succeeded.
         * @note Only relevant for manual-reset events.
         */
        bool reset_event() noexcept { return ResetEvent(hHandle_) != 0; }
    };
} // namespace core::General

#endif // EVENT_H