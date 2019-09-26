#pragma once
#include <queue>

namespace fw
{
    //Forward Declarations
    class GameCore;
    class Event;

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

    };

    class InputEvent : public Event
    {
    public:
        InputEvent();
        ~InputEvent();

        EventType GetEventType() override;

    private:
        DeviceType m_eDevice;
        ButtonState m_eState;
    };

}//End Namespace
