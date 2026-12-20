#include "triangle.hpp"

#include <cmath>

void Triangle::update(float dt) {
	pos.x += vel.x * dt;
	pos.y += vel.y * dt;
}

void Triangle::detectWallCollision(float screenWidth, float screenHeight) {
	if (pos.x >= screenWidth) {
		pos.x = screenWidth;
		invertXVelocity();
	} else if (pos.x <= 0.0f) {
		pos.x = 0.0f;
		invertXVelocity();
	}

	if (pos.y >= screenHeight) {
		pos.y = screenHeight;
		invertYVelocity();
	} else if (pos.y <= 0.0f) {
		pos.y = 0.0f;
		invertYVelocity();
	}
}

Vector2 Triangle::direction() const {
	float spd = std::sqrt(vel.x * vel.x + vel.y * vel.y);
	if (spd < 0.0001f) {
		return {1.0f, 0.0f};
	}

	return {vel.x / spd, vel.y / spd};
}

std::array<Vector2, 3> Triangle::shape() const {
	Vector2 forward = direction();
	Vector2 right = {-forward.y, forward.x};

	Vector2 tip = {pos.x + 12.0f * forward.x, pos.y + 12.0f * forward.y};

	Vector2 backCenter = {pos.x - 8.0f * forward.x, pos.y - 8.0f * forward.y};

	Vector2 backLeft = {backCenter.x - 6.0f * right.x,
	                    backCenter.y - 6.0f * right.y};

	Vector2 backRight = {backCenter.x + 6.0f * right.x,
	                     backCenter.y + 6.0f * right.y};

	return {tip, backLeft, backRight};
}

void Triangle::invertXVelocity() { vel.x *= -1.0f; }

void Triangle::invertYVelocity() { vel.y *= -1.0f; }
