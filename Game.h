#ifndef GAME_H
#define GAME_H
#define WIDTH 1000
#define HEIGHT 520
#include "LevelParser.h"
#include <math.h>

    class Game{

        public:
            Game();//le constructeur de la classe Game
            void render();//la méthode chargé du rendu
            void update();//la mise à jour des objects et des éléments du jeu
            void handleEvents();//la gestion des évènements
            bool manageCollisions();
            void rotateCube();
            ~Game();//le deconstructeur de la classe
        private:
            SDL_Window *window = nullptr;
            SDL_Renderer *renderer = nullptr;
            int  actuelTimer = 0, afterGraphicTimer = 0, afterTimer = 0, fps = 17;
            bool running = true;
            SDL_Surface *icon = nullptr;
            SDL_Event event;

            //partie tilemap
            Level* level1;
            LevelParser parser;
            std::vector<SDL_Rect> grounds;//les rect pour la gestion des collisions avec le sol
            std::vector<SDL_Rect> death;//les rect pour la gestion des collisions avec les pics
            SDL_Rect playerRect = { 300, 490, 20, 20};
            SDL_Texture* cubeTexture = nullptr; 
            float impulsion = -9;
            float YVelocity = 0;
            float gravity = 0.5;
            float angle = 0;
            float rotationSpeed = 3;
            float offset = 0.0f;
            bool enLair = false;
    };
#endif
