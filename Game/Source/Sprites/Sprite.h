#pragma once
#include "GamePCH.h"

class Sprite
{
public:
    Sprite(const char* filename);
    Sprite(const char* filename, int spriteFramesWidth);
    Sprite(const char* filename, int spriteFramesWidth, int spriteFramesHeight);

    Sprite(GLuint textID);
    Sprite(GLuint textID, int spriteFramesWidth);
    Sprite(GLuint textID, int spriteFramesWidth, int spriteFramesHeight);

    //Sprite(std::string filename, fw::SpriteFrame* frame); //This is for when we set up the json and the frames?  Maybe

    ~Sprite();

    void Draw(fw::ShaderProgram* sp, class Camera* cam);
    void Update(float Delta);

    void SetDoesAnimate(bool doesAnim);

private:
    Mesh* m_Mesh;

    int nNumFrames;
    int nFrameWidth;
    int nFrameHeight;

    GLuint TextureID;

    fw::Vec2 Scale;
    fw::Vec2 Position;

    fw::Vec2 TextureScale;
    fw::Vec2 TextureTranslation;

    bool bDoesAnimate;
    int nCurrentFrame;
};