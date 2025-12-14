#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "raylib.h"
#include <cstdlib>
#include <time.h>
#include "Game.h"

int main(void)
{
    int width = 800;
    int heigth = 600;
    const char* title = "Entrega Unidad 5 - Leonel Mc Cormack";
    
    InitWindow(width, heigth, title);
    SetTargetFPS(60);

    Game* partida = new Game(width, heigth);

    // Bucle principal del juego (se repite hasta que se cierre la ventana)
    while (!WindowShouldClose())
    {
        
        partida->Event();
        partida->UpdateBall(width,heigth);

        // Iniciamos la etapa de dibujo
        BeginDrawing();

        partida->DrawGame();

        // Finalizamos el dibujo
        EndDrawing();
    }

    partida->~Game();

    // Cerramos la ventana
    CloseWindow();

    return 0;
}

