#include "flock.hpp"

#include "raylib.h"
#include <cmath>

Flock::Flock(const FlockConfig &config)
    : screenWidth(config.screenWidth), screenHeight(config.screenHeight) {
	triangles.reserve(config.count);
	for (int i = 0; i < config.count; i++) {
		Vector2 pos = {
		    static_cast<float>(
		        GetRandomValue(static_cast<int>(config.margin),
		                       static_cast<int>(screenWidth - config.margin))),
		    static_cast<float>(GetRandomValue(
		        static_cast<int>(config.margin),
		        static_cast<int>(screenHeight - config.margin)))};

		float angle = static_cast<float>(GetRandomValue(0, 359)) * DEG2RAD;
		Vector2 vel = {std::cos(angle) * config.startSpeed,
		               std::sin(angle) * config.startSpeed};

		triangles.push_back({pos, vel});
	}
}

void Flock::update(float dt) {
	for (auto &triangle : triangles) {
		triangle.update(dt);
		triangle.detectWallCollision(screenWidth, screenHeight);
	}
}
