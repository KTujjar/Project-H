#include "Mob.hpp"

Mob::Mob() {}
Mob::~Mob() {
    if (idleSpriteSheet) SDL_DestroyTexture(idleSpriteSheet);
    if (walkSpriteSheet) SDL_DestroyTexture(walkSpriteSheet);
}

void Mob::Init(SDL_Renderer* r, const std::string& name, const char* idleLoc, const char* walkLoc,
               float cW, float cH, float X, float Y) 
{
    this->entityName = name;
    this->idleSpriteSheetLocation = idleLoc;
    this->walkSpriteSheetLocation = walkLoc;
    this->canvasWidth = cW;
    this->canvasHeight = cH;

    idleSpriteSheet = IMG_LoadTexture(r, idleLoc);
    if(idleSpriteSheet == nullptr)
    {
        SDL_Log("Idle Sprite Sheet could not be loaded");
    }
    SDL_SetTextureScaleMode(idleSpriteSheet, SDL_SCALEMODE_NEAREST);

    walkSpriteSheet = IMG_LoadTexture(r, walkLoc);
    if(walkSpriteSheet == nullptr)
    {
        SDL_Log("Walk Sprite Sheet could not be loaded");
    }
    SDL_SetTextureScaleMode(walkSpriteSheet, SDL_SCALEMODE_NEAREST);


    currentSpriteSheet = idleSpriteSheet;

    entityRect = { X, Y, 160, 160 };
    currentFrameRect = { 0, cH, cW, cH };
}


void Mob::Update(float dt, const Player& player) {
    // If you want polymorphic Update usage (no player)
}

void Mob::Render(SDL_Renderer* r) {

    const Uint32 frameDuration = 100;

    int currentSpriteSheetWidth = currentSpriteSheet->w;

    int animationFrames = currentSpriteSheetWidth / canvasWidth;

    Uint32 ticks = SDL_GetTicks();
    int currentFrame = (ticks / frameDuration) % static_cast<int>(animationFrames);
    
    currentFrameRect.x = 0 + canvasWidth * currentFrame;    

    SDL_RenderTexture(r, currentSpriteSheet, &currentFrameRect, &entityRect);

    SDL_FRect collisionRect = getCollisionRect();
    
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    if(!SDL_RenderRect(r, &collisionRect))
    {
        SDL_Log("Collision Rect for %s not loading", entityName);
    }
}

SDL_FRect Mob::getCollisionRect()
{
    return {entityRect.x + 62, entityRect.y + 62, entityRect.w - 125, entityRect.h - 125};
}

void Mob::onInteract(SDL_FRect playerCollision)
{

}

// void Mob::Update(float dt, float playerX, float playerY) {
//     // Example AI movement: move toward player
//     float dx = playerX - entityRect.x;
//     float dy = playerY - entityRect.y;
//     float length = SDL_sqrtf(dx*dx + dy*dy);

//     if (length > 0.1f) {
//         entityRect.x += (dx / length) * movementSpeed * dt;
//         entityRect.y += (dy / length) * movementSpeed * dt;
//     }
// }

// #include "Mob.hpp"


// Mob::Mob()
// {

// }
// Mob::~Mob()
// {
    
// }


// void Mob::Update(float dt, float playerX, float playerY)
// {
//     //mob collision
//     SDL_FRect mobC = getCollisionRect();

//     //distance between player and mob
//     float distanceX = playerX - mobC.x;
//     float distanceY = playerY - mobC.y;
//     float length = SDL_sqrtf(distanceX * distanceX + distanceY * distanceY);

//     if(length != 0)
//     {
//         distanceX /= length;
//         distanceY /= length;
//     }

//     entityRect.x += distanceX * movementSpeed * dt;
//     entityRect.y += distanceY * movementSpeed * dt;
// }

// void Mob::Init(SDL_Renderer *r, const char* name, const char* idleLoc, const char* walkLoc, float cW, float cH, float X, float Y)
// {
//     entityName = name;
//     idleSpriteSheetLocation = idleLoc;
//     walkSpriteSheetLocation = walkLoc;
//     canvasWidth = cW;
//     canvasHeight = cH;



//     idleSpriteSheet = IMG_LoadTexture(r, idleSpriteSheetLocation);

//     if(idleSpriteSheet == nullptr)
//     {
//         SDL_Log("Could Not load %s Idle Texture", entityName);

//     }

//     SDL_SetTextureScaleMode(idleSpriteSheet, SDL_SCALEMODE_NEAREST);

//     walkSpriteSheet = IMG_LoadTexture(r, walkSpriteSheetLocation);

//     if(walkSpriteSheet == nullptr)
//     {
//         SDL_Log("Could Not load %s Idle Texture", entityName);

//     }

//     SDL_SetTextureScaleMode(walkSpriteSheet, SDL_SCALEMODE_NEAREST);

//     idleDownRect = {0, canvasHeight, canvasWidth, canvasHeight};
//     entityRect = {X,Y,125,125};

//     currentFrameRect = idleDownRect;
//     currentSpriteSheet = idleSpriteSheet;
// }

// SDL_FRect Mob::getCollisionRect()
// {
//     return {mobRect.x + 50, mobRect.y + 50, mobRect.w - 100, mobRect.h - 100};
// }

// bool Mob::Render(SDL_Renderer *r)
// {
//     const Uint32 frameDuration = 100;

//     int currentSpriteSheetWidth = currentSpriteSheet->w;

//     int animationFrames = currentSpriteSheetWidth / canvasWidth;

//     Uint32 ticks = SDL_GetTicks();
//     int currentFrame = (ticks / frameDuration) % static_cast<int>(animationFrames);
//     //SDL_Log("%d", currentFrame);
//     currentFrameRect.x = 0 + canvasWidth * currentFrame;    
//     //SDL_Log("%f", currentFrameRect.x);

//     if(!SDL_RenderTexture(r, currentSpriteSheet, &currentFrameRect, &mobRect))
//     {
//         return false;
//     }

//     SDL_FRect collisionRect = getCollisionRect();
    
//     SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
//     if(!SDL_RenderRect(r, &collisionRect))
//     {
//         SDL_Log("Collision Rect for %s not loading", mobName);
//         return false;
//     }

//     return true;

// }