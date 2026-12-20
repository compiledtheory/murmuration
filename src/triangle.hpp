#pragma once

#include "raylib.h"
#include <array>

struct Triangle {
	Vector2 pos;
	Vector2 vel;

	void update(float dt);
	void detectWallCollision(float screenWidth, float screenHeight);
	Vector2 direction() const;
	std::array<Vector2, 3> shape() const;
	void invertXVelocity();
	void invertYVelocity();
};
