#include "Game.h"

Game:: Game(){

    if(SDL_Init(SDL_INIT_VIDEO) >= 0){//on va initialiser les éléments dont la SDL a besoin
        //initialisation bien passée
        window = SDL_CreateWindow("Geometry Dash", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
        if(window == NULL){
            //on a pas pu créer la fenêtre du jeu donc on ne lance pas le jeu
            running =  false;
            std::cout<<"Echec creation de la fenetre\n";
        }
        else{//on a reussi à créer la fenetre du jeu on passe donc à la suite
            renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
            if(renderer == NULL){
                //on a pas reussi à creer le rendu de la fenetre pour l'affichage des différentes images du jeu
                running = false;//on ne lance donc pas le jeu
                std::cout<<"Echec creation du rendu de la fenetre\n";
            }
            else{//en fin de compte on a reussi à creer le rendu donc on peut continuer les autres initialisations
                icon = IMG_Load("Graphics/icon.jpg");
                if(icon != NULL){//chargement de l'icone du jeu parfaitement faite on continue les initialisations
                    SDL_SetWindowIcon(window,icon);
                    level1 = parser.createMap("Graphics", "carte2.tmx");//recuperation du niveau
                    if(level1 == NULL){
                        std::cout<<"Echec lors de la creation de la map\n";
                        running = false;
                    }
                    else{
                        
                        if(level1->loadTexture(renderer)){
                            //les textutes ont bien été chargées donc on peut continuer les autres initialisations
                            TileLayer::loadScreenSize({0,0,WIDTH,HEIGHT});//on a besoin de connaitre la taille de la fenetre pour pouvoir facilement faire les calculs relatifs aux scrolling et à l'affichage des tuiles
                            /************************Les autres initialisations continuent à partir d'ici **************************/
                            for(ObjectLayer& object : level1->getObjects()){
                                if(object.getType() == "ground"){
                                    SDL_Rect rect = {(int)object.getX(), (int)object.getY(), (int)object.getWidth(), (int)object.getHeight()};
                                    grounds.push_back(rect);
                                }
                                else if(object.getType() == "death"){
                                    SDL_Rect rect = {(int)object.getX(), (int)object.getY(), (int)object.getWidth(), (int)object.getHeight()};
                                    death.push_back(rect);
                                }
                                
                            }
                            cubeTexture = IMG_LoadTexture(renderer, "Graphics/cube.png");
                        }
                        else{
                            std::cout<<"Echec lors du chargement des textures des tilesets\n";
                            running = false;//on arrête le jeu
                        }
                    }
                } 
                else{//on a pas réussi à charger l'image de l'icone du jeu donc on arrête le jeu
                    running = false;
                    std::cout<<"Echec chargement de l'icone du jeu\n";
                }
            }
        }
    }
    else{
        running = false;//si l'initialisation c'est mal passée pas de lancement du jeu
        std::cout<<"Echec lors de l'initialisation\n";
    }
}

void Game:: render(){
    SDL_SetRenderDrawColor(renderer, 189, 24, 49, 255);
    SDL_RenderClear(renderer);
    level1->render(renderer); 
    SDL_Point center = {playerRect.w / 2,playerRect.h / 2};
    SDL_RenderCopyEx(renderer,cubeTexture,nullptr,&playerRect,angle,&center,SDL_FLIP_NONE);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN://cette technique rend les déplacements du joueur effectivement plus fluide
                switch(event.key.keysym.sym){
                    case SDLK_SPACE:
                        if(!enLair){
                            YVelocity = impulsion;
                            enLair = true;
                        }
                        break;
                }
                break;
            case SDL_QUIT:
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            render();
            playerRect.y += YVelocity;
            YVelocity += gravity;
            if(enLair){
                angle += rotationSpeed;

                if (angle >= 360.0f)
                    angle -= 360.0f;
            }
            manageCollisions();
            afterGraphicTimer = actuelTimer;
        } 
        if(actuelTimer - afterTimer >= 10){
            level1->scrolling(-1,0);
            offset -= 4;
            afterTimer = actuelTimer;
        }
        handleEvents();  
    }
}

bool Game:: manageCollisions(){
    SDL_Rect subRect = playerRect;
    subRect.x = playerRect.x + abs(offset);
    for(SDL_Rect& rect : grounds){
       if(SDL_HasIntersection(&subRect, &rect) && subRect.y < rect.y){
            YVelocity = 0;
            playerRect.y = rect.y - playerRect.h;
            enLair = false;
            // SNAP rotation (Geometry Dash style)
            angle = round(angle / 90.0f) * 90.0f;
       }
    }
    for(SDL_Rect& rect : death){
       if(SDL_HasIntersection(&subRect, &rect)){
            running = false;
       }
    }
    return false;
}

Game:: ~Game(){
    TileLayer::destroyTexture();
    SDL_DestroyTexture(cubeTexture);
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_FreeSurface(icon);
    SDL_Quit();
}
