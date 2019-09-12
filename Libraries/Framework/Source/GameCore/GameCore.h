#pragma once

#define pure 

namespace fw
{
    class GameCore
    {
    public:
        virtual ~GameCore() {};

        pure virtual void Init() = 0;
        pure virtual void Update(double delta) = 0;
        pure virtual void Draw() = 0;

    protected:
    private:

    };//End Class
}//End Namespace