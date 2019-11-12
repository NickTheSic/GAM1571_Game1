#pragma once
#include "GamePCH.h"


class Player : public GameObject
{
public:
	Player(Mesh* mesh, GLuint textureid, float radius = 0.5f);
	~Player();

	virtual void Update(float delta) override;

	void SetPlayerInputController(class AnInputController* aic);

	bool CheckTilemap(class Tile** objects, int numobjects); //Pass in a ** since vector.data() makes a pointer

	void SetColliderPointsPositions();

private:
	class AnInputController* m_InputController;

	std::vector<GameObject*> CollisionPoints;

};