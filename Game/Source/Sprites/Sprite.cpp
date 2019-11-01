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
    GLuint textID = fw::LoadTexture(filename);
    Sprite(TextureID, spriteFramesWidth, spriteFramesHeight);
}

Sprite::Sprite(GLuint textID)
{
    Sprite(textID, 1, 1);
}

Sprite::Sprite(GLuint textID, int spriteFramesWidth)
{
    Sprite(textID, spriteFramesWidth, 1);
}

Sprite::Sprite(GLuint textID, int spriteFramesWidth, int spriteFramesHeight)
{
    bDoesAnimate = false;

    TextureID = textID;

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

    float SIZE = 100.f;

    fw::VertexFormat vfs[4] =
    {
        fw::VertexFormat(fw::Vec2(-SIZE,-SIZE),0.f,0.f, fw::Colour()),
        fw::VertexFormat(fw::Vec2(-SIZE, SIZE), 0.f,1.f,fw::Colour()),
        fw::VertexFormat(fw::Vec2(SIZE,SIZE), 1.f,1.f,fw::Colour()),
        fw::VertexFormat(fw::Vec2(SIZE,-SIZE), 1.f,0.f, fw::Colour()),
    };

    m_Mesh->Init(vfs, 4);

}

Sprite::~Sprite()
{
    SafeDelete(m_Mesh);
}

void Sprite::Draw(fw::ShaderProgram* sp, Camera* cam)
{
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, TextureID);
    GLint locSampler1 = glGetUniformLocation(sp->GetProgram(), "u_Texture1");
    glUniform1i(locSampler1, TextureID);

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

