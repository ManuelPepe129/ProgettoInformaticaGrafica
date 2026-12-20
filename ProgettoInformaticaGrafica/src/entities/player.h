#pragma once

#include "entitybase.h"
#include "../io/camera.h"
#include "../io/joystick.h"
#include "../physics/environment.h"

class Player : public EntityBase
{
public:
	Player(const std::string& name, Scene* scene);

	void setPlayerCamera(Camera* camera);

	virtual void init(glm::vec3 size, float mass, glm::vec3 pos);
	virtual void update(double dt);

	void throwAxe();

private: 
	Camera* camera;

	Joystick joystick;

	bool axeThrown;
};

