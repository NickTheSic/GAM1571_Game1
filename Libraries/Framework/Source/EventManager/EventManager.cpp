#include "FrameworkPCH.h"

namespace fw
{

    EventManager::EventManager()
    {

    }

    void EventManager::DispatchEvents()
    {

    }

    void EventManager::QueueEvent(Event* e)
    {

    }

    Event::Event()
    {
      
    }

    Event::~Event()
    {

    }

    InputEvent::InputEvent()
    {
        m_eType = EventType::INPUT;
    }

    InputEvent::~InputEvent()
    {

    }

    EventType InputEvent::GetEventType()
    {
        return m_eType;
    }

    DeviceType InputEvent::GetDeviceType()
    {
        return DeviceType();
    }

    ButtonState InputEvent::GetButtonState()
    {
        return ButtonState();
    }

}