#include "GamePCH.h"
#include "Sprite.h"
#include "Camera/Camera.h"

Sprite::Sprite(const char* filename)
{
    int defaultwidth = 1;
    int defaultheight = 1;
    Sprite(filename, defaultwidth, defaultheight);
}

Sprite::Sprite(const char* filename, int spriteFramesWidth)
{
    int defaultheight = 1;
    Sprite(filename, spriteFramesWidth, defaultheight);
}

Sprite::Sprite(const char* filename, int spriteFramesWidth, int spriteFramesHeight)
{
    bDoesAnimate = false;
    TextureID = fw::LoadTexture(filename);

    nFrameWidth = spriteFramesWidth;
    nFrameHeight = spriteFramesHeight;
    nNumFrames = nFrameHeight * nFrameWidth;
    nCurrentFrame = 0;

    TextureTranslation.x = nCurrentFrame * nFrameWidth;
    TextureTranslation.y = nCurrentFrame * nFrameHeight;
    
    TextureScale.x = 1.f / (float)nFrameWidth;
    TextureScale.y = 1.f / (float)nFrameHeight;

    Position = fw::Vec2(0.f, 0.f);

    m_Mesh = new Mesh();

    /*fw::VertexFormat vfs[4] =
    {
        fw::VertexFormat(fw::Vec2(0.f,0.f),0.f,0.f, fw::Colour()),
        fw::VertexFormat(fw::vec2()),
        fw::VertexFormat(fw::vec2()),
        fw::VertexFormat(fw::vec2()),
    };*/

}

Sprite::~Sprite()
{
    SafeDelete(m_Mesh);
}

void Sprite::Draw(fw::ShaderProgram* sp, Camera* cam)
{
    m_Mesh->Draw(sp, Position, cam);
}

void Sprite::Update(float Delta)
{
    if (!bDoesAnimate)
        return;


}

void Sprite::SetDoesAnimate(bool doesAnim)
{
    bDoesAnimate = doesAnim;
}

