#include "FrameworkPCH.h"

namespace fw
{
	/*Start of the Event Manager Definitions*/
    EventManager::EventManager()
    {

    }

	
    void EventManager::ProcessEvents(GameCore* pGame)
    {
		while (m_Queue.empty() == false)
		{
			Event* pEvent = m_Queue.front();
			m_Queue.pop();
			pGame->OnEvent(pEvent);

			delete pEvent;
		}
    }

    void EventManager::QueueEvent(Event* e)
    {
		m_Queue.push(e);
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