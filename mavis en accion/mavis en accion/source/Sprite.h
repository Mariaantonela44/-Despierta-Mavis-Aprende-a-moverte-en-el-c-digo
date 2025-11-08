#ifndef SPRITE_H
#define SPRITE_H
#include "raylib.h"

class ventana {
private:
    Texture2D fondoimagen;
    Texture2D player1;
	Vector2 posicion;   
    Vector2 posicion1;
    Sound sonidosalto = { 0 };
    float velocidad;
    float escala1;
	float rotacion;
    float rotacion1;
    int anchopantalla;
    int altopantalla;
	bool saltando;  
    float alturaSalto;
	float inicio; 
    bool mostrarmensaje;
    bool ButtonAct; 
    Color BackGroundColor;

public:
    ventana();
    ~ventana();
    void limpiar();
    void Cargatextura();
    void movimiento();
};



#endif

