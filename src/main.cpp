#include "raylib.h"
#include <array>
#include <cmath>
#include <vector>

struct Triangle {
	Vector2 pos;
	Vector2 vel;

	void update(float dt) {
		pos.x += vel.x * dt;
		pos.y += vel.y * dt;
	}

	void detectWallCollision(float screenWidth, float screenHeight) {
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

	Vector2 direction() const {
		float spd = sqrt(pow(vel.x, 2.0f) + pow(vel.y, 2.0f));
		if (spd < 0.0001) {
			return {1.0f, 0.0f};
		}

		return {vel.x / spd, vel.y / spd};
	}

	std::array<Vector2, 3> shape() const {
		Vector2 forward = direction();
		Vector2 right = {-forward.y, forward.x};

		Vector2 tip = {pos.x + 12.0f * forward.x, pos.y + 12.0f * forward.y};

		Vector2 backCenter = {pos.x - 8.0f * forward.x,
		                      pos.y - 8.0f * forward.y};

		Vector2 backLeft = {backCenter.x - 6.0f * right.x,
		                    backCenter.y - 6.0f * right.y};

		Vector2 backRight = {backCenter.x + 6.0f * right.x,
		                     backCenter.y + 6.0f * right.y};

		return {tip, backLeft, backRight};
	}

	void invertXVelocity() { vel.x *= -1.0f; }

	void invertYVelocity() { vel.y *= -1.0f; }
};

int main() {

	const float screenWidth = 1280.0f;
	const float screenHeight = 720.0f;
	const int targetFps = 60;
	const float margin = 20.0;
	const float startSpeed = 150.0f;
	const int MAX_TARGETS = 200;

	InitWindow(screenWidth, screenHeight, "Murmuration");

	std::vector<Triangle> triangles;
	triangles.reserve(MAX_TARGETS);

	for (int i = 0; i < MAX_TARGETS; i++) {
		Vector2 pos = {(float)GetRandomValue(margin, screenWidth - margin),
		               (float)GetRandomValue(margin, screenHeight - margin)};

		float angle = (float)GetRandomValue(0, 359) * DEG2RAD;
		Vector2 vel = {std::cos(angle) * startSpeed,
		               std::sin(angle) * startSpeed};
		Triangle triangle = {pos, vel};

		triangles.push_back(triangle);
	}

	SetTargetFPS(targetFps);

	while (!WindowShouldClose()) {

		float dt = GetFrameTime();

		for (int i = 0; i < triangles.size(); i++) {
			triangles[i].update(dt);
			triangles[i].detectWallCollision(screenWidth, screenHeight);
		}

		BeginDrawing();
		ClearBackground(MAROON);

		for (int i = 0; i < triangles.size(); i++) {
			auto corners = triangles[i].shape();
			DrawTriangle(corners[0], corners[1], corners[2], RAYWHITE);
		}
		EndDrawing();
	}

	CloseWindow();

	return 0;
}