#pragma once
#include "Global.hpp"
#include "Entity.hpp"
#include "DialogeManager.hpp"
#include <ctime>
#include <cmath>

class NPC : public Entity {
    private:
        const char* idleSpriteSheetLocation = nullptr;
        const char* walkSpriteSheetLocation = nullptr;

        float canvasWidth = 0.0f;
        float canvasHeight = 0.0f;

        SDL_Texture* idleSpriteSheet = nullptr;
        SDL_Texture* walkSpriteSheet = nullptr;

        SDL_FRect currentFrameRect{};
        SDL_Texture* currentSpriteSheet = nullptr;

        bool interact = false;

        float movementSpeed = 100.0f;   

        std::vector<DialogueLine> firstLines;
        std::vector<DialogueLine> randomLines;
        
        DialogueManager* dialogueManager;
    public:
        NPC();
        ~NPC();

        void Init(SDL_Renderer* r, const std::string& name, const char* idleLoc, const char* walkLoc,
                float cW, float cH, float X, float Y);
        void Update(float dt, const Player& player) override; // empty if you don't need generic update
        void Dialogue();
        void Render(SDL_Renderer *r) override;
        void onInteract(SDL_FRect playerCollision) override;

        SDL_FRect getCollisionRect() override;
};