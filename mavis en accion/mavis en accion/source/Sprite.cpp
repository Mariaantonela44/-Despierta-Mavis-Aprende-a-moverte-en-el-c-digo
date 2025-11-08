#include "Sprite.h"
#include "raylib.h"

ventana::ventana() {
    player1 = { 0 };  
    fondoimagen = { 0 };
    anchopantalla = 1080;
    altopantalla = 920;
    escala1 = 0.2f;
    rotacion = 0.0f;
    rotacion1 = 0.0f;
    posicion = { 0,0 };
    posicion1 = { 0,0 };
    velocidad = 200;
    saltando = false;
    alturaSalto = 100.0f;
   inicio = 300.0f;
   mostrarmensaje = false;
    ButtonAct = false;
    BackGroundColor = WHITE;
}

void ventana::limpiar() {
    UnloadTexture(fondoimagen);
    UnloadTexture(player1);
    UnloadSound(sonidosalto);
    CloseAudioDevice();
    CloseWindow();
}

ventana::~ventana() {
    limpiar();
}

void ventana::Cargatextura() {
    InitWindow(anchopantalla, altopantalla, "Despierta, Mavis... Aprende a moverte en el codigo");

    InitAudioDevice();
    SetMasterVolume(1.0f);

    SetTargetFPS(60);

    posicion1 = { 200, 300 };

    fondoimagen = LoadTexture("imagenes/fondo1.png");
    SetTextureFilter(fondoimagen, TEXTURE_FILTER_BILINEAR);

    player1 = LoadTexture("imagenes/mario1.png");
    SetTextureFilter(player1, TEXTURE_FILTER_BILINEAR);

    sonidosalto = LoadSound("imagenes/salto.wav"); 
    SetSoundVolume(sonidosalto, 0.8f);
}

void ventana::movimiento() {
    while (!WindowShouldClose()) {
        float deltatime = GetFrameTime();
        float velocidad = 200.0f;

		// MOVIMIENTO IZQUIERDA Y DERECHA   
        if (IsKeyDown(KEY_RIGHT)) {
            posicion1.x = posicion1.x + velocidad * deltatime;
        }
        if (IsKeyDown(KEY_LEFT)) {
            posicion1.x = posicion1.x - velocidad * deltatime;
        }
		//TECLA R RESETEA POSICION  
        if (IsKeyPressed(KEY_R)) {
            posicion1 = { 200, 300 };
            saltando = false;
        }
        // SALTO CON ESPACIO
        if (!saltando && IsKeyPressed(KEY_SPACE)) {
            saltando = true;
            PlaySound(sonidosalto);
        }

        if (saltando) {
            posicion1.y -= 300 * deltatime;
            if (posicion1.y <= inicio - alturaSalto) {
                saltando = false;
            }
        }
        else {
            if (posicion1.y < inicio) {
                posicion1.y += 300 * deltatime;
                if (posicion1.y > inicio) {
                    posicion1.y = inicio;
                }
            }
        } 
        //MENSAJE POR PRESIONAR M
   
        if (IsKeyPressed(KEY_M)) {
            mostrarmensaje = !mostrarmensaje;
        }

        // LIMITES DE PANTALLA
        if (posicion1.x < 0) posicion1.x = 0;
        if ((posicion1.x + player1.width * escala1) > anchopantalla) {
            posicion1.x = anchopantalla - player1.width * escala1;
        }
		//CLICK MOUSE BOTON 
        Vector2 MousePos = GetMousePosition();

        if (MousePos.x >= 800 && MousePos.x <= 915 && MousePos.y >= 370 && MousePos.y <= 425 &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            ButtonAct = !ButtonAct;
        }

        if (ButtonAct == false) {
            BackGroundColor = WHITE;
        }
        else {
            BackGroundColor = DARKBLUE;
        }

        BackGroundColor = (ButtonAct ? DARKBLUE : WHITE);

        BeginDrawing();

        ClearBackground(BackGroundColor);

        Rectangle rectangulotextura = { 0, 0, (float)fondoimagen.width, (float)fondoimagen.height };
        Rectangle rectangulopantalla = { 0, 0, (float)anchopantalla, (float)altopantalla };

        DrawTexturePro(fondoimagen, rectangulotextura, rectangulopantalla, { 0, 0 }, 0.0f, BackGroundColor);

        DrawTextureEx(player1, posicion1, rotacion1, escala1, WHITE);

        DrawText(TextFormat("MARIO BROS Posicion: %.0f, %.0f", posicion1.x, posicion1.y), 10, 40, 20, BLACK);
        DrawText("Movimiento: Flechas | Salto: Espacio | Reset: R | Mensaje: M", 10, 10, 20, BLACK);

        DrawCircleV(GetMousePosition(), 10, RED);

        if (mostrarmensaje) {
            DrawRectangle(300, 200, 400, 100, Fade(DARKBLUE, 0.6f));
            DrawText("PRUEBAS EN MAVI", 320, 240, 20, RAYWHITE);
        }
        DrawRectangle(800, 370, 115, 55, (ButtonAct ? DARKBLUE : LIGHTGRAY));
        DrawText("Click", 820, 385, 20, BLACK);

        EndDrawing();
    }
}