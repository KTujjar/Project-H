#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>

class Entity {
protected:
    std::string entityName;
    SDL_FRect entityRect;            // position + size
    SDL_Texture* sprite = nullptr;

public:
    Entity() = default;
    virtual ~Entity() {}

    virtual void Update(float dt) = 0;
    virtual void Render(SDL_Renderer* r) = 0;
    virtual void onInteract() {}
    std::string getName() const { return entityName; }
};