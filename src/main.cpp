#include "raylib.h"
#include <vector>

struct Triangle {
	Vector2 pos;
	Vector2 vel;

	Triangle(Vector2 pos, Vector2 vel) {
		this->pos = pos;
		this->vel = vel;
	};

	void update(float dt) {
		pos.x += vel.x * dt;
		pos.y += vel.y * dt;
	}

	void detectWallCollision(int screenWidth, int screenHeight) {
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

	Vector2 tip() { return {pos.x + 12.0f, pos.y}; }

	Vector2 top() { return {pos.x - 8.0f, pos.y - 6.0f}; }

	Vector2 bottom() { return {pos.x - 8.0f, pos.y + 6.0f}; }

	void invertXVelocity() { vel.x *= -1.0f; }

	void invertYVelocity() { vel.y *= -1.0f; }
};

int main() {

	const int screenWidth = 1280;
	const int screenHeight = 720;

	InitWindow(screenWidth, screenHeight, "Murmuration");

	Vector2 pos = {(float)screenWidth / 2, (float)screenHeight / 2};
	Vector2 vel = {100.0f, 0.0f};

	Triangle triangle = {pos, vel};

	int targetFps = 60;
	SetTargetFPS(targetFps);

	while (!WindowShouldClose()) {

		float dt = GetFrameTime();

		BeginDrawing();

		triangle.update(dt);
		triangle.detectWallCollision(screenWidth, screenHeight);

		ClearBackground(MAROON);
		DrawTriangle(triangle.tip(), triangle.top(), triangle.bottom(),
		             RAYWHITE);

		EndDrawing();
	}

	CloseWindow();

	return 0;
}