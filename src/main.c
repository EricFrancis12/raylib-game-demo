#include <stdio.h>

#include "raylib/raygui.h"
#include "raylib/raylib.h"
#include "raylib/raymath.h"

#include "arena.c"
#include "strings.c"

int main()
{
    // Create arena
    mem_arena *arena = arena_create(MiB(1));

    // String manip demo
    char *s = concat(arena, 3, "Hello", " World!", " My Dear!");
    printf("%s\n", s);

    printf("`%s`\n", trim_right(arena, "hi"));
    printf("`%s`\n", trim_right(arena, "hi   "));
    printf("`%s`\n", trim_right(arena, "   hi"));
    printf("`%s`\n", trim_right(arena, "   hi   "));

    printf("`%s`\n", left_pad(arena, "hello", '-', 9));
    printf("`%s`\n", right_pad(arena, "hello", '-', 11));

    printf("`%s`\n", substr(arena, "hello", 1, 9));

    printf("`%d`\n", indexof("hello", 'l'));

    printf("`%d`\n", starts_with("hello", 'h'));
    printf("`%d`\n", starts_with("hello", 'l'));

    printf("`%d`\n", ends_with("hello", 'o'));
    printf("`%d`\n", ends_with("hello", 'l'));

    printf("`%d`\n", eq_ignore_case("hello", "HeLlO"));
    printf("`%d`\n", eq_ignore_case("foo", "bar"));

    str_split spl = split(arena, "Hello my name is John.", " ");
    for (int i = 0; i < spl.num_parts; i++)
    {
        printf("part[%d]: `%s`\n", i, spl.parts[i]);
    }

    // Basic Raylib UI
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Raylib Basic UI");
    SetTargetFPS(60);

    int counter = 0;
    bool buttonPressed = false;

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawText("Basic Raylib UI", 20, 20, 30, DARKGRAY);

        DrawText(TextFormat("Counter: %d", counter), 20, 70, 20, DARKBLUE);

        Rectangle buttonRect = {20, 110, 150, 40};
        Color buttonColor = buttonPressed ? DARKBLUE : BLUE;

        if (CheckCollisionPointRec(GetMousePosition(), buttonRect))
        {
            buttonColor = buttonPressed ? DARKBLUE : SKYBLUE;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                buttonPressed = true;
                counter++;
            }
        }

        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
        {
            buttonPressed = false;
        }

        DrawRectangleRec(buttonRect, buttonColor);
        DrawText("Click Me!", 45, 120, 20, WHITE);

        DrawText("Press ESC to exit", 20, screenHeight - 40, 20, GRAY);
        DrawFPS(screenWidth - 100, 20);

        EndDrawing();
    }

    CloseWindow();

    // Free arena
    arena_destroy(arena);

    return 0;
}
