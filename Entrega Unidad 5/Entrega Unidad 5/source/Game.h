#pragma once
#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "raylib.h"
#include <cstdlib>
#include <time.h>

class Game
{
private: 

	//Parametros de la pelota
	
	//Sprite de la pelota
	Texture2D pelota = LoadTexture("Assets/ball.png");
	//origen del sprite
	Vector2 origen_pelota;
	//Posicion de la pelota
	Vector2 pos_pelota;
	//radio de la pelota
	float radio_pelota;
	//Color de la pelota
	Color color_pelota;
	//Velocidad de la pelota
	Vector2 velocidad_pelota;
	//Escala pelota
	float escala_pelota;


	float deltaTime;

	//Texto en pantalla
	const char* mensaje;
	int pos_x;
	int pos_y;
	int font_size;
	Color text_color;


public:

	Game(int _width, int _heigth);
	~Game();

	void Event();

	void UpdateBall(int _width, int _heigth);

	void DrawGame();


};

