#include <raylib.h>

using namespace std;

int player_score = 0;
int cpu_score = 0;

class Ball
{
public:
	float x, y;
	int speed_x, speed_y;
	int radius;

	void draw() {
		DrawCircle(x, y, radius, WHITE);
	}

	void update() {
		x += speed_x;
		y += speed_y;

		if (y + radius >= GetScreenHeight() || y - radius <= 0)
		{
			speed_y *= -1;
		}
		if (x + radius >= GetScreenWidth())
		{
			cpu_score++;
			reset();
		}
			
		if( x - radius <= 0)
		{
			player_score++;
			reset();
		}
	}

	void reset()
	{
		x = GetScreenWidth() / 2;
		y = GetScreenHeight() / 2;

		int speed_choices[2] = { -1,1 };
		speed_x *= speed_choices[GetRandomValue(0, 1)];
		speed_y *= speed_choices[GetRandomValue(0, 1)];
	}
};

class Paddle
{
protected:
	void LimitMovement() {
		if (y <= 0)
		{
			y = 0;
		}
		if (y + height >= GetScreenHeight())
		{
			y = GetScreenHeight() - height;
		}
	}
public:
	float x, y;
	float width, height;
	int speed;

	void draw()
	{
		DrawRectangle(x, y, width, height, WHITE);
	}

	void update()
	{
		Vector2 mouse = GetMousePosition();

		y = mouse.y;
		

		LimitMovement();
	}
};

class CpuPaddle: public Paddle
{
public:
	void update(int ball_y)
	{
		if (y + height / 2 >= ball_y)
		{
			y = y - speed;
		}
		if (y + height / 2 <= ball_y)
		{
			y = y + speed;
		}
		LimitMovement();
	}

};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main()
{
	InitWindow(1280, 800, "pong");
	SetTargetFPS(60);
	

	ball.radius = 20;
	ball.x = 1280 / 2;
	ball.y = 800 / 2;
	ball.speed_x = 7;
	ball.speed_y = 7;

	player.width = 25;
	player.height = 120;
	player.x = 1280 - player.width - 10;
	player.y = 800/2 - player.width/2;
	player.speed = 6;

	cpu.width = 25;
	cpu.height = 120;
	cpu.x = 10;
	cpu.y = 800 / 2 - cpu.width / 2;
	cpu.speed = 10;

	while (WindowShouldClose() == false)
	{
		BeginDrawing();


		ClearBackground(BLACK);
		ball.update();
		player.update();
		cpu.update(ball.y);

		if (CheckCollisionCircleRec(Vector2{ ball.x,ball.y }, ball.radius, Rectangle{ player.x, player.y, player.width,player.height }))
		{
			ball.speed_x *= -1;
		}

		if (CheckCollisionCircleRec(Vector2{ ball.x,ball.y }, ball.radius, Rectangle{ cpu.x, cpu.y, cpu.width,cpu.height }))
		{
			ball.speed_x *= -1;
		}

		DrawLine(1280/2, 0, 1280 / 2, 800, WHITE);
		
		cpu.draw();
		ball.draw();
		player.draw();
		
		HideCursor();

		DrawText(TextFormat("%i", cpu_score), 1280 / 4 - 20, 20, 80, RED);
		DrawText(TextFormat("%i", player_score), 3* 1280 / 4 - 20, 20, 80, BLUE);
		
		
		EndDrawing();
	}

	CloseWindow();
	return 0;
}