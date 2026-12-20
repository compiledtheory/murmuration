#pragma once

#include "triangle.hpp"
#include <vector>

struct FlockConfig {
	int count;
	float margin;
	float startSpeed;
	float screenWidth;
	float screenHeight;
};

struct Flock {
	std::vector<Triangle> triangles;
	float screenWidth;
	float screenHeight;

	explicit Flock(const FlockConfig &config);

	void update(float dt);
};
