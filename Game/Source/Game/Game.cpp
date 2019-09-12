#include "Game.h"

Game::Game()
{
    m_Col = 0.0;
}

Game::~Game()
{

}

void Game::Init()
{

}

void Game::Update(double delta)
{
    m_Col += delta;

    if (m_Col > 4)
        m_Col -= 4.0;
}

void Game::Draw()
{

    if (m_Col < 1)
        glClearColor(m_Col, 0, 0.5f, 1.0f);

    else if (m_Col > 1 && m_Col < 2)
        glClearColor(1.0f, (m_Col - 1.0), 0.5f, 1.0f);

    else if (m_Col > 2 && m_Col < 3)
        glClearColor(1.0f, (3.0 - m_Col), 0.5f, 1.0f);

    else if (m_Col > 3 && m_Col < 4)
        glClearColor(4.0f - m_Col, 0.0f, 0.5f, 1.0f);


    glClear(GL_COLOR_BUFFER_BIT);
}
