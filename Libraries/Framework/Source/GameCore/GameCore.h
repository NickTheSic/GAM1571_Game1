#pragma once

namespace fw
{
    class Framework;
    class GameCore
    {
    public:
        GameCore(Framework* framework);
        virtual ~GameCore() {};

        virtual void Init() = 0;
        virtual void Update(double delta) = 0;
        virtual void Draw() = 0;

    protected:
        Framework* m_pFramework;
    private:

    };//End Class
}//End Namespace