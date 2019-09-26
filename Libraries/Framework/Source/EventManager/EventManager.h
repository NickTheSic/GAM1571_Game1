#pragma once
#include "FrameworkPCH.h"

namespace fw
{

    enum class EventType
    {
        INPUT,
        NULLEVENT,
    };

    enum class DeviceType
    {
        Keyboard,
        Mouse,
        Joystick,
    };

    enum class ButtonState
    {
        Pressed,
        Held,
        Released,
    };

    enum class ButtonID
    {
        UP,
        DOWN,
        LEFT,
        RIGHT,
    };

    class EventManager
    {
    public:
        EventManager();

        void DispatchEvents();
        void QueueEvent(Event* e);
    protected:
    private:
        std::queue<Event*> m_Queue;
        GameCore* m_GameCore;
    };//End Event Manager


    class Event
    {
    public:
        Event();
        virtual ~Event();

        virtual EventType GetEventType() = 0;

    protected:
        EventType m_eType;

    };//End of Event

    class InputEvent : public Event
    {
    public:
        InputEvent();
        ~InputEvent();

        EventType GetEventType() override;

    private:
        DeviceType m_eDevice;
        ButtonState m_eState;
    };//End of Input Event

}//End Namespace
