#ifndef __Helpers_H__
#define __Helpers_H__

namespace fw
{
    void OutputMessage(const char* message, ...);
    char* LoadCompleteFile(const char* filename, long* length);
    double GetSystemTime();
    double GetSystemTimeSinceGameStart();

    GLuint LoadTexture(const char* filename);
    void Flip32BitImageVertically(unsigned char* buffer, unsigned int width, unsigned int height);

    template <class T> 
    T Clamp(T& t1, T min, T max)
    {
        if (t1 < min) t1 = min;
        if (t1 > max) t1 = max;
        return t1;
    }

} // namespace fw

#endif //__Helpers_H__
