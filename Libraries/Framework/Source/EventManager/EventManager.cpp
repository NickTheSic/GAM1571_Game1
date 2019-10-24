#include "FrameworkPCH.h"

namespace fw
{
	/*Start of the Event Manager Definitions*/
    EventManager::EventManager()
    {

    }

    void EventManager::DispatchEvents()
    {

    }

    void EventManager::QueueEvent(Event* e)
    {

    }
	/*End of the Event Manager Definitions*/


	/*Start of the Event Definitions*/
    Event::Event()
    {
		m_eType = EventType::NULLEVENT;
    }

    Event::~Event()
    {

    }
	/*End of the Event Definitions*/

	/*Start of the Input Event Definitions*/
    InputEvent::InputEvent()
    {
        m_eType = EventType::INPUT;
		m_eDevice = DeviceType::NULLDEVICE;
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