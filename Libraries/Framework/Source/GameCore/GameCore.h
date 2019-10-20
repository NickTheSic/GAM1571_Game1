#pragma once

namespace fw
{
    class Framework;
    class Event;
    class GameCore
    {
    public:
        GameCore(Framework* framework);
        virtual ~GameCore() {};

        virtual void Init() = 0;
        virtual void OnEvent(Event* e) = 0;
        virtual void Update(float delta) = 0;
        virtual void Draw() = 0;

		virtual void CheckCollision() = 0;

    protected:
        Framework* m_pFramework;
    private:

    };//End Class
}//End Namespace