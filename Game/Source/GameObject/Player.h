#pragma once
#include "GamePCH.h"


class Player : public GameObject
{
public:
	Player(Mesh* mesh, GLuint textureid, float radius = 0.5f);
	~Player();

	virtual void Update(float delta) override;

	void SetPlayerInputController(class AnInputController* aic);

	void CheckTilemap(class Tile* objects, int numobjects);

private:
	class AnInputController* m_InputController;

	std::vector<GameObject*> CollisionPoints;

};