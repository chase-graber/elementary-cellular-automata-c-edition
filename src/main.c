#include "util.h"
#include "raymath.h"

#define CELL_SIZE 12
#define WORLD_DIMENSIONS 64
#define SCREEN_DIMENSIONS WORLD_DIMENSIONS * CELL_SIZE

typedef struct
{
	uint64_t grid[WORLD_DIMENSIONS];
	uint8_t ecaRule;
} World;

void determineCellStates(World* world)
{
	for (int row_idx = 1; row_idx < WORLD_DIMENSIONS; row_idx++)
	{
		uint64_t lastRow = world->grid[row_idx - 1];
		uint64_t row = 0;

		for (int i = 0; i < WORLD_DIMENSIONS; i++)
		{
			uint8_t pattern = 0;

			for (int j = -1; j < 2; j++) pattern |= getBitU64(lastRow, i + j) << (j + 1);

			row |= getBitU8(world->ecaRule, pattern) << i;
		}

		world->grid[row_idx] = row;
	}
}

void draw(World* world)
{
	const Vector2 CELL_DIMENSIONS = (Vector2){ CELL_SIZE, CELL_SIZE };

	BeginDrawing();
	ClearBackground(BLACK);

	for (int row = 0; row < sizeof(world->grid) / sizeof(world->grid[0]); row++) {
		for (int col = 0; col < WORLD_DIMENSIONS; col++)
		{
			if (getBitU64(world->grid[row], col) == 1) {
				Vector2 pos = Vector2Scale((Vector2) { col, row }, CELL_SIZE);
				DrawRectangleV(pos, CELL_DIMENSIONS, WHITE);
			}
		}
	}

#ifdef _DEBUG
	DrawFPS(10, 10);
#endif

	EndDrawing();
}

World initWorld(uint8_t rule)
{
	World world = (World){
		.ecaRule = rule,
		.grid[0] = randomU64()
	};
	determineCellStates(&world);

	SetWindowTitle(TextFormat("Elementary Cellular Automata | Rule = %d | Initial State = %d", rule, world.grid[0]));

	return world;
}

int main(void)
{
#ifdef _DEBUG
	SetTraceLogLevel(LOG_DEBUG);
#elif
	SetTraceLogLevel(LOG_WARNING);
#endif

	InitWindow(SCREEN_DIMENSIONS, SCREEN_DIMENSIONS, "Elementary Cellular Automata | Rule = | Initial State = ");
	SetTargetFPS(60);

	World world = initWorld(randomU8());

	while (!WindowShouldClose())
	{
		if (IsKeyPressed(KEY_R)) world = initWorld(randomU8());

		draw(&world);
	}

	CloseWindow();

	return 0;
}
