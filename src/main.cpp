#include "flock.hpp"
#include "raylib.h"

int main() {
	const float screenWidth = 1280.0f;
	const float screenHeight = 720.0f;
	const int targetFps = 60;

	const FlockConfig flockConfig{
	    .count = 200,
	    .margin = 20.0f,
	    .startSpeed = 150.0f,
	    .screenWidth = screenWidth,
	    .screenHeight = screenHeight,
	};

	InitWindow(static_cast<int>(screenWidth), static_cast<int>(screenHeight),
	           "Murmuration");

	Flock flock(flockConfig);

	SetTargetFPS(targetFps);

	while (!WindowShouldClose()) {
		float dt = GetFrameTime();

		flock.update(dt);

		BeginDrawing();
		ClearBackground(MAROON);

		for (const auto &triangle : flock.triangles) {
			auto corners = triangle.shape();
			DrawTriangle(corners[0], corners[1], corners[2], RAYWHITE);
		}
		EndDrawing();
	}

	CloseWindow();

	return 0;
}
