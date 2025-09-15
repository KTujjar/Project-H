#include "NPC.hpp"

NPC::NPC()
{

}

NPC::~NPC()
{
    if (idleSpriteSheet) SDL_DestroyTexture(idleSpriteSheet);
    if (walkSpriteSheet) SDL_DestroyTexture(walkSpriteSheet);
    if (dialogueManager) delete dialogueManager;
}

void NPC::Init(SDL_Renderer* r, const std::string& name, const char* idleLoc, const char* walkLoc,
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

    dialogueManager = new DialogueManager(r, Global::windowWidth, Global::windowHeight);

    firstLines = {
        {"White Man", "It’s cold. Too cold."},
        {"Unknown", "Do you hear them?"},
        {"White Man", "The footsteps grow louder..."}
    };

    randomLines = {
        {"White Man", "Look for the location of the sound"},
        {"White Man", "What was that sound"},
        {"White Man", "The footsteps grow louder..."}
    };

    dialogueManager->setDialogue(firstLines);
    //crashing from this
    //dialogueManager->setDialogue(lines);
}

void NPC::Update(float dt, const Player& player) {

}

void NPC::Dialogue()
{
}

void NPC::Render(SDL_Renderer* r) {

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
    if(interact)
    {
        dialogueManager->render();
    }
}

SDL_FRect NPC::getCollisionRect()
{
    return {entityRect.x + 62, entityRect.y + 62, entityRect.w - 125, entityRect.h - 125};
}

void NPC::onInteract(SDL_FRect playerCollision)
{
    SDL_FRect collisionNPC = getCollisionRect();
    
    if(SDL_HasRectIntersectionFloat(&playerCollision, &collisionNPC))
    {
        if(interact == true)
        {
            dialogueManager->nextLine();
        }
        else if(!dialogueManager->isActive())
        {
            srand(time(NULL));
            int randomLineIdx = rand() % randomLines.size();
            dialogueManager->setDialogue({randomLines[randomLineIdx]});
            interact = false;
        }
        interact = true;
    }
    else
    {
        interact = false;
    }
}