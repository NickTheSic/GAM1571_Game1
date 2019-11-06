#pragma once
#include "FrameworkPCH.h"

namespace fw
{
	/*********************************************************************************/
	/*I am not entirely sure what I am doing here, I have used your code as reference*/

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
        NULLDEVICE,
    };

    enum class ButtonState
    {
        Pressed,
        Held,
        Released,
        NULLSTATE,
    };

    enum class ButtonID
    {
        UP,
        DOWN,
        LEFT,
        RIGHT,
		W,
		A,
		S,
		D,
        NULLID,
    };


    /*******Start of Event Manager*****/
    class EventManager
    {
    public:
        EventManager();

        void ProcessEvents(GameCore* pGame);
        void QueueEvent(Event* e);
    protected:
    private:
        std::queue<Event*> m_Queue;
        //GameCore* m_GameCore;
    };//End Event Manager



    /*******Start of Event**********/
    class Event
    {
    public:
        Event();
        virtual ~Event();

        virtual EventType GetEventType() = 0;

    protected:
        EventType m_eType;

    };//End of Event


    /*****Start of Input Event ********/
    class InputEvent : public Event
    {
    public:
        InputEvent();
        ~InputEvent();
	
        EventType GetEventType() override;
        DeviceType GetDeviceType();
        ButtonState GetButtonState();
	
    private:
        DeviceType m_eDevice;
        ButtonState m_eState;
    };//End of Input Event

}//End Namespace
