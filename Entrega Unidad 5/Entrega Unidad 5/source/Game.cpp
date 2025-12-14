#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "raylib.h"
#include <cstdlib>
#include <time.h>
#include "Game.h"

Game::Game(int _width, int _heigth)
{
	
	
	pos_pelota = { (float)_width / 2,(float)_heigth / 2 };
	radio_pelota = 27.0f;
	color_pelota = Fade(BLACK, 0.5f);
	velocidad_pelota = { 50.0f,50.0f };
	origen_pelota = { (float)pos_pelota.x - radio_pelota, (float)pos_pelota.y - radio_pelota};
	escala_pelota = 0.1f;

	mensaje = "Presiona la tecla ARRIBA para aumentar la velocidad y presiona la tecla ABAJO para disminuir la velocidad. Presiona ESCAPE para salir";
	pos_x = 0;
	pos_y = 0;
	font_size = 10;
	text_color = BLACK;
}

Game::~Game()
{
	UnloadTexture(pelota);
}


void Game::Event()
{

	if (IsKeyPressed(KEY_ESCAPE))
	{
		CloseWindow();
	}

	if (IsKeyPressed(KEY_UP))
	{
		velocidad_pelota.x *= 1.5f;
		velocidad_pelota.y *= 1.5f;
	}

	if (IsKeyPressed(KEY_DOWN))
	{
		velocidad_pelota.x *= 0.5f;
		velocidad_pelota.y *= 0.5f;
	}

}

void Game::UpdateBall(int _width,int _heigth)
{

	deltaTime = GetFrameTime();

	//Movemos la pelota segun la velocidad establecida
	pos_pelota.x += velocidad_pelota.x * deltaTime;
	pos_pelota.y += velocidad_pelota.y * deltaTime;

	origen_pelota.x += velocidad_pelota.x * deltaTime;
	origen_pelota.y += velocidad_pelota.y * deltaTime;

	//Detectamos colisiones con los extremos de las pantallas e invertimos su direccion
	if ((pos_pelota.x + radio_pelota) >= _width)
	{
		pos_pelota.x = _width - radio_pelota;
		origen_pelota.x = _width - ((float)pelota.width * escala_pelota);
		velocidad_pelota.x *= -1;

		color_pelota.r = GetRandomValue(0, 255);
		color_pelota.g = GetRandomValue(0, 255);
		color_pelota.b = GetRandomValue(0, 255);
	}
	if ((pos_pelota.x - radio_pelota) <= 0)
	{
		pos_pelota.x = radio_pelota;
		origen_pelota.x = 0;
		velocidad_pelota.x *= -1;

		color_pelota.r = GetRandomValue(0, 255);
		color_pelota.g = GetRandomValue(0, 255);
		color_pelota.b = GetRandomValue(0, 255);
	}

	if ((pos_pelota.y + radio_pelota) >= _heigth)
	{
		pos_pelota.y = _heigth - radio_pelota;
		origen_pelota.y = _heigth - ((float)pelota.height * escala_pelota);
		velocidad_pelota.y *= -1;

		color_pelota.r = GetRandomValue(0, 255);
		color_pelota.g = GetRandomValue(0, 255);
		color_pelota.b = GetRandomValue(0, 255);

	}

	if ((pos_pelota.y - radio_pelota) <= 0)
	{
		pos_pelota.y = radio_pelota;
		origen_pelota.y = 0;
		velocidad_pelota.y *= -1;

		color_pelota.r = GetRandomValue(0, 255);
		color_pelota.g = GetRandomValue(0, 255);
		color_pelota.b = GetRandomValue(0, 255);
	}

}

void Game::DrawGame()
{

	//Limpiamos la pantalla
	ClearBackground(WHITE);

	//Mensaje de sistema
	DrawText(mensaje,pos_x,pos_y,font_size,text_color);

	//Dibujamos la pelota con su sprite
	DrawTextureEx(pelota, origen_pelota, 0, escala_pelota, WHITE);
	DrawCircleV(pos_pelota,radio_pelota,color_pelota);

}
